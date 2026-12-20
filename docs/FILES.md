# Board and case files

Everything to download for TDV2USB rev 1 in one place: the 36 x 54 mm adapter board for the Tandberg
TDV 1200 terminal keyboard, with a LOLIN S2 Mini or S3 Mini module, and its 3D-printed case.

> [!NOTE]
> State, 2026-12-20: the board is drawn and checked, the case is drawn and sliced. Neither has been
> made yet, and nothing has been connected to a real keyboard. The firmware for the TDV 1200
> keyboard is not written.

**[Open the interactive BOM](hardware/tdv2usb-rev1-ibom.html)** ·
**[Download the case to print](../hardware/case/TDV2USB-case-pins-bambu-studio.3mf)** ·
**[Download the gerbers](../hardware/kicad/rev1/TDV2USB-manufacturing/TDV2USB-gerbers.zip)**

![The TDV2USB case, closed, seen from the USB side](images/tdv2usb-case.png)

![The TDV2USB rev 1 board in 3D, with the RJ12 socket, the module and the USB-C socket](images/tdv2usb-pcb-3d.png)

## The board

[![Interactive BOM of TDV2USB rev 1: parts list on the left, board front and back on the right](hardware/tdv2usb-rev1-ibom.png)](hardware/tdv2usb-rev1-ibom.html)

| What | File |
|---|---|
| Interactive BOM: board front and back with every part, track and net. Click a row to light up its parts | [tdv2usb-rev1-ibom.html](hardware/tdv2usb-rev1-ibom.html) |
| Gerbers and drill file, to upload to JLCPCB | [TDV2USB-gerbers.zip](../hardware/kicad/rev1/TDV2USB-manufacturing/TDV2USB-gerbers.zip) |
| BOM for JLCPCB assembly | [bom-jlcpcb.csv](../hardware/kicad/rev1/TDV2USB-manufacturing/bom-jlcpcb.csv) |
| Placement file for JLCPCB assembly (CPL), corrected for JLCPCB's own footprints | [positions.csv](../hardware/kicad/rev1/TDV2USB-manufacturing/positions.csv) |
| BOM with manufacturer and manufacturer's part number | [bom.csv](../hardware/kicad/rev1/TDV2USB-manufacturing/bom.csv) |
| Schematic | [TDV2USB-schematic.pdf](../hardware/kicad/rev1/TDV2USB-schematic.pdf) |
| Board as a 3D model | [TDV2USB.step](../hardware/kicad/rev1/TDV2USB.step) |
| KiCad 9 project | [hardware/kicad/rev1](../hardware/kicad/rev1) |

Read with it:

- [Order settings](../hardware/kicad/rev1/TDV2USB-manufacturing/README.md), and what to check in
  JLCPCB's placement preview before paying.
- [The board](../hardware/README.md): circuit, power, module pins, checks done, what to verify
  before soldering.
- [What it costs to make](COST.md): an estimate for five boards.

## The case

![The case with the lid lifted, the board inside](images/tdv2usb-case-open.png)

Two versions, the same from outside. In the screwless one the board sits on printed pins and the lid
holds it down; in the other it is held by four M3 x 6 mm self-tapping screws. The lid text and logo
are a second colour. No opening is bridged: the socket openings are slots in the base, closed by the
lid.

| What | Screwless | Screws |
|---|---|---|
| Bambu Studio project, ready to slice, two colours | [TDV2USB-case-pins-bambu-studio.3mf](../hardware/case/TDV2USB-case-pins-bambu-studio.3mf) | [TDV2USB-case-bambu-studio.3mf](../hardware/case/TDV2USB-case-bambu-studio.3mf) |
| Plain 3MF plate for other slicers | [TDV2USB-case-pins-print-plate.3mf](../hardware/case/TDV2USB-case-pins-print-plate.3mf) | [TDV2USB-case-print-plate.3mf](../hardware/case/TDV2USB-case-print-plate.3mf) |
| Base, STL | [TDV2USB-case-base-pins.stl](../hardware/case/TDV2USB-case-base-pins.stl) | [TDV2USB-case-base.stl](../hardware/case/TDV2USB-case-base.stl) |
| Lid, STL | [TDV2USB-case-lid-pins.stl](../hardware/case/TDV2USB-case-lid-pins.stl) | [TDV2USB-case-lid.stl](../hardware/case/TDV2USB-case-lid.stl) |
| Assembled, STEP | [TDV2USB-case-pins.step](../hardware/case/TDV2USB-case-pins.step) | [TDV2USB-case.step](../hardware/case/TDV2USB-case.step) |

For both versions: the lid inlay in the second colour,
[TDV2USB-case-lid-inlay.stl](../hardware/case/TDV2USB-case-lid-inlay.stl), and the FreeCAD source
with every size a parameter, [TDV2USB-case.FCStd](../hardware/case/TDV2USB-case.FCStd).

Read with it: [the case](../hardware/case/README.md), with sizes, print settings, how to close
and open the lid, and the fit check.

## The keyboard

![The TDV 1200 series keyboard, Norsk Data model, seen from above](images/tdv1200-keyboard-top.jpg)

[The TDV 1200 keyboard](TDV1200-KEYBOARD.md): photos of the keyboard and its board, the measured
pinout of the RJ12 socket, and what is known of the protocol.

## More

- [What is done and what is left](PLAN.md).
- [The firmware](FIRMWARE.md) and its key map.
