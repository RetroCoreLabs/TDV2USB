# TDV2USB

**TDV2USB is a small adapter board that lets you use a 1980s Tandberg terminal keyboard as a USB
keyboard on a modern PC.**

[![build](https://github.com/RetroCoreLabs/TDV2USB/actions/workflows/build.yml/badge.svg)](https://github.com/RetroCoreLabs/TDV2USB/actions/workflows/build.yml)
[![licence](https://img.shields.io/github/license/RetroCoreLabs/TDV2USB)](LICENSE)

[What it does](#what-you-can-use-it-for) · [Status](#status) · [Quick start](#quick-start) ·
[Building](#building-from-source) · [The keyboard](#about-the-tandberg-tdv-2200-s-keyboard)

> [!WARNING]
> The wires in the keyboard's RJ plug are not known yet. Do not connect a keyboard to
> anything built from this repository: 5 V on the wrong wire can destroy it.

## Why it exists

The keyboards do not speak USB. They send their own key codes over a serial line and need 5 V from
the terminal they are plugged into. No PC can use them directly.

TDV2USB sits in between. One end is USB, the other end is a socket for the keyboard's 6-contact RJ
plug.

## What you can use it for

 - Type on a PC with the real keyboard. No driver is meant to be needed.
 - Use the Norwegian word-processing keys (STRYK, KOPI, FLYTT, MERK and others) in the
   [RetroTerm](https://github.com/RetroCoreLabs/RetroTerm) terminal program. They arrive as the PC
   keys RetroTerm already uses for them.
 - Let a program read the keyboard's raw codes over a USB serial port, and light its lamps.

The Norwegian keys and other keys a PC keyboard does not have send nothing until a program switches
them on over the serial port: see [docs/FIRMWARE.md](docs/FIRMWARE.md#the-serial-port).

These are what the firmware is written to do. See Status for what has been tried.

## Status

No release yet.

| Part | State |
|---|---|
| Which keyboard | The firmware and circuit so far are for the **TDV 2200 S**. The keyboard on our bench is a **TDV 1200**, with other electronics: support for it is the next step |
| Firmware | Builds for the LOLIN S2 Mini and S3 Mini. Not yet run on a module |
| Key map | Every key in the listing of keyboard ROM 965313 is tested on a PC, alone, with Shift and with Ctrl |
| Wiring of the RJ plug | TDV 1200: measured 2026-12-19, see [docs/TDV1200-KEYBOARD.md](docs/TDV1200-KEYBOARD.md). TDV 2200 S: not known |
| Circuit board | Rev 1 for the **TDV 1200** keyboard (36 x 54 mm) drawn and checked in KiCad 9, with JLCPCB files and a snap-fit two-colour 3D-printed case: [hardware/README.md](hardware/README.md). Not built yet |

What is left, in order: [docs/PLAN.md](docs/PLAN.md).

## Prerequisites

| # | Requirement | Needed for | How to check |
|---|---|---|---|
| 1 | arduino-cli with the ESP32 core 3.3.12 | building the firmware | `arduino-cli core list` |
| 2 | CMake 3.16 or newer and a C11 compiler | the key map test | `cmake --version` |

## Quick start

There is no board to plug in yet. What runs today is the key map test, on a PC:

```
git clone https://github.com/RetroCoreLabs/TDV2USB.git
cd TDV2USB
cmake -S src/tests -B build/tests
cmake --build build/tests
ctest --test-dir build/tests --output-on-failure
```

## Building from source

```
arduino-cli compile --fqbn esp32:esp32:esp32s2 src/TDV2USB
arduino-cli compile --fqbn esp32:esp32:lolin_s3_mini:USBMode=default src/TDV2USB
```

## Current limitations

 - Only the TDV 2200 S keyboard, item no. 4580. The TDV 1200 keyboard is not supported yet: see
   [docs/TDV1200-KEYBOARD.md](docs/TDV1200-KEYBOARD.md).
 - The keyboard never tells when a key is let go. Typing and key repeat are covered, games are not.
 - More in [docs/FIRMWARE.md](docs/FIRMWARE.md#limits-from-the-keyboard-itself).

## About the Tandberg TDV 2200 S keyboard

Tandberg Data was a Norwegian company that made computer terminals: a screen and a keyboard
connected to a larger computer. The TDV 2200 series dates from around 1980, and Norsk Data sold
the TDV 2200/9 S with its minicomputers. Its keyboard has over a hundred keys, many of them with
Norwegian names for word processing. The
[Deskthority wiki](https://deskthority.net/wiki/Tandberg_Data_TDV_2200_Series) has more.

## Documentation

| Document | What |
|---|---|
| [docs/HARDWARE.md](docs/HARDWARE.md) | Keyboard signals, connector, circuit, and the source of each fact |
| [docs/TDV1200-KEYBOARD.md](docs/TDV1200-KEYBOARD.md) | What is known about the TDV 1200 keyboard, and what to measure |
| [docs/USB-NUMBER.md](docs/USB-NUMBER.md) | How the adapter gets its own USB number |
| [docs/MEASURE-FIRST.md](docs/MEASURE-FIRST.md) | Sheet to fill in with a multimeter before the board is drawn |
| [docs/FIRMWARE.md](docs/FIRMWARE.md) | What the firmware does, its key map, how to build it |
| [docs/PLAN.md](docs/PLAN.md) | What is left to do, next step first |
| [hardware/README.md](hardware/README.md) | The rev 1 board: circuit, checks, what to verify before soldering |
| [Interactive BOM](docs/hardware/tdv2usb-rev1-ibom.html) | Where each part goes on the board (open the HTML file in a browser) |
| [hardware/case/README.md](hardware/case/README.md) | The 3D-printed case and how to print it |

## Contributing

Measurements from a real 4580 keyboard are the most useful thing you can send. See
[CONTRIBUTING.md](.github/CONTRIBUTING.md), and [SECURITY.md](.github/SECURITY.md) for security
problems.

## Acknowledgements

 - Magnus Alvestad, who traced a 4580 keyboard and its 9-pin cable:
   [tdv2200kbd](https://github.com/Mammux/tdv2200kbd).
 - Frode, for the disassembly and layout listing of keyboard ROM 965313.
 - Torfinn Ingolfsen, for the cable measurements and the redrawn TDV 2200 schematics.

## Licence

MIT. See [LICENSE](LICENSE). It does not cover the Tandberg Data schematic in `docs/reference/`.
