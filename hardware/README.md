# TDV2USB hardware, rev 1

A small two-layer board (45 x 74 mm) that connects a **Tandberg TDV 1200 keyboard** (board 967003
"Tiny Keyboard", RJ12 plug) to a PC over USB, or to the network over Wi-Fi, through a LOLIN S2 Mini or
S3 Mini module.

![TDV2USB rev 1, top](../docs/images/tdv2usb-pcb-top.png)

| What | Where |
|---|---|
| KiCad 9 project | [kicad/rev1/TDV2USB.kicad_pro](kicad/rev1/TDV2USB.kicad_pro) |
| Schematic (PDF) | [kicad/rev1/TDV2USB-schematic.pdf](kicad/rev1/TDV2USB-schematic.pdf) |
| Board STEP (for the case) | [kicad/rev1/TDV2USB.step](kicad/rev1/TDV2USB.step) |
| JLCPCB files (gerbers, BOM, placement) | [kicad/rev1/TDV2USB-manufacturing](kicad/rev1/TDV2USB-manufacturing/README.md) |
| Interactive BOM (open in a browser) | [../docs/hardware/tdv2usb-rev1-ibom.html](../docs/hardware/tdv2usb-rev1-ibom.html) |
| 3D-printed case | [case/README.md](case/README.md) |
| Footprints drawn for this board | [kicad/rev1/TDV2USB.pretty](kicad/rev1/TDV2USB.pretty) |
| Datasheets used | `hardware/datasheets/` (LCSC copies; not in git, see below) |

## The circuit

![Schematic](../docs/images/tdv2usb-schematic.png)

| Block | Parts | What it does |
|---|---|---|
| Keyboard socket | J1 RJ12 6P6C (EVERCOM 5301-6P6C, C3097716), C1 22 uF + C2 100 nF | The keyboard's own plug. Contacts as measured on 2026-12-19 ([TDV1200-KEYBOARD.md](../docs/TDV1200-KEYBOARD.md)): 1 +5 V, 2 data to keyboard, 3 data from keyboard, 4 GND, 5 reset to keyboard, 6 case earth |
| Jumper field | J2 2x6 pin header | Joins each RJ12 contact to the circuit: jumpers 1-2, 3-4 ... 11-12 when the order is right. If a socket or cable turns out reversed, dupont wires across J2 fix it without a new board. Pull the 1-2 jumper and put a meter across it to measure the keyboard's current |
| Level shifters | Q1-Q3 BSS138, R1-R4 and R6 10k, R5 1.5k | One per signal: data to the keyboard, reset to the keyboard, data from the keyboard. 3.3 V on the module side, keyboard supply on the other. The same circuit as a 4-channel BSS138 breakout module, except R5: on the data-from-keyboard line it pulls the keyboard side **down** (1.5k to GND) instead of up, so the adapter can see whether a keyboard is plugged in (below) |
| Module | U1 LOLIN S2 Mini or S3 Mini (same pads as HDLCGW) | USB to the PC, Wi-Fi |
| External 5 V (optional) | J4 USB-C power-only (SHOU HAN TYPE-C 6P, C456012), R9/R10 5.1k on CC1/CC2, C3 22 uF + C4 100 nF | Any USB-C phone charger. The 5.1k resistors make a USB-C charger switch its 5 V on |
| Keyboard power select | J3 1x3 header | Jumper 1-2: keyboard powered from the module's USB. Jumper 2-3: keyboard powered from J4 |
| Stand-alone power | D2 SS34 | Feeds J4's 5 V into the module's VBUS when no USB cable is in, so the adapter can run on Wi-Fi alone. With both cables in, D2 keeps J4's supply out of the PC (EXT 5 V minus about 0.3 V is below the PC's VBUS) |
| LEDs | D4 red + R11 1k, D3 green + R8 1k, D5 yellow + R12 330 | Left to right on the board and in the lid. **EXT** (red): a USB-C supply is in J4. **5V** (green): the module has 5 V, from its own USB or from J4 through D2. **KBD** (yellow): driven by the firmware, on when the keyboard answers |
| Case earth | JP1 solder jumper, open | The keyboard's case earth floats, as it does inside the keyboard. Close JP1 only if the keyboard needs earth |

### Module pins

| Signal | Module pad | S2 Mini | S3 Mini |
|---|---|---|---|
| Data to keyboard | J2.6 | GPIO11 | GPIO11 |
| Data from keyboard | J2.5 | GPIO9 | GPIO13 |
| Reset to keyboard | J2.4 | GPIO7 | GPIO12 |
| KBD LED (D5), high = on | J2.3 | GPIO5 | GPIO4 |

TX and RX are the pads the firmware already uses. **The reset and KBD LED pins are new: the firmware
does not drive them yet.** Its polarity and pulse length are not known (see "Reset" in
[TDV1200-KEYBOARD.md](../docs/TDV1200-KEYBOARD.md)); the shifter passes either level, so the firmware
decides. While the module boots, the 10k pull-ups hold the two lines to the keyboard high; the line
from the keyboard is high only while a powered keyboard drives it.

### Keyboard plugged in or not

The keyboard drives its data line itself (74HC244 output, TDV1200-KEYBOARD.md), and an idle serial
line is high. R5 pulls that line low when nothing drives it, so:

