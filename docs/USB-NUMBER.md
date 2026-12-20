# Own USB number

The adapter now uses the ESP32 core's default vendor and product numbers, shared with other devices.
Programs find it by name, so nothing waits for this. Decided 2026-12-14: ask Espressif first, use
pid.codes if a number of our own is needed later. Apply when the hardware works.

## First: Espressif (vendor number 303A)

Open a "PID request" issue at [espressif/usb-pids](https://github.com/espressif/usb-pids). No number is
picked by us; the next free one is given after approval. The form asks for:

- what the device is: "USB adapter that lets a Tandberg TDV terminal keyboard work on a PC";
- the chip: ESP32-S2 and ESP32-S3;
- why the default is not enough: terminal programs must recognise the adapter safely;
- company name and a link: RetroCore Labs, this repository.

They may say no: their page says devices with standard drivers normally do not need an own number.

## Later, if needed: pid.codes (vendor number 1209)

| What they ask for | TDV2USB |
|---|---|
| Public source code | Yes |
| LICENSE file with an open source licence | Yes, MIT |
| Board design files published too (schematic and layout) | Yes since 2026-12-19: the KiCad project of the rev 1 board is in `hardware/kicad/rev1` |
| An open licence that covers the board as well | **To decide.** The board is drawn; the repository has one licence file, MIT, and nothing says separately what covers the hardware |

A number from 2000 to FFFF that is not in [their list](https://pid.codes/1209/). 0000-1FFF is reserved.
One request read took 38 days (18 October to 25 November 2026). It is a pull request to
[pidcodes.github.com](https://github.com/pidcodes/pidcodes.github.com) with two new files:

`org/RetroCoreLabs/index.md`

```
---
layout: org
title: RetroCore Labs
site: https://retrocorelabs.github.io
---
Hardware and software that keeps old computers and terminals in use.
```

`1209/<number>/index.md`

```
---
layout: pid
title: TDV2USB
owner: RetroCoreLabs
license: MIT
site: https://github.com/RetroCoreLabs/TDV2USB
source: https://github.com/RetroCoreLabs/TDV2USB
---
USB adapter for Tandberg TDV terminal keyboards: a USB keyboard and a USB serial port.
```

Rules: [pid.codes/howto](https://pid.codes/howto/).
