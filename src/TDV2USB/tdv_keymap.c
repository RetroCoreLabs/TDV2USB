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
    [0x01] = {TDV_MOD_CTRL, 0x04, false},                     // Ctrl+A
    [0x02] = {TDV_MOD_CTRL, 0x05, false},                     // Ctrl+B
    [0x03] = {TDV_MOD_CTRL, 0x06, false},                     // Ctrl+C
    [0x04] = {TDV_MOD_CTRL, 0x07, false},                     // Ctrl+D
    [0x05] = {TDV_MOD_CTRL, 0x08, false},                     // Ctrl+E
    [0x06] = {TDV_MOD_CTRL, 0x09, false},                     // Ctrl+F
    [0x07] = {TDV_MOD_CTRL, 0x0A, false},                     // Ctrl+G
    [0x08] = {TDV_MOD_CTRL, 0x0B, false},                     // Ctrl+H
    [0x09] = {TDV_MOD_CTRL, 0x0C, false},                     // Ctrl+I
    [0x0A] = {TDV_MOD_CTRL, 0x0D, false},                     // Ctrl+J
    [0x0B] = {TDV_MOD_CTRL, 0x0E, false},                     // Ctrl+K
    [0x0C] = {TDV_MOD_CTRL, 0x0F, false},                     // Ctrl+L
    [0x0D] = {TDV_MOD_CTRL, 0x10, false},                     // Ctrl+M
    [0x0E] = {TDV_MOD_CTRL, 0x11, false},                     // Ctrl+N
    [0x0F] = {TDV_MOD_CTRL, 0x12, false},                     // Ctrl+O
    [0x10] = {TDV_MOD_CTRL, 0x13, false},                     // Ctrl+P
    [0x11] = {TDV_MOD_CTRL, 0x14, false},                     // Ctrl+Q
    [0x12] = {TDV_MOD_CTRL, 0x15, false},                     // Ctrl+R
    [0x13] = {TDV_MOD_CTRL, 0x16, false},                     // Ctrl+S
    [0x14] = {TDV_MOD_CTRL, 0x17, false},                     // Ctrl+T
    [0x15] = {TDV_MOD_CTRL, 0x18, false},                     // Ctrl+U
    [0x16] = {TDV_MOD_CTRL, 0x19, false},                     // Ctrl+V
    [0x17] = {TDV_MOD_CTRL, 0x1A, false},                     // Ctrl+W
    [0x18] = {TDV_MOD_CTRL, 0x1B, false},                     // Ctrl+X
    [0x19] = {TDV_MOD_CTRL, 0x1C, false},                     // Ctrl+Y
    [0x1A] = {TDV_MOD_CTRL, 0x1D, false},                     // Ctrl+Z
    [0x1B] = {TDV_MOD_CTRL, 0x30, false},                     // Ctrl+caret/tilde
    [0x1C] = {TDV_MOD_CTRL, 0x64, false},                     // Ctrl+less/greater
    [0x1D] = {TDV_MOD_CTRL, 0x32, false},                     // Ctrl+quote/star
    [0x1E] = {TDV_MOD_CTRL, 0x35, false},                     // Ctrl+at/grave
    [0x1F] = {TDV_MOD_CTRL, 0x27, false},                     // Ctrl+0
    [0x20] = {TDV_MOD_NONE, 0x2C, false},                     // Space
    [0x21] = {TDV_MOD_SHIFT, 0x1E, false},                    // Shift+1
    [0x22] = {TDV_MOD_SHIFT, 0x1F, false},                    // Shift+2
    [0x23] = {TDV_MOD_SHIFT, 0x20, false},                    // Shift+3
    [0x24] = {TDV_MOD_SHIFT, 0x21, false},                    // Shift+4
    [0x25] = {TDV_MOD_SHIFT, 0x22, false},                    // Shift+5
    [0x26] = {TDV_MOD_SHIFT, 0x23, false},                    // Shift+6
    [0x27] = {TDV_MOD_SHIFT, 0x24, false},                    // Shift+7
    [0x28] = {TDV_MOD_SHIFT, 0x25, false},                    // Shift+8
    [0x29] = {TDV_MOD_SHIFT, 0x26, false},                    // Shift+9
    [0x2A] = {TDV_MOD_SHIFT, 0x34, false},                    // Shift+AE
    [0x2B] = {TDV_MOD_SHIFT, 0x33, false},                    // Shift+OE
    [0x2C] = {TDV_MOD_NONE, 0x36, false},                     // comma
    [0x2D] = {TDV_MOD_NONE, 0x2D, false},                     // plus
    [0x2E] = {TDV_MOD_NONE, 0x37, false},                     // period
    [0x2F] = {TDV_MOD_NONE, 0x38, false},                     // minus
    [0x30] = {TDV_MOD_NONE, 0x27, false},                     // 0
    [0x31] = {TDV_MOD_NONE, 0x1E, false},                     // 1
    [0x32] = {TDV_MOD_NONE, 0x1F, false},                     // 2
    [0x33] = {TDV_MOD_NONE, 0x20, false},                     // 3
    [0x34] = {TDV_MOD_NONE, 0x21, false},                     // 4
    [0x35] = {TDV_MOD_NONE, 0x22, false},                     // 5
    [0x36] = {TDV_MOD_NONE, 0x23, false},                     // 6
    [0x37] = {TDV_MOD_NONE, 0x24, false},                     // 7
    [0x38] = {TDV_MOD_NONE, 0x25, false},                     // 8
    [0x39] = {TDV_MOD_NONE, 0x26, false},                     // 9
    [0x3A] = {TDV_MOD_NONE, 0x34, false},                     // AE
    [0x3B] = {TDV_MOD_NONE, 0x33, false},                     // OE
    [0x3C] = {TDV_MOD_SHIFT, 0x36, false},                    // Shift+comma
    [0x3D] = {TDV_MOD_SHIFT, 0x2D, false},                    // Shift+plus
    [0x3E] = {TDV_MOD_SHIFT, 0x37, false},                    // Shift+period
    [0x3F] = {TDV_MOD_SHIFT, 0x38, false},                    // Shift+minus
    [0x40] = {TDV_MOD_SHIFT, 0x2F, false},                    // Shift+AA
    [0x41] = {TDV_MOD_SHIFT, 0x04, false},                    // Shift+A
    [0x42] = {TDV_MOD_SHIFT, 0x05, false},                    // Shift+B
    [0x43] = {TDV_MOD_SHIFT, 0x06, false},                    // Shift+C
    [0x44] = {TDV_MOD_SHIFT, 0x07, false},                    // Shift+D
    [0x45] = {TDV_MOD_SHIFT, 0x08, false},                    // Shift+E
    [0x46] = {TDV_MOD_SHIFT, 0x09, false},                    // Shift+F
    [0x47] = {TDV_MOD_SHIFT, 0x0A, false},                    // Shift+G
    [0x48] = {TDV_MOD_SHIFT, 0x0B, false},                    // Shift+H
    [0x49] = {TDV_MOD_SHIFT, 0x0C, false},                    // Shift+I
    [0x4A] = {TDV_MOD_SHIFT, 0x0D, false},                    // Shift+J
    [0x4B] = {TDV_MOD_SHIFT, 0x0E, false},                    // Shift+K
    [0x4C] = {TDV_MOD_SHIFT, 0x0F, false},                    // Shift+L
    [0x4D] = {TDV_MOD_SHIFT, 0x10, false},                    // Shift+M
    [0x4E] = {TDV_MOD_SHIFT, 0x11, false},                    // Shift+N
    [0x4F] = {TDV_MOD_SHIFT, 0x12, false},                    // Shift+O
    [0x50] = {TDV_MOD_SHIFT, 0x13, false},                    // Shift+P
    [0x51] = {TDV_MOD_SHIFT, 0x14, false},                    // Shift+Q
    [0x52] = {TDV_MOD_SHIFT, 0x15, false},                    // Shift+R
    [0x53] = {TDV_MOD_SHIFT, 0x16, false},                    // Shift+S
    [0x54] = {TDV_MOD_SHIFT, 0x17, false},                    // Shift+T
    [0x55] = {TDV_MOD_SHIFT, 0x18, false},                    // Shift+U
    [0x56] = {TDV_MOD_SHIFT, 0x19, false},                    // Shift+V
    [0x57] = {TDV_MOD_SHIFT, 0x1A, false},                    // Shift+W
    [0x58] = {TDV_MOD_SHIFT, 0x1B, false},                    // Shift+X
    [0x59] = {TDV_MOD_SHIFT, 0x1C, false},                    // Shift+Y
    [0x5A] = {TDV_MOD_SHIFT, 0x1D, false},                    // Shift+Z
    [0x5B] = {TDV_MOD_SHIFT, 0x30, false},                    // Shift+caret/tilde
    [0x5C] = {TDV_MOD_NONE, 0x64, false},                     // less/greater
    [0x5D] = {TDV_MOD_SHIFT, 0x32, false},                    // Shift+quote/star
    [0x5E] = {TDV_MOD_NONE, 0x35, false},                     // at/grave
    [0x5F] = {TDV_MOD_SHIFT, 0x27, false},                    // Shift+0
    [0x60] = {TDV_MOD_NONE, 0x2F, false},                     // AA
    [0x61] = {TDV_MOD_NONE, 0x04, false},                     // A
    [0x62] = {TDV_MOD_NONE, 0x05, false},                     // B
    [0x63] = {TDV_MOD_NONE, 0x06, false},                     // C
    [0x64] = {TDV_MOD_NONE, 0x07, false},                     // D
    [0x65] = {TDV_MOD_NONE, 0x08, false},                     // E
    [0x66] = {TDV_MOD_NONE, 0x09, false},                     // F
    [0x67] = {TDV_MOD_NONE, 0x0A, false},                     // G
    [0x68] = {TDV_MOD_NONE, 0x0B, false},                     // H
    [0x69] = {TDV_MOD_NONE, 0x0C, false},                     // I
    [0x6A] = {TDV_MOD_NONE, 0x0D, false},                     // J
    [0x6B] = {TDV_MOD_NONE, 0x0E, false},                     // K
    [0x6C] = {TDV_MOD_NONE, 0x0F, false},                     // L
    [0x6D] = {TDV_MOD_NONE, 0x10, false},                     // M
    [0x6E] = {TDV_MOD_NONE, 0x11, false},                     // N
    [0x6F] = {TDV_MOD_NONE, 0x12, false},                     // O
    [0x70] = {TDV_MOD_NONE, 0x13, false},                     // P
    [0x71] = {TDV_MOD_NONE, 0x14, false},                     // Q
    [0x72] = {TDV_MOD_NONE, 0x15, false},                     // R
    [0x73] = {TDV_MOD_NONE, 0x16, false},                     // S
    [0x74] = {TDV_MOD_NONE, 0x17, false},                     // T
    [0x75] = {TDV_MOD_NONE, 0x18, false},                     // U
    [0x76] = {TDV_MOD_NONE, 0x19, false},                     // V
    [0x77] = {TDV_MOD_NONE, 0x1A, false},                     // W
    [0x78] = {TDV_MOD_NONE, 0x1B, false},                     // X
    [0x79] = {TDV_MOD_NONE, 0x1C, false},                     // Y
    [0x7A] = {TDV_MOD_NONE, 0x1D, false},                     // Z
    [0x7B] = {TDV_MOD_NONE, 0x30, false},                     // caret/tilde
    [0x7C] = {TDV_MOD_SHIFT, 0x64, false},                    // Shift+less/greater
    [0x7D] = {TDV_MOD_NONE, 0x32, false},                     // quote/star
    [0x7E] = {TDV_MOD_SHIFT, 0x35, false},                    // Shift+at/grave
    [0x7F] = {TDV_MOD_NONE, 0x2A, false},                     // DEL
    [0x80] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x10, true},       // Shift+MERK
    [0x81] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x09, true},       // Shift+FELT
    [0x82] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x19, true},       // Shift+AVSN
    [0x83] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x11, true},       // Shift+SETN
    [0x84] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x12, true},       // Shift+ORD
    [0x85] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x15, true},       // Shift+TAB left
    [0x86] = {TDV_MOD_SHIFT, 0x2B, false},                    // Shift+TAB right
    [0x87] = {TDV_MOD_CTRL, 0x2B, true},                      // F47 TAB+
    [0x88] = {TDV_MOD_ALT, 0x0D, true},                       // JUST
    [0x89] = {TDV_MOD_ALT, 0x1A, true},                       // F48
    [0x8A] = {TDV_MOD_ALT, 0x14, true},                       // F49
    [0x8B] = {TDV_MOD_NONE, 0x6C, true},                      // F5
    [0x8C] = {TDV_MOD_NONE, 0x6D, true},                      // F6
    [0x8D] = {TDV_MOD_NONE, 0x6E, true},                      // F7
    [0x8E] = {TDV_MOD_NONE, 0x6F, true},                      // F8
    [0x8F] = {TDV_MOD_ALT, 0x04, true},                       // ANGRE
    [0x90] = {TDV_MOD_NONE, 0x49, true},                      // EKSP INNS
    [0x91] = {TDV_MOD_ALT, 0x1D, true},                       // C99
    [0x92] = {TDV_MOD_SHIFT, 0x6C, true},                     // Shift+F5
    [0x93] = {TDV_MOD_SHIFT, 0x49, true},                     // Shift+EKSP INNS
    [0x94] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x1D, true},       // Shift+C99
    [0x95] = {TDV_MOD_SHIFT, 0x6D, true},                     // Shift+F6
    [0x96] = {TDV_MOD_ALT, 0x05, true},                       // E47
    [0x97] = {TDV_MOD_ALT, 0x06, true},                       // E49
    [0x98] = {TDV_MOD_SHIFT, 0x6E, true},                     // Shift+F7
    [0x99] = {TDV_MOD_NONE, 0x2B, false},                     // TAB right
    [0x9B] = {TDV_MOD_NONE, 0x6B, true},                      // F4
    [0x9C] = {TDV_MOD_NONE, 0x69, true},                      // F2
    [0x9D] = {TDV_MOD_NONE, 0x68, true},                      // F1
    [0x9E] = {TDV_MOD_NONE, 0x6A, true},                      // F3
    [0x9F] = {TDV_MOD_SHIFT, 0x6F, true},                     // Shift+F8
    [0xA0] = {TDV_MOD_NONE, 0x3A, true},                      // P1
    [0xA1] = {TDV_MOD_NONE, 0x3B, true},                      // P2
    [0xA2] = {TDV_MOD_NONE, 0x3C, true},                      // P3
    [0xA3] = {TDV_MOD_NONE, 0x3D, true},                      // P4
    [0xA4] = {TDV_MOD_NONE, 0x3E, true},                      // P5
    [0xA5] = {TDV_MOD_NONE, 0x3F, true},                      // P6
    [0xA6] = {TDV_MOD_NONE, 0x40, true},                      // P7
    [0xA7] = {TDV_MOD_NONE, 0x41, true},                      // P8
    [0xA8] = {TDV_MOD_SHIFT, 0x3A, true},                     // Shift+P1
    [0xA9] = {TDV_MOD_SHIFT, 0x3B, true},                     // Shift+P2
    [0xAA] = {TDV_MOD_SHIFT, 0x3C, true},                     // Shift+P3
    [0xAB] = {TDV_MOD_SHIFT, 0x3D, true},                     // Shift+P4
    [0xAC] = {TDV_MOD_SHIFT, 0x3E, true},                     // Shift+P5
    [0xAD] = {TDV_MOD_SHIFT, 0x3F, true},                     // Shift+P6
    [0xAE] = {TDV_MOD_SHIFT, 0x40, true},                     // Shift+P7
    [0xAF] = {TDV_MOD_SHIFT, 0x41, true},                     // Shift+P8
    [0xB0] = {TDV_MOD_ALT, 0x11, true},                       // SETN
    [0xB1] = {TDV_MOD_NONE, 0x52, false},                     // Up
    [0xB2] = {TDV_MOD_NONE, 0x51, false},                     // Down
    [0xB3] = {TDV_MOD_NONE, 0x4F, false},                     // Right
    [0xB4] = {TDV_MOD_NONE, 0x50, false},                     // Left
    [0xB5] = {TDV_MOD_SHIFT, 0x43, true},                     // Shift+FUNK
    [0xB6] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x13, true},       // Shift+SKRIV
    [0xB7] = {TDV_MOD_SHIFT, 0x44, true},                     // Shift+HJELP
    [0xB8] = {TDV_MOD_NONE, 0x4A, false},                     // Home
    [0xB9] = {TDV_MOD_SHIFT, 0x4D, true},                     // Shift+SLUTT
    [0xBA] = {TDV_MOD_SHIFT, 0x68, true},                     // Shift+F1
    [0xBB] = {TDV_MOD_SHIFT, 0x69, true},                     // Shift+F2
    [0xBC] = {TDV_MOD_ALT, 0x09, true},                       // FELT
    [0xBD] = {TDV_MOD_ALT, 0x10, true},                       // MERK
    [0xBE] = {TDV_MOD_SHIFT, 0x6A, true},                     // Shift+F3
    [0xBF] = {TDV_MOD_SHIFT, 0x6B, true},                     // Shift+F4
    [0xC0] = {TDV_MOD_ALT, 0x19, true},                       // AVSN
    [0xC1] = {TDV_MOD_NONE, 0x43, true},                      // FUNK
    [0xC2] = {TDV_MOD_ALT, 0x13, true},                       // SKRIV
    [0xC3] = {TDV_MOD_ALT, 0x07, true},                       // Field left
    [0xC4] = {TDV_MOD_ALT, 0x0A, true},                       // Field right
    [0xC5] = {TDV_MOD_NONE, 0x4B, false},                     // Roll up
    [0xC6] = {TDV_MOD_NONE, 0x4E, false},                     // Roll down
    [0xC7] = {TDV_MOD_SHIFT, 0x4E, false},                    // Shift+Roll down
    [0xC8] = {TDV_MOD_SHIFT, 0x4B, false},                    // Shift+Roll up
    [0xC9] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x04, true},       // Shift+ANGRE
    [0xCA] = {TDV_MOD_ALT, 0x15, true},                       // TAB left
    [0xCB] = {TDV_MOD_NONE, 0x44, true},                      // HJELP
    [0xCC] = {TDV_MOD_NONE, 0x4D, true},                      // SLUTT
    [0xCD] = {TDV_MOD_NONE, 0x28, false},                     // Return
    [0xCE] = {TDV_MOD_CTRL, 0x6A, true},                      // Ctrl+F3
    [0xCF] = {TDV_MOD_CTRL, 0x69, true},                      // Ctrl+F2
    [0xD0] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x16, true},       // Shift+STRYK
    [0xD1] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x0E, true},       // Shift+KOPI
    [0xD2] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x1C, true},       // Shift+FLYTT
    [0xD3] = {TDV_MOD_CTRL | TDV_MOD_SHIFT, 0x2B, true},      // Shift+F47 TAB+
    [0xD4] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x1A, true},       // Shift+F48
    [0xD5] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x14, true},       // Shift+F49
    [0xD6] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x05, true},       // Shift+E47
    [0xD7] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x0D, true},       // Shift+JUST
    [0xD8] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x06, true},       // Shift+E49
    [0xD9] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x07, true},       // Shift+Field left
    [0xDA] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x0A, true},       // Shift+Field right
    [0xDB] = {TDV_MOD_NONE, 0x29, false},                     // ESC
    [0xE0] = {TDV_MOD_NONE, 0x62, false},                     // Pad 0
    [0xE1] = {TDV_MOD_NONE, 0x59, false},                     // Pad 1
    [0xE2] = {TDV_MOD_NONE, 0x5A, false},                     // Pad 2
    [0xE3] = {TDV_MOD_NONE, 0x5B, false},                     // Pad 3
    [0xE4] = {TDV_MOD_NONE, 0x5C, false},                     // Pad 4
    [0xE5] = {TDV_MOD_NONE, 0x5D, false},                     // Pad 5
    [0xE6] = {TDV_MOD_NONE, 0x5E, false},                     // Pad 6
    [0xE7] = {TDV_MOD_NONE, 0x5F, false},                     // Pad 7
    [0xE8] = {TDV_MOD_NONE, 0x60, false},                     // Pad 8
    [0xE9] = {TDV_MOD_NONE, 0x61, false},                     // Pad 9
    [0xEA] = {TDV_MOD_NONE, 0x56, false},                     // Pad minus
    [0xEB] = {TDV_MOD_NONE, 0x63, false},                     // Pad point
    [0xEC] = {TDV_MOD_NONE, 0x2C, false},                     // Pad space
    [0xED] = {TDV_MOD_NONE, 0x58, false},                     // Pad ENTER
    [0xEE] = {TDV_MOD_ALT, 0x08, true},                       // NewParagraph
    [0xF0] = {TDV_MOD_ALT, 0x1C, true},                       // FLYTT
    [0xF1] = {TDV_MOD_ALT, 0x16, true},                       // STRYK
    [0xF2] = {TDV_MOD_ALT, 0x0E, true},                       // KOPI
    [0xF4] = {TDV_MOD_ALT, 0x12, true},                       // ORD
    [0xF8] = {TDV_MOD_CTRL, 0x44, true},                      // Ctrl+HJELP
    [0xF9] = {TDV_MOD_CTRL, 0x4D, true},                      // Ctrl+SLUTT
    [0xFA] = {TDV_MOD_NONE, 0x48, true},                      // LOKAL
    [0xFB] = {TDV_MOD_CTRL, 0x6B, true},                      // Ctrl+F4
    [0xFC] = {TDV_MOD_CTRL | TDV_MOD_ALT, 0x13, true},        // Ctrl+SKRIV
    [0xFD] = {TDV_MOD_CTRL, 0x43, true},                      // Ctrl+FUNK
    [0xFE] = {TDV_MOD_SHIFT | TDV_MOD_ALT, 0x08, true},       // Shift+NewParagraph
};

