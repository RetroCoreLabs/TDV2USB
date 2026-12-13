//
// Turns the bytes of a Tandberg 4580 keyboard into events.
//
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Ronny Hansen
// RetroCore Labs - TDV2USB, Tandberg TDV 2200 S keyboard to USB adapter
//

#include "tdv_decoder.h"

#include <stddef.h>

// Source for every code here: keyboard ROM 965313, its disassembly and its layout listing.
enum
{
    CODE_CAPS_OFF = 0xC0,       // Only after the prefix; alone it is the AVSN key
    CODE_CAPS_ON = 0xC1,        // Only after the prefix; alone it is the FUNK key
    CODE_SHIFT_SLUTT = 0xB9,
    CODE_LOCKS_FIRST = 0xDC,    // DC-DF: state of the two lock switches AL1 and AL2
    CODE_LOCKS_LAST = 0xDF,
    CODE_EXP_BUSY = 0xEF,
    CODE_EXP_ABSENT = 0xF3,
    CODE_EXP_READY = 0xF5,
    CODE_EXP_START = 0xF6,
    CODE_EXP_END = 0xF7,
    CODE_BREAK_DOWN = 0xF9,
    CODE_BREAK_UP = 0xFE,       // Also the code of Shift+NewParagraph
    CODE_PREFIX = 0xFF
};

static bool is_status(uint8_t byte)
{
    return ((byte >= CODE_LOCKS_FIRST) && (byte <= CODE_LOCKS_LAST)) || (byte == CODE_EXP_BUSY) ||
           (byte == CODE_EXP_ABSENT) || (byte == CODE_EXP_READY) || (byte == CODE_EXP_START) ||
           (byte == CODE_EXP_END);
}

// The byte after FF: a CAPS report, or a key pressed with Ctrl.
static TdvEvent decode_prefixed(uint8_t byte)
{
    TdvEvent event = {TDV_EVENT_KEY, byte, true};

    if (byte == CODE_CAPS_ON)
    {
        event.type = TDV_EVENT_CAPS_ON;
    }
    else if (byte == CODE_CAPS_OFF)
    {
        event.type = TDV_EVENT_CAPS_OFF;
    }
    return event;
}

void tdv_decoder_init(TdvDecoder *decoder)
{
    if (decoder == NULL)
    {
        return;
    }
    decoder->have_prefix = false;
    decoder->break_down = false;
}

TdvEvent tdv_decoder_feed(TdvDecoder *decoder, uint8_t byte)
{
    TdvEvent event = {TDV_EVENT_NONE, byte, false};

    if (decoder == NULL)
    {
        return event;
    }
    if (byte == CODE_PREFIX)
    {
        decoder->have_prefix = true;
        return event;
    }
    if (decoder->have_prefix)
    {
        decoder->have_prefix = false;
        return decode_prefixed(byte);
    }
    if (is_status(byte))
    {
        event.type = TDV_EVENT_STATUS;
        return event;
    }
    // The ROM sends FE both when Shift+SLUTT is let go and for Shift+NewParagraph. It is the
    // first only when F9 came before it with no other key than SLUTT itself in between.
    if ((byte == CODE_BREAK_UP) && decoder->break_down)
    {
        decoder->break_down = false;
        event.type = TDV_EVENT_BREAK_UP;
        return event;
    }
    if (byte == CODE_BREAK_DOWN)
    {
        decoder->break_down = true;
    }
    else if (byte != CODE_SHIFT_SLUTT)
    {
        decoder->break_down = false;
    }
    event.type = TDV_EVENT_KEY;
    return event;
}
