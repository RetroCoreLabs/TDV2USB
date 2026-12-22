# The TDV 1200 keyboard

![The TDV 1200 series keyboard, Norsk Data model, seen from above](images/tdv1200-keyboard-top.jpg)

Ronny's keyboard, photographed 2026-12-20. The label underneath reads "Keyboard TDV 1200 Series,
Item No. 7672" (type and item number written in by hand), serial 12 019894 87, with a warranty grid
for 1986 to 1990. The top carries the Norsk Data name. The cable plugs into an RJ12 socket on the
back edge, beside one of the feet.

![The underside of the keyboard with its label](images/tdv1200-keyboard-underside-label.jpg)
![The label: Keyboard TDV 1200 Series, Item No. 7672](images/tdv1200-keyboard-label.jpg)
![The RJ12 socket on the back edge of the keyboard](images/tdv1200-keyboard-rj12-socket.jpg)

Ronny has a TDV 1200 terminal with this RJ12 keyboard, and a TDV 2200 whose keyboard plug is not
checked yet. ND 246 is the name of a TDV 2200/9S *terminal* (Wikipedia, Deskthority), whose keyboard
has a 9-pin plug; ND-322 is the name of a graphics terminal. Neither is the name of this keyboard. Ronny's keyboard is a TDV 1200 type with an RJ12 plug. The circuit in [HARDWARE.md](HARDWARE.md) and
the firmware so far are for the TDV 2200 S keyboard. **Do not connect a TDV 1200 keyboard to them.**

What exists for this keyboard, 2026-12-20:

| What | State |
|---|---|
| The rev 1 board, drawn from the pinout below | Drawn and checked, not built: [hardware/README.md](../hardware/README.md) |
| `src/TDV1200Probe`, a bench program for the S2 Mini | Sends any byte to the keyboard, drives the reset line, logs every byte that comes back. Its wiring and commands are in the head of `src/TDV1200Probe/TDV1200Probe.ino`. Builds; no result with the keyboard is recorded here yet |
| Adapter firmware and key map for this keyboard | Not written. They wait for what the probe finds |

No schematic or manual page for this connector has been found (searched 2026-12-14: both TDV 1200
user guides, the programmer's guide, the TDV 2200 and 2215 papers, and the web). The pinout below
was measured instead.

## Measured pinout of the RJ12 socket

Ronny's beep test on his Tiny Keyboard (967003 rev 3), 2026-12-19, with the keyboard unplugged and
a 6-wire RJ12 breakout cable. Position 1 is the leftmost contact when the socket on the board is seen
from the top as in Ronny's photos of that day. The colours are those of his breakout cable.

| Position | Breakout wire | Path on the keyboard board | Signal |
|---|---|---|---|
| 1 | white | 967100 chip (Intel D8751H) pin 40 | +5 V |
| 2 | yellow | 2nd resistor beside the socket, TC74HC244P pin 11 in, pin 9 out, D8751H pin 10 (serial in, RXD) | **data, terminal to keyboard** |
| 3 | green | TC74HC244P pin 5 out, from pin 15 in, from D8751H pin 11 (serial out, TXD) | **data, keyboard to terminal** |
| 4 | red | D8751H pin 20, TC74HC240P pin 10 | chip ground |
| 5 | black | 3rd resistor beside the socket, TC74HC244P pin 17 in, pin 3 out, R6, diode CR1, D8751H pin 9 (RST) | **reset, terminal to keyboard** |
| 6 | blue | the earth tab with the black wire; **not** joined to chip ground | case earth |

The 74HC244 pin functions are from TI's SN74HC244 data sheet (2Y3 on pin 5 driven by 2A3 on pin 15,
2Y1 on pin 9 by 2A1 on pin 11, 2Y4 on pin 3 by 2A4 on pin 17).

**So the TDV 1200 keyboard has no TRANS+/- and REC+/- pairs.** Each signal is one wire at 5 V logic
level, buffered by the 74HC244, and there is a reset line from the terminal that the TDV 2200
keyboard does not have.

