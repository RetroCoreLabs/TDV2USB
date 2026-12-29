# What a TDV2USB costs to make

JLCPCB's own quote for **five boards** with the parts fitted, from its order page in
December 2026: the price of the bare boards, every assembly fee and the price of every part.
All sums are US dollars, for five boards unless a column says per board.

> [!NOTE]
> **Five assembled boards: 33.40 with a purple solder mask** (PCB 4.00 + assembly 29.40), which is
> **6.68 a board**. The order page in the screenshots showed the PCB at 2.00 (special offer), which
> makes 31.40. The LOLIN module, the printed case, shipping, customs and tax come on top.

## At a glance

| | 5 boards | Per board |
|---|---:|---:|
| Bare boards, 36 x 54 mm, 2 layers, 1.6 mm, purple | 4.00 | 0.80 |
| Assembly and parts, Economic PCBA | 29.40 | 5.88 |
| **Boards, assembled** | **33.40** | **6.68** |

Build time quoted: PCB 24 hours, assembly 2-3 days, no extra charge.

### A finished adapter

| Per adapter | USD |
|---|---:|
| Assembled board (above) | 6.68 |
| LOLIN S2 Mini or S3 Mini (JLCPCB does not sell or fit it) | about 2-5 (S2) or 5-10 (S3), December 2026 |
| Printed case: about 26 g of PLA, 67 minutes on a P1S ([case README](../hardware/case/README.md)) | under 1 |
| **One finished adapter** | **about 10 to 18** |

## The bare boards

| PCB | 5 boards |
|---|---:|
| Via covering | 0.00 |
| Special offer (as in the screenshot) | 2.00 |
| **PCB price in the screenshot** | **2.00** |
| PCB price with a purple solder mask (quoted the same day) | 4.00 |

## Assembly: every fee

Economic PCBA, top side, 5 boards.

| Fee | 5 boards | Per board |
|---|---:|---:|
| Setup fee | 8.24 | 1.65 |
| Stencil | 1.55 | 0.31 |
| Panel | 0.00 | 0.00 |
| Large size | 0.00 | 0.00 |
| Components (15 items) | 4.69 | 0.94 |
| Extended components fee | 9.27 | 1.85 |
| SMT assembly | 0.63 | 0.13 |
| Hand-soldering labour fee | 3.61 | 0.72 |
| Manual assembly | 0.50 | 0.10 |
| Nitrogen reflow soldering | 0.91 | 0.18 |
| **Economic PCBA price** | **29.40** | **5.88** |

## Parts: every line of the BOM

What JLCPCB charges for each part, most expensive first. *Qty* is what JLCPCB buys for five boards,
including its spares for parts that are easily lost (J4: 7 for 5, Q1-Q3: 20 for 15). *Unit* is the
line's cost divided by that quantity. Links go to each part's LCSC page.

