# TDV2USB

**TDV2USB is a small adapter board that lets you use a 1980s Tandberg terminal keyboard as a USB
keyboard on a modern PC.**

[![build](https://github.com/RetroCoreLabs/TDV2USB/actions/workflows/build.yml/badge.svg)](https://github.com/RetroCoreLabs/TDV2USB/actions/workflows/build.yml)
[![licence](https://img.shields.io/github/license/RetroCoreLabs/TDV2USB)](LICENSE)

[What it does](#what-you-can-use-it-for) · [Status](#status) · [Quick start](#quick-start) ·
[Building](#building-from-source) · [The keyboard](#about-the-tandberg-tdv-2200-s-keyboard)

> [!WARNING]
> Nothing here has been tried with a real keyboard yet. The wires in the TDV 1200 keyboard's RJ plug
> were measured on one keyboard ([docs/TDV1200-KEYBOARD.md](docs/TDV1200-KEYBOARD.md)); those of the
> TDV 2200 S are not known. 5 V on the wrong wire can destroy a keyboard: measure yours before you
> connect it to anything built from this repository.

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
| Which keyboard | Two keyboards with different electronics. The adapter firmware and its key map are for the **TDV 2200 S**. The keyboard on our bench is a **TDV 1200**: the circuit board is drawn for that one, and its firmware is not written yet |
| Firmware (TDV 2200 S) | Builds for the LOLIN S2 Mini and S3 Mini. Not yet run on a module |
| Probe program (TDV 1200) | `src/TDV1200Probe`, a bench tool for the S2 Mini: sends any byte to the keyboard and logs what comes back, to find out the protocol. Builds. No result with the keyboard is recorded yet |
| Key map | Every key in the listing of keyboard ROM 965313 is tested on a PC, alone, with Shift and with Ctrl |
| Wiring of the RJ plug | TDV 1200: measured 2026-12-19, see [docs/TDV1200-KEYBOARD.md](docs/TDV1200-KEYBOARD.md). TDV 2200 S: not known |
| Circuit board | Rev 1 for the **TDV 1200** keyboard (36 x 54 mm) drawn and checked in KiCad 9, with JLCPCB files: [hardware/README.md](hardware/README.md). Not built yet |
| Case | Snap-fit, two colours, for the rev 1 board, with the board held by printed pins or by screws: [hardware/case/README.md](hardware/case/README.md). Not printed yet |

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

 - The firmware is for the TDV 2200 S keyboard only, item no. 4580. The rev 1 board is for the
   TDV 1200 keyboard, which this firmware does not support: see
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
| [docs/HARDWARE.md](docs/HARDWARE.md) | TDV 2200 S: keyboard signals, connector, circuit, and the source of each fact. No board is drawn for it |
| [docs/MEASURE-FIRST.md](docs/MEASURE-FIRST.md) | TDV 2200 S: sheet to fill in with a multimeter before a board is drawn for it |
| [docs/TDV1200-KEYBOARD.md](docs/TDV1200-KEYBOARD.md) | TDV 1200: the measured pinout, what is known of the protocol, and what is still to measure |
| [hardware/README.md](hardware/README.md) | The rev 1 board for the TDV 1200: circuit, checks, what to verify before soldering |
| [hardware/kicad/rev1/TDV2USB-manufacturing](hardware/kicad/rev1/TDV2USB-manufacturing/README.md) | The files to upload to JLCPCB, and the order settings |
| [docs/JLCPCB-PLACEMENT.md](docs/JLCPCB-PLACEMENT.md) | How the placement file is made and checked against JLCPCB's own footprints |
| [Interactive BOM](docs/hardware/tdv2usb-rev1-ibom.html) | Where each part goes on the board (open the HTML file in a browser) |
| [hardware/case/README.md](hardware/case/README.md) | The 3D-printed case, how to print it, and how to close and open it |
| [docs/FIRMWARE.md](docs/FIRMWARE.md) | What the firmware does, its key map, how to build it |
| [docs/USB-NUMBER.md](docs/USB-NUMBER.md) | How the adapter gets its own USB number |
| [docs/PLAN.md](docs/PLAN.md) | What is done and what is left, next step first |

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
