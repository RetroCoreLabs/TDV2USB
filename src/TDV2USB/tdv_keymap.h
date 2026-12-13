//
// Finds the PC key for a Tandberg 4580 key code.
//
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Ronny Hansen
// RetroCore Labs - TDV2USB, Tandberg TDV 2200 S keyboard to USB adapter
//

#ifndef TDV_KEYMAP_H
#define TDV_KEYMAP_H

#include <stdbool.h>
#include <stdint.h>

#include "tdv_decoder.h"

#ifdef __cplusplus
extern "C" {
#endif

// Modifier bits of a USB keyboard report.
enum
{
    TDV_MOD_NONE = 0x00,
    TDV_MOD_CTRL = 0x01,
    TDV_MOD_SHIFT = 0x02,
    TDV_MOD_ALT = 0x04
};

// One PC key press: the key's USB usage number and the modifiers held with it.
typedef struct
{
    uint8_t modifiers;
    uint8_t usage;
    bool special;           // A Tandberg key that a PC keyboard does not have
} TdvStroke;

/**
 * @brief Finds the PC key press for a key event.
 *
 * Keys go by position, like any PC keyboard: the PC's own layout setting picks the character.
 *
 * @param event  The event from the decoder.
 * @param stroke Receives the key press. Not changed when false is returned.
 * @return True when found; false for a NULL pointer, an event that is not a key, or a key with
 *         no PC key chosen.
 */
bool tdv_keymap_lookup(const TdvEvent *event, TdvStroke *stroke);

#ifdef __cplusplus
}
#endif

#endif
