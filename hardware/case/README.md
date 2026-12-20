# TDV2USB case

A two-part 3D-printed box for the rev 1 board (36 x 54 mm), drawn in FreeCAD 1.1 for a Bambu Lab P1S
with AMS. The lid snaps onto the base, and the lid text and logo are printed in a second colour. The
board is held either by printed pins and the lid (no screws at all) or by four screws: one parameter
switches between the two, and both have print files here. Neither part has an opening with a roof
of its own: the three socket openings are slots in the base, open to the rim, and the lid closes
them, so the case prints without supports and without bridges over the openings.

![Case, closed, USB side](../../docs/images/tdv2usb-case.png)
![Case, closed, RJ12 side](../../docs/images/tdv2usb-case-rj12-side.png)
![Case, lid lifted, with the board and its sockets and module](../../docs/images/tdv2usb-case-open.png)

The pictures on this page show the **screwless version**, which is how the FreeCAD file is saved
(`pcb_fix = 1`). The screw version looks the same from outside; inside, its posts have screw holes
instead of pins and its lid has no sleeves.

| File | Use |
|---|---|
| [TDV2USB-case.FCStd](TDV2USB-case.FCStd) | FreeCAD source. Every size is in the spreadsheet `Params`. Saved as the screwless version |
| [TDV2USB-case-pins-bambu-studio.3mf](TDV2USB-case-pins-bambu-studio.3mf) | **Screwless version, open this one to print it.** Bambu Studio project, ready to slice: P1S 0.4 mm, 0.2 mm layers, 3 walls, the inlay already on filament 2 |
| [TDV2USB-case-pins-print-plate.3mf](TDV2USB-case-pins-print-plate.3mf) | Screwless version as a plain 3MF: geometry only, no colours or settings. For other slicers |
| [TDV2USB-case-base-pins.stl](TDV2USB-case-base-pins.stl), [TDV2USB-case-lid-pins.stl](TDV2USB-case-lid-pins.stl) | Screwless base and lid. The lid takes the inlay `TDV2USB-case-lid-inlay.stl` |
| [TDV2USB-case-bambu-studio.3mf](TDV2USB-case-bambu-studio.3mf) | **Screw version, open this one to print it.** Bambu Studio project with the same settings and colours |
| [TDV2USB-case-print-plate.3mf](TDV2USB-case-print-plate.3mf) | Screw version as a plain 3MF: geometry only |
| [TDV2USB-case-base.stl](TDV2USB-case-base.stl), [TDV2USB-case-lid.stl](TDV2USB-case-lid.stl) | Screw-version base and lid |
| [TDV2USB-case-lid-inlay.stl](TDV2USB-case-lid-inlay.stl) | The inlay (colour 2) for either lid. The lids and the inlay are already turned plate-down and aligned to each other |
| [TDV2USB-case-pins.step](TDV2USB-case-pins.step) | Screwless version: base, lid and inlay as solids, assembled |
| [TDV2USB-case.step](TDV2USB-case.step) | Screw version: base, lid and inlay as solids, assembled |
| [retrocore-logo-outline.json](retrocore-logo-outline.json) | The RetroCore logo outline in mm, used for the inlay |

## What it is

- Outside **41.3 x 59.0 x 25.1 mm**: 2 mm walls and floor, 3 mm rounded corners, 2 mm lid.
- Left wall: a slot for the keyboard's RJ12 socket, 14.3 mm wide (the socket is 13.8), open to the top
  of the base and closed by the lid, so there is no thin strip of wall to print above the socket.
- Right wall: openings for both USB-C sockets, the board's power input (J4, lower) and the module's own
  USB-C (upper), 7.9 mm apart edge to edge, so both cables fit at the same time. Each opening is
  **14 x 8 mm**, centred on its socket. The sockets sit 2.6-3 mm behind the outside of the wall, so the
  plug's plastic overmould has to go about 2.5 mm into the opening before the plug is fully in: the
  USB-C specification allows an overmould of 12.35 x 6.5 mm, which leaves 0.8 mm each side. For a cable
  with a fatter plug, raise `usbc_w`/`usbc_h` (J4) and `mod_w`/`mod_h` (module). In the base each
  opening is a slot up to the rim; its top edge is a tongue on the lid: see the next section.
- The board sits on four posts, **7 mm above the floor**, so the module's header pins can come through
  the board long end down. How it is held on the posts is the next section.
- 12.5 mm inside height above the board: the RJ12 socket (11.45 mm) is the tallest part, 1.05 mm from
  the lid.