// Codes that come after the FF prefix: Ctrl with a digit or sign key.
static const TdvStroke s_prefixed_map[256] =
{
    [0x80] = {TDV_MOD_CTRL, 0x36, false},                     // Ctrl+comma
    [0x81] = {TDV_MOD_CTRL, 0x37, false},                     // Ctrl+period
    [0x82] = {TDV_MOD_CTRL, 0x38, false},                     // Ctrl+minus
    [0x83] = {TDV_MOD_CTRL, 0x33, false},                     // Ctrl+OE
    [0x84] = {TDV_MOD_CTRL, 0x34, false},                     // Ctrl+AE
    [0x85] = {TDV_MOD_CTRL, 0x2F, false},                     // Ctrl+AA
    [0x86] = {TDV_MOD_CTRL, 0x1E, false},                     // Ctrl+1
    [0x87] = {TDV_MOD_CTRL, 0x1F, false},                     // Ctrl+2
    [0x88] = {TDV_MOD_CTRL, 0x20, false},                     // Ctrl+3
    [0x89] = {TDV_MOD_CTRL, 0x21, false},                     // Ctrl+4
    [0x8A] = {TDV_MOD_CTRL, 0x22, false},                     // Ctrl+5
    [0x8B] = {TDV_MOD_CTRL, 0x23, false},                     // Ctrl+6
    [0x8C] = {TDV_MOD_CTRL, 0x24, false},                     // Ctrl+7
    [0x8D] = {TDV_MOD_CTRL, 0x25, false},                     // Ctrl+8
    [0x8E] = {TDV_MOD_CTRL, 0x26, false},                     // Ctrl+9
    [0x8F] = {TDV_MOD_CTRL, 0x2D, false},                     // Ctrl+plus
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
