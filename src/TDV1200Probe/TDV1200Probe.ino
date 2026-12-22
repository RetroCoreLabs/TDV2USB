//
// TDV 1200 keyboard probe: drive the keyboard by hand from a PC and log every byte it sends.
//
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Ronny Hansen
// RetroCore Labs - TDV2USB, Tandberg keyboard to USB adapter
//

// This is a bench tool, not the adapter firmware. It exists because the TDV 1200 keyboard's
// protocol is only partly known: what is known was read from the terminal ROM 967200
// (docs/TDV1200-KEYBOARD.md, "The protocol, read from the terminal's program"). The probe lets
// Ronny send any byte, change the speed, drive the reset line, and see the answer with its time.
//
// Wiring (LOLIN S2 Mini, or S3 Mini in brackets, through a 3.3 V / 5 V BSS138 level shifter; never
// wire 5 V straight to an ESP32 pin). The step-by-step breadboard test is docs/BREADBOARD.md.
//   IO11 -> shifter -> RJ12 position 2, yellow, data to the keyboard (S3 Mini: IO11 as well)
//   IO9  <- shifter <- RJ12 position 3, green,  data from the keyboard (S3 Mini: IO13), plus 1.5k from green
//          to GND (the same as R5 on hardware/kicad/rev1). With no keyboard the 1.5k pulls the
//          5 V side low and the BSS138 then pulls IO9 low too (about 0.4 V, worked out in
//          docs/TDV1200-KEYBOARD.md, "Decided for rev 1"), which is how an unplugged keyboard is seen.
//   IO7  -> shifter -> RJ12 position 5, black,  reset to the keyboard (S3 Mini: IO12)
//          (setup() leaves it high. If the keyboard's reset is active high, as worked out in
//          docs/TDV1200-KEYBOARD.md, high holds the keyboard in reset: then try r 0 before t.)
//   VBUS (5 V)      -> RJ12 position 1, white;  GND -> RJ12 position 4, red
//   IO15 = the S2 Mini's own LED (S3 Mini: its RGB LED on IO47, needs Arduino core 3.x): on while
//   the keyboard has passed the test and is plugged in.
// The same pads as hardware/kicad/rev1 uses for the S2 Mini and the S3 Mini.
//
// Keyboard watching (on by default, command a): the data line from the keyboard should sit high
// while it is idle (a serial line's rest level; NOT yet measured on this keyboard). Low for longer
// than GONE_MS means the keyboard is gone; high again for SETTLE_MS means it is back. Then any
// junk bytes are thrown away, the reset pulse is given if one is set (command k), and the
// power-up test runs. A pass lights the LED. A failed test is tried again every RETRY_MS.
//
// Made to be driven by a program or an AI as well as by hand: every command ends with a line "OK"
// or "ERR ...", and every event line starts with a fixed word (RX, TX, RESET, KEYBOARD, JUNK,
// TEST) followed by the time in ms since start.
//
// Commands, one per line, over the USB serial port (any speed setting on the PC side):
//   ?               this help
//   s 01 11 10      send bytes (hex)
//   b 2400          set the line speed, both directions
//   f 8N1 | 8N2 | 8E1 | 8O1   set the frame
//   r 0 | r 1       hold the reset line low / high (3.3 V side; the shifter keeps the level)
//   p 1 50          pulse the reset line to level 1 for 50 ms, then back
//   t               run the terminal's power-up test: 01, 11, 10, each waiting for an answer
//   w 500           how long t waits for each answer, in ms (default 500)
//   x               show the settings and the error counts
//   i               identity line, "TDV1200Probe 1"
//   a 0 | a 1       keyboard watching off / on
//   k 1 50 | k 0 0  reset pulse before each automatic test: level and ms (ms 0 = no pulse, the
//                   default, because which level resets the keyboard is not known yet)

#include <Arduino.h>

#include "driver/gpio.h"

#if !ARDUINO_USB_CDC_ON_BOOT
#error "Set USB CDC On Boot to Enabled: the probe talks to the PC on the USB serial port"
#endif


