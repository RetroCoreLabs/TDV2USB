# TDV2USB rev 1 - files for JLCPCB

Made with KiCad 9.0 from `TDV2USB.kicad_pcb`. The zones were filled in KiCad and its design rules check
reported 0 errors, 0 warnings, 0 unconnected items and no schematic/board differences
(`design-rules-check.json`).

The gerbers were made again on 2026-12-20, after a diode symbol was added to the top silkscreen under
each LED. Only the top silkscreen layer differs from the files of 2026-12-19; the BOM and the placement
file are the same. Upload the zip that is here now.

| File | Upload where |
|---|---|
| `TDV2USB-gerbers.zip` | "Add gerber file" (copper, mask, paste, silkscreen, outline and Excellon drill in mm) |
| `bom-jlcpcb.csv` | Assembly: BOM |
| `positions.csv` | Assembly: CPL (pick and place) |
| `bom.csv` | Not uploaded: the same parts with manufacturer and manufacturer's part number, for reference |

## Order settings

- 2 layers, **36 x 54 mm**, FR-4, 1.6 mm, 1 oz copper. Any solder-mask colour. HASL or ENIG.
- Assembly: top side only. Economic PCBA is enough.
- **U1 (LOLIN S2/S3 Mini) has no LCSC number**: leave it unselected; you solder it yourself.
- **U2 TPS2116 (C3235557) is an extended part** (one extended-part fee). Check the flags JLCPCB shows
  for the rest: the parts-list copy used for the cost estimate on 2026-12-20 marks Q1-Q3 (C40912), J1
  and J4 as extended too, which makes four fees, not one. JLCPCB's quote on 2026-12-26: PCB 4.00 + PCBA 29.40 = 33.40 USD for five, purple
  ([docs/COST.md](../../../../docs/COST.md)).
- J1 (RJ12) is through-hole and J4 (USB-C) has through-hole shell legs: JLCPCB charges extra for
  through-hole parts. Leaving them out and soldering them yourself is cheaper.
- JP1 (solder jumper) and the mounting holes are not in the BOM on purpose.

## Check in JLCPCB's placement preview before paying

The placement file is KiCad's export in JLCPCB's columns, with these parts corrected so that they sit
as JLCPCB's own footprint for each part number is drawn (its EasyEDA library footprint, laid on the
board's pads and holes; every pad lands within 0.3 mm):

| Part | Correction to KiCad's row |
|---|---|
| J1 (RJ12, C3097716) | +90 degrees |
| J4 (USB-C, C456012) | +180 degrees, and placed by the middle of its pads (140.5) instead of the board-edge origin (145.0) |
| Q1, Q2, Q3 (BSS138, C40912) | +180 degrees |
| U2 (TPS2116, C3235557) | +270 degrees |

Without them JLCPCB's preview shows both connectors, the transistors and U2 turned off their pads.
The resistors, capacitors and LEDs need no correction. Still check every part below in the preview.

How these were found, and the check to run before this file is changed or handed over again:
[docs/JLCPCB-PLACEMENT.md](../../../../docs/JLCPCB-PLACEMENT.md).

| Part | Look for |
|---|---|
| U2 (TPS2116, SOT-583-8) | Pin 1 dot on the silkscreen dot, at the corner toward the board's top-left of the part |
| Q1, Q2, Q3 (BSS138, SOT-23) | Single pin (drain) and the two-pin side as the silkscreen outline shows; all three the same way |
| D4 red, D3 green, D5 yellow (LEDs, 0805) | All three the same way: cathode (pad 1, GND) on the right, anode on the left toward its resistor (R11, R8, R12). The silkscreen has a diode symbol under each LED: the part's cathode mark must be at the symbol's bar |
| J4 (USB-C) | Mouth at the board's right edge. The footprint's origin is at the board edge, 4.5 mm from the pad centre, so check it sits on its pads |
| J1 (RJ12) | Through-hole: placed by the middle of its pads; mouth at the board's left edge |

Parts and stock were checked in JLCPCB's catalogue on 2026-12-19; confirm stock on each LCSC listing
when ordering.
