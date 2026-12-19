# TDV2USB case

A two-part 3D-printed box for the rev 1 board (36 x 54 mm), drawn in FreeCAD 1.1 for a Bambu Lab P1S
with AMS. The lid snaps onto the base without screws, and the lid text and logo are printed in a second
colour.

![Case, closed, USB side](../../docs/images/tdv2usb-case.png)
![Case, closed, RJ12 side](../../docs/images/tdv2usb-case-rj12-side.png)
![Case, open, with the board and stand-ins for the connectors](../../docs/images/tdv2usb-case-open.png)

| File | Use |
|---|---|
| [TDV2USB-case.FCStd](TDV2USB-case.FCStd) | FreeCAD source. Every size is in the spreadsheet `Params` |
| [TDV2USB-case-bambu-studio.3mf](TDV2USB-case-bambu-studio.3mf) | Bambu Studio project, ready to slice: P1S 0.4 mm, 0.2 mm layers, 3 walls, the inlay already on filament 2. **Open this one to print** |
| [TDV2USB-case-print-plate.3mf](TDV2USB-case-print-plate.3mf) | The same plate as a plain 3MF: geometry only, no colours or settings. For other slicers |
| [TDV2USB-case-base.stl](TDV2USB-case-base.stl) | Base alone |
| [TDV2USB-case-lid.stl](TDV2USB-case-lid.stl), [TDV2USB-case-lid-inlay.stl](TDV2USB-case-lid-inlay.stl) | Lid (colour 1) and its inlay (colour 2), already turned plate-down and aligned to each other |
| [TDV2USB-case-pins-bambu-studio.3mf](TDV2USB-case-pins-bambu-studio.3mf) | **Screwless version** (see below): Bambu Studio project, ready to slice, same settings and colours |
| [TDV2USB-case-pins-print-plate.3mf](TDV2USB-case-pins-print-plate.3mf) | Screwless version as a plain 3MF: geometry only |
| [TDV2USB-case-base-pins.stl](TDV2USB-case-base-pins.stl), [TDV2USB-case-lid-pins.stl](TDV2USB-case-lid-pins.stl) | Screwless base and lid. The lid takes the same inlay, `TDV2USB-case-lid-inlay.stl` |
| [TDV2USB-case.step](TDV2USB-case.step) | Base, lid and inlay as solids, assembled |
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
  with a fatter plug, raise `usbc_w`/`usbc_h` (J4) and `mod_w`/`mod_h` (module).
- The board sits on four posts, **7 mm above the floor**, so the module's header pins can come through
  the board long end down. The posts have 2.6 mm pilot holes for **M3 self-tapping screws, 6 mm long**,
  through the board's four corner holes. For brass heat-set inserts set `screw_d` to the insert's hole
  size and recompute.
- 12.5 mm inside height above the board: the RJ12 socket (11.45 mm) is the tallest part, 1.05 mm from
  the lid.

## Screwless option

The parameter `pcb_fix` in `Params` chooses how the board is held: `0` is the screws above; `1`, as
the FreeCAD file is saved now, replaces them with printed parts. Both versions have print files in
this folder: the ones with `pins` in the name are the screwless ones. `TDV2USB-case.step` is still
the screw version.

- **Base:** a pin on each post through the board's corner hole (`pin_d` 2.9 mm in the 3.2 mm hole),
  standing `pin_above` 1.4 mm over the board, with a tapered tip (`pin_tip`). The pilot holes are
  filled.
- **Lid:** four sleeves (`sleeve_od` 6 mm, bore `sleeve_id` 3.4 mm) that slip over the pin tips and
  end `hold_gap` 0.15 mm above the board, so the board cannot lift off the pins.

Fit check with `pcb_fix = 1`, against the board and part models in `BoardFit`: nothing intersects
the base or the lid; pin to hole 0.15 mm all round; sleeve to pin 0.25 mm; nearest part to a sleeve
is the module's board at 1.05 mm, then the RJ12 socket (1.08 mm), a resistor (1.2 mm) and the J4
socket (1.6 mm). The board goes straight down onto the pins without touching the base at any height.

Sliced as saved (2026-12-19, Bambu Studio 2.9): about 66 minutes and 25 g, no supports; both colours
print on layers 1 to 3 only.

Not printed yet. With this option the board is loose until the lid is on, the hold-down relies on
the lid's snap, and the sleeve length may need one tuning print: `hold_gap` larger if the lid will
not click, smaller if the board rattles. After changing a parameter, export the print files again.

## Snap-fit lid

The lid has a 3.4 mm lip, 1.2 mm thick, that goes inside the base all the way round (0.15 mm clearance
per side, `lip_gap`); it keeps the lid from sliding. On the two long sides the lip carries a wedge
bead: sloped underneath, flat on top, reaching 0.45 mm (`snap_p`) into a groove in the base's inner
wall, 1.4 mm below the rim. The bead is 46 mm long on the USB side and 25 mm on the RJ12 side (it starts
after the socket). Press the lid down: the slopes push the walls apart by 0.45 mm each, and the beads
click into the grooves. The flat tops then hold the lid: it does not come off by pulling.

