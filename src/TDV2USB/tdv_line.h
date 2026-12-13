//
// The serial line to the keyboard.
//
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Ronny Hansen
// RetroCore Labs - TDV2USB, Tandberg TDV 2200 S keyboard to USB adapter
//

#ifndef TDV_LINE_H
#define TDV_LINE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Command that restarts the keyboard. The 2200/9 S terminal sends it first at power-on.
#define TDV_COMMAND_RESTART 0x20u

/**
 * @brief Starts both directions of the keyboard line.
 * @return 0 on success, -1 when a serial unit could not be set up.
 */
int tdv_line_open(void);

/**
 * @brief Reads the bytes that have arrived, waiting a short time for the first.
 * @param buffer  Receives the bytes.
 * @param size    Room in buffer, in bytes.
 * @param wait_ms Longest time to wait, in milliseconds.
 * @return Number of bytes read, 0 when none came, -1 on error.
 */
int tdv_line_read(uint8_t *buffer, size_t size, uint32_t wait_ms);

/**
 * @brief Sends one command byte to the keyboard. Waits when the send buffer is full.
 * @param command The byte to send.
 * @return 0 on success, -1 on error.
 */
int tdv_line_send(uint8_t command);

#ifdef __cplusplus
}
#endif

#endif
