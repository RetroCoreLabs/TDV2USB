# Placement files for JLCPCB assembly

Read this before making, changing or handing over a placement (CPL, pick-and-place) file for JLCPCB.
It is written for an assistant or a person who was not there the first time.

## What went wrong on 2026-12-19

The first placement file for TDV2USB rev 1 was KiCad's export with the column names changed. KiCad's
design rules check was clean, the gerbers were right, and the file was handed over as ready. In
JLCPCB's preview both connectors, the three transistors and U2 sat turned and off their pads. The
resistors, capacitors and LEDs were fine, which is why the fault was not obvious from the numbers.

The cause: **JLCPCB does not place KiCad's footprint. It places its own footprint for the part number.**

## How JLCPCB reads a row

`Designator, Mid X, Mid Y, Layer, Rotation`

- `Mid X`, `Mid Y`: where the **origin of JLCPCB's footprint** for that part number goes, in mm, in the
  gerbers' coordinates. KiCad's gerbers and its position export both have Y negative (KiCad's Y runs
  down the page). Keep both as KiCad writes them; do not flip a sign in one and not the other.
- `Rotation`: degrees counter-clockwise, seen from above, **from the way JLCPCB drew its footprint**.
  Rotation 0 is JLCPCB's drawing, not KiCad's.
- `Layer`: `Top` or `Bottom`.

KiCad's export differs from that in two ways, part by part:

1. **Rotation zero.** KiCad's footprint and JLCPCB's footprint for the same package are often drawn
   a quarter or half turn apart. There is no rule: it depends on the footprint and on the part number.
2. **Origin.** KiCad gives the footprint's origin. For a connector that is often pin 1 or the board
   edge. JLCPCB's origin is normally the middle of the pads.

Two-pad parts in a symmetric package (0603, 0805) are the same at 0 and 180 degrees as far as pads go,
so they look right even when nothing was checked. Do not take them as evidence that the file is right.

## The check that must pass before the file is handed over

```
pip install easyeda2kicad
python hardware/kicad/tools/jlcpcb_placement_check.py \
    --board hardware/kicad/rev1/TDV2USB.kicad_pcb \
    --positions hardware/kicad/rev1/TDV2USB-manufacturing/positions.csv
```

[`jlcpcb_placement_check.py`](../hardware/kicad/tools/jlcpcb_placement_check.py) fetches JLCPCB's
footprint for each part's `LCSC` number (from the EasyEDA library, through `easyeda2kicad`), lays it on
the board as the row places it, and measures how far each of its pads and holes lands from the pads and
holes of that part on the board. For a part that is off it prints the rotation and position that fit.
Exit code 0 means every checked part is on its pads, with pin 1 on pin 1.

What its lines mean:

| Line | Meaning | What to do |
|---|---|---|
| `ok` | pads on pads, numbered pins on the same numbers | nothing |
| `OFF ITS PADS ... fits at ... (add N degrees)` | wrong rotation, wrong origin, or both | correct the row to the values printed, run again |
| `TURNED: on pads, but pins on the wrong ones` | a symmetric package half a turn out (pin 1 on the far corner) | add the degrees printed, run again |
| `CHECK ITS POLARITY MARK` | a two-pad part whose pin 1 lands on the board's pin 2 | see Polarity below. The script cannot settle it |
| `not checked: ...` | no `LCSC` number, bottom side, or the footprint could not be fetched | say so to the person; do not call that part checked |

Rules:

- **Never say a placement file is ready, checked or validated unless this script has run on that
  exact file and exited 0**, and say which parts it did not check.
- A clean design rules check says nothing about placement. Neither do right-looking coordinates.
- Corrections come from this fit, part number by part number. Do not take them from a rotation table
  matched by footprint name, and do not guess from the package name.
- After any change to the board (a part moved, turned, or its footprint replaced) make the file again
  and run the check again.
- The check is not the last word. JLCPCB's own placement preview is: tell the person to look at it
  before paying, and name the parts to look at (every part with a pin 1 or a polarity).

## Polarity of two-pad parts