## USB openings: slots in the base, roof on the lid

Until 2026-12-20 the two USB openings were windows in the wall, each with 3.4 to 6.9 mm of wall above
it. That strip is printed in the air over a 14 mm gap. Now each opening is a slot from its lower edge
up to the rim of the base, and the lid carries a tongue that slides down into the slot and is the
roof of the opening.

![Slot in the base and tongue on the lid](../../docs/images/tdv2usb-case-usb-roof.png)

- **Base:** two slots in the right wall, as wide as the openings (`usbc_w`, `mod_w`, both 14 mm),
  from the opening's lower edge to the rim.
- **Lid:** a tongue over each slot, T-shaped seen from above. The web fills the slot through the
  whole 2 mm wall and is flush with the outside; it is `roof_gap` 0.2 mm narrower than the slot on
  each side. Behind it a lip, 1.2 mm thick (`lip_t`), reaches `roof_lip` 1.5 mm past the slot on both
  sides and lies against the inside of the wall, 0.15 mm from it (`lip_gap`), so the tongue is guided
  as it goes down, cannot be pulled outwards, and no light shows through the seam. Pushed inwards it
  is held by the lid alone.
- The tongue's lower edge is the top of the opening, at the same height as the old window: the
  openings are still 14 x 8 mm, 5.63 mm (J4) and 9.1 mm (module) above the board. The J4 tongue is
  6.87 mm long, the module's 3.4 mm.
- Both parts print with these features standing straight up from the plate: the base on its floor,
  the lid on its top face.

Checked in the model: nothing of the lid intersects the base or the board with the lid on, or with
the lid lifted straight up by 1 to 10 mm (apart from the snap ridges, which are meant to push the
walls out by 0.45 mm on the way down). Tilting the lid off about the USB edge, the tongues touch
neither the base nor the board at any angle tried (1 to 25 degrees). Nearest board part to a tongue:
the J4 socket, 2.4 mm from the J4 tongue, and the module's USB-C, 2.4 mm from the module's tongue. Sliced in Bambu Studio before and after:
the two "overhang wall" layers over the old windows (at 16.4 and 20.0 mm) are gone; what is left are
the 0.45 to 0.55 mm ledges of the snap ridge and its groove.

Not printed yet: `roof_gap` may need one tuning print. Raise it (0.3 mm) if a tongue jams in its
slot, lower it (0.1 mm) if the seam looks wide.

## Holding the board: pins or screws

The parameter `pcb_fix` in `Params` chooses how the board is held on its four posts. After changing
it, recompute and export the print files again.

| `pcb_fix` | Base | Lid | Hardware |
|---|---|---|---|
| `1` (as saved) | A pin on each post, through the board's corner hole | Four sleeves that hold the board down | None |
| `0` | A 2.6 mm pilot hole in each post | No sleeves | Four **M3 self-tapping screws, 6 mm long** |

Neither version needs metal in the board: the four corner holes are unplated 3.2 mm holes.

### Screwless (`pcb_fix = 1`)

![The base alone: a pin on each post](../../docs/images/tdv2usb-case-base-pins.png)

- **Base:** a pin on each post through the board's corner hole (`pin_d` 2.9 mm in the 3.2 mm hole),
  standing `pin_above` 1.4 mm over the board, with a tapered tip (`pin_tip`). There are no pilot holes.
- **Lid:** four sleeves (`sleeve_od` 6 mm, bore `sleeve_id` 3.4 mm) that slip over the pin tips and
  end `hold_gap` 0.15 mm above a 1.6 mm board, so the board cannot lift off the pins.

A cut through one corner, board in and lid off, then lid on:

![How a pin and a sleeve hold the board](../../docs/images/tdv2usb-case-pin-section.png)

Fit check with `pcb_fix = 1`, against the board and part models in `BoardFit`: nothing intersects
the base or the lid; pin to hole 0.15 mm all round; sleeve to pin 0.25 mm; nearest part to a sleeve
is the module's board at 1.05 mm, then the RJ12 socket (1.08 mm), a resistor (1.2 mm) and the J4
socket (1.6 mm). The board goes straight down onto the pins without touching the base at any height.
The board model in `BoardFit` is 1.51 mm thick, so the gap under the sleeves measures 0.24 mm there.

Not printed yet. With this version the board is loose until the lid is on, the hold-down relies on
the lid's snap, and the sleeve length may need one tuning print: `hold_gap` larger if the lid will
not click, smaller if the board rattles.

