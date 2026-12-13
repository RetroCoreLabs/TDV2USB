//
// What a PC program has switched on over the serial port.
//
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Ronny Hansen
// RetroCore Labs - TDV2USB, Tandberg TDV 2200 S keyboard to USB adapter
//

#ifndef TDV_CONTROL_H
#define TDV_CONTROL_H

#include <stdbool.h>
#include <stdint.h>

#include "tdv_keymap.h"

#ifdef __cplusplus
extern "C" {
#endif

// Commands from the PC. The keyboard itself ignores 40-FF (ROM 965313), so those values are free
// for the adapter, and everything below 40 goes on to the keyboard.
enum
{
    TDV_CONTROL_FIRST = 0x40,
    TDV_CONTROL_IDENTIFY = 'I',
    TDV_CONTROL_SPECIAL_ON = 'S',
    TDV_CONTROL_SPECIAL_OFF = 's',
    TDV_CONTROL_RAW_ON = 'R',
    TDV_CONTROL_RAW_OFF = 'r'
};

// What the caller must do with a byte from the PC.
typedef enum
{
    TDV_ACTION_NONE,            // Nothing more to do
    TDV_ACTION_TO_KEYBOARD,     // Send the byte on to the keyboard
    TDV_ACTION_IDENTIFY         // Answer with the identity line
} TdvAction;

typedef struct
{
    bool special_keys;          // Keys a PC keyboard does not have are typed too
    bool raw_codes;             // Key codes go to the serial port and nothing is typed
} TdvControl;

/**
 * @brief Switches everything off: at start, and when the PC program closes the port.
 * @param control The state to reset. NULL is ignored.
 */
void tdv_control_reset(TdvControl *control);

/**
 * @brief Takes one byte from the PC.
 * @param control The state.
 * @param byte    The byte received.
 * @return What to do with it; TDV_ACTION_NONE when control is NULL.
 */
TdvAction tdv_control_take(TdvControl *control, uint8_t byte);

/**
 * @brief Tells whether a key press may be typed on the PC now.
 * @param control The state.
 * @param stroke  The key press.
 * @return True when it may; false also for a NULL pointer.
 */
bool tdv_control_may_type(const TdvControl *control, const TdvStroke *stroke);

#ifdef __cplusplus
}
#endif

#endif
