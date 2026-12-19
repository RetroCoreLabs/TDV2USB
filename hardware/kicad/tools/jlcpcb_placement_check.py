"""Check a JLCPCB placement (CPL) file against JLCPCB's own footprints.

JLCPCB places each part by ITS footprint for that part number: the row's Mid X / Mid Y is where the
origin of JLCPCB's footprint goes, and Rotation turns that footprint counter-clockwise from the way
JLCPCB drew it. KiCad's footprint for the same part can be drawn turned, and with its origin somewhere
else (pin 1, a board edge). This script lays JLCPCB's footprint on the board as each row places it and
measures how far its pads land from the board's pads, then says which rotation and position would fit.

    python jlcpcb_placement_check.py --board TDV2USB.kicad_pcb --positions positions.csv

Needs `pip install easyeda2kicad` (it fetches JLCPCB's footprints from the EasyEDA library; they are
cached in --cache). Each footprint on the board needs a field named LCSC with JLCPCB's part number.
Top-side parts only: a part on the back is listed as not checked.

Exit code 0: every checked part is on its pads. 1: at least one is not. 2: could not run.
"""

from __future__ import annotations

import argparse
import contextlib
import csv
import io
import math
import re
import sys
from pathlib import Path

TOLERANCE_MM = 0.5          # a pad further than this from every pad of its part is "off its pads"
UNPOLARISED = ("R", "C", "L", "FB", "F")    # reference prefixes of two-pad parts that may sit either way round


def parse_sexpr(text: str):
    """A KiCad file as nested lists. Quoted strings come back as str, like bare words."""
    tokens = re.findall(r'"(?:\\.|[^"\\])*"|[()]|[^\s()]+', text)
    stack, current = [], []
    for token in tokens:
        if token == "(":
            stack.append(current)
            current = []
        elif token == ")":
            done = current
            current = stack.pop()
            current.append(done)
        elif token.startswith('"'):
            current.append(token[1:-1].replace('\\"', '"'))
        else:
            current.append(token)
    return current[0]


def child(node, name):
    return next((item for item in node if isinstance(item, list) and item and item[0] == name), None)


def children(node, name):
    return [item for item in node if isinstance(item, list) and item and item[0] == name]


def rotate(x: float, y: float, degrees: float):
    """KiCad's and JLCPCB's rotation: counter-clockwise as seen on screen, in coordinates with Y down."""
    angle = math.radians(degrees)
    return x * math.cos(angle) + y * math.sin(angle), -x * math.sin(angle) + y * math.cos(angle)


def board_parts(board_path: Path):
    """Every footprint: side, JLCPCB part number, and the board position of each of its pads and holes."""
    tree = parse_sexpr(board_path.read_text(encoding="utf-8"))
    parts = {}
    for footprint in children(tree, "footprint"):
        fields = {prop[1]: prop[2] for prop in children(footprint, "property") if len(prop) > 2}
        at = child(footprint, "at")
        x, y = float(at[1]), float(at[2])
        turn = float(at[3]) if len(at) > 3 else 0.0
        pads = []
        for pad in children(footprint, "pad"):
            pad_at = child(pad, "at")
            dx, dy = rotate(float(pad_at[1]), float(pad_at[2]), turn)
            pads.append({"number": pad[1], "at": (x + dx, y + dy)})
        parts[fields.get("Reference", "?")] = {
            "footprint": footprint[1],
            "side": "top" if child(footprint, "layer")[1] == "F.Cu" else "bottom",
            "lcsc": fields.get("LCSC", ""),
            "pads": pads,
        }
    return parts


def jlcpcb_footprint(lcsc: str, cache: Path):
    """JLCPCB's footprint for a part number: pads in mm about its origin, as JLCPCB drew it (rotation 0)."""
    found = list(cache.glob(f"{lcsc}.pretty/*.kicad_mod"))
    if not found:
        try:
            from easyeda2kicad.__main__ import main as fetch
        except ImportError:
            raise SystemExit("easyeda2kicad is not installed: pip install easyeda2kicad") from None
        cache.mkdir(parents=True, exist_ok=True)
        with contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(io.StringIO()):
            try:
                fetch(["--footprint", "--lcsc_id", lcsc, "--output", str(cache / lcsc), "--overwrite"])
            except SystemExit:
                pass
        found = list(cache.glob(f"{lcsc}.pretty/*.kicad_mod"))
    if not found:
        return None, []
    tree = parse_sexpr(found[0].read_text(encoding="utf-8"))
    pads = []
    for pad in children(tree, "pad"):
        at = child(pad, "at")
        pads.append({"number": pad[1], "at": (float(at[1]), float(at[2]))})
    return found[0].stem, pads


def worst_miss(library_pads, x, y, turn, board_pads):
    """Furthest that any pad of JLCPCB's footprint lands from the nearest pad or hole of the part."""
    worst = 0.0
    for pad in library_pads:
        dx, dy = rotate(*pad["at"], turn)
        worst = max(worst, min(math.hypot(x + dx - target["at"][0], y + dy - target["at"][1]) for target in board_pads))
    return worst


def shared_numbers(library_pads, board_pads):
    """Pad numbers that occur exactly once in JLCPCB's footprint and once on the board's."""
    board_numbers = [pad["number"] for pad in board_pads]
    library_numbers = [pad["number"] for pad in library_pads]
    return sorted(number for number in set(board_numbers) & set(library_numbers)
                  if number and board_numbers.count(number) == 1 and library_numbers.count(number) == 1)


