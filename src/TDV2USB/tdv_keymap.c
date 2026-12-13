//
// Finds the PC key for a Tandberg 4580 key code.
//
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Ronny Hansen
// RetroCore Labs - TDV2USB, Tandberg TDV 2200 S keyboard to USB adapter
//

#include "tdv_keymap.h"

#include <stddef.h>

// Keyboard codes: ROM 965313, tables at 600-7FF. Where two keys send the same code (an unmarked
// key and Shift+MERK, for example) the adapter cannot tell them apart.
//
// PC keys: RetroTerm's TDV 2200 PC key map read backwards, so RetroTerm gets the key that was
// pressed. Not from that map: the pad ENTER and pad space, and F1-F8, which become F13-F20
// because P1-P8 already use F1-F8.
//
// USB usage numbers: USB HID Usage Tables, Keyboard/Keypad page. 0 marks "no PC key chosen".
// clang-format off
static const TdvStroke s_plain_map[256] =
{
    [0x01] = {TDV_MOD_CTRL, 0x04},                                // Ctrl+A
    [0x02] = {TDV_MOD_CTRL, 0x05},                                // Ctrl+B
    [0x03] = {TDV_MOD_CTRL, 0x06},                                // Ctrl+C
    [0x04] = {TDV_MOD_CTRL, 0x07},                                // Ctrl+D
    [0x05] = {TDV_MOD_CTRL, 0x08},                                // Ctrl+E
    [0x06] = {TDV_MOD_CTRL, 0x09},                                // Ctrl+F
    [0x07] = {TDV_MOD_CTRL, 0x0A},                                // Ctrl+G
    [0x08] = {TDV_MOD_CTRL, 0x0B},                                // Ctrl+H
    [0x09] = {TDV_MOD_CTRL, 0x0C},                                // Ctrl+I
    [0x0A] = {TDV_MOD_CTRL, 0x0D},                                // Ctrl+J
    [0x0B] = {TDV_MOD_CTRL, 0x0E},                                // Ctrl+K
    [0x0C] = {TDV_MOD_CTRL, 0x0F},                                // Ctrl+L
    [0x0D] = {TDV_MOD_CTRL, 0x10},                                // Ctrl+M
    [0x0E] = {TDV_MOD_CTRL, 0x11},                                // Ctrl+N
    [0x0F] = {TDV_MOD_CTRL, 0x12},                                // Ctrl+O
    [0x10] = {TDV_MOD_CTRL, 0x13},                                // Ctrl+P
    [0x11] = {TDV_MOD_CTRL, 0x14},                                // Ctrl+Q
    [0x12] = {TDV_MOD_CTRL, 0x15},                                // Ctrl+R
    [0x13] = {TDV_MOD_CTRL, 0x16},                                // Ctrl+S
    [0x14] = {TDV_MOD_CTRL, 0x17},                                // Ctrl+T
    [0x15] = {TDV_MOD_CTRL, 0x18},                                // Ctrl+U
    [0x16] = {TDV_MOD_CTRL, 0x19},                                // Ctrl+V
    [0x17] = {TDV_MOD_CTRL, 0x1A},                                // Ctrl+W
    [0x18] = {TDV_MOD_CTRL, 0x1B},                                // Ctrl+X
    [0x19] = {TDV_MOD_CTRL, 0x1C},                                // Ctrl+Y
    [0x1A] = {TDV_MOD_CTRL, 0x1D},                                // Ctrl+Z
    [0x1B] = {TDV_MOD_CTRL, 0x30},                                // Ctrl+caret/tilde
    [0x1C] = {TDV_MOD_CTRL, 0x64},                                // Ctrl+less/greater
    [0x1D] = {TDV_MOD_CTRL, 0x32},                                // Ctrl+quote/star
    [0x1E] = {TDV_MOD_CTRL, 0x35},                                // Ctrl+at/grave
    [0x1F] = {TDV_MOD_CTRL, 0x27},                                // Ctrl+0
    [0x20] = {TDV_MOD_NONE, 0x2C},                                // Space
    [0x21] = {TDV_MOD_SHIFT, 0x1E},                               // Shift+1
    [0x22] = {TDV_MOD_SHIFT, 0x1F},                               // Shift+2
    [0x23] = {TDV_MOD_SHIFT, 0x20},                               // Shift+3
    [0x24] = {TDV_MOD_SHIFT, 0x21},                               // Shift+4
    [0x25] = {TDV_MOD_SHIFT, 0x22},                               // Shift+5
    [0x26] = {TDV_MOD_SHIFT, 0x23},                               // Shift+6
    [0x27] = {TDV_MOD_SHIFT, 0x24},                               // Shift+7
    [0x28] = {TDV_MOD_SHIFT, 0x25},                               // Shift+8
    [0x29] = {TDV_MOD_SHIFT, 0x26},                               // Shift+9
    [0x2A] = {TDV_MOD_SHIFT, 0x34},                               // Shift+AE
    [0x2B] = {TDV_MOD_SHIFT, 0x33},                               // Shift+OE
    [0x2C] = {TDV_MOD_NONE, 0x36},                                // comma
    [0x2D] = {TDV_MOD_NONE, 0x2D},                                // plus
    [0x2E] = {TDV_MOD_NONE, 0x37},                                // period
    [0x2F] = {TDV_MOD_NONE, 0x38},                                // minus
    [0x30] = {TDV_MOD_NONE, 0x27},                                // 0
    [0x31] = {TDV_MOD_NONE, 0x1E},                                // 1
    [0x32] = {TDV_MOD_NONE, 0x1F},                                // 2
    [0x33] = {TDV_MOD_NONE, 0x20},                                // 3
    [0x34] = {TDV_MOD_NONE, 0x21},                                // 4
    [0x35] = {TDV_MOD_NONE, 0x22},                                // 5
    [0x36] = {TDV_MOD_NONE, 0x23},                                // 6
    [0x37] = {TDV_MOD_NONE, 0x24},                                // 7
    [0x38] = {TDV_MOD_NONE, 0x25},                                // 8
    [0x39] = {TDV_MOD_NONE, 0x26},                                // 9
    [0x3A] = {TDV_MOD_NONE, 0x34},                                // AE
    [0x3B] = {TDV_MOD_NONE, 0x33},                                // OE
    [0x3C] = {TDV_MOD_SHIFT, 0x36},                               // Shift+comma
    [0x3D] = {TDV_MOD_SHIFT, 0x2D},                               // Shift+plus
    [0x3E] = {TDV_MOD_SHIFT, 0x37},                               // Shift+period
    [0x3F] = {TDV_MOD_SHIFT, 0x38},                               // Shift+minus
    [0x40] = {TDV_MOD_SHIFT, 0x2F},                               // Shift+AA
    [0x41] = {TDV_MOD_SHIFT, 0x04},                               // Shift+A
    [0x42] = {TDV_MOD_SHIFT, 0x05},                               // Shift+B
    [0x43] = {TDV_MOD_SHIFT, 0x06},                               // Shift+C
    [0x44] = {TDV_MOD_SHIFT, 0x07},                               // Shift+D
    [0x45] = {TDV_MOD_SHIFT, 0x08},                               // Shift+E
    [0x46] = {TDV_MOD_SHIFT, 0x09},                               // Shift+F
    [0x47] = {TDV_MOD_SHIFT, 0x0A},                               // Shift+G
    [0x48] = {TDV_MOD_SHIFT, 0x0B},                               // Shift+H
    [0x49] = {TDV_MOD_SHIFT, 0x0C},                               // Shift+I
    [0x4A] = {TDV_MOD_SHIFT, 0x0D},                               // Shift+J
    [0x4B] = {TDV_MOD_SHIFT, 0x0E},                               // Shift+K
    [0x4C] = {TDV_MOD_SHIFT, 0x0F},                               // Shift+L
    [0x4D] = {TDV_MOD_SHIFT, 0x10},                               // Shift+M
    [0x4E] = {TDV_MOD_SHIFT, 0x11},                               // Shift+N
    [0x4F] = {TDV_MOD_SHIFT, 0x12},                               // Shift+O
    [0x50] = {TDV_MOD_SHIFT, 0x13},                               // Shift+P
    [0x51] = {TDV_MOD_SHIFT, 0x14},                               // Shift+Q
    [0x52] = {TDV_MOD_SHIFT, 0x15},                               // Shift+R
    [0x53] = {TDV_MOD_SHIFT, 0x16},                               // Shift+S
    [0x54] = {TDV_MOD_SHIFT, 0x17},                               // Shift+T
    [0x55] = {TDV_MOD_SHIFT, 0x18},                               // Shift+U
    [0x56] = {TDV_MOD_SHIFT, 0x19},                               // Shift+V
    [0x57] = {TDV_MOD_SHIFT, 0x1A},                               // Shift+W
    [0x58] = {TDV_MOD_SHIFT, 0x1B},                               // Shift+X
    [0x59] = {TDV_MOD_SHIFT, 0x1C},                               // Shift+Y
    [0x5A] = {TDV_MOD_SHIFT, 0x1D},                               // Shift+Z
    [0x5B] = {TDV_MOD_SHIFT, 0x30},                               // Shift+caret/tilde
    [0x5C] = {TDV_MOD_NONE, 0x64},                                // less/greater
    [0x5D] = {TDV_MOD_SHIFT, 0x32},                               // Shift+quote/star
    [0x5E] = {TDV_MOD_NONE, 0x35},                                // at/grave
    [0x5F] = {TDV_MOD_SHIFT, 0x27},                               // Shift+0
    [0x60] = {TDV_MOD_NONE, 0x2F},                                // AA
    [0x61] = {TDV_MOD_NONE, 0x04},                                // A
    [0x62] = {TDV_MOD_NONE, 0x05},                                // B
    [0x63] = {TDV_MOD_NONE, 0x06},                                // C
    [0x64] = {TDV_MOD_NONE, 0x07},                                // D
    [0x65] = {TDV_MOD_NONE, 0x08},                                // E
    [0x66] = {TDV_MOD_NONE, 0x09},                                // F
    [0x67] = {TDV_MOD_NONE, 0x0A},                                // G
    [0x68] = {TDV_MOD_NONE, 0x0B},                                // H
    [0x69] = {TDV_MOD_NONE, 0x0C},                                // I
    [0x6A] = {TDV_MOD_NONE, 0x0D},                                // J
    [0x6B] = {TDV_MOD_NONE, 0x0E},                                // K
    [0x6C] = {TDV_MOD_NONE, 0x0F},                                // L
    [0x6D] = {TDV_MOD_NONE, 0x10},                                // M
    [0x6E] = {TDV_MOD_NONE, 0x11},                                // N
    [0x6F] = {TDV_MOD_NONE, 0x12},                                // O
    [0x70] = {TDV_MOD_NONE, 0x13},                                // P
    [0x71] = {TDV_MOD_NONE, 0x14},                                // Q
    [0x72] = {TDV_MOD_NONE, 0x15},                                // R
    [0x73] = {TDV_MOD_NONE, 0x16},                                // S
    [0x74] = {TDV_MOD_NONE, 0x17},                                // T
    [0x75] = {TDV_MOD_NONE, 0x18},                                // U
    [0x76] = {TDV_MOD_NONE, 0x19},                                // V
    [0x77] = {TDV_MOD_NONE, 0x1A},                                // W
    [0x78] = {TDV_MOD_NONE, 0x1B},                                // X
    [0x79] = {TDV_MOD_NONE, 0x1C},                                // Y
    [0x7A] = {TDV_MOD_NONE, 0x1D},                                // Z
    [0x7B] = {TDV_MOD_NONE, 0x30},                                // caret/tilde
    [0x7C] = {TDV_MOD_SHIFT, 0x64},                               // Shift+less/greater
    [0x7D] = {TDV_MOD_NONE, 0x32},                                // quote/star
    [0x7E] = {TDV_MOD_SHIFT, 0x35},                               // Shift+at/grave
    [0x7F] = {TDV_MOD_NONE, 0x2A},                                // DEL
    [0x80] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x10},                 // Shift+MERK
    [0x81] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x09},                 // Shift+FELT
    [0x82] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x19},                 // Shift+AVSN
    [0x83] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x11},                 // Shift+SETN
    [0x84] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x12},                 // Shift+ORD
    [0x85] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x15},                 // Shift+TAB left
    [0x86] = {TDV_MOD_SHIFT, 0x2B},                               // Shift+TAB right
    [0x87] = {TDV_MOD_CTRL, 0x2B},                                // F47 TAB+
    [0x88] = {TDV_MOD_ALT, 0x0D},                                 // JUST
    [0x89] = {TDV_MOD_ALT, 0x1A},                                 // F48
    [0x8A] = {TDV_MOD_ALT, 0x14},                                 // F49
    [0x8B] = {TDV_MOD_NONE, 0x6C},                                // F5
    [0x8C] = {TDV_MOD_NONE, 0x6D},                                // F6
    [0x8D] = {TDV_MOD_NONE, 0x6E},                                // F7
    [0x8E] = {TDV_MOD_NONE, 0x6F},                                // F8
    [0x8F] = {TDV_MOD_ALT, 0x04},                                 // ANGRE
    [0x90] = {TDV_MOD_NONE, 0x49},                                // EKSP INNS
    [0x91] = {TDV_MOD_ALT, 0x1D},                                 // C99
    [0x92] = {TDV_MOD_SHIFT, 0x6C},                               // Shift+F5
    [0x93] = {TDV_MOD_SHIFT, 0x49},                               // Shift+EKSP INNS
    [0x94] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x1D},                 // Shift+C99
    [0x95] = {TDV_MOD_SHIFT, 0x6D},                               // Shift+F6
    [0x96] = {TDV_MOD_ALT, 0x05},                                 // E47
    [0x97] = {TDV_MOD_ALT, 0x06},                                 // E49
    [0x98] = {TDV_MOD_SHIFT, 0x6E},                               // Shift+F7
    [0x99] = {TDV_MOD_NONE, 0x2B},                                // TAB right
    [0x9B] = {TDV_MOD_NONE, 0x6B},                                // F4
    [0x9C] = {TDV_MOD_NONE, 0x69},                                // F2
    [0x9D] = {TDV_MOD_NONE, 0x68},                                // F1
    [0x9E] = {TDV_MOD_NONE, 0x6A},                                // F3
    [0x9F] = {TDV_MOD_SHIFT, 0x6F},                               // Shift+F8
    [0xA0] = {TDV_MOD_NONE, 0x3A},                                // P1
    [0xA1] = {TDV_MOD_NONE, 0x3B},                                // P2
    [0xA2] = {TDV_MOD_NONE, 0x3C},                                // P3
    [0xA3] = {TDV_MOD_NONE, 0x3D},                                // P4
    [0xA4] = {TDV_MOD_NONE, 0x3E},                                // P5
    [0xA5] = {TDV_MOD_NONE, 0x3F},                                // P6
    [0xA6] = {TDV_MOD_NONE, 0x40},                                // P7
    [0xA7] = {TDV_MOD_NONE, 0x41},                                // P8
    [0xA8] = {TDV_MOD_SHIFT, 0x3A},                               // Shift+P1
    [0xA9] = {TDV_MOD_SHIFT, 0x3B},                               // Shift+P2
    [0xAA] = {TDV_MOD_SHIFT, 0x3C},                               // Shift+P3
    [0xAB] = {TDV_MOD_SHIFT, 0x3D},                               // Shift+P4
    [0xAC] = {TDV_MOD_SHIFT, 0x3E},                               // Shift+P5
    [0xAD] = {TDV_MOD_SHIFT, 0x3F},                               // Shift+P6
    [0xAE] = {TDV_MOD_SHIFT, 0x40},                               // Shift+P7
    [0xAF] = {TDV_MOD_SHIFT, 0x41},                               // Shift+P8
    [0xB0] = {TDV_MOD_ALT, 0x11},                                 // SETN
    [0xB1] = {TDV_MOD_NONE, 0x52},                                // Up
    [0xB2] = {TDV_MOD_NONE, 0x51},                                // Down
    [0xB3] = {TDV_MOD_NONE, 0x4F},                                // Right
    [0xB4] = {TDV_MOD_NONE, 0x50},                                // Left
    [0xB5] = {TDV_MOD_SHIFT, 0x43},                               // Shift+FUNK
    [0xB6] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x13},                 // Shift+SKRIV
    [0xB7] = {TDV_MOD_SHIFT, 0x44},                               // Shift+HJELP
    [0xB8] = {TDV_MOD_NONE, 0x4A},                                // Home
    [0xB9] = {TDV_MOD_SHIFT, 0x4D},                               // Shift+SLUTT
    [0xBA] = {TDV_MOD_SHIFT, 0x68},                               // Shift+F1
    [0xBB] = {TDV_MOD_SHIFT, 0x69},                               // Shift+F2
    [0xBC] = {TDV_MOD_ALT, 0x09},                                 // FELT
    [0xBD] = {TDV_MOD_ALT, 0x10},                                 // MERK
    [0xBE] = {TDV_MOD_SHIFT, 0x6A},                               // Shift+F3
    [0xBF] = {TDV_MOD_SHIFT, 0x6B},                               // Shift+F4
    [0xC0] = {TDV_MOD_ALT, 0x19},                                 // AVSN
    [0xC1] = {TDV_MOD_NONE, 0x43},                                // FUNK
    [0xC2] = {TDV_MOD_ALT, 0x13},                                 // SKRIV
    [0xC3] = {TDV_MOD_ALT, 0x07},                                 // Field left
    [0xC4] = {TDV_MOD_ALT, 0x0A},                                 // Field right
    [0xC5] = {TDV_MOD_NONE, 0x4B},                                // Roll up
    [0xC6] = {TDV_MOD_NONE, 0x4E},                                // Roll down
    [0xC7] = {TDV_MOD_SHIFT, 0x4E},                               // Shift+Roll down
    [0xC8] = {TDV_MOD_SHIFT, 0x4B},                               // Shift+Roll up
    [0xC9] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x04},                 // Shift+ANGRE
    [0xCA] = {TDV_MOD_ALT, 0x15},                                 // TAB left
    [0xCB] = {TDV_MOD_NONE, 0x44},                                // HJELP
    [0xCC] = {TDV_MOD_NONE, 0x4D},                                // SLUTT
    [0xCD] = {TDV_MOD_NONE, 0x28},                                // Return
    [0xCE] = {TDV_MOD_CTRL, 0x6A},                                // Ctrl+F3
    [0xCF] = {TDV_MOD_CTRL, 0x69},                                // Ctrl+F2
    [0xD0] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x16},                 // Shift+STRYK
    [0xD1] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x0E},                 // Shift+KOPI
    [0xD2] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x1C},                 // Shift+FLYTT
    [0xD3] = {TDV_MOD_CTRL | TDV_MOD_SHIFT, 0x2B},                // Shift+F47 TAB+
    [0xD4] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x1A},                 // Shift+F48
    [0xD5] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x14},                 // Shift+F49
    [0xD6] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x05},                 // Shift+E47
    [0xD7] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x0D},                 // Shift+JUST
    [0xD8] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x06},                 // Shift+E49
    [0xD9] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x07},                 // Shift+Field left
    [0xDA] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x0A},                 // Shift+Field right
    [0xDB] = {TDV_MOD_NONE, 0x29},                                // ESC
    [0xE0] = {TDV_MOD_NONE, 0x62},                                // Pad 0
    [0xE1] = {TDV_MOD_NONE, 0x59},                                // Pad 1
    [0xE2] = {TDV_MOD_NONE, 0x5A},                                // Pad 2
    [0xE3] = {TDV_MOD_NONE, 0x5B},                                // Pad 3
    [0xE4] = {TDV_MOD_NONE, 0x5C},                                // Pad 4
    [0xE5] = {TDV_MOD_NONE, 0x5D},                                // Pad 5
    [0xE6] = {TDV_MOD_NONE, 0x5E},                                // Pad 6
    [0xE7] = {TDV_MOD_NONE, 0x5F},                                // Pad 7
    [0xE8] = {TDV_MOD_NONE, 0x60},                                // Pad 8
    [0xE9] = {TDV_MOD_NONE, 0x61},                                // Pad 9
    [0xEA] = {TDV_MOD_NONE, 0x56},                                // Pad minus
    [0xEB] = {TDV_MOD_NONE, 0x63},                                // Pad point
    [0xEC] = {TDV_MOD_NONE, 0x2C},                                // Pad space
    [0xED] = {TDV_MOD_NONE, 0x58},                                // Pad ENTER
    [0xEE] = {TDV_MOD_ALT, 0x08},                                 // NewParagraph
    [0xF0] = {TDV_MOD_ALT, 0x1C},                                 // FLYTT
    [0xF1] = {TDV_MOD_ALT, 0x16},                                 // STRYK
    [0xF2] = {TDV_MOD_ALT, 0x0E},                                 // KOPI
    [0xF4] = {TDV_MOD_ALT, 0x12},                                 // ORD
    [0xF8] = {TDV_MOD_CTRL, 0x44},                                // Ctrl+HJELP
    [0xF9] = {TDV_MOD_CTRL, 0x4D},                                // Ctrl+SLUTT
    [0xFA] = {TDV_MOD_NONE, 0x48},                                // LOKAL
    [0xFB] = {TDV_MOD_CTRL, 0x6B},                                // Ctrl+F4
    [0xFC] = {TDV_MOD_CTRL | TDV_MOD_ALT, 0x13},                  // Ctrl+SKRIV
    [0xFD] = {TDV_MOD_CTRL, 0x43},                                // Ctrl+FUNK
    [0xFE] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x08},                 // Shift+NewParagraph
};

