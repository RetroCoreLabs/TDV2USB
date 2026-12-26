# TDV2USB hardware, rev 1

A small two-layer board (**36 x 54 mm**) that connects a **Tandberg TDV 1200 keyboard** (board 967003
"Tiny Keyboard", RJ12 plug) to a PC over USB through a LOLIN S2 Mini or S3 Mini module. The module
also has Wi-Fi; no firmware in this repository uses it.

**State, 2026-12-20:** drawn and checked in KiCad, files for JLCPCB made, not built. The adapter
firmware for this board is not written; `src/TDV1200Probe` is a bench tool for finding out this keyboard's protocol
([TDV1200-KEYBOARD.md](../docs/TDV1200-KEYBOARD.md)).

**github.io:** the documents of the repository are published at
<https://retrocorelabs.github.io/TDV2USB/> by `.github/workflows/docs.yml` on every push to `master`
(MkDocs, set up in `docs-site/`). The interactive BOM is at
<https://retrocorelabs.github.io/TDV2USB/docs/hardware/tdv2usb-rev1-ibom.html>; the files for JLCPCB
(gerbers, BOM, placement) are listed in the
[manufacturing README](kicad/rev1/TDV2USB-manufacturing/README.md), and every file to download in
[FILES.md](../docs/FILES.md).

![TDV2USB rev 1, top](../docs/images/tdv2usb-pcb-top.png)
![TDV2USB rev 1, bottom](../docs/images/tdv2usb-pcb-bottom.png)
![TDV2USB rev 1, 3D, USB side](../docs/images/tdv2usb-pcb-3d.png)
![TDV2USB rev 1, 3D, RJ12 side](../docs/images/tdv2usb-pcb-3d-rj12.png)

| What | Where |
|---|---|
| KiCad 9 project | [kicad/rev1/TDV2USB.kicad_pro](kicad/rev1/TDV2USB.kicad_pro) |
| Schematic (PDF) | [kicad/rev1/TDV2USB-schematic.pdf](kicad/rev1/TDV2USB-schematic.pdf) |
| Board STEP (for the case) | [kicad/rev1/TDV2USB.step](kicad/rev1/TDV2USB.step) |
| Design rules report (KiCad 9, 2026-12-20) | [kicad/rev1/TDV2USB-drc.json](kicad/rev1/TDV2USB-drc.json) |
| JLCPCB files (gerbers, BOM, placement) | [kicad/rev1/TDV2USB-manufacturing](kicad/rev1/TDV2USB-manufacturing/README.md) |
| Cost of a batch of five (JLCPCB quote: 33.40 USD) | [docs/COST.md](../docs/COST.md) |
| The same files on one page, with the case files | [docs/FILES.md](../docs/FILES.md) |
| How the placement file is made and checked against JLCPCB's footprints | [docs/JLCPCB-PLACEMENT.md](../docs/JLCPCB-PLACEMENT.md), [kicad/tools/jlcpcb_placement_check.py](kicad/tools/jlcpcb_placement_check.py) |
| Interactive BOM (open in a browser) | [../docs/hardware/tdv2usb-rev1-ibom.html](../docs/hardware/tdv2usb-rev1-ibom.html) |
| 3D-printed case | [case/README.md](case/README.md) |
| Footprints drawn for this board | [kicad/rev1/TDV2USB.pretty](kicad/rev1/TDV2USB.pretty) |
| 3D models of the sockets and the module | [kicad/rev1/TDV2USB.3dshapes](kicad/rev1/TDV2USB.3dshapes): the RJ12 and USB-C are the LCSC/EasyEDA models of the exact parts (C3097716, C456012); the LOLIN S2 Mini is a simplified model drawn in FreeCAD (outline, headers, USB-C and chip positions from the footprint, not from a LOLIN drawing) |
| Datasheets used | `hardware/datasheets/` (LCSC copies; not in git, see below) |

## The circuit

![Schematic](../docs/images/tdv2usb-schematic.png)