def pin_miss(library_pads, x, y, turn, board_pads, numbers):
    """Furthest that a numbered pad of JLCPCB's footprint lands from the board pad of the same number."""
    board_at = {pad["number"]: pad["at"] for pad in board_pads}
    worst = 0.0
    for pad in library_pads:
        if pad["number"] in numbers:
            dx, dy = rotate(*pad["at"], turn)
            target = board_at[pad["number"]]
            worst = max(worst, math.hypot(x + dx - target[0], y + dy - target[1]))
    return worst


def best_fit(library_pads, board_pads):
    """The rotation and position that put JLCPCB's footprint on the board's pads.

    With at least two pad numbers in common the pads are paired by number, so pin 1 lands on pin 1:
    a symmetric package fits its pads at two rotations, and only the numbers tell them apart.
    Without, by shape alone. Either way the result is also measured on every pad and hole.
    """
    numbers = shared_numbers(library_pads, board_pads)
    by_number = len(numbers) >= 2
    board_at = {pad["number"]: pad["at"] for pad in board_pads}
    library_at = {pad["number"]: pad["at"] for pad in library_pads}
    best = None
    for turn in (0, 90, 180, 270):
        if by_number:
            turned = {number: rotate(*library_at[number], turn) for number in numbers}
            x = sum(board_at[number][0] - turned[number][0] for number in numbers) / len(numbers)
            y = sum(board_at[number][1] - turned[number][1] for number in numbers) / len(numbers)
            score = pin_miss(library_pads, x, y, turn, board_pads, numbers)
        else:
            turned = [rotate(*pad["at"], turn) for pad in library_pads]
            x = sum(pad["at"][0] for pad in board_pads) / len(board_pads) - sum(point[0] for point in turned) / len(turned)
            y = sum(pad["at"][1] for pad in board_pads) / len(board_pads) - sum(point[1] for point in turned) / len(turned)
            score = worst_miss(library_pads, x, y, turn, board_pads)
        if best is None or score < best["score"] - 1e-6:
            best = {"turn": turn, "x": x, "y": y, "score": score, "by_number": by_number, "numbers": numbers,
                    "miss": worst_miss(library_pads, x, y, turn, board_pads)}
    return best


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("--board", required=True, type=Path, help="the .kicad_pcb the placement file was made from")
    parser.add_argument("--positions", required=True, type=Path, help="CPL file: Designator, Mid X, Mid Y, Layer, Rotation")
    parser.add_argument("--cache", type=Path, default=None, help="folder for JLCPCB's footprints (default: jlcpcb-footprints beside the positions file)")
    arguments = parser.parse_args()
    cache = arguments.cache or arguments.positions.parent / "jlcpcb-footprints"

    parts = board_parts(arguments.board)
    with arguments.positions.open(newline="", encoding="utf-8-sig") as handle:
        rows = list(csv.DictReader(handle))
    if not rows or not {"Designator", "Mid X", "Mid Y", "Rotation"} <= set(rows[0]):
        print("The positions file needs the columns Designator, Mid X, Mid Y, Layer, Rotation", file=sys.stderr)
        return 2

    failed = 0
    print(f"{'part':<6}{'JLCPCB':<10}{'miss mm':>8}  result")
    for row in rows:
        reference = row["Designator"]
        part = parts.get(reference)
        if part is None:
            print(f"{reference:<6}{'':<10}{'':>8}  NOT ON THE BOARD")
            failed += 1
            continue
        if not part["lcsc"]:
            print(f"{reference:<6}{'-':<10}{'':>8}  not checked: no LCSC number (JLCPCB will not place it)")
            continue
        if part["side"] != "top" or row.get("Layer", "Top").lower().startswith("b"):
            print(f"{reference:<6}{part['lcsc']:<10}{'':>8}  not checked: bottom side")
            continue
        name, library_pads = jlcpcb_footprint(part["lcsc"], cache)
        if not library_pads:
            print(f"{reference:<6}{part['lcsc']:<10}{'':>8}  not checked: JLCPCB's footprint could not be fetched")
            continue
        x, y, turn = float(row["Mid X"]), -float(row["Mid Y"]), float(row["Rotation"]) % 360
        miss = worst_miss(library_pads, x, y, turn, part["pads"])
        fit = best_fit(library_pads, part["pads"])
        wants = f"Mid X {fit['x']:.2f}, Mid Y {-fit['y']:.2f}, Rotation {fit['turn']}"
        add = (fit["turn"] - turn) % 360
        pins_off = fit["by_number"] and pin_miss(library_pads, x, y, turn, part["pads"], fit["numbers"]) > TOLERANCE_MM
        two_pads = len(part["pads"]) == 2
        if miss > TOLERANCE_MM:
            failed += 1
            print(f"{reference:<6}{part['lcsc']:<10}{miss:>8.2f}  OFF ITS PADS. JLCPCB's {name} fits at {wants} "
                  f"(add {add:g} degrees; fit within {fit['miss']:.2f} mm)")
        elif pins_off and two_pads and reference.rstrip("0123456789") in UNPOLARISED:
            print(f"{reference:<6}{part['lcsc']:<10}{miss:>8.2f}  ok (either way round)")
        elif pins_off and two_pads:
            print(f"{reference:<6}{part['lcsc']:<10}{miss:>8.2f}  on its pads, but JLCPCB's pin 1 is on the board's pin 2: either JLCPCB "
                  f"numbers this part's pins the other way round or it is reversed. CHECK ITS POLARITY MARK in JLCPCB's preview")
        elif pins_off:
            failed += 1
            print(f"{reference:<6}{part['lcsc']:<10}{miss:>8.2f}  TURNED: on pads, but pins on the wrong ones. JLCPCB's {name} fits at "
                  f"{wants} (add {add:g} degrees)")
        else:
            print(f"{reference:<6}{part['lcsc']:<10}{miss:>8.2f}  ok")
    print(f"\n{failed} part(s) to correct" if failed else "\nEvery checked part is on its pads")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