// Codes that come after the FF prefix: Ctrl with a digit or sign key.
static const TdvStroke s_prefixed_map[256] =
{
    [0x80] = {TDV_MOD_CTRL, 0x36},                                // Ctrl+comma
    [0x81] = {TDV_MOD_CTRL, 0x37},                                // Ctrl+period
    [0x82] = {TDV_MOD_CTRL, 0x38},                                // Ctrl+minus
    [0x83] = {TDV_MOD_CTRL, 0x33},                                // Ctrl+OE
    [0x84] = {TDV_MOD_CTRL, 0x34},                                // Ctrl+AE
    [0x85] = {TDV_MOD_CTRL, 0x2F},                                // Ctrl+AA
    [0x86] = {TDV_MOD_CTRL, 0x1E},                                // Ctrl+1
    [0x87] = {TDV_MOD_CTRL, 0x1F},                                // Ctrl+2
    [0x88] = {TDV_MOD_CTRL, 0x20},                                // Ctrl+3
    [0x89] = {TDV_MOD_CTRL, 0x21},                                // Ctrl+4
    [0x8A] = {TDV_MOD_CTRL, 0x22},                                // Ctrl+5
    [0x8B] = {TDV_MOD_CTRL, 0x23},                                // Ctrl+6
    [0x8C] = {TDV_MOD_CTRL, 0x24},                                // Ctrl+7
    [0x8D] = {TDV_MOD_CTRL, 0x25},                                // Ctrl+8
    [0x8E] = {TDV_MOD_CTRL, 0x26},                                // Ctrl+9
    [0x8F] = {TDV_MOD_CTRL, 0x2D},                                // Ctrl+plus
};
// clang-format on

bool tdv_keymap_lookup(const TdvEvent *event, TdvStroke *stroke)
{
    const TdvStroke *found;

    if ((event == NULL) || (stroke == NULL) || (event->type != TDV_EVENT_KEY))
    {
        return false;
    }
    found = event->prefixed ? &s_prefixed_map[event->code] : &s_plain_map[event->code];
    if (found->usage == 0)
    {
        return false;
    }
    *stroke = *found;
    return true;
}