### Closing the lid

The lid fits one way only. Seen from below it has the lip, a snap ridge on each long side, a gap in
the lip for the RJ12 socket, and three light pipes at one end:

![The lid from below](../../docs/images/tdv2usb-case-lid-underside.png)

1. Screw the board into the base first (four M3 x 6 mm self-tapping screws).
2. Hold the lid over the base with the LED holes at the LED end, so the gap in the lip is over the
   RJ12 socket. The text then reads with the RJ12 opening on the left.
3. Lower it until the lip is inside the rim and the light pipes stand over the LEDs.
4. Press down on both long edges, thumbs near the middle, until each side clicks. The lid then lies
   flat on the rim all the way round, with no gap.

![Closing the lid](../../docs/images/tdv2usb-case-lid-close.png)

What happens at each long wall while you press:

![How the snap closes](../../docs/images/tdv2usb-case-lid-snap.png)

If one side will not click, do not force it: check that the board is screwed down and that nothing
(a tall header pin, a wire) is under a light pipe or the lip.

### Opening the lid

The flat top of each ridge is caught under the edge of its groove, so pulling the lid straight up does
not open it. One wall has to be bent outwards by 0.45 mm to let its ridge go. Start on the RJ12 side:
the ridge there is the short one (25 mm), and the wall next to the RJ12 opening has a free end, so it
bends most easily.

![Opening the lid](../../docs/images/tdv2usb-case-lid-open.png)

1. Unplug the cables.
2. Push a thin blade (a plastic spudger, a guitar pick, a small flat screwdriver) into the seam between
   lid and base on the long side with the RJ12 opening, just beside the opening.
3. Twist the blade so the wall bends outwards and slide it along the seam towards the far corner. The
   ridge comes out of its groove and that edge of the lid lifts.
4. Lift that edge and tilt the lid off the other long side. If the second side holds, lever it the same
   way.

Do not lever against the RJ12 socket or push anything down through the LED holes. A metal blade can
mark the plastic; a plastic one does not.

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

In Bambu Studio: open `TDV2USB-case-bambu-studio.3mf`. The lid is one object with two parts,
"lid (colour 1)" on filament 1 and "lid inlay (colour 2)" on filament 2, and both filament slots are
there already (Generic PLA, dark and white as placeholders). Set the two slots to the spools you have
loaded, or use **Sync info** to take them from the AMS, then slice.

The plain `TDV2USB-case-print-plate.3mf` carries no colours or settings: Bambu Studio says it "is not
from Bambu Lab" and loads the geometry only. There the lid's two parts are listed as
`TDV2USB-case-lid` (the lid) and `TDV2USB-case-lid_2` (the inlay): add a second filament, give
`TDV2USB-case-lid_2` that filament, and set the walls to 3. With the STL files, import both lid STLs
together and choose "load as a single object with multiple parts"; the inlay is then the part named
after `TDV2USB-case-lid-inlay.stl`.

Sliced as saved (2026-12-19, Bambu Studio 2.9): about 59 minutes and 24 g, of which 1.8 g is the
second colour, nearly all of it purge and prime tower. Both colours print on layers 1 to 3 only.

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
| Supports | None. The openings' top edges are short bridges (max 14.3 mm) |
| Orientation | Base on its floor; lid on its top face (as in both 3MF files and the lid STLs) |

## Fit check

The FreeCAD file contains the board as exported from KiCad (group `BoardFit`), with the 3D models of
the RJ12 socket and the J4 USB-C socket (the LCSC models of the exact parts) and a simplified LOLIN S2
Mini on 2.5 mm headers. No part intersects the base or the lid. Smallest gaps: RJ12 body to the lid
0.85 mm (the model is 11.65 mm tall) and to the left wall 0.2 mm, J4 to the lid 3.4 mm, the module's
USB-C to the right wall 0.65 mm, the module's pin ends 2.5 mm above the floor. The module model is not
from a LOLIN drawing: its USB-C height depends on the headers you use.

## Assembly

1. Solder the module on male headers, long ends through the board.
2. Put the board in from above, RJ12 side first, so the sockets line up with their openings.
3. Four M3 x 6 mm self-tapping screws through the board into the posts. Tighten gently: the threads are
   cut in plastic.
4. Snap the lid on, LED holes over the LEDs (the LED row is at the short end away from the module).

## Not checked

- The real connector shapes and the exact height of the module's USB-C (it depends on the header
  height). **Print the base first** and try the board before printing the lid.
- The snap stiffness. It depends on material and print settings; tune `snap_p`.
- The module's BOOT and RESET buttons are inside the case. Flashing normally works over USB without
  them; if a module needs BOOT held, open the lid.