### Screws (`pcb_fix = 0`)

The posts have 2.6 mm pilot holes (`screw_d`) for M3 self-tapping screws, 6 mm long, through the
board's four corner holes. Tighten gently: the threads are cut in plastic. For brass heat-set inserts
set `screw_d` to the insert's hole size and recompute. The lid has no sleeves, so the board stays
fixed with the lid off.

## Snap-fit lid

The lid has a 3.4 mm lip, 1.2 mm thick, that goes inside the base all the way round (0.15 mm clearance
per side, `lip_gap`); it keeps the lid from sliding. On the two long sides the lip carries a wedge
bead: sloped underneath, flat on top, reaching 0.45 mm (`snap_p`) into a groove in the base's inner
wall, 1.4 mm below the rim. The bead is 25 mm long on the RJ12 side (it starts after the socket). On
the USB side it is 46 mm long, but the two slots interrupt the wall there: 18 mm of it catch in the
groove, 8 mm on the piece of wall between the slots and 1 and 9 mm at the ends. Press the lid down:
the slopes push the walls apart by 0.45 mm each, and the beads click into the grooves. The flat tops
then hold the lid: it does not come off by pulling.

### Closing the lid

The lid fits one way only. Seen from below it has the lip, a snap ridge on each long side, a gap in
the lip for the RJ12 socket, the two roof tongues for the USB slots, three light pipes at one end
and, in the screwless version, a sleeve near each corner:

![The lid from below](../../docs/images/tdv2usb-case-lid-underside.png)

1. Put the board in the base first. Screwless version: lower it onto the four pins until it lies flat
   on all four posts. Screw version: fasten it with four M3 x 6 mm self-tapping screws.
2. Hold the lid over the base with the LED holes at the LED end, so the gap in the lip is over the
   RJ12 socket and the two tongues are over the USB slots. The text then reads with the RJ12 opening
   on the left.
3. Lower it straight down. The longer tongue (J4) enters its slot first and guides the lid; then the
   lip goes inside the rim and the light pipes stand over the LEDs. In the screwless version each
   sleeve then stands over its pin.
4. Press down on both long edges, thumbs near the middle, until each side clicks. The lid then lies
   flat on the rim all the way round, with no gap.

![Closing the lid](../../docs/images/tdv2usb-case-lid-close.png)

What happens at each long wall while you press:

![How the snap closes](../../docs/images/tdv2usb-case-lid-snap.png)

If one side will not click, do not force it: check that the board lies flat on all four posts (every
pin through its hole, or every screw in), that both tongues are in their slots, and that nothing (a
tall header pin, a wire) is under a light pipe, a sleeve or the lip.

### Opening the lid

The flat top of each ridge is caught under the edge of its groove, so pulling the lid straight up does
not open it. One wall has to be bent outwards by 0.45 mm to let its ridge go. Start on the RJ12 side:
the seam there is one straight line with no tongue in the way of the blade, and the wall next to the
RJ12 opening has a free end, so it bends easily.

![Opening the lid](../../docs/images/tdv2usb-case-lid-open.png)

1. Unplug the cables.
2. Push a thin blade (a plastic spudger, a guitar pick, a small flat screwdriver) into the seam between
   lid and base on the long side with the RJ12 opening, just beside the opening.
3. Twist the blade so the wall bends outwards and slide it along the seam towards the far corner. The
   ridge comes out of its groove and that edge of the lid lifts.
4. Lift that edge and tilt the lid off the other long side: the tongues swing inwards out of their
   slots. If the second side holds, bend the piece of wall between the two USB slots outwards with
   the blade.

Do not lever against the RJ12 socket or push anything down through the LED holes. A metal blade can
mark the plastic; a plastic one does not. In the screwless version nothing holds the board once the
lid is off: keep the base upright.

- Too hard to close or open: lower `snap_p` (0.3 mm). Falls off: raise it (0.6 mm).
- Too tight or loose sideways: `lip_gap` (0.1 tighter, 0.2 looser).

The lip is cut back where the RJ12 socket stands close to the wall.

## Light pipes and labels

