# TDV2USB hardware

**For the TDV 2200 S keyboard only.** Ronny's keyboard is a TDV 1200: see
[TDV1200-KEYBOARD.md](TDV1200-KEYBOARD.md).

**No board has been drawn for the circuit on this page.** The board that exists (rev 1,
[hardware/README.md](../hardware/README.md)) is for the TDV 1200 keyboard and has another circuit:
level shifters, no RS-422 chip.

Every fact names its source. **NOT VALIDATED** means nobody has checked it on the real keyboard.

## Sources

| Name | What |
|---|---|
| DESIGN | RetroCore repository, `Nuget/_shared/docs/tdv4580-keyboard-usb-adapter.md`: the earlier study for this adapter (ROM disassembly, 1980 hardware manual) |
| MAMMUX | https://github.com/Mammux/tdv2200kbd, `docs/hardware.md`, read 2026-12-13: a 4580 board from 1987, traced by its owner. The repository has no licence: read it for facts, do not copy code |
| MAX | MAX3483-MAX3491 datasheet, copy in the HDLCGW repository, `docs/MAX3483-MAX3491.pdf` |
| HDLCGW | HDLCGW repository, `docs/S2-S3-Dual-Target-Brief.md`, and the parts list of its board |

## The keyboard's signals

| Signal | Direction | What |
|---|---|---|
| +5 V | to keyboard | the only supply, 4.75 to 5.25 V (MAMMUX) |
| GND | - | |
| TRANS+ / TRANS- | from keyboard | wire pair, 2400 baud, 8 data bits, no parity, 1 stop bit |
| REC+ / REC- | to keyboard | wire pair, 600 baud, 8 data bits, no parity |

- The pairs are RS-422: the two wires of a pair always swing opposite ways. Inside the keyboard
  an AM26LS31 sends and an AM26LS32 receives (MAMMUX).
- It is not RS-232. RS-232 voltages can damage the keyboard (MAMMUX).
- No reset, bell or click wire. Those are bytes on the serial line (DESIGN).
- The two directions run at different speeds, so the firmware uses two UARTs.

## The connector

**The order of the signals on the RJ plug is NOT KNOWN.** No source found on 2026-12-13 describes a
4580 with an RJ plug. The published 4580 cable ends in a 9-pin D plug:

![TDV 2200 keyboard connector J2, redrawn](images/tdv2200-keyboard-connector.svg)