// The same module pads on both: hardware/kicad/rev1 takes either module.
#if defined(CONFIG_IDF_TARGET_ESP32S2)
#define PIN_TO_KEYBOARD 11
#define PIN_FROM_KEYBOARD 9
#define PIN_RESET 7
#define PIN_LED 15
#elif defined(CONFIG_IDF_TARGET_ESP32S3)
#define PIN_TO_KEYBOARD 11
#define PIN_FROM_KEYBOARD 13
#define PIN_RESET 12
// The S3 Mini's LED is an RGB LED on IO47. The core's digitalWrite() drives it through LED_BUILTIN
// (Arduino core 3.x, board "LOLIN S3 Mini"): HIGH is white, LOW is off.
#define PIN_LED LED_BUILTIN
#else
#error "The probe is wired for the LOLIN S2 Mini (ESP32-S2) or S3 Mini (ESP32-S3)"
#endif

// A 00h byte at 2400 baud holds the line low for 9 bits, under 4 ms; 50 ms low is no byte.
#define GONE_MS 50u
#define SETTLE_MS 200u
#define RETRY_MS 3000u

typedef enum
{
    KEYBOARD_GONE,
    KEYBOARD_SETTLING,
    KEYBOARD_OK,
    KEYBOARD_FAILED,
} KeyboardState;

// What a program (or an AI) checks with the i command to know it found the probe.
#define IDENTITY "TDV1200Probe 1"

#define DEFAULT_BAUD 2400u
#define DEFAULT_WAIT_MS 500u
#define PC_LINE_MAX 96
#define SEND_MAX 32

static uint32_t s_baud = DEFAULT_BAUD;
static uint32_t s_frame = SERIAL_8N1;
static const char *s_frame_name = "8N1";
static uint32_t s_wait_ms = DEFAULT_WAIT_MS;
static int s_reset_level = 1;
static bool s_watch = true;
static int s_pulse_level = 1;
static uint32_t s_pulse_ms = 0;
static KeyboardState s_state = KEYBOARD_GONE;
static uint32_t s_level_since;
static int s_level_last = -1;
static uint32_t s_failed_at;
static char s_line[PC_LINE_MAX];
static size_t s_line_length;
static volatile uint32_t s_errors_frame;
static volatile uint32_t s_errors_parity;
static volatile uint32_t s_errors_overflow;
static volatile uint32_t s_errors_other;
static bool s_command_failed;

// Every command ends with one line: "OK", or a line starting "ERR". A program reads until it
// sees one of them. Lines starting RX, TX, RESET, KEYBOARD, JUNK and TEST can come at any time.
static void report_error(const char *text)
{
    s_command_failed = true;
    Serial.println(text);
}

// Called by the core from its UART task when the line reports an error.
static void on_line_error(hardwareSerial_error_t error)
{
    switch (error)
    {
    case UART_FRAME_ERROR:
        s_errors_frame = s_errors_frame + 1u;
        break;
    case UART_PARITY_ERROR:
        s_errors_parity = s_errors_parity + 1u;
        break;
    case UART_BUFFER_FULL_ERROR:
        /* fall through */
    case UART_FIFO_OVF_ERROR:
        s_errors_overflow = s_errors_overflow + 1u;
        break;
    default:
        s_errors_other = s_errors_other + 1u;
        break;
    }
}

static void open_line(void)
{
    Serial1.end();
    Serial1.begin(s_baud, s_frame, PIN_FROM_KEYBOARD, PIN_TO_KEYBOARD);
    Serial1.onReceiveError(on_line_error);
}

static void print_settings(void)
{
    Serial.printf("speed %lu, frame %s, reset line %d, answer wait %lu ms\n",
                  (unsigned long)s_baud, s_frame_name, s_reset_level, (unsigned long)s_wait_ms);
    Serial.printf("errors: frame %lu, parity %lu, overflow %lu, other %lu\n",
                  (unsigned long)s_errors_frame, (unsigned long)s_errors_parity,
                  (unsigned long)s_errors_overflow, (unsigned long)s_errors_other);
    Serial.printf("watching %s, reset pulse before test: %s level %d for %lu ms\n",
                  s_watch ? "on" : "off", (s_pulse_ms > 0u) ? "yes" : "no", s_pulse_level,
                  (unsigned long)s_pulse_ms);
}

