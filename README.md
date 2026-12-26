# TDV2USB

**TDV2USB is a small adapter board that lets you use the Tandberg TDV 1200 terminal keyboard, the
one with the RJ12 plug, as a USB keyboard on a modern PC.**

Everything here is for that one keyboard: the board, the case, the code and the documents. It is
Tandberg Data's "Tiny Keyboard", order no. 967003, sold by Norsk Data with its own name on the top.
It is not for the older TDV 2200 keyboard with the 9-pin plug, which has other electronics.

[![build](https://github.com/RetroCoreLabs/TDV2USB/actions/workflows/build.yml/badge.svg)](https://github.com/RetroCoreLabs/TDV2USB/actions/workflows/build.yml)
[![licence](https://img.shields.io/github/license/RetroCoreLabs/TDV2USB)](LICENSE)

Documentation site: <https://retrocorelabs.github.io/TDV2USB/>

[The keyboard](#about-the-tdv-1200-keyboard) · [Make one](#make-one) · [Status](#status) ·
[What it is for](#what-it-is-for) · [Quick start](#quick-start) · [Building](#building-from-source) ·
[Documentation](#documentation)

![The TDV 1200 keyboard, Norsk Data model, that TDV2USB is made for](docs/images/tdv1200-keyboard-top.jpg)

<p align="center">
  <img src="docs/images/tdv2usb-case.png" alt="The 3D-printed case, closed, seen from the USB side" width="48%">
  <img src="docs/images/tdv2usb-pcb-3d.png" alt="The rev 1 board in 3D: RJ12 socket, module and USB-C socket" width="48%">
</p>

> [!WARNING]
> Nothing here has been tried with a real keyboard yet. The wires in the keyboard's RJ12 plug were
> measured on one keyboard ([docs/TDV1200-KEYBOARD.md](docs/TDV1200-KEYBOARD.md)). 5 V on the wrong
> wire can destroy a keyboard: measure yours before you connect it to anything built from this
> repository.

## About the TDV 1200 keyboard

| | |
|---|---|
| Name | Tandberg TDV 1200 keyboard, Norsk Data model |
| Board inside | Tandberg Data "Tiny Keyboard", order no. **967003** |
| Plug | **RJ12**, six contacts, in a socket on the back edge of the keyboard |
| Label underneath | "Keyboard TDV 1200 Series, Item No. 7672" on the keyboard photographed here. The Norsk Data hardware page gives keyboard item type 8720 |
| Processor | Intel D8751H, an 8-bit microcontroller, labelled 967100 |
| Keys | 114, on Siemens D11-K6 switches. Norwegian layout |
| Lamps | L1 (green/red): power on / error. CAPS (green). LOCK (green) |
| Line to the terminal | 5 V logic: one wire in each direction and a reset wire. The terminal supplies the 5 V |

Source for the board number, the item type, the processor, the lamps and the switches:
[norsk-data.com, 967003 - TDV-1200 keyboard](http://norsk-data.com/hardware/hw-terminal/nd-967003.html).
The plug, the label and the line were read and measured on a real keyboard: photos, the measured
pinout and what is known of the protocol are in [docs/TDV1200-KEYBOARD.md](docs/TDV1200-KEYBOARD.md).

![The RJ12 socket on the back edge of the TDV 1200 keyboard](docs/images/tdv1200-keyboard-rj12-socket.jpg)

Tandberg Data was a Norwegian company that made computer terminals: a screen and a keyboard
connected to a larger computer. Norsk Data sold them with its minicomputers, under its own name.

## Make one

The board and the case are drawn and checked but not made yet: see [Status](#status).

**[Open the interactive BOM](https://retrocorelabs.github.io/TDV2USB/docs/hardware/tdv2usb-rev1-ibom.html)** - board
front and back with every part, track and net. **[Board and case files](docs/FILES.md)** -
everything to download in one place.

[![Interactive BOM of TDV2USB rev 1](docs/hardware/tdv2usb-rev1-ibom.png)](https://retrocorelabs.github.io/TDV2USB/docs/hardware/tdv2usb-rev1-ibom.html)

| You want to | Go to |
|---|---|
| **Print the case** | [TDV2USB-case-pins-bambu-studio.3mf](hardware/case/TDV2USB-case-pins-bambu-studio.3mf): Bambu Studio project, two colours, ready to slice, no screws needed. The plain 3MF for other slicers, the FreeCAD source, print settings and how the lid goes on: [hardware/case](hardware/case/README.md) |
| **Order the board** | [TDV2USB-gerbers.zip](hardware/kicad/rev1/TDV2USB-manufacturing/TDV2USB-gerbers.zip), [bom-jlcpcb.csv](hardware/kicad/rev1/TDV2USB-manufacturing/bom-jlcpcb.csv) and [positions.csv](hardware/kicad/rev1/TDV2USB-manufacturing/positions.csv) for JLCPCB. Order settings and what to check before paying: [TDV2USB-manufacturing](hardware/kicad/rev1/TDV2USB-manufacturing/README.md) |
| **See where each part goes** | [Interactive BOM](https://retrocorelabs.github.io/TDV2USB/docs/hardware/tdv2usb-rev1-ibom.html) |
| **Read the parts list** | [bom.csv](hardware/kicad/rev1/TDV2USB-manufacturing/bom.csv), with manufacturer and part number |
| **Know what it costs** | JLCPCB's quote for five boards (purple): PCB 4.00 + PCBA 29.40 = 33.40 USD, 6.68 USD a board; 10 to 18 USD for a finished adapter with module and case, before shipping and tax: [docs/COST.md](docs/COST.md) |
| **Understand or change the board** | [hardware/README.md](hardware/README.md), the [schematic (PDF)](hardware/kicad/rev1/TDV2USB-schematic.pdf) and the [KiCad 9 project](hardware/kicad/rev1) |
| **Know your keyboard** | [docs/TDV1200-KEYBOARD.md](docs/TDV1200-KEYBOARD.md): photos, the measured RJ12 pinout, the protocol as far as it is known |
| **Test the keyboard on a breadboard** | [docs/TESTPLAN.md](docs/TESTPLAN.md): load the probe code, test it, then the keyboard with an ESP32-S3; results sheet and FAQ. The circuit with its wiring picture: [docs/BREADBOARD.md](docs/BREADBOARD.md) |

## Why it exists

The keyboard does not speak USB. It sends its own key codes over a serial line and needs 5 V from
the terminal it is plugged into. No PC can use it directly.

TDV2USB sits in between. One end is USB, the other end is an RJ12 socket for the keyboard's own
cable.

## What it is for

 - Type on a PC with the real keyboard. No driver is meant to be needed.
 - Use the Norwegian word-processing keys (STRYK, KOPI, FLYTT, HJELP, SLUTT and others) in the
   [RetroTerm](https://github.com/RetroCoreLabs/RetroTerm) terminal program.
 - Let a program read the keyboard's raw codes over a USB serial port, and light its lamps.

None of this works yet: the adapter firmware is not written. See Status.

## Status

No release yet.

| Part | State |
|---|---|
| Wiring of the RJ12 plug | Measured on one keyboard: [docs/TDV1200-KEYBOARD.md](docs/TDV1200-KEYBOARD.md) |
| Circuit board | Rev 1 (36 x 54 mm) drawn and checked in KiCad 9, with JLCPCB files: [hardware/README.md](hardware/README.md). Not built yet |
| Case | Snap-fit, two colours, for the rev 1 board, held by printed pins (no screws): [hardware/case/README.md](hardware/case/README.md). Sliced in Bambu Studio without warnings; not printed yet |
| Probe program | `src/TDV1200Probe`, a bench tool for the S2 Mini and S3 Mini: sends any byte to the keyboard and logs what comes back, to find out the protocol. Builds. No result with the keyboard is recorded yet |
| Adapter firmware and key map | Not written. They wait for what the probe finds |
| Cost | JLCPCB quote, 33.40 USD for five boards: [docs/COST.md](docs/COST.md) |

What is left, in order: [docs/PLAN.md](docs/PLAN.md).

## Prerequisites

| # | Requirement | Needed for | How to check |
|---|---|---|---|
| 1 | arduino-cli with the ESP32 core 3.3.12 | building the probe program | `arduino-cli core list` |

## Quick start

There is no board to plug in yet. What runs today is the probe program on a LOLIN S3 Mini or S2 Mini
module on a breadboard: follow [docs/TESTPLAN.md](docs/TESTPLAN.md).

```
git clone https://github.com/RetroCoreLabs/TDV2USB.git
cd TDV2USB
arduino-cli compile --fqbn esp32:esp32:lolin_s3_mini:CDCOnBoot=cdc src/TDV1200Probe
```

## Building from source

```
arduino-cli compile --fqbn esp32:esp32:lolin_s3_mini:CDCOnBoot=cdc src/TDV1200Probe
arduino-cli compile --fqbn esp32:esp32:lolin_s2_mini src/TDV1200Probe
```

## Current limitations

 - There is no adapter firmware yet, so the board cannot be used as a keyboard adapter.
 - Only one keyboard has been measured: board 967003, revision 3. Another TDV 1200 keyboard board
   exists ("Ruby Keyboard"); whether its RJ12 contacts are the same is not known.

## Documentation

| Document | What |
|---|---|
| [docs/TDV1200-KEYBOARD.md](docs/TDV1200-KEYBOARD.md) | Photos of the keyboard, the measured pinout, what is known of the protocol, and what is still to measure |
| [docs/TESTPLAN.md](docs/TESTPLAN.md) | The test plan for the breadboard: tools, loading the code, testing it, the keyboard, results sheet, FAQ. Not yet run |
| [docs/BREADBOARD.md](docs/BREADBOARD.md) | The breadboard test with an S3 Mini (or S2 Mini) and the probe program, step by step, with a results table. Not yet done |
| [hardware/README.md](hardware/README.md) | The rev 1 board: circuit, checks, what to verify before soldering |
| [hardware/kicad/rev1/TDV2USB-manufacturing](hardware/kicad/rev1/TDV2USB-manufacturing/README.md) | The files to upload to JLCPCB, and the order settings |
| [docs/JLCPCB-PLACEMENT.md](docs/JLCPCB-PLACEMENT.md) | How the placement file is made and checked against JLCPCB's own footprints |
| [docs/COST.md](docs/COST.md) | What a batch of five boards costs: JLCPCB's quote and the estimate behind it |
| [docs/FILES.md](docs/FILES.md) | Every file to download on one page: board, parts lists, case |
| [Interactive BOM](docs/hardware/tdv2usb-rev1-ibom.html) | Where each part goes on the board (open the HTML file in a browser) |
| [hardware/case/README.md](hardware/case/README.md) | The 3D-printed case, how to print it, and how to close and open it |
| [docs/USB-NUMBER.md](docs/USB-NUMBER.md) | How the adapter gets its own USB number |
| [docs/PLAN.md](docs/PLAN.md) | What is done and what is left, next step first |

## Contributing

Measurements from another TDV 1200 keyboard, above all one with another board revision or the Ruby
board, are the most useful thing you can send. See [CONTRIBUTING.md](.github/CONTRIBUTING.md), and
[SECURITY.md](.github/SECURITY.md) for security problems.

## Licence

MIT - see [LICENSE](LICENSE). Copyright Ronny Hansen, 2026. Third-party files keep their own
licences: the RJ12 and USB-C 3D models in `hardware/kicad/rev1/TDV2USB.3dshapes/`
(`RJ12_EVERCOM_5301-6P6C_C3097716.step`, `USB_C_SHOUHAN_TYPE-C-6P_C456012.step`) are the LCSC/EasyEDA
models of those parts, and the interactive BOM page `docs/hardware/tdv2usb-rev1-ibom.html` is made by
InteractiveHtmlBom and keeps the licence notices of the scripts inside it. The LOLIN S2 Mini model
in the same folder was drawn for this project.