| Block | Parts | What it does |
|---|---|---|
| Keyboard socket | J1 RJ12 6P6C (EVERCOM 5301-6P6C, C3097716), C1 22 uF + C2 100 nF | The keyboard's own plug, wired straight to the circuit. Contacts as measured on 2026-12-19 ([TDV1200-KEYBOARD.md](../docs/TDV1200-KEYBOARD.md)): 1 +5 V, 2 data to keyboard, 3 data from keyboard, 4 GND, 5 reset to keyboard, 6 case earth |
| Level shifters | Q1-Q3 BSS138, R1-R4 and R6 10k, R5 1.5k | One per signal: data to the keyboard, reset to the keyboard, data from the keyboard. 3.3 V on the module side, keyboard supply on the other. The same circuit as a 4-channel BSS138 breakout module, except R5: on the data-from-keyboard line it pulls the keyboard side **down** (1.5k to GND) instead of up, so the adapter can see whether a keyboard is plugged in (below) |
| Module | U1 LOLIN S2 Mini or S3 Mini (same pads as HDLCGW) | USB to the PC, Wi-Fi |
| External 5 V (optional) | J4 USB-C power-only (SHOU HAN TYPE-C 6P, C456012), R9/R10 5.1k on CC1/CC2, C3 22 uF + C4 100 nF | Any USB-C phone charger, for a keyboard that needs more current than the PC's port gives. The 5.1k resistors make a USB-C charger switch its 5 V on |
| Keyboard power mux | U2 TPS2116 (C3235557), R13 33k / R14 10k | Picks the keyboard's 5 V: J4 when a supply is in it (above about 4.3 V, set by R13/R14 on PR1), else the module's USB 5 V. See "Power" below |
| LEDs | D4 red + R11 1k, D3 green + R8 1k, D5 yellow + R12 330 | Left to right on the board and in the lid. **EXT** (red): a USB-C supply is in J4. **5V** (green): the module's USB has 5 V. **KBD** (yellow): driven by the firmware, on when the keyboard answers. A diode symbol in the silkscreen under each LED shows its direction: the bar is the cathode, on the right for all three |
| Case earth | JP1 solder jumper on the back, open | The keyboard's case earth floats, as it does inside the keyboard. Close JP1 only if the keyboard needs earth |

### Power

- **Both cables can be in at the same time.** The TPS2116 is an ideal-diode power mux: it switches
  between its inputs with no diode drop (37 mOhm) and blocks reverse current, so J4's supply never feeds
  back into the PC, and the PC's 5 V never feeds J4.
- **No 0.3-0.7 V diode loss.** From the 5 V input to J1 pin 1 there is the mux (37 mOhm) and about
  59 mOhm of copper: at 0.3 A keyboard current that is $0.3 \cdot (0.037 + 0.059) \approx 29$ mV, so a 5.00 V
  supply gives the keyboard about 4.97 V. Whatever the PC or charger delivers comes through almost
  unchanged; a weak PC port that sags under load is the reason for J4.
- **The ESP32 always runs from its own USB-C** (the module's port). J4 powers only the keyboard. To use
  the adapter on Wi-Fi without a PC, plug a USB charger into the module's port (and into J4 too if the
  keyboard needs more current).
- C1/C2 sit at the keyboard socket, on the mux output.

### Module pins

Pad letters as in HDLCGW (docs/S2-S3-Dual-Target-Brief.md there).

| Signal | Module pad | S2 Mini | S3 Mini |
|---|---|---|---|
| Data to keyboard | A6 | GPIO11 | GPIO11 |
| Data from keyboard | A5 | GPIO9 | GPIO13 |
| Reset to keyboard | A4 | GPIO7 | GPIO12 |
| KBD LED (D5), high = on | A3 | GPIO5 | GPIO4 |

TX and RX are the pads the probe program (src/TDV1200Probe) uses. **The KBD LED is on GPIO5 (S2) /
GPIO4 (S3), not on the module's own LED pin (GPIO15) that the probe program uses today**: the firmware
must change that pin. Reset polarity and pulse length are not known (see "Reset" in
[TDV1200-KEYBOARD.md](../docs/TDV1200-KEYBOARD.md)); the shifter passes either level, so the firmware
decides. While the module boots, the 10k pull-ups hold the two lines to the keyboard high.

### Keyboard plugged in or not

The keyboard drives its data line itself (74HC244 output, TDV1200-KEYBOARD.md), and an idle serial
line is high. R5 pulls that line low when nothing drives it, so:

