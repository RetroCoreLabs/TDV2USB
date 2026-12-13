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

#include "esp32-hal-tinyusb.h"
#include "tdv_control.h"
#include "tdv_decoder.h"
#include "tdv_keymap.h"
#include "tdv_line.h"

#if ARDUINO_USB_MODE
#error "Set USB Mode to USB-OTG (TinyUSB): the other mode cannot be a USB keyboard"
#endif
#if ARDUINO_USB_CDC_ON_BOOT
#error "Set USB CDC On Boot to Disabled: it starts USB before this program can set the names"
#endif

// What a PC program looks for to find the adapter. Do not change: RetroTerm and others match it.
#define PRODUCT_NAME "TDV2USB"
#define PORT_NAME "TDV2USB Tandberg TDV 2200 S keyboard"
// The protocol number goes up when a command changes meaning.
#define IDENTITY "TDV2USB protocol=1 firmware=0.1.0 keyboard=TDV2200S-4580"
#define FIRMWARE_BCD 0x0010

static USBHIDKeyboard s_keyboard;
static USBCDC *s_port;
static TdvDecoder s_decoder;
static TdvControl s_control;
static bool s_line_ok;

// The serial port's part of the USB description. The Arduino core has its own, with the fixed
// name "TinyUSB CDC"; this one differs only in the name. Endpoints 3, 4 and 5 are the ones the
// core reserves for a serial port.
static uint16_t describe_port(uint8_t *dst, uint8_t *itf)
{
    const uint8_t name = tinyusb_add_string_descriptor(PORT_NAME);
    const uint8_t descriptor[TUD_CDC_DESC_LEN] = {TUD_CDC_DESCRIPTOR(
        *itf, name, 0x85, CFG_TUD_ENDPOINT_SIZE, 0x03, 0x84, CFG_TUD_ENDPOINT_SIZE)};

    *itf += 2;
    memcpy(dst, descriptor, sizeof descriptor);
    return sizeof descriptor;
}

static bool open_port()
{
    // First one in wins: the core keeps this description and turns down the one USBCDC brings.
    // So the USBCDC object must be made after this call, not as a global.
    if (tinyusb_enable_interface(USB_INTERFACE_CDC, TUD_CDC_DESC_LEN, describe_port) != ESP_OK)
    {
        return false;
    }
    static USBCDC port;
    // Without this, a PC program that moves the port's control lines in a certain order puts the
    // chip in its upload mode and the keyboard is gone until it is plugged in again.
    port.enableReboot(false);
    port.begin();
    s_port = &port;
    return true;
}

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

static void take_from_keyboard(uint8_t byte)
{
    // Always fed, so the decoder is in step when raw codes are switched off.
    const TdvEvent event = tdv_decoder_feed(&s_decoder, byte);
    TdvStroke stroke;

    if (s_control.raw_codes)
    {
        s_port->write(byte);
    }
    else if (tdv_keymap_lookup(&event, &stroke) && tdv_control_may_type(&s_control, &stroke))
    {
        tap(&stroke);
    }
}

static void take_from_pc(uint8_t byte)
{
    switch (tdv_control_take(&s_control, byte))
    {
    case TDV_ACTION_TO_KEYBOARD:
        (void)tdv_line_send(byte); // A lost lamp command is not worth a stop
        break;
    case TDV_ACTION_IDENTIFY:
        s_port->printf("%s line=%s special=%d raw=%d\r\n", IDENTITY, s_line_ok ? "ok" : "failed",
                       s_control.special_keys ? 1 : 0, s_control.raw_codes ? 1 : 0);
        break;
    case TDV_ACTION_NONE:
    default:
        break;
    }
}

void setup()
{
    tdv_decoder_init(&s_decoder);
    tdv_control_reset(&s_control);
    USB.productName(PRODUCT_NAME);
    USB.manufacturerName("RetroCore Labs");
    USB.serialNumber("__MAC__"); // The core puts the chip's own number here
    USB.firmwareVersion(FIRMWARE_BCD);
    (void)open_port(); // Without a port the keyboard still types
    s_keyboard.begin();
    USB.begin();
    s_line_ok = (tdv_line_open() == 0) && (tdv_line_send(TDV_COMMAND_RESTART) == 0);
}

void loop()
{
    uint8_t bytes[32];

    if ((s_port == nullptr) || !*s_port)
    {
        // No program has the port open, so nothing may stay switched on.
        tdv_control_reset(&s_control);
    }
    else
    {
        while (s_port->available() > 0)
        {
            take_from_pc((uint8_t)s_port->read());
        }
    }
    if (!s_line_ok)
    {
        delay(5);
        return;
    }
    const int count = tdv_line_read(bytes, sizeof bytes, 5);
    for (int i = 0; i < count; i++)
    {
        take_from_keyboard(bytes[i]);
    }
}
