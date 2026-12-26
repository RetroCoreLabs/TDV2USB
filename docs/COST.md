# What a TDV2USB costs to make

JLCPCB's own quote for **five boards** with the parts fitted, read from its order page on
2026-12-26: the price of the bare boards, every assembly fee and the price of every part.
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
| LOLIN S2 Mini or S3 Mini (JLCPCB does not sell or fit it) | about 2-5 (S2) or 5-10 (S3), prices seen 2026-12-20 |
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

<details markdown="1">
<summary>The estimate made before the quote (2026-12-20)</summary>

Made from JLCPCB's published Economic PCBA fees and a copy of its parts list, before the board was
quoted. It came to 33.18 for assembly and parts; the quote is 29.40.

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

#### Parts in the estimate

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

#### How the estimate was made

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

</details>
