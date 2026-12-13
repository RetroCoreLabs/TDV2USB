# Contributing to TDV2USB

## Getting a build

| # | Requirement | Needed for | How to check |
|---|---|---|---|
| 1 | arduino-cli with the ESP32 core 3.3.12 | the firmware | `arduino-cli core list` |
| 2 | CMake 3.16 or newer and a C11 compiler | the key map test | `cmake --version` |
| 3 | Python 3 | the document check | `python --version` |

The commands are in [docs/FIRMWARE.md](../docs/FIRMWARE.md#build-and-test).

## What the code is expected to look like

 - C11. Keyboard logic goes in the C files; `TDV2USB.ino` only joins them to the Arduino USB classes.
 - Four spaces, braces on their own line, 100 columns, plain ASCII.
 - Functions are named `module_verb` and documented in the header.
 - No warnings with the flags in `src/tests/CMakeLists.txt`.
 - A new or changed key code gets a check in `src/tests/test_keymap.c`.
 - Keep the comments that name a source: a ROM address, a manual page, a measurement.

## Facts about the hardware

Say where each one comes from: measured on which keyboard, read in which document. If it is a
guess, write that it is. A wrong pin can destroy a keyboard that cannot be replaced.

## Submitting a change

 1. Branch off `master`.
 2. One change per commit. Say what changed and why, in plain words.
 3. Run the test, build for both modules, and run `python src/tools/check-docs.py`.
 4. Say in the pull request what you checked and how: "Ctrl+F2 read from a 965313-1 keyboard, test
    added" rather than "works".

By contributing you agree that your work is under the MIT licence in [LICENSE](../LICENSE).