The fit pairs pads by number. That is right for chips, transistors and connectors, whose pin numbers
come from the datasheet. It is **not** proof for diodes and LEDs: JLCPCB's library numbers some of
them anode = 1 and others cathode = 1 (its footprints with `-R-` in the name, such as `LED0805-R-RD`,
are the same drawing with the numbers reversed), while KiCad's `LED_0805` has cathode = 1. So a
reversed number is either a real reversal or only JLCPCB's numbering.

For such a part look at the silkscreen of JLCPCB's footprint (the cached `.kicad_mod`): the chamfered
end of its outline is the cathode. Compare that with the board's cathode pad at the row's rotation.
Then tell the person to confirm the polarity mark in JLCPCB's preview. Do not report it as checked.

## Corrections for TDV2USB rev 1

Degrees added to KiCad's exported rotation, and where the position differs. Found with the script
against the board as committed on 2026-12-19; every pad lands within 0.3 mm afterwards. Run again on
2026-12-20 after the LED direction marks were added to the silkscreen (no part moved): exit code 0.

| Part | JLCPCB part | KiCad's row | Corrected row | Why |
|---|---|---|---|---|
| J1 RJ12 | C3097716 | 124.73, -134.375, 270 | 124.73, -134.375, **0** | footprints drawn a quarter turn apart. Position is the middle of the six pins, not KiCad's origin at pin 1 (126.0, -131.2) |
| J4 USB-C | C456012 | 145.0, -136.0, 270 | **140.5**, -136.0, **90** | half a turn apart, and KiCad's origin is at the board edge, 4.5 mm from the middle of the pads |
| Q1, Q2, Q3 BSS138 | C40912 | ..., 90 | ..., **270** | SOT-23 half a turn apart |
| U2 TPS2116 | C3235557 | 140.54, -113.05, 0 | 140.54, -113.05, **270** | SOT-583 three quarter turns apart |
| R, C (0805) | several | unchanged | unchanged | same drawing |
| D3, D4, D5 (0805 LEDs) | C2297, C84256, C2296 | ..., 180 | unchanged | cathode end of JLCPCB's outline is on the board's cathode pad; D3 and D5 only have their pin numbers reversed in JLCPCB's library. Confirm in the preview: the board's silkscreen has a diode symbol under each LED, with its bar at the cathode pad |
| U1 LOLIN module | none | in the file | in the file | JLCPCB does not place it: no part number |

These numbers belong to these footprints and these part numbers. A different USB-C socket, or the same
one on another footprint, needs the check again, not this table.

## How the file is made

1. Export positions from KiCad: `kicad-cli pcb export pos --format csv --units mm --side both`.
2. Rename the columns to `Designator, Mid X, Mid Y, Layer, Rotation`; `Layer` is `Top` or `Bottom`.
3. Through-hole parts and parts whose KiCad origin is not the middle of their pads: use the middle of
   the pads (the script prints the position JLCPCB's footprint needs).
4. Apply the corrections above.
5. Run the check. Fix what it prints. Run it again until it exits 0.
6. Upload, and look at JLCPCB's preview.

In Vector, steps 1 to 4 are `board.placements(exported, form="jlcpcb", turns={...}, centred=[...])`
with `turns = {"J1": 90, "J4": 180, "Q1": 180, "Q2": 180, "Q3": 180, "U2": 270}` and
`centred = ["J4"]`. Step 5 is still the script.

## Limits of the check

- Top side only. A part on the back is mirrored in JLCPCB's convention and is reported as not checked.
- It trusts that the `LCSC` field holds the part that will be ordered. Change the part, check again.
- It needs JLCPCB's footprint. Direct requests to EasyEDA's API were refused (HTTP 403) on
  2026-12-19 and `easyeda2kicad` worked; fetched footprints are cached in `jlcpcb-footprints/` beside
  the positions file, so a later run needs no network. After many requests the library answered with
  nothing for a while: a part reported as "could not be fetched" is not checked, try it again later.
- It compares pad positions, not bodies. A part that fits its pads can still overhang a neighbour.