static void print_help(void)
{
    Serial.println("TDV1200Probe - commands:");
    Serial.println("  s 01 11 10   send bytes (hex)");
    Serial.println("  b 2400       line speed");
    Serial.println("  f 8N1|8N2|8E1|8O1  frame");
    Serial.println("  r 0|1        hold reset low/high");
    Serial.println("  p 1 50       pulse reset to level 1 for 50 ms");
    Serial.println("  t            power-up test 01, 11, 10");
    Serial.println("  w 500        answer wait for t, ms");
    Serial.println("  x            settings and error counts");
    Serial.println("  i            identity line (for programs)");
    Serial.println("  a 0|1        keyboard watching off/on (LED on when the test passed)");
    Serial.println("  k 1 50       reset pulse before each automatic test (k 0 0 = none)");
    Serial.println("Plug in/out prints KEYBOARD GONE / BACK / OK / FAILED.");
    Serial.println("Every byte from the keyboard prints as: RX <ms since start> <hex> [<char>]");
}

static void print_received(uint8_t value)
{
    const char shown = ((value >= 0x20u) && (value < 0x7Fu)) ? (char)value : ' ';

    // Bit 7 set means key released, read from the terminal ROM; the probe only shows it.
    Serial.printf("RX %lu %02X %c%s\n", (unsigned long)millis(), value, shown,
                  ((value & 0x80u) != 0u) ? " (bit 7)" : "");
}

// Prints everything waiting on the line.
static void drain_line(void)
{
    while (Serial1.available() > 0)
    {
        print_received((uint8_t)Serial1.read());
    }
}

static void send_byte(uint8_t value)
{
    Serial1.write(value);
    Serial1.flush();
    Serial.printf("TX %lu %02X\n", (unsigned long)millis(), value);
}

// Sends one byte and waits for one answer byte. Returns the byte, or -1 when none came in time.
// Bytes after the first are left for the main loop to print.
static int ask(uint8_t value)
{
    const uint32_t start = millis();

    drain_line();
    send_byte(value);
    while ((millis() - start) < s_wait_ms)
    {
        if (Serial1.available() > 0)
        {
            const uint8_t answer = (uint8_t)Serial1.read();
            print_received(answer);
            return answer;
        }
        delay(1);
    }
    Serial.printf("   no answer in %lu ms\n", (unsigned long)s_wait_ms);
    return -1;
}

// The terminal's own power-up test, F000:0840 in ROM 967200. Returns the terminal's result
// number: 0 is a pass.
static int run_power_up_test(void)
{
    int answer = ask(0x01u);

    if ((answer != 0x01) && ((answer < 0x06) || (answer > 0x0F)))
    {
        Serial.println("TEST result 6 (step 1: answer to 01 not 01 or 06-0F)");
        return 6;
    }
    answer = ask(0x11u);
    if (answer == 0x13)
    {
        Serial.println("TEST result 2 (step 2: answer 13)");
        return 2;
    }
    if (answer != 0x12)
    {
        Serial.println("TEST result 4 (step 2: answer not 12 or 13)");
        return 4;
    }
    answer = ask(0x10u);
    if (answer == 0x10)
    {
        Serial.println("TEST result 0: pass, as the terminal reads it");
        return 0;
    }
    if (answer == 0x11)
    {
        Serial.println("TEST result 3 (step 3: answer 11)");
        return 3;
    }
    Serial.println("TEST result 5 (step 3: answer not 10 or 11)");
    return 5;
}

static void set_reset(int level)
{
    s_reset_level = (level != 0) ? 1 : 0;
    digitalWrite(PIN_RESET, (s_reset_level != 0) ? HIGH : LOW);
    Serial.printf("RESET %lu level %d\n", (unsigned long)millis(), s_reset_level);
}

