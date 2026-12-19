# TDV2USB rev 1 - files for JLCPCB

Made with KiCad 9.0 from `TDV2USB.kicad_pcb` after KiCad filled the zones and its design rules check
reported 0 errors, 0 warnings and 0 unconnected items (`design-rules-check.json`).

| File | Upload where |
|---|---|
| `TDV2USB-gerbers.zip` | "Add gerber file" |
| `bom-jlcpcb.csv` | Assembly: BOM |
| `positions.csv` | Assembly: CPL (pick and place) |

## Order settings

- 2 layers, 45 x 74 mm, FR-4, **1.6 mm**, 1 oz copper. Any solder-mask colour. HASL or ENIG.
- Assembly: top side only.
- **U1 (LOLIN S2/S3 Mini) has no LCSC number**: leave it unselected; you solder it yourself.
- J1-J3 are through-hole and J4 has through-hole shell legs: JLCPCB charges extra for hand-soldered
  through-hole parts. Leaving them out and soldering them yourself is cheaper.
- JP1 and the mounting holes are not in the BOM on purpose.

## Check in JLCPCB's placement preview before paying

The placement file is KiCad's own export in JLCPCB's columns; no rotation corrections are applied.

| Part | Look for |
|---|---|
| Q1, Q2, Q3 (BSS138, SOT-23) | The single pin (drain) toward the RJ12 side, the two pins toward the module side, as on the silkscreen |
| D2 (SS34, SMA) | Cathode band (pad 1, +5V) toward the bottom edge of the board, away from the module |
| D4 red, D3 green, D5 yellow (LEDs, 0805) | All three the same way: cathode (pad 1, GND) on the right, toward J3; anode on the left, under its resistor (R11, R8, R12) |
| J4 (USB-C) | Mouth at the board's left edge. The footprint's origin is at the board edge, 4.5 mm from the pad centre, so check it sits on its pads |
| J1, J2, J3 | Through-hole: orientation from the silkscreen outline |

Parts and stock were checked in JLCPCB's catalogue on 2026-12-19; confirm stock on each LCSC listing
when ordering.