Not measured yet: the values of the two resistors, which way CR1 points, and the speed and level of
the signals with the terminal on.

### The 90-degree PCB socket for the adapter

Ronny's 6P6C right-angle PCB socket (AliExpress), beeped 2026-12-19. Held with the opening towards
you and the six pins on top, the pins stand in two rows of three. The keyboard's own cable, plugged
into the keyboard at one end and this socket at the other, carries the signals straight through: +5 V
(D8751H pin 40) reached the front-right pin and ground (D8751H pin 20) the back-middle pin, as the
table below predicts. The other four follow from the breakout-cable beep test; they were not beeped
through the keyboard cable.

| Socket pin | Breakout colour | Signal |
|---|---|---|
| front-right | white | +5 V |
| back-right | yellow | data, adapter to keyboard |
| front-middle | green | data, keyboard to adapter |
| back-middle | red | ground |
| front-left | black | reset, adapter to keyboard |
| back-left | blue | case earth |

**The terminal supplies the power.** Breakout plugged straight into the TDV 1200's keyboard socket,
terminal on, 2026-12-19: white to red measured **+5.16 V**.

There is no standard that fixes how a PCB footprint numbers these pins, so the board layout must follow
this table, not a library footprint's pin numbers, unless the two have been compared.

## Ronny's keyboard

The board inside, "Tiny Keyboard", order no. 967003, revision 3 (Ronny's photos of 2026-12-14 and
2026-12-19):

![The controller board in the opened keyboard](images/tdv1200-keyboard-board.jpg)
![J1, the RJ12 socket on the board, with the beeper and the earth clip](images/tdv1200-keyboard-board-j1.jpg)
![The D8751H processor with its 967100 label, and the TC74HC244P and TC74HC240P buffers](images/tdv1200-keyboard-board-chips.jpg)
![The Intel D8751H processor, label 967100 -3-](images/tdv1200-keyboard-board-processor.jpg)
![The board name: Tandberg Data A.S, Tiny Keyboard, order no. 967003, revision 3](images/tdv1200-keyboard-board-name.jpg)

The underside, whole and around J1:

![The underside of the controller board](images/tdv1200-keyboard-board-underside.jpg)
![The underside of the controller board around J1](images/tdv1200-keyboard-board-underside-j1.jpg)

Read from Ronny's four photos of the opened keyboard, 2026-12-14:

| Part | Marking |
|---|---|
| Board | Tandberg Data, K31600-2, order no. **967003**, revision 3 |
| U1, processor | Intel D8751H, label 967100 -3- |
| U2 | TC74HC240P, inverting logic buffer, week 49 of 1986 |
| U3 | TC74HC244P, logic buffer, week 20 of 1987 |
| U4 | 74HC154, picks the key column |
| U6 | MC1455P, the timer for the beeper |
| J1 | RJ socket with 6 contacts |
| U5 | Not found in the photos |
| Beside J1 | two 33 ohm resistors, R10, R13, R18, coil L3, C9 22 uF |
| RS-422 chip | **None.** None in the photos of the top side, and Ronny looked: no chips on the underside |

More photos from Ronny, 2026-12-19:

| Part | Marking |
|---|---|
| Board name | Printed beside U4: "TANDBERG DATA A.S, **TINY KEYBOARD**" |
| ST1 | Green jumper block, two jumpers, beside U1 and crystal Y1. What it sets is not known |
| Key board (the large board the switches sit on) | "TINY", C23972-F8101-C1-53-26 |

The D8751H keeps its program inside the chip, in memory that can be erased; the label covers the
window. Whether the C23972 number is a Siemens part number (it would fit the Siemens switches) is a
guess, NOT VALIDATED.