static void set_state(KeyboardState state, const char *text)
{
    s_state = state;
    digitalWrite(PIN_LED, (state == KEYBOARD_OK) ? HIGH : LOW);
    Serial.printf("KEYBOARD %lu %s\n", (unsigned long)millis(), text);
}

// Reset pulse if one is set, then the test; the result sets the state and the LED.
static void check_keyboard(void)
{
    if (s_pulse_ms > 0u)
    {
        const int idle = s_reset_level;
        set_reset(s_pulse_level);
        delay(s_pulse_ms);
        set_reset(idle);
        delay(SETTLE_MS);
    }
    while (Serial1.available() > 0)
    {
        const uint8_t junk = (uint8_t)Serial1.read();
        Serial.printf("JUNK %lu %02X (thrown away before the test)\n", (unsigned long)millis(), junk);
    }
    if (run_power_up_test() == 0)
    {
        set_state(KEYBOARD_OK, "OK: test passed, LED on");
    }
    else
    {
        s_failed_at = millis();
        set_state(KEYBOARD_FAILED, "FAILED: test did not pass, trying again later");
    }
}

// Watches the rest level of the line from the keyboard. Called from loop().
static void watch_keyboard(void)
{
    const uint32_t now = millis();
    // gpio_get_level, not digitalRead: digitalRead warns on every call for a pin the UART owns.
    const int level = gpio_get_level((gpio_num_t)PIN_FROM_KEYBOARD);

    if (level != s_level_last)
    {
        s_level_last = level;
        s_level_since = now;
    }
    const uint32_t steady_ms = now - s_level_since;

    if ((level == LOW) && (steady_ms >= GONE_MS))
    {
        if (s_state != KEYBOARD_GONE)
        {
            set_state(KEYBOARD_GONE, "GONE: line low, no keyboard");
        }
        return;
    }
    if (level != HIGH)
    {
        return;
    }
    if (s_state == KEYBOARD_GONE)
    {
        set_state(KEYBOARD_SETTLING, "BACK: line high, waiting for it to settle");
        return;
    }
    if ((s_state == KEYBOARD_SETTLING) && (steady_ms >= SETTLE_MS))
    {
        check_keyboard();
        return;
    }
    if ((s_state == KEYBOARD_FAILED) && ((now - s_failed_at) >= RETRY_MS))
    {
        check_keyboard();
    }
}

static void command_send(char *arguments)
{
    uint8_t bytes[SEND_MAX];
    size_t count = 0;
    char *next = arguments;

    while ((*next != '\0') && (count < SEND_MAX))
    {
        char *end = NULL;
        const unsigned long value = strtoul(next, &end, 16);

        if (end == next)
        {
            break;
        }
        if (value > 0xFFul)
        {
            report_error("ERR a byte is 00 to FF");
            return;
        }
        bytes[count] = (uint8_t)value;
        count++;
        next = end;
    }
    if (count == 0)
    {
        report_error("ERR give bytes in hex: s 01 11");
        return;
    }
    for (size_t i = 0; i < count; i++)
    {
        send_byte(bytes[i]);
    }
}

static void command_frame(const char *name)
{
    if (strcmp(name, "8N1") == 0)
    {
        s_frame = SERIAL_8N1;
        s_frame_name = "8N1";
    }
    else if (strcmp(name, "8N2") == 0)
    {
        s_frame = SERIAL_8N2;
        s_frame_name = "8N2";
    }
    else if (strcmp(name, "8E1") == 0)
    {
        s_frame = SERIAL_8E1;
        s_frame_name = "8E1";
    }
    else if (strcmp(name, "8O1") == 0)
    {
        s_frame = SERIAL_8O1;
        s_frame_name = "8O1";
    }
    else
    {
        report_error("ERR frame is 8N1, 8N2, 8E1 or 8O1");
        return;
    }
    open_line();
    print_settings();
}