Three 5 mm tubes hang from the lid down to 1.6 mm above the three LEDs, with a 3 mm hole through the
lid over each. They keep the light of one LED out of the next hole. Print the lid in a dark colour so
the tube walls stay opaque. Labels above the holes, left to right: **EXT** (red, power on the J4 input),
**5V** (green, the module's USB power), **KBD** (yellow, keyboard working, set by firmware).

## Two-colour lid

The inlay (RetroCore logo, "RetroCore", "TDV 1200", "Keyboard to USB" and the three LED labels) is
0.6 mm deep and flush with the lid top. Because the lid prints plate-down, the inlay is the first three
layers at 0.2 mm, so the colour change happens only at the start of the lid.

In Bambu Studio: open `TDV2USB-case-pins-bambu-studio.3mf` (screwless) or
`TDV2USB-case-bambu-studio.3mf` (screws). In both, the lid is one object with two parts, the lid on
filament 1 and the inlay on filament 2, and both filament slots are there already (Generic PLA, dark
and white as placeholders). Set the two slots to the spools you have loaded, or use **Sync info** to
take them from the AMS, then slice.

The plain `TDV2USB-case-pins-print-plate.3mf` and `TDV2USB-case-print-plate.3mf` carry no colours or
settings: Bambu Studio loads the geometry only. It lists the lid's two parts as `TDV2USB-case-lid`
(the lid) and `TDV2USB-case-lid_2` (the inlay), or `TDV2USB-case-lid-pins` and
`TDV2USB-case-lid-pins_2` from the screwless plate: add a second filament, give the `_2` part that
filament, and set the walls to 3. With the STL files,
import the lid STL and `TDV2USB-case-lid-inlay.stl` together and choose "load as a single object with
multiple parts"; the inlay is then the part named after `TDV2USB-case-lid-inlay.stl`.

Sliced as saved (2026-12-20, Bambu Studio 2.9), valid with no warnings, no supports, both colours on
layers 1 to 3 only:

| Version | Time | Plastic |
|---|---|---|
| Screwless | about 67 minutes | 26 g |
| Screws | about 60 minutes | 24 g |

In both, 1.8 g is the second colour, nearly all of it purge and prime tower.

The smallest inlay details are the dots of "RC" in the logo, about 0.5 mm. They print with a 0.4 mm
nozzle, but a 0.2 mm nozzle or a larger `logo_h` gives sharper dots. Text and logo sizes and positions
are parameters too (`logo_h`, `brand_size`, `title_size`, `label_size` and the `*_y` values).

## Printing on the P1S

| Setting | Value |
|---|---|
| Material | PLA or PETG. Lid in a dark colour (light pipes) |
| Layer height | 0.2 mm |
| Walls | 3 |
| Infill | 15-20 % |
| Supports | None. No opening is bridged: all three are slots open to the rim of the base, closed by the lid |
| Orientation | Base on its floor; lid on its top face (as in all the 3MF files and the lid STLs) |

## Fit check

The FreeCAD file contains the board as exported from KiCad (group `BoardFit`), with the 3D models of
the RJ12 socket and the J4 USB-C socket (the LCSC models of the exact parts) and a simplified LOLIN S2
Mini on 2.5 mm headers. No part intersects the base or the lid. Smallest gaps: RJ12 body to the lid
0.85 mm (the model is 11.65 mm tall) and to the left wall 0.2 mm, J4 to the lid 3.4 mm, the module's
USB-C to the right wall 0.65 mm, the module's pin ends 2.5 mm above the floor. The module model is not
from a LOLIN drawing: its USB-C height depends on the headers you use. The gaps around the roof
tongues are under "USB openings" above, those around the pins and sleeves of the screwless version
under "Holding the board".

## Assembly

1. Solder the module on male headers, long ends through the board.
2. Put the board in from above, RJ12 side first, so the sockets line up with their openings.
3. Screwless version: press the board down onto the four pins until it lies flat on the posts.
   Screw version: four M3 x 6 mm self-tapping screws through the board into the posts. Tighten gently:
   the threads are cut in plastic.
4. Snap the lid on, LED holes over the LEDs (the LED row is at the short end away from the module):
   see "Closing the lid" above.

## Not checked

- The real connector shapes and the exact height of the module's USB-C (it depends on the header
  height). **Print the base first** and try the board before printing the lid.
- The snap stiffness. It depends on material and print settings; tune `snap_p`. The USB side holds
  with 18 mm of ridge since the slots were opened to the rim, against 46 mm before.
- How the roof tongues slide into their slots (`roof_gap`, 0.2 mm per side) and how the seams look.
- Neither version has been printed. For the screwless one, how firmly the sleeves hold the board
  (`hold_gap`) is known only from the model.
- The module's BOOT and RESET buttons are inside the case. Flashing normally works over USB without
  them; if a module needs BOOT held, open the lid.