**Another TDV 1200 keyboard board exists.** A 2023 photo in Ronny's own photo folder (not in this
repository) shows "TANDBERG DATA A/S ... RUBY KEYBOARD", REV 2, with an AMD 967144-1 "(C) INTEL
1980" processor, CD74HC244E, CD74HC240E, CD74HC154E, an 11.0 MHz crystal, an RJ12 socket J2 and a
second connector beside it. It has no RS-422 chip either. Whether its RJ12 contacts match the Tiny
board's is not known.

The TDV 2200 keyboard schematic (Tandberg part no. 391170, October 1980) is **not** this keyboard:
it has an 8035 with a 2716, 26LS31 and 26LS32 line chips, and a 7-contact J2 (+5 V, REC, REC
inverted, TRANS, TRANS inverted, GND, housing).

A photo of a keyboard numbered 967003 in the RetroTerm documents shows the Norsk Data model with the
same NOTIS keys as the TDV 2200 S (STRYK, KOPI, FLYTT, P1-P8, F1-F8).

**The photos do not show which contact carries what.** The copper from J1 runs under the parts and on
the underside. The beep test of 2026-12-19 settled it: "Measured pinout" at the top of this page.

### What the sintran.com photos add

sintran.com has photos of both sides of the same board type, 967003 (revision 2; Ronny's is
revision 3) [S967]. Read from those photos on 2026-12-14, not measured:

| Contacts of J1 | Where the copper goes |
|---|---|
| One | Wide copper to C9 and the coil L3: power. Whether +5 V or ground is not settled |
| Two | Each to its own 33 ohm resistor: signal wires. Direction not settled |
| Three | Continue on the component side, not traced |

The same page calls the board **"TDV-1200 keyboard", keyboard item type 8720**, with 114 keys on
**Siemens D11-K6** switches.

These photos did not settle which contact is which. The beep test of 2026-12-19 did: "Measured
pinout" at the top of this page.

The book that should hold the TDV 1200 schematics is **ND-721100, "Maintenance & Parts Manual for
ND-110140"** (ND-110140 is the TDV 1200). It is listed in ND's service handbook; no copy has been
found, and whether it holds the keyboard schematic is not known.

## What is known about the TDV 1200 line

| Fact | Where it comes from |
|---|---|
| A later keyboard board, 967032, "uses a serial interface" and has no RS-422 chip either | Deskthority wiki [DT], photo [KBD] |
| The terminal sets its one single-line serial chip (MC68B50, U28) to 8 data bits, no parity, 1 stop bit, clock divided by 16 (value 95h) | Terminal ROM 967200, address F000:0D6C, and the chip's data sheet |
| Just before that it makes a 38400 Hz signal in the chip beside it (MC2681: 3.6864 MHz / 16 / 6) | ROM, F000:0D4D to 0D5E, and the data sheet |
| In the terminal, next to U28: a shielded connector J6, an open-collector buffer 7407 and two filter coils | Photo [CPU] |

Guesses, NOT VALIDATED:

- U28 is the keyboard line and J6 the keyboard socket.
- Speed from the keyboard: 38400 / 16 = **2400 baud**, as on the TDV 2200. Speed to the keyboard: 600
  baud, if the 74LS107 beside U28 divides by 4.
- (Settled 2026-12-19 by the beep test above: one 5 V wire per direction, through the 74HC244, not
  the 74HC240; no pairs.)
- Q1 to Q3 are probably the beeper circuit, as on the TDV 2200 schematic (BC489B, BC548B, BC558).
- The key codes are those of the TDV 2200 S.
- Ronny's older board works like the later one and like this terminal.

## The protocol, read from the terminal's program

Read on 2026-12-19 from the TDV 1200 terminal ROM 967200 in Ghidra (program `/TDV1200-main` in the
RetroGhidra project). Addresses are in that program. "Read" means the instructions were read;
"guess" means not proven. Chip register meanings are from memory, not checked against a data sheet.

**This is not the TDV 2200 scheme.** The 2200 command list in [FIRMWARE.md](FIRMWARE.md) does not apply.

