#!/usr/bin/env python3
"""
jlcpcb_cost_estimate.py - estimate what a small JLCPCB order of a KiCad board costs.

    python hardware/kicad/tools/jlcpcb_cost_estimate.py \
        --board hardware/kicad/rev1/TDV2USB.kicad_pcb \
        --bom hardware/kicad/rev1/TDV2USB-manufacturing/bom-jlcpcb.csv

SPDX-License-Identifier: MIT
Copyright (c) 2026 Ronny Hansen
RetroCore Labs

WHAT IT DOES

It reads the JLCPCB BOM (columns Comment, Designator, Footprint, LCSC Part #) and the board,
counts the solder joints of the parts in the BOM (surface-mount pads and plated through-hole
pads, from the board's footprints), looks every LCSC number up in a public copy of JLCPCB's
parts list, and adds up JLCPCB's published assembly fees. It prints a markdown report.

WHAT IT IS NOT

An estimate, not a quote. It leaves out the bare boards (JLCPCB only prices them in its quote
form), shipping, customs and tax, and the extra parts JLCPCB adds for small components. Part
prices and the basic / extended flags come from a third party's copy of the parts list and can
be out of date. Parts without an LCSC number are not priced. The order page has the last word.

SOURCES

Fees: JLCPCB help article "PCB Assembly Cost: What Does the Price Include?", Economic PCBA
column, as last updated 2026-10-22 (https://jlcpcb.com/help/article/pcb-assembly-price).
Change FEES below when JLCPCB changes them.

Part prices: https://jlcsearch.tscircuit.com (a copy of JLCPCB's parts list). Needs network.
"""

import argparse
import csv
import io
import json
import re
import sys
import time
import urllib.request
from pathlib import Path

FEES = {
    "setup": 8.18,          # per order
    "stencil": 1.53,        # per order
    "smt_joint": 0.0016,    # per surface-mount joint
    "tht_joint": 0.0164,    # per hand-soldered through-hole joint
    "tht_labour": 3.58,     # per order with through-hole parts
    "extended": 3.07,       # per different extended part (not basic, not preferred)
}
PARTS_API = "https://jlcsearch.tscircuit.com/components/list.json?search={code}"


def parse_sexpr(source):
    """Reads a KiCad S-expression file into nested lists of strings."""
    stack = [[]]
    for match in re.finditer(r'\(|\)|"(?:\\.|[^"\\])*"|[^\s()]+', source):
        token = match.group(0)
        if token == "(":
            stack.append([])
        elif token == ")":
            finished = stack.pop()
            stack[-1].append(finished)
        elif token.startswith('"'):
            stack[-1].append(token[1:-1])
        else:
            stack[-1].append(token)
    return stack[0][0]


def children(node, name):
    return [child for child in node if isinstance(child, list) and child and child[0] == name]


def read_board(path):
    """Returns size, layer count, thickness and the pad counts of every footprint."""
    tree = parse_sexpr(Path(path).read_text(encoding="utf-8"))
    thickness = float(children(children(tree, "general")[0], "thickness")[0][1])
    layers = [layer for layer in children(tree, "layers")[0][1:] if isinstance(layer, list) and layer[1].endswith(".Cu")]
    xs = []
    ys = []
    for kind in ("gr_line", "gr_arc", "gr_rect", "gr_poly", "gr_circle"):
        for shape in children(tree, kind):
            layer = children(shape, "layer")
            if not layer or layer[0][1] != "Edge.Cuts":
                continue
            for key in ("start", "end", "mid", "center"):
                for point in children(shape, key):
                    xs.append(float(point[1]))
                    ys.append(float(point[2]))
    pads = {}
    for footprint in children(tree, "footprint"):
        reference = None
        for prop in children(footprint, "property"):
            if prop[1] == "Reference":
                reference = prop[2]
        pads[reference] = {
            "smd": sum(1 for pad in children(footprint, "pad") if pad[2] == "smd"),
            "tht": sum(1 for pad in children(footprint, "pad") if pad[2] == "thru_hole"),
        }
    return {
        "width": round(max(xs) - min(xs), 2),
        "height": round(max(ys) - min(ys), 2),
        "layers": len(layers),
        "thickness": thickness,
        "pads": pads,
    }


def read_bom(path, skip):
    """Returns {lcsc: {"what": text, "refs": [...]}} and the parts without an LCSC number."""
    rows = csv.DictReader(io.StringIO(Path(path).read_text(encoding="utf-8-sig")))
    parts = {}
    unnumbered = []
    for row in rows:
        references = [ref.strip() for ref in row["Designator"].split(",") if ref.strip() and ref.strip() not in skip]
        if not references:
            continue
        code = (row.get("LCSC Part #") or "").strip()
        if not code:
            unnumbered.append((row["Comment"], references))
            continue
        entry = parts.setdefault(code, {"what": row["Comment"], "refs": []})
        entry["refs"].extend(references)
    return parts, unnumbered