| Keyboard | Data line at the module's RX pin |
|---|---|
| Plugged in and powered | High when idle, bytes when keys are pressed |
| Unplugged (or without power) | Held low: R5 1.5k against the 10k pull-up R6 gives $3.3 \cdot \frac{1.5}{10 + 1.5} \approx 0.43$ V, below the ESP32-S2/S3 input low limit of $0.25 \cdot 3.3 \approx 0.83$ V |

This is what the probe program already expects: RX low for 50 ms = keyboard gone, high for 200 ms =
keyboard back. The keyboard's idle line sources $\frac{5}{1.5\,k\Omega} \approx 3.3$ mA into R5, well within a
74HC244 output.

## Layout

- 36 x 54 mm, 3 mm rounded corners, four unplated 3.2 mm holes in the corners (for the
  case's printed pins, or M3 screws), GND planes on both sides.
- RJ12 mouth on the left edge; J4 and the module's USB-C both on the right edge, 22 mm apart, so both
  cables fit side by side.
- **Parts under the module:** U2, C1-C4, R9, R10, R13 and R14 sit under the module's right end, in the
  2.5 mm gap the header plastic leaves. The tallest is 1.25 mm (the 22 uF 0805 capacitors). This assumes
  the module's underside is flat (the LOLIN S2/S3 Mini have parts on the top only); check yours.
- Module antenna end: no copper on either layer under it (rule area "Antenna keep-out", 8 x 33 mm,
  both layers, no tracks, vias or pour; checked 2026-12-26: no copper inside). See "Antenna" below.
- **Nothing but ground on the top layer under the J4 shell.** The USB-C socket's metal shell sits on
  the board, so the +5V LED feed and CC1 run on the back layer there, and the signal pads start
  0.35 mm behind the shell's rear edge.

### Antenna

Checked 2026-12-26. No firmware in this repository uses Wi-Fi, so rev 1 is ordered as it is.

- **Which end.** The LOLIN S2 Mini and S3 Mini both have a PCB trace antenna on the short end
  opposite their USB-C, between the module's two mounting holes, next to the EN pin (A1). Same size
  (34.3 x 25.4 mm), same end on both modules ([S2 Mini](https://www.wemos.cc/en/latest/s2/s2_mini.html),
  [S3 Mini](https://www.wemos.cc/en/latest/s3/s3_mini.html)). On this board the module's USB-C is at the
  right edge, so the antenna is at the left end of U1, over the keep-out.
- **Size.** The keep-out runs from the board edge to 6.5 mm in under the module, across its full width.
  The S3 Mini's antenna reaches about 4-4.5 mm in from the module's end (scaled from the WEMOS photo,
  not from a drawing), so about 2 mm to spare.
- **Against Espressif's guideline** ([ESP32-S2 PCB layout](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32s2/pcb-layout-design.html)):
  not met. Espressif wants the antenna outside the base board, or the board cut away under it, and
  15 mm free of copper, tracks and parts all round. Here the antenna sits over the board (FR-4 under
  it, the module 2.5 mm above), with only 1.5 mm of board past the module's end. The RJ12 J1 starts
  0.3 mm from the module's side near the antenna end. The corner hole H1 (unplated, but it takes a
  printed pin or an M3 screw) is about 8 mm away.

## Checks done

- KiCad 9 ERC: 0 errors, 0 warnings. DRC: 0 errors, 0 warnings, 0 unconnected, schematic and board agree
  (run again on 2026-12-20, after the LED direction marks were added to the silkscreen).
- The placement file for JLCPCB was checked against JLCPCB's own footprint for each part number, and
  corrected where KiCad's export put a part off its pads: [JLCPCB-PLACEMENT.md](../docs/JLCPCB-PLACEMENT.md).
- Against JLCPCB's published minimums (jlcpcb.com/capabilities/pcb-capabilities, read 2026-12-19):
  narrowest track 0.25 mm (min 0.10), smallest gap 0.20 mm (min 0.10), vias 0.3/0.6 mm (min 0.15/0.25),
  via hole to hole 0.50 mm (min 0.2), copper to edge 0.5 mm (min 0.2).
- Supply tracks 0.3 mm (0.25 mm at U2's pins). Drop from mux to J1 about 59 mOhm, see "Power".
- **J1 pinout:** the footprint's pad n is contact n of the EVERCOM 5301 (checked against its drawing:
  pads 1, 3, 5 in the row away from the opening, pad 1 on the left). The 90-degree socket from
  AliExpress that was beeped on the bench has its rows the other way round (pads 1/2, 3/4 and 5/6
  swapped), so **only the EVERCOM part (or one with the same drawing) fits this board as wired.**
- Level shifters: a 10k pull-up against roughly 100 pF of cable and inputs gives a rise time near 1 us;
  one bit at 2400 baud is 417 us.
- LED currents: green $\frac{5 - 2.8}{1\,k\Omega} \approx 2.2$ mA, red $\frac{5 - 2.0}{1\,k\Omega} = 3$ mA, yellow from
  the 3.3 V GPIO $\frac{3.3 - 2.1}{330\,\Omega} \approx 3.6$ mA (forward voltages from the LCSC listings).

## Not verified - check these before soldering

1. **The keyboard's current.** Not measured. The TPS2116 carries up to 2.5 A and a PC port gives 500 mA,
   shared with the module. If the keyboard misbehaves on the PC's power, plug a charger into J4.
2. **The parts in JLCPCB's placement preview.** In the first upload both sockets, the three
   transistors and U2 sat turned and off their pads, because JLCPCB places its own footprint for each
   part number. The placement file is corrected and passes the check in
   [JLCPCB-PLACEMENT.md](../docs/JLCPCB-PLACEMENT.md), but JLCPCB's preview has the last word: look at
   every part with a pin 1 or a polarity before paying. The J4 footprint itself was re-checked against
   the SHOU HAN drawing and the part's 3D model: the signal pads span 5.95-7.15 mm from the board edge
   (drawing: 5.95-6.95, the leads 5.87-6.70), and the pad names follow the drawing.
3. **The S2/S3 Mini VBUS path.** Whether the module has a diode between its USB-C and its VBUS pad (which
   would lower the keyboard's 5 V when it runs from the PC) was not checked. Measure 5 V at J1 pin 1
   before plugging in the keyboard.
4. **The module's underside** is clear of the parts below it (see "Layout").
5. **Reset polarity and length**, and the baud rate (2400 is read from the terminal ROM, not measured):
   see the measuring steps in [TDV1200-KEYBOARD.md](../docs/TDV1200-KEYBOARD.md).

## For rev 2

Only needed if the firmware will use Wi-Fi.

1. **Antenna over the edge.** Move U1 (or make the board shorter at that end) so the module's antenna
   end, at least the first 6.5 mm, hangs past the board edge. Second choice: cut the board away under
   the antenna (routed slot), not only a copper keep-out.
2. **Keep metal away from the antenna end.** Move J1 (RJ12) away from the module's antenna corner, and
   never put a metal screw in H1, aiming at Espressif's 15 mm where the 36 mm width allows.
3. **Case.** Keep the printed case free of metal (inserts, screws) near the antenna end, and check that
   the case wall in front of the antenna stays plastic only.
4. **Measure first.** Before changing the board, measure Wi-Fi signal strength (RSSI) with rev 1 in its
   case next to the module loose on a bench; change the layout only if rev 1 is clearly worse.

## Assembly

All parts can be hand-soldered: 0805 passives, SOT-23 transistors, a SOT-583 mux (0.5 mm pitch, the
hardest part), the RJ12 socket and the USB-C socket. Solder the parts under the module before the module.
JLCPCB can place everything except the module U1 (no LCSC number: buy the LOLIN S2 Mini or S3 Mini and
solder it yourself).

By hand, each LED goes with its cathode at the bar of the diode symbol printed under it (the right-hand
pad); which end of the part is the cathode is in the LED's data sheet.

Solder the module on its male pin headers. The case leaves 7 mm under the board, so the long ends of the
pins may come through the board. In the case the board is held by printed pins, no screws:
[case/README.md](case/README.md).

Before the keyboard goes in: USB in the module, the green 5V LED lights; measure about 5 V between
J1 pins 1 and 4, and 3.3 V on the module's 3V3 pin. A charger in J4 lights the red EXT LED and J1 pin 1
switches to it. The yellow KBD LED is the firmware's: it lights once the keyboard has answered.

## Datasheets

The LCSC data sheets read for this board are kept locally in `hardware/datasheets/` (named by LCSC
number: C3097716 RJ12, C456012 USB-C, C3235557 TPS2116). They belong to their makers and are not
committed; the LCSC numbers fetch them again.