**The line.** The keyboard line is the serial chip at ports 80h (control/status) and 81h (data). The
port is read; that it is the keyboard is a strong guess (its traffic is a self-test, lamp pairs and key
codes). Set-up writes 03h then 95h to port 80h (F000:0D67-0D6F): 8 data bits, no parity, 1 stop bit,
clock divided by 16. The clock is 38400 Hz from the MC2681 beside it (F000:0D4D-0D5E), so **2400 baud**
(guess). Whether both directions use the same clock is wired on the terminal board, not set in the
program.

**From the keyboard** (receive interrupt, F000:18E4; normal state F000:9C7A; read):

| Byte | Meaning |
|---|---|
| bits 0-6 | key number |
| bit 7 set | key released |
| FFh | an answer follows: up to 3 ASCII digits (guess: an id or version), or a status code 01h-0Fh |
| FEh | a key number follows (special handling; the terminal may answer 12h) |

**To the keyboard** (every byte through F000:081C, which waits for the transmit register to be empty):

| Byte | Use |
|---|---|
| 01h | reset/test; the keyboard answers FF ..., then the terminal sends 1Dh |
| 05h/06h, 07h/08h | sent in pairs as a toggle (guess: a lamp on/off, for example CAPS) |
| 09h/0Ah, 0Bh, 12h, 27h, 02h, 04h | sent; what the keyboard does with them is not known |

**Power-up test** (F000:0840-08CB, read; the helper at F000:08D6 sends one byte and waits for the answer):

| Step | Terminal sends | Keyboard answers | Result |
|---|---|---|---|
| 1 | 01h | 01h or 06h-0Fh | go on; anything else gives result 6 |
| 2 | 11h | 12h | go on to step 3 |
| 2 | 11h | 13h | result 2 |
| 2 | 11h | anything else | result 4 |
| 3 | 10h | 10h | **result 0: pass** |
| 3 | 10h | 11h | result 3 |
| 3 | 10h | anything else | result 5 |

**Reset.** The program pulses no output that looks like a keyboard reset. The only candidate is the
serial chip's RTS bit: F000:0DBA writes 95h (RTS on) or D5h (RTS off) to port 80h (bytes read). It is
95h after start-up and pulsed only for microseconds in two places, one of them when the code C0h is
received. Whether RTS is wired to the keyboard's reset contact is not known; the terminal may also reset
the keyboard only at power-on, in hardware. The TDV2USB adapter will drive reset from a GPIO; the level
and pulse length must be measured (an oscilloscope on the reset contact while the terminal starts).

## Step 1: find the six signals

**Done for Ronny's Tiny Keyboard on 2026-12-19: the result is "Measured pinout" at the top of this
page.** The sheet below is kept for another keyboard: the Ruby board, another revision, or a second
Tiny board to compare.

Cable out, no power. Meter on beep, then on ohm where it does not beep.

**Contact names.** Look at the open socket J1 on the board. **K1 is the contact nearest the beeper
and the coil L3. K6 is the one nearest the earth clip with the black wire.**

**Finding the pins.** U1 has its notch at the end by the coil L1. Pin 1 is at that end, on the side
facing U3. Pins 1 to 20 run along that side towards the crystal. Pin 40 is across from pin 1.
Check: pin 20 of U1 must beep to pin 10 of U3.

| Contact | U1 pin 40 (+5 V) | U1 pin 20 (GND) | U1 pin 10 (data in) | U1 pin 11 (data out) | Earth clip |
|---|---|---|---|---|---|
| K1 | | | | | |
| K2 | | | | | |
| K3 | | | | | |
| K4 | | | | | |
| K5 | | | | | |
| K6 | | | | | |

Then the two 33 ohm resistors beside J1. This decides between one wire and a pair:

| Resistor | End 1 beeps to contact | End 2 beeps to U2 pin |
|---|---|---|
| nearest L3 | | |
| nearest C9 | | |