| Keyboard | Data line at the module's RX pin |
|---|---|
| Plugged in and powered | High when idle, bytes when keys are pressed |
| Unplugged (or without power) | Held low: R5 1.5k against the 10k pull-up R6 gives $3.3 \cdot \frac{1.5}{10 + 1.5} \approx 0.43$ V, below the ESP32-S2/S3 input low limit of $0.25 \cdot 3.3 \approx 0.83$ V |

Firmware plan (not written yet):

- RX low for longer than one byte ($\frac{10}{2400} \approx 4.2$ ms at 2400 baud) is a UART *break*:
  treat it as "keyboard unplugged", turn the KBD LED off and forget the keyboard's state.
- RX high again: a keyboard was plugged in. It gets its power from the adapter, so it starts from its own
  power-on reset. Wait a moment, send the reset/test byte 01h and run the terminal's power-up test
  (TDV1200-KEYBOARD.md: 01h, 11h, 10h). When it passes, turn the KBD LED on.
- Blink the KBD LED while the test runs or fails, so a dead keyboard and a missing one look different.
- The keyboard's idle line now sources $\frac{5}{1.5\,k\Omega} \approx 3.3$ mA into R5, well within a
  74HC244 output.

## Checks done

- KiCad 9 ERC: 0 errors, 0 warnings. DRC: 0 errors, 0 warnings, 0 unconnected, schematic and board agree.
- Against JLCPCB's published minimums (jlcpcb.com/capabilities, read 2026-12-19): narrowest track 0.25 mm
  (min 0.10), smallest gap 0.205 mm (min 0.10), vias 0.3/0.6 mm (min 0.15/0.25), via hole to hole
  0.41 mm (min 0.2), copper to edge 0.5 mm (min 0.2), plated slots 0.6 mm (min 0.5), silkscreen text
  1.0 mm high with 0.15 mm stroke (their minimum).
- Supply tracks 0.5-0.6 mm. Worst drop on +5V at 0.4 A is about 24 mV (0.06 ohm of copper).
- Level shifters: a 10k pull-up against roughly 100 pF of cable and inputs gives a rise time near 1 us;
  one bit at 2400 baud is 417 us.
- Module antenna end: no copper on either layer under it (keep-out zone).
- LED currents: green $\frac{5 - 2.8}{1\,k\Omega} \approx 2.2$ mA, red $\frac{5 - 2.0}{1\,k\Omega} = 3$ mA, yellow from
  the 3.3 V GPIO $\frac{3.3 - 2.1}{330\,\Omega} \approx 3.6$ mA (forward voltages from the LCSC listings: green
  2.6-3.1 V, red 1.6-2.6 V, yellow 1.8-2.4 V).

## Not verified - check these before soldering

1. **Which J1 pad is which contact.** The RJ12 footprint uses the standard 6P6C layout (1.27 mm pitch,
   rows 2.54 mm apart, pegs 10.16 mm apart), the same as the EVERCOM 5301 and Kinghelm KH-9801
   drawings. Whether pad 1 meets the contact that carries +5 V in *your* socket and cable has not been
   proven. Print the board 1:1, lay the socket on it, and beep it before soldering. J2 is there so a
   reversed order is fixed with wires, not a new board.
2. **J4 USB-C signal pads.** The SHOU HAN drawing gives a 0.45 mm offset between the pad row and the rear
   shell legs whose direction could not be read for certain. The signal pads are drawn 1.4 mm long so
   they cover the leads either way. Check the part in JLCPCB's placement preview.
3. **The keyboard's current.** Not measured. The D8751H alone is specified up to about 250 mA (Intel
   data sheet, from memory). A PC's USB port gives 500 mA, shared with the module. If the keyboard
   misbehaves on USB power, move J3 to 2-3 and use a USB-C charger on J4.
4. **The S2/S3 Mini VBUS path.** Whether the module has a diode between its USB-C and its VBUS pad (which
   would lower the keyboard's 5 V) was not checked. Measure 5 V at J2 pin 2 before plugging in the keyboard.
5. **Reset polarity and length**, and the data line's idle level: see the measuring steps in
   [TDV1200-KEYBOARD.md](../docs/TDV1200-KEYBOARD.md).

## Assembly

All parts can be hand-soldered: 0805 passives, SOT-23 transistors, an SMA diode, through-hole headers and
sockets. The USB-C socket (J4) is the fiddliest part: its six pads are 1 mm apart. JLCPCB can place
everything except the module U1 (no LCSC number: buy the LOLIN S2 Mini or S3 Mini and solder it yourself).

Solder the module on its male pin headers. The case leaves 7 mm under the board, so the long ends of the
pins may come through the board.

Before the keyboard goes in: USB in, the green 5V LED lights; measure about 5 V between J2 pins 2 and 8
with J3 on 1-2, and 3.3 V on the module's 3V3 pin. A charger in J4 lights the red EXT LED. The yellow
KBD LED is the firmware's: it lights once the keyboard has answered.

## Datasheets

The LCSC data sheets read for this board are kept locally in `hardware/datasheets/` (named by LCSC
number: C3097716 RJ12, C2683355 RJ12 alternative, C456012 USB-C, C347478 AO3407A, C2071056 AP63205,
C111567 DC jack). They belong to their makers and are not committed; the LCSC numbers fetch them again.
The AO3407A, AP63205 and DC jack were part of a barrel-jack supply that was dropped for the USB-C input.