def look_up(code):
    """One part from the parts list copy, or None when it is not there."""
    request = urllib.request.Request(PARTS_API.format(code=code), headers={"User-Agent": "Mozilla/5.0"})
    for attempt in range(3):
        try:
            with urllib.request.urlopen(request, timeout=30) as response:
                data = json.loads(response.read().decode("utf-8"))
            wanted = int(code[1:])
            for component in data.get("components", []):
                if component.get("lcsc") == wanted:
                    return component
            return None
        except OSError:
            time.sleep(2)
    return None


def unit_price(tiers, quantity):
    """Unit price for a quantity from 'low-high:price,low-high:price'."""
    best = None
    for part in tiers.split(","):
        span, price = part.split(":")
        low = int(span.split("-")[0])
        if best is None or quantity >= low:
            best = float(price)
    return best


def main():
    parser = argparse.ArgumentParser(description="Estimate the cost of a small JLCPCB assembly order.")
    parser.add_argument("--board", required=True, help="the .kicad_pcb file")
    parser.add_argument("--bom", required=True, help="the BOM in JLCPCB's columns")
    parser.add_argument("--boards", type=int, default=5, help="boards in the order (default 5)")
    parser.add_argument("--skip", default="", help="references JLCPCB does not fit, comma separated")
    arguments = parser.parse_args()

    skip = {ref.strip() for ref in arguments.skip.split(",") if ref.strip()}
    board = read_board(arguments.board)
    parts, unnumbered = read_bom(arguments.bom, skip)
    count = arguments.boards

    rows = []
    unpriced = []
    extended = 0
    smd_joints = 0
    tht_joints = 0
    parts_per_board = 0.0
    for code, entry in parts.items():
        per_board = len(entry["refs"])
        smd_joints += sum(board["pads"].get(ref, {}).get("smd", 0) for ref in entry["refs"])
        tht_joints += sum(board["pads"].get(ref, {}).get("tht", 0) for ref in entry["refs"])
        found = look_up(code)
        time.sleep(0.3)
        kind = "unknown"
        if found:
            kind = "basic" if found.get("is_basic") else ("preferred" if found.get("is_preferred") else "extended")
        if kind in ("extended", "unknown"):
            extended += 1
        if not found or not found.get("price"):
            unpriced.append((code, entry["what"], per_board))
            rows.append((entry["what"], code, per_board, None, kind))
            continue
        price = unit_price(found["price"], per_board * count)
        parts_per_board += price * per_board
        rows.append((entry["what"], code, per_board, price, kind))

    fees = {
        "Setup": FEES["setup"],
        "Stencil": FEES["stencil"],
        f"Surface-mount joints, {smd_joints} per board": smd_joints * count * FEES["smt_joint"],
        f"Through-hole joints by hand, {tht_joints} per board, and the labour fee":
            (tht_joints * count * FEES["tht_joint"] + FEES["tht_labour"]) if tht_joints else 0.0,
        f"Extended parts, {extended} different": extended * FEES["extended"],
        f"Parts, {parts_per_board:.2f} per board": parts_per_board * count,
    }
    total = sum(fees.values())

    print(f"Board: {board['width']} x {board['height']} mm, {board['layers']} layers, {board['thickness']} mm thick.")
    print(f"Order: {count} boards, Economic PCBA, every part in the BOM with an LCSC number fitted"
          + (f", except {', '.join(sorted(skip))}" if skip else "") + ".")
    print()
    print(f"| Item | USD for {count} boards |")
    print("|---|---|")
    for label, value in fees.items():
        print(f"| {label} | {value:.2f} |")
    print(f"| **Assembly and parts, without the bare boards** | **{total:.2f}** |")
    print(f"| The same per board | {total / count:.2f} |")
    print()
    print("| Part | LCSC | Per board | Unit USD | Kind |")
    print("|---|---|---|---|---|")
    for what, code, per_board, price, kind in sorted(rows, key=lambda row: -(row[3] or 0) * row[2]):
        shown = f"{price:.4f}" if price is not None else "not in the price list"
        print(f"| {what} | {code} | {per_board} | {shown} | {kind} |")
    for what, references in unnumbered:
        print(f"| {what} | none | {len(references)} | not priced | not fitted by JLCPCB |")
    if unpriced:
        print()
        print("Not in the price list, so not in the sum: "
              + ", ".join(f"{what} ({code}, {per_board} per board)" for code, what, per_board in unpriced) + ".")
    return 0


if __name__ == "__main__":
    sys.exit(main())