U2 outputs are pins 3, 5, 7, 9, 12, 14, 16 and 18; inputs are 2, 4, 6, 8, 11, 13, 15 and 17. Both resistors
on outputs: the keyboard sends on a pair. One on an output: probably one wire each way.

Write "beep" or the ohms in each box. A power wire may go through a coil: a few ohms or less. A data
wire may go through a resistor, or through U2, U3 or a transistor. If no contact reaches pin 10 or 11,
try every pin of U2 and U3 and write down which one answers.

**A sharp photo of the underside of the board around J1 would show most of this.**

Then the loose 6P6C socket: plug the keyboard's cable into J1 and into the loose socket, and beep each
coloured wire to K1-K6. Do not expect the same order: many such cables reverse it.

| Contact | K1 | K2 | K3 | K4 | K5 | K6 |
|---|---|---|---|---|---|---|
| Wire colour | | | | | | |

## Step 2: breadboard

Step 1 found one 5 V wire per direction, so this drawing applies. NOT VALIDATED: no result from it
is written down here. It has no reset wire; the probe program's wiring adds one (IO7 through the shifter to position
5) and the same 1.5 kohm pull-down as rev 1 on the line from the keyboard, so that an unplugged
keyboard reads low (an earlier version of this page used a 10k/20k divider instead; dropped so the
bench matches the board, see "Decided for rev 1"). Use the wiring in the head of `src/TDV1200Probe/TDV1200Probe.ino`
when the probe is the program on the module.

```
S2 Mini                  level shifter module             loose 6P6C socket
                         (4 channels, BSS138)
3V3  ------------------- LV          HV ---+------------- +5 V wire
VBUS (USB 5 V) ----------------------------+
GND  ------------------- GND        GND ----------------- GND wire
GPIO9  (S3: GPIO13) <--- LV1        HV1 <---------------- data from the keyboard
GPIO11 ----------------> LV2        HV2 ----------------> data to the keyboard
```

- **This drawing is for single wires only**, which is what step 1 found on the Tiny board. A
  keyboard that sends on a pair needs another circuit.
- Never a MAX232: its RS-232 voltages can destroy the keyboard.
- The small BSS138 modules fit this slow line. The TXS0108E from the HDLCGW breadboard may work too, but
  it is picky about extra resistors and capacitors on the wire, and the terminal end has both.
- Never a keyboard wire straight into the ESP32: 5 V can destroy it.

In this order:

1. Nothing plugged in: +5 V to GND in the loose socket must not be near 0 ohm.
2. Module on USB, keyboard not connected: the socket shows 5 V on the right wire, with the right sign.
3. Only +5 V and GND to the keyboard. A short beep or a lamp is a good sign. Measure the current and
   the 5 V at U1 pins 40 and 20. Below 4.75 V: stop.
4. Volts to GND on the two data wires at rest. Near 5 V is the normal rest state of a serial line.
   **Near 0 V means the line is inverted: the firmware must then be changed first.**
5. Connect only "data from the keyboard". Open the TDV2USB serial port, send `R`, press A. A code must
   come each time. Write down the codes for A, 1, Return, STRYK, P1 and F1.
6. Last, "data to the keyboard": the lamps and the beep.

The present firmware can be used for step 5. It already listens at 2400 baud, 8 bits, no parity.

## Step 3: the real board

Drawn on 2026-12-19, before any breadboard result was written down here: rev 1, in
[hardware/README.md](../hardware/README.md). It is not built yet. What became of each planned part:

