//
// Turns the bytes of a Tandberg 4580 keyboard into events.
//
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Ronny Hansen
// RetroCore Labs - TDV2USB, Tandberg TDV 2200 S keyboard to USB adapter
//

#ifndef TDV_DECODER_H
#define TDV_DECODER_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// What one byte from the keyboard turned out to mean.
typedef enum
{
    TDV_EVENT_NONE,         // Nothing to do yet (first half of a two-byte code)
    TDV_EVENT_KEY,          // A key code; the keyboard repeats it by itself while the key is held
    TDV_EVENT_CAPS_ON,      // The keyboard turned its own CAPS on
    TDV_EVENT_CAPS_OFF,     // The keyboard turned its own CAPS off
    TDV_EVENT_BREAK_UP,     // Shift+SLUTT was let go
    TDV_EVENT_STATUS        // Lock-switch or expansion-port report, not a key
} TdvEventType;

typedef struct
{
    TdvEventType type;
    uint8_t code;           // The byte itself, without the FF prefix
    bool prefixed;          // True when FF came first (Ctrl on a digit or sign key)
} TdvEvent;

typedef struct
{
    bool have_prefix;       // FF seen, its second byte not yet
    bool break_down;        // F9 seen, and no unrelated key since
} TdvDecoder;

/**
 * @brief Puts a decoder in its start state.
 * @param decoder The decoder to set up. NULL is ignored.
 */
void tdv_decoder_init(TdvDecoder *decoder);

/**
 * @brief Takes one byte from the keyboard.
 * @param decoder The decoder state.
 * @param byte    The byte received.
 * @return The event; type TDV_EVENT_NONE when more bytes are needed or decoder is NULL.
 */
TdvEvent tdv_decoder_feed(TdvDecoder *decoder, uint8_t byte);

#ifdef __cplusplus
}
#endif

#endif
