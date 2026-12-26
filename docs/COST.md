# What a TDV2USB costs to make

## JLCPCB's quote (2026-12-26)

JLCPCB's order page on 2026-12-26 for **five boards**, **purple** solder mask, with JLCPCB fitting the
parts in the BOM (everything except the module U1). All sums are US dollars. Shipping, customs and tax
are not included.

| What | 5 boards | Per board |
|---|---|---|
| Bare boards, 36 x 54 mm, 2 layers, purple | 4.00 | 0.80 |
| Assembly and parts (PCBA) | 29.40 | 5.88 |
| **Boards, assembled** | **33.40** | **6.68** |

The line-by-line split of the PCBA price was not recorded. The estimate further down (made before the
quote, from JLCPCB's published Economic PCBA fees) shows where the money goes; it came to 33.18 for
assembly and parts. Leaving J1 (RJ12) and J4 (USB-C) out to solder yourself was estimated to save
about 9 for five boards.

To finish one adapter you add, per board:

| What | Cost |
|---|---|
| LOLIN S2 Mini or S3 Mini module (JLCPCB does not sell or fit it) | About 2 to 5 for an S2 Mini and 5 to 10 for an S3 Mini, depending on the shop (prices seen on 2026-12-20) |
| The printed case | About 26 g of PLA and 67 minutes on a P1S (sliced, [case README](../hardware/case/README.md)): under 1 at 20 to 25 per kg of filament |
| J1 and J4, if you left them out above | 0.10 and 0.04 at the price list used here, from another seller |

So one finished adapter, board (6.68), module and case, comes to roughly **10 to 18 dollars** in a
batch of five, before shipping and tax.

## The estimate made before the quote (2026-12-20)

### The estimate, line by line

Board: 36.0 x 54.0 mm, 2 layers, 1.6 mm thick.
Order: 5 boards, Economic PCBA, every part in the BOM with an LCSC number fitted.

| Item | USD for 5 boards |
|---|---|
| Setup | 8.18 |
| Stencil | 1.53 |
| Surface-mount joints, 63 per board | 0.50 |
| Through-hole joints by hand, 10 per board, and the labour fee | 4.40 |
| Extended parts, 4 different | 12.28 |
| Parts, 1.26 per board | 6.29 |
| **Assembly and parts, without the bare boards** | **33.18** |
| The same per board | 6.64 |

Leaving J1 and J4 out removes the through-hole fee and two extended-part fees:

| Item | USD for 5 boards |
|---|---|
| Setup | 8.18 |
| Stencil | 1.53 |
| Surface-mount joints, 57 per board | 0.46 |
| Through-hole joints by hand, 0 per board, and the labour fee | 0.00 |
| Extended parts, 2 different | 6.14 |
| Parts, 1.12 per board | 5.60 |
| **Assembly and parts, without the bare boards** | **21.91** |
| The same per board | 4.38 |

## Parts

| Part | LCSC | Per board | Unit USD | Kind |
|---|---|---|---|---|
| 22uF | C45783 | 2 | 0.2384 | basic |
| TPS2116 | C3235557 | 1 | 0.3770 | extended |
| BSS138 | C40912 | 3 | 0.0445 | extended |
| RJ12 6P6C | C3097716 | 1 | 0.0979 | extended |
| USB-C 5V in | C456012 | 1 | 0.0391 | extended |
| 100nF | C49678 | 2 | 0.0189 | basic |
| 10k | C17414 | 6 | 0.0034 | basic |
| green 5V | C2297 | 1 | 0.0164 | basic |
| yellow KBD | C2296 | 1 | 0.0147 | basic |
| red EXT | C84256 | 1 | 0.0135 | basic |
| 5.1k | C27834 | 2 | 0.0056 | basic |
| 1k | C17513 | 2 | 0.0035 | basic |
| 330 | C17630 | 1 | 0.0050 | basic |
| 33k | C17633 | 1 | 0.0039 | basic |
| 1.5k | C4310 | 1 | 0.0031 | basic |
| LOLIN S2 Mini or S3 Mini | none | 1 | not priced | not fitted by JLCPCB |

The price list marks Q1-Q3 (C40912), J1, J4 and U2 as extended parts, each with its 3.07 fee. That is
most of the assembly cost: a basic part for Q1-Q3 would save one fee.

## How the figures were made

- **Fees** are JLCPCB's published Economic PCBA fees, from its help article
  [PCB Assembly Cost: What Does the Price Include?](https://jlcpcb.com/help/article/pcb-assembly-price)
  as last updated 2026-10-22: setup 8.18, stencil 1.53, 0.0016 per surface-mount joint, 0.0164 per
  hand-soldered through-hole joint plus 3.58 labour per order, 3.07 for each different extended
  part.
- **Joints** are counted from the board file: the pads of the parts in the BOM.
- **Part prices** and the basic / preferred / extended flags are from
  [jlcsearch.tscircuit.com](https://jlcsearch.tscircuit.com), a third party's copy of JLCPCB's parts
  list, read on 2026-12-20, at the price step for five boards' worth of each part.
- **Bare boards** are not in JLCPCB's published tables. JLCPCB advertises "from $2.00" for five
  boards of 1 to 4 layers up to 100 x 100 mm
  ([jlcpcb.com/ads/pcb-prototype](https://jlcpcb.com/ads/pcb-prototype)); anything else is priced
  only in its quote form.
- The sum was made with `hardware/kicad/tools/jlcpcb_cost_estimate.py`.

## What is not in it

- Shipping, customs and tax.
- The extra parts JLCPCB adds for small components that can be lost in placement.
- Any change JLCPCB makes when it reviews the order, such as moving it to Standard PCBA.
- Prices move. This is an estimate to plan with, not a quote: the order page has the last word.