| Planned | On rev 1 |
|---|---|
| S2 or S3 Mini | The same |
| 6P6C socket for boards, its pins on the signals found in step 1 | EVERCOM 5301-6P6C (C3097716). The footprint's pad numbers were checked against its drawing. The AliExpress socket that was beeped has its rows the other way round and does not fit the board as wired |
| 2 x BSS138 and 4 x 10 kohm, one shifter per direction | 3 x BSS138: the third is for the reset line. The line from the keyboard is pulled down with 1.5 kohm on the keyboard side, so an unplugged keyboard reads low |
| 6 solder bridges or a pin row between socket and circuit, to fix a wrong contact order without a new board | **Not there.** The socket is wired straight to the circuit: a wrong order means a new board. The only jumper is JP1, for the case earth |
| 100 nF and 22 uF on the 5 V wire | C2 and C1, at the socket |
| The cable type printed on the board | The contact list is printed on the back: 1 +5V, 2 data to keyboard, 3 data from keyboard, 4 GND, 5 reset to keyboard, 6 earth |

Added since the plan: a second USB-C socket (J4) for an external 5 V supply, a power mux that picks
between it and the module's USB 5 V, and three LEDs.

### Decided for rev 1 (2026-12-22)

Several sessions worked on this board. These are the choices that stand; the bench wiring follows them.

**Data from the keyboard: a BSS138 channel with 1.5 kohm to GND on the 5 V side (Q3, R5, R6 10k to
3.3 V).** Not the 10k/20k divider. Both see an unplugged keyboard as a low line; the shifter is
already on the drawn board. Worked out, not measured:

- Keyboard sends high: the TC74HC244P drives 5 V, the BSS138 is off, R6 holds IO9 at 3.3 V. The
  chip drives 5 V / 1.5 kohm = 3.3 mA into R5, well inside what a 74HC244 output can give.
- Keyboard sends low: the BSS138 pulls IO9 to about 0 V.
- No keyboard: R5 pulls the 5 V side low and the BSS138 turns on. IO9 ends near
  3.3 V x 1.5k / (10k + 1.5k) = 0.43 V, below the ESP32-S2 low limit of 0.25 x 3.3 V = 0.83 V
  (from memory of the ESP32-S2 data sheet, not looked up), so it reads low.

**Power: as drawn** (USB-C J4, the TPS2116 mux, the LEDs). The keyboard's current is still not
measured.

**Reset (black wire): R3 10k up to 5 V, Q2 BSS138 from IO7. No change to the board.** Worked out from
the measured path, not measured: black goes through the TC74HC244P, which does not invert, then R6
and CR1 to pin 9 (RST) of the 967100 chip (Intel D8751H). An 8051-family chip is held in reset while
RST is high. So, if CR1 passes that way (its direction is not checked):

- IO7 low: Q2 pulls black low, the keyboard runs;
- IO7 high, or the ESP32 still starting up: R3 pulls black high, the keyboard is held in reset.

That is a working circuit, as long as the firmware drives IO7 low to let the keyboard run. Being
held in reset while the ESP32 starts does no harm. The terminal's program fits this too (GUESS,
NOT VALIDATED: that its ACIA RTS output is wired to black at all): it keeps RTS low in normal use (reading 95h and D5h as MC6850 control words, bits 6-5: 00 RTS low, 10 RTS high; from memory of that data sheet, not looked up)
and makes it high only briefly ("The protocol, read from the terminal's program"). The probe's
`r 0` / `r 1` then `t` settle which level lets the keyboard answer.

The board is drawn for the keyboard's own cable, plugged straight from the keyboard into the adapter:
that cable carried +5 V and ground straight through when it was beeped ("The 90-degree PCB socket
for the adapter" above).

## Sources

- [KBD] [Photos of a TDV 1200 keyboard and terminal](https://terminals-wiki.org/wiki/index.php/Tandberg_TDV_1200), keyboard board photos of 2023-02-05
- [CPU] Same page, processor board photos of 2020-07-09
- [DT] [Deskthority wiki, TDV 5000 series](https://deskthority.net/wiki/Tandberg_Data_TDV_5000_Series), parts table
- [S967] [sintran.com, keyboard board 967003](http://www.sintran.com/sintran/hardware/hw-terminal/nd-967003.html), photos of both sides
