//
// Main program: Tandberg 4580 keyboard in, USB keyboard and USB serial port out.
//
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Ronny Hansen
// RetroCore Labs - TDV2USB, Tandberg TDV 2200 S keyboard to USB adapter
//

// This file is C++ only because the Arduino USB classes are. All keyboard logic is in the C files.

#include <USB.h>
#include <USBCDC.h>
#include <USBHIDKeyboard.h>

#include "tdv_decoder.h"
#include "tdv_keymap.h"
#include "tdv_line.h"

#if ARDUINO_USB_MODE
#error "Set USB Mode to USB-OTG (TinyUSB): the other mode cannot be a USB keyboard"
#endif

#if ARDUINO_USB_CDC_ON_BOOT
#define PC_SERIAL Serial
#else
static USBCDC s_pc_serial;
#define PC_SERIAL s_pc_serial
#endif

static USBHIDKeyboard s_keyboard;
static TdvDecoder s_decoder;
static bool s_line_ok;

// Presses and lets go at once. The Tandberg keyboard never reports a key going up, and it sends
// the code again by itself while a key is held, so one press per byte also gives key repeat.
static void tap(const TdvStroke *stroke)
{
    KeyReport report = {};

    report.modifiers = stroke->modifiers;
    report.keys[0] = stroke->usage;
    s_keyboard.sendReport(&report);
    report = {};
    s_keyboard.sendReport(&report);
}

static void handle_byte(uint8_t byte, bool raw)
{
    // Always fed, so the decoder is in step when the serial port closes.
    const TdvEvent event = tdv_decoder_feed(&s_decoder, byte);
    TdvStroke stroke;

    if (raw)
    {
        PC_SERIAL.write(byte);
    }
    else if (tdv_keymap_lookup(&event, &stroke))
    {
        tap(&stroke);
    }
}

void setup()
{
    tdv_decoder_init(&s_decoder);
    USB.productName("TDV2USB");
    USB.manufacturerName("RetroCore Labs");
    s_keyboard.begin();
    PC_SERIAL.begin();
    USB.begin();
    s_line_ok = (tdv_line_open() == 0) && (tdv_line_send(TDV_COMMAND_RESTART) == 0);
}

void loop()
{
    uint8_t bytes[32];
    // While a program on the PC has the serial port open it gets the raw bytes, and nothing is
    // typed, so no key arrives twice.
    const bool raw = static_cast<bool>(PC_SERIAL);

    if (!s_line_ok)
    {
        if (raw)
        {
            PC_SERIAL.println("TDV2USB: the keyboard line did not start");
        }
        delay(1000);
        return;
    }
    const int count = tdv_line_read(bytes, sizeof bytes, 5);
    for (int i = 0; i < count; i++)
    {
        handle_byte(bytes[i], raw);
    }
    while (raw && (PC_SERIAL.available() > 0))
    {
        (void)tdv_line_send((uint8_t)PC_SERIAL.read()); // A lost lamp command is not worth a stop
    }
}
