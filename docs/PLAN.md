# Plan

State on 2026-12-20. Nothing has been connected to a real keyboard yet.

**Next:** the bench test of the TDV 1200 keyboard with the probe program (step 1), and ordering the
rev 1 board, whose files are ready (step 2). Neither waits for the other.

## Left to do

1. Bench test: S2 Mini with `src/TDV1200Probe`, a level shifter and the real keyboard, wired as in the
   head of `src/TDV1200Probe/TDV1200Probe.ino`. Find the reset level and pulse length, confirm 2400
   baud, run the terminal's power-up test, write down key codes and what the bytes to the keyboard do.
   Measure the keyboard's current. Background: [TDV1200-KEYBOARD.md](TDV1200-KEYBOARD.md).
2. Order a small first batch of the rev 1 board: [hardware/README.md](../hardware/README.md). Look at
   every polarised part in JLCPCB's placement preview before paying. On the board, test +5 V and GND
   on the socket before a keyboard is plugged in, and go through "Not verified" in that file.
3. Print the case, base first, and try the board in it: [hardware/case/README.md](../hardware/case/README.md).
4. Firmware and key map for the TDV 1200, from what step 1 finds. The KBD LED is on another pin on the
   board than in the probe program (see "Module pins" in the hardware README). The first firmware in
   this repository was written for the TDV 2200 S keyboard, which TDV2USB is not for, and was removed
   with its key map test and documents. Its USB side may be worth reading again: a USB keyboard and a
   USB serial port at once, found by USB name, special keys silent until a program switches them on.
   It is in the git history, last in commit f08a78b (`src/TDV2USB`, `docs/FIRMWARE.md`).
5. Firmware on the real board: the PC sees the keyboard and the serial port by their USB names.
6. RetroTerm and ndterm find the adapter by its port name and switch the special keys on.
7. Own USB product number: [USB-NUMBER.md](USB-NUMBER.md).

## Done

| What | When | Where |
|---|---|---|
| The six contacts of the TDV 1200 keyboard's RJ12 socket beeped out | 2026-12-19 | [TDV1200-KEYBOARD.md](TDV1200-KEYBOARD.md#measured-pinout-of-the-rj12-socket) |
| RJ12 socket chosen as a real part with an LCSC number (EVERCOM 5301-6P6C, C3097716); footprint checked against its drawing, not yet tried with the plug | 2026-12-19 | [hardware/README.md](../hardware/README.md) |
| KiCad 9 schematic for the TDV 1200, electrical check clean | 2026-12-19 | [hardware/README.md](../hardware/README.md) |
| Board layout, 36 x 54 mm, no copper under the antenna, design check clean | 2026-12-19 | [hardware/README.md](../hardware/README.md) |
| JLCPCB files: gerber and drill zip, parts list, placement list, the placement checked against JLCPCB's footprints | 2026-12-19, gerbers again 2026-12-20 | [TDV2USB-manufacturing](../hardware/kicad/rev1/TDV2USB-manufacturing/README.md) |
| 3D-printed case drawn, screwless: the board is held by printed pins (screw version dropped 2026-12-22) | 2026-12-19 | [hardware/case/README.md](../hardware/case/README.md) |
| Probe program for the TDV 1200 keyboard | 2026-12-19 | `src/TDV1200Probe` |
| Cost of a batch of five boards estimated; JLCPCB quote 33.40 USD (2026-12-26) | 2026-12-20 | [COST.md](COST.md) |
| Photos of the keyboard and its board in the repository, documentation site published | 2026-12-20 | [TDV1200-KEYBOARD.md](TDV1200-KEYBOARD.md), [FILES.md](FILES.md), https://retrocorelabs.github.io/TDV2USB/ |
