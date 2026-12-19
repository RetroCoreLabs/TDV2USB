# TDV2USB case

A two-part 3D-printed box for the rev 1 board, drawn in FreeCAD 1.1 for a Bambu Lab P1S (any FDM
printer works).

![Case, closed](../../docs/images/tdv2usb-case.png)
![Case, open, with the board and stand-ins for the connectors](../../docs/images/tdv2usb-case-open.png)

| File | Use |
|---|---|
| [TDV2USB-case.FCStd](TDV2USB-case.FCStd) | FreeCAD source. Every size is in the spreadsheet `Params` |
| [TDV2USB-case-print-plate.3mf](TDV2USB-case-print-plate.3mf) | Both parts laid out for printing: open in Bambu Studio |
| [TDV2USB-case-base.stl](TDV2USB-case-base.stl), [TDV2USB-case-lid.stl](TDV2USB-case-lid.stl) | The same, one part per file (lid already turned plate-down) |
| [TDV2USB-case.step](TDV2USB-case.step) | Base and lid as solids, assembled |

## What it is

- Outside 50.3 x 79.0 x 26.1 mm, 2 mm walls and floor, 3 mm rounded corners.
- Left side: openings for the keyboard's RJ12 plug and the external USB-C power. Right side: opening for
  the module's USB-C. Each opening is 0.5 mm larger than the connector on every side, so a cable's
  overmould fits.
- The board sits on four posts, **7 mm above the floor**, so pins whose long end comes through the board
  (the module's headers soldered long end down) stay clear. In the model the lowest pin end is 1.6 mm
  above the floor with 6 mm header pins.
- The posts have 2.6 mm pilot holes for **M3 self-tapping screws, 6-8 mm long**, through the board's
  four mounting holes. For brass heat-set inserts instead, set `screw_d` to the insert's hole size
  (often 4.0 mm) and recompute.
- The lid is a 2 mm plate with a 3 mm lip that presses into the base (0.15 mm clearance per side). The lip
  is cut back where the RJ12 socket stands. Three 3 mm holes, 4.5 mm apart (`led_pitch`), sit over the LEDs: red EXT, green 5V,
  yellow KBD.
- 13.5 mm inside height above the board: the RJ12 socket (11.45 mm) is the tallest part.

## Fit check

The FreeCAD file contains the board as exported from KiCad (`PCB_fit_reference`) and orange stand-in
blocks for the parts KiCad has no 3D model for (RJ12 socket, USB-C socket, the module on 2.5 mm
headers, and the zone of module pins under the board). None of them touch the base or the lid
(intersection volume 0). The stand-ins are datasheet sizes, not the real parts.

## Printing on the P1S

| Setting | Value |
|---|---|
| Material | PLA or PETG |
| Layer height | 0.2 mm |
| Walls | 3 |
| Infill | 15-20 % |
| Supports | None. The openings' top edges are short bridges (max 14.3 mm) |
| Orientation | Base on its floor; lid on its top face (as in the 3MF and the lid STL) |

If the lid is too tight or too loose, change `lip_gap` (0.15 mm) and export again: 0.1 mm tighter, 0.2 mm
looser. The board clearances are `gap_l` (connector side, 0.3 mm), `gap_r` (module side, 1.0 mm) and
`gap_y` (ends, 0.5 mm).

## Assembly

1. Solder the module on male headers, long ends through the board.
2. Put the board in from above, connector side first, so the RJ12 and USB-C sit in their openings.
3. Four M3 screws through the board into the posts. Tighten gently: the threads are cut in plastic.
4. Set the keyboard-power jumper J3 before closing: 1-2 for power from the PC's USB, 2-3 for a USB-C
   charger in the side socket.
5. Press the lid on.

## Not checked

- The real connector shapes (only datasheet boxes were used), and whether the module's USB-C sits exactly
  where the stand-in puts it. Print the base first and try the board before printing the lid.
- The module's BOOT and RESET buttons are inside the case. Flashing normally works over USB without
  them; if a module needs BOOT held, open the lid.