The whole keyboard: [Tandberg's schematic, part no. 391170, October 1980](reference/tandberg-tdv2200-keyboard-schematic-391170.pdf).
The drawing belongs to Tandberg Data. It is here for reference, and the MIT licence does not cover it.

| 9-pin D | Inside the keyboard (J2) | Signal | Wire | Chip pin in the keyboard |
|---|---|---|---|---|
| 3 | 1 | +5 V | red | AM26LS31 pin 16 |
| 7 | 2 | REC+ | blue | AM26LS32 pin 2 |
| 2 | 3 | REC- | white | AM26LS32 pin 1 |
| 9 | 4 | TRANS+ | brown | AM26LS31 pin 2 |
| 4 | 5 | TRANS- | yellow | AM26LS31 pin 3 |
| 6 | 6 | GND | black | AM26LS31 pin 8 |

(MAMMUX; the same table was measured by another owner in 2013.) Tandberg's own TDV 2200 Hardware
Manual, publication 392894, gives the same signals on both ends: printed page 22, section 4.1 (9-pin
plug) and page 25, section 5.1 (inside the keyboard). Both pages were checked in the scan on
2026-12-14. That manual is from 1980 and has no RJ plug.

GUESS, NOT VALIDATED: the RJ contacts may follow the J2 order, 1 to 6 or reversed. Reversed puts
+5 V on GND, so this must be measured. Use [MEASURE-FIRST.md](MEASURE-FIRST.md).

**A TDV 1200 keyboard must not be plugged into this circuit.** The photos of one (Tandberg order
no. 967043) show a 6-contact RJ socket, and next to it an ordinary logic chip, CD74HC244, but no
RS-422 chip. On Ronny's TDV 1200 keyboard (board 967003) the six contacts were measured on
2026-12-19: one 5 V logic wire in each direction and a reset wire, no pairs. See
[TDV1200-KEYBOARD.md](TDV1200-KEYBOARD.md). No manual found describes that socket; the two TDV 1200
user guides only say to connect the cable.

**So a keyboard with an RJ12 plug may be a TDV 1200 type.** Read the label underneath before
anything else: step 1 in [MEASURE-FIRST.md](MEASURE-FIRST.md).

## The circuit

```
PC --USB--> S2/S3 Mini --3.3 V--> MAX3490E --two wire pairs--> RJ socket --> keyboard
                |                                                  ^
                +-- USB 5 V ---------- power part ------ +5 V -----+
```

### Line chip: one MAX3490E

| Chip pin | Name | Goes to |
|---|---|---|
| 1 | VCC | 3.3 V, with 100 nF to GND |
| 2 | RO | module RX pad |
| 3 | DI | module TX pad |
| 4 | GND | GND |
| 5 | Y (+ out) | REC+ |
| 6 | Z (- out) | REC- |
| 7 | B (- in) | TRANS- |
| 8 | A (+ in) | TRANS+ |

Limits read in MAX, which answer the open questions in DESIGN:

- The receiver works with common-mode voltages from -7 V to +12 V, so 0 to 5 V signals are fine.
- The driver gives at least 2.0 V between the wires into 100 ohm. DESIGN says the AM26LS32 needs
  about 0.2 V; that figure was not checked in the AM26LS32 datasheet.
- DI needs 2.0 V for a high level, so 3.3 V logic drives it directly.
- The copy read is for the MAX3490, not the E version with stronger static protection.

### Module pads, same board for S2 and S3

| Signal | Module header | S2 Mini | S3 Mini |
|---|---|---|---|
| TX (to keyboard) | J2.6 | GPIO11 | GPIO11 |
| RX (from keyboard) | J2.5 | GPIO9 | GPIO13 |
| 3.3 V | J2.8 | 3V3 | 3V3 |
| GND | J4.7, J3.7 | GND | GND |
| USB 5 V | J3.8 | VBUS | VBUS |

These are the data pads HDLCGW uses, and its pad table was checked against the makers' drawings.

### Power: the main risk

- Below about 4.65 V the keyboard stays in reset and beeps all the time (MAMMUX).
- With a 500 mA polyfuse MAMMUX measured 4.25 V at the keyboard: it did not start. With a plain
  wire it got 4.93 V. MAMMUX concludes that the keyboard draws close to 500 mA; it was not measured.
- A PC's USB 2.0 port is specified for 500 mA, and the ESP32 needs some of that.

So: no polyfuse in the 5 V path, and the current must be measured before the power part is chosen.
If keyboard plus module is above 500 mA, the board needs a second 5 V input. Not checked: how much
current the Mini modules can pass from USB to their VBUS pad.

## Breadboard: the HDLCGW one can be used

Only for a keyboard with RS-422 chips (4580). The HDLCGW breadboard already has its data line on the
same S2 Mini pins as this project: GPIO11 out, GPIO9 in. Leave its clock half unconnected.

| Keyboard signal | MAX3490E (3.3 V) | or two MAX485 modules (5 V) |
|---|---|---|
| REC+ | pin 5 (Y) | sending module, A |
| REC- | pin 6 (Z) | sending module, B |
| TRANS+ | pin 8 (A) | listening module, A |
| TRANS- | pin 7 (B) | listening module, B |

- The MAX3490E is the better choice: the real board uses it and it needs no level shifter.
- MAX485 modules need DE and /RE at 5 V on the sending one and at GND on the listening one. They work
  at 5 V, so the two logic wires must go through the level shifter (TXS0108E). A 5 V signal straight
  into the ESP32 can destroy it. That A is the plus wire on these modules is an assumption.
- The keyboard needs its own +5 V and GND wires. HDLCGW has no 5 V on its line plug.
- Nothing here has been tried yet.

## Parts already used on the HDLCGW board (made for JLCPCB)

| Part | LCSC number |
|---|---|
| MAX3490EESA, SOIC-8 | C23404 |
| 100 nF, 0603 | C14663 |
| 1 uF, 0603 | C1592 |
| ME6211C33M5G-N, 3.3 V regulator | C82942 |

For the breadboard: loose 6P6C sockets with six wires (type 623K), bought by Ronny. They have no
pins for a board.

Stock and price not checked. The RJ socket for this circuit is not chosen: it must fit the real
plug. KiCad 9 has footprints for two 6-contact sockets, `RJ12_Amphenol_54601-x06_Horizontal` and
`RJ25_Wayconn_MJEA-660X1_Horizontal`. The rev 1 board for the TDV 1200 uses an EVERCOM 5301-6P6C
(LCSC C3097716) on a footprint drawn for it; whether the TDV 2200 S plug is the same is not known.

Firmware: see [FIRMWARE.md](FIRMWARE.md).