static void run_command(char *line)
{
    char *arguments = line + 1;
    char *end = NULL;
    unsigned long first = 0;
    unsigned long second = 0;

    while (*arguments == ' ')
    {
        arguments++;
    }
    switch (line[0])
    {
    case 'i':
        Serial.println(IDENTITY);
#if defined(CONFIG_IDF_TARGET_ESP32S3)
        Serial.println("module: S3 Mini, data out IO11, data in IO13, reset IO12");
#else
        Serial.println("module: S2 Mini, data out IO11, data in IO9, reset IO7");
#endif
        break;
    case '?':
        print_help();
        break;
    case 's':
        command_send(arguments);
        break;
    case 'b':
        first = strtoul(arguments, &end, 10);
        if ((end == arguments) || (first < 50ul) || (first > 115200ul))
        {
            report_error("ERR speed is 50 to 115200");
            break;
        }
        s_baud = (uint32_t)first;
        open_line();
        print_settings();
        break;
    case 'f':
        command_frame(arguments);
        break;
    case 'r':
        set_reset((arguments[0] == '1') ? 1 : 0);
        break;
    case 'p':
        first = strtoul(arguments, &end, 10);
        second = strtoul(end, NULL, 10);
        if ((second == 0ul) || (second > 10000ul))
        {
            report_error("ERR p <level> <ms>, ms 1 to 10000");
            break;
        }
        {
            const int idle = s_reset_level;
            set_reset((first != 0ul) ? 1 : 0);
            delay((uint32_t)second);
            set_reset(idle);
        }
        break;
    case 't':
        run_power_up_test();
        break;
    case 'w':
        first = strtoul(arguments, &end, 10);
        if ((end == arguments) || (first == 0ul) || (first > 10000ul))
        {
            report_error("ERR wait is 1 to 10000 ms");
            break;
        }
        s_wait_ms = (uint32_t)first;
        print_settings();
        break;
    case 'x':
        print_settings();
        break;
    case 'a':
        s_watch = (arguments[0] == '1');
        if (!s_watch)
        {
            digitalWrite(PIN_LED, LOW);
        }
        else
        {
            // Start from "gone" so a keyboard already in place is found and tested.
            s_state = KEYBOARD_GONE;
        }
        print_settings();
        break;
    case 'k':
        first = strtoul(arguments, &end, 10);
        second = strtoul(end, NULL, 10);
        if (second > 10000ul)
        {
            report_error("ERR k <level> <ms>, ms 0 to 10000 (0 = no pulse)");
            break;
        }
        s_pulse_level = (first != 0ul) ? 1 : 0;
        s_pulse_ms = (uint32_t)second;
        print_settings();
        break;
    default:
        report_error("ERR unknown command, ? for help");
        break;
    }
}

static void read_pc(void)
{
    while (Serial.available() > 0)
    {
        const int value = Serial.read();

        if ((value == '\r') || (value == '\n'))
        {
            if (s_line_length > 0)
            {
                s_line[s_line_length] = '\0';
                s_command_failed = false;
                run_command(s_line);
                if (!s_command_failed)
                {
                    Serial.println("OK");
                }
                s_line_length = 0;
            }
        }
        else if (s_line_length < (PC_LINE_MAX - 1))
        {
            s_line[s_line_length] = (char)value;
            s_line_length++;
        }
        else
        {
            // Too long: drop the line rather than run half of it.
            s_line_length = 0;
            report_error("ERR line too long");
        }
    }
}

void setup()
{
    // Reset starts high: with the shifter's pull-ups that is also what the line does before this
    // runs. Whether high means "in reset" on this keyboard is not known yet.
    pinMode(PIN_RESET, OUTPUT);
    digitalWrite(PIN_RESET, HIGH);
    pinMode(PIN_LED, OUTPUT);
    digitalWrite(PIN_LED, LOW);
    Serial.begin(115200);
    open_line();
    // The UART owns IO9 now. Reading its level with gpio_get_level() is meant to still work, since
    // the pin stays an input; NOT yet tried on the board. If KEYBOARD never changes state when
    // the plug goes in and out, this is the first thing to check.
}

void loop()
{
    read_pc();
    if (s_watch)
    {
        watch_keyboard();
    }
    drain_line();
}