| Designators | Value | Part | LCSC | Qty | Type | 5 boards | Per board | Unit | Share |
|---|---|---|---|---:|---|---:|---:|---:|---:|
| U2 | TPS2116 | TPS2116DRLR | [C3235557](https://www.lcsc.com/product-detail/C3235557.html) | 5 | **Extended** | 1.8790 | 0.3758 | 0.3758 | 40 % |
| Q1, Q2, Q3 | BSS138 | BSS138-7-F | [C40912](https://www.lcsc.com/product-detail/C40912.html) | 20 | **Extended** | 0.9160 | 0.1832 | 0.0458 | 20 % |
| C1, C3 | 22 µF | CL21A226MAQNNNE | [C45783](https://www.lcsc.com/product-detail/C45783.html) | 10 | Basic | 0.6120 | 0.1224 | 0.0612 | 13 % |
| J1 | RJ12 6P6C | 5301-6P6C | [C3097716](https://www.lcsc.com/product-detail/C3097716.html) | 5 | **Extended** | 0.4910 | 0.0982 | 0.0982 | 10 % |
| J4 | USB-C, 5V in | TYPE-C 6P | [C456012](https://www.lcsc.com/product-detail/C456012.html) | 7 | **Extended** | 0.2562 | 0.0512 | 0.0366 | 5 % |
| C2, C4 | 100 nF | CC0805KRX7R9BB104 | [C49678](https://www.lcsc.com/product-detail/C49678.html) | 10 | Basic | 0.1210 | 0.0242 | 0.0121 | 3 % |
| R1-R4, R6, R14 | 10k | 0805W8F1002T5E | [C17414](https://www.lcsc.com/product-detail/C17414.html) | 30 | Basic | 0.0930 | 0.0186 | 0.0031 | 2 % |
| D3 | green, 5V | KT-0805G | [C2297](https://www.lcsc.com/product-detail/C2297.html) | 5 | Basic | 0.0820 | 0.0164 | 0.0164 | 2 % |
| D5 | yellow, KBD | KT-0805Y | [C2296](https://www.lcsc.com/product-detail/C2296.html) | 5 | Basic | 0.0745 | 0.0149 | 0.0149 | 2 % |
| D4 | red, EXT | NCD0805R1 | [C84256](https://www.lcsc.com/product-detail/C84256.html) | 5 | Basic | 0.0665 | 0.0133 | 0.0133 | 1 % |
| R8, R11 | 1k | 0805W8F1001T5E | [C17513](https://www.lcsc.com/product-detail/C17513.html) | 10 | Basic | 0.0280 | 0.0056 | 0.0028 | 1 % |
| R9, R10 | 5.1k | 0805W8F5101T5E | [C27834](https://www.lcsc.com/product-detail/C27834.html) | 10 | Basic | 0.0270 | 0.0054 | 0.0027 | 1 % |
| R12 | 330 | 0805W8F3300T5E | [C17630](https://www.lcsc.com/product-detail/C17630.html) | 5 | Basic | 0.0145 | 0.0029 | 0.0029 | 0 % |
| R13 | 33k | 0805W8F3302T5E | [C17633](https://www.lcsc.com/product-detail/C17633.html) | 5 | Basic | 0.0140 | 0.0028 | 0.0028 | 0 % |
| R5 | 1.5k | 0805W8F1501T5E | [C4310](https://www.lcsc.com/product-detail/C4310.html) | 5 | Basic | 0.0135 | 0.0027 | 0.0027 | 0 % |
| **15 lines, 26 parts per board** | | | | | | **4.6882** | **0.9376** | | 100 % |

JLCPCB rounds the sum to **4.69** for "Components (15 items)" above.

**Not fitted by JLCPCB:** U1, the LOLIN S2 Mini or S3 Mini (no LCSC number, "No Part Selected" in the
BOM step). Buy it and solder it yourself.

## Where the money goes

| Part of the price | 5 boards | Share of 33.40 |
|---|---:|---:|
| Fees that are the same for 1 or 50 boards: setup, stencil, nitrogen reflow, hand-soldering labour | 14.31 | 43 % |
| Extended-part fee: J1, J4, Q1-Q3 and U2 are extended parts | 9.27 | 28 % |
| Parts | 4.69 | 14 % |
| Bare boards, purple | 4.00 | 12 % |
| Placing them: SMT assembly 0.63, manual assembly (through-hole J1, J4 legs) 0.50 | 1.13 | 3 % |

- **The board itself is cheap; the order is not.** Two thirds of the price are fixed fees and the
  extended-part fee, which barely change with the number of boards. Ten boards would cost far less
  than twice as much.
- **Extended parts.** The four extended lines cost 9.27 in fees but only 3.54 in parts. A basic part
  in place of the BSS138 (Q1-Q3) would save one fee.
- **The most expensive part** is U2, the TPS2116 power switch: 0.38 a board.

## The order page

![JLCPCB charge details for TDV2USB, 5 boards](images/tdv2usb-jlcpcb-quote.png)

![JLCPCB BOM step with the price of every part](images/tdv2usb-jlcpcb-bom-prices.png)

## Not included

- Shipping, customs and tax.
- The LOLIN module and the printed case (see "A finished adapter").
- Prices move. This is JLCPCB's quote on the day, not an invoice: the order page has the last word.

## Estimating another order

`hardware/kicad/tools/jlcpcb_cost_estimate.py` adds up JLCPCB's published Economic PCBA fees
([PCB Assembly Cost: What Does the Price Include?](https://jlcpcb.com/help/article/pcb-assembly-price))
and the part prices for a board file and a BOM, for any number of boards. It is an estimate: for
this board it came to 33.18 for assembly and parts, where JLCPCB's quote was 29.40.
