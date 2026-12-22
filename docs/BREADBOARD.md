# Breadboard test: TDV 1200 keyboard to an ESP32-S3 (LOLIN S3 Mini)

The first time the keyboard meets an ESP32. The circuit is the rev 1 board's, built from a level-shifter
module and loose parts, so what is learnt here holds for the board. The S2 Mini works the same way; its
pins are in the last column of the wiring table.

**State, 2026-12-22: written, not yet done.** Nothing on this page has been tried on the bench. The probe
program builds for both modules (Arduino ESP32 core 3.3.12, no warnings) but has not run on either.

**To run the test: [TESTPLAN.md](TESTPLAN.md)** - installing the tools, loading the code, testing the code
on the bare module and through the shifter before the keyboard, numbered tests, a results sheet and a FAQ.
This page is the circuit and the reasons behind it.

![Wiring: LOLIN S3 Mini to a BSS138 level shifter to the RJ12 breakout, every wire coloured by its signal, the keyboard cable in its own colours](images/breadboard-s3-wiring.svg)

## In short

1. Wire it as the picture: 3V3 to LV, VBUS to HV and to the white wire, GND to both GNDs and the red
   wire, IO11 / IO12 / IO13 through channels 1 / 3 / 2 to yellow / black / green. Blue stays loose.
   **No resistor and no soldering needed**: the 1.5 kohm in the picture is optional (see the note under
   "Wiring").
2. Upload `src/TDV1200Probe` (board "LOLIN S3 Mini", USB CDC On Boot: Enabled), open the serial monitor.
   Without the 1.5 kohm, type `a 0` first: the probe then stops looking for the keyboard by itself.
3. No keyboard yet: measure the six wires (step 2 below).
4. Plug in the keyboard.
5. Type `r 0`, then `t`. **`TEST result 0: pass`** means the keyboard works on the ESP32. Then press keys and write down what `RX` shows.

Anything else: the steps below say what each result means.

## What the test is for

Every point below is still open. Write each answer in the results table at the end.

1. How much current the keyboard draws, and whether a PC's USB port can feed it.
2. Whether the data line from the keyboard rests high (a normal serial line) or low (inverted).
3. Which level on the reset wire lets the keyboard run. Worked out, not measured: low runs, high holds it
   in reset ("Decided for rev 1" in [TDV1200-KEYBOARD.md](TDV1200-KEYBOARD.md)).
4. Whether the keyboard answers the terminal's power-up test (01, 11, 10) at 2400 baud, 8N1.
5. The codes the keys send, and what the bytes to the keyboard do (lamps, beep).

**Use the probe, not the adapter firmware.** `src/TDV2USB` is written for the TDV 2200 S keyboard: it
neither drives the reset wire nor knows the TDV 1200 protocol. With the reset wire held high by the
shifter, the keyboard would probably stay silent. The probe, `src/TDV1200Probe`, drives every wire by hand
from the PC and logs every byte. The TDV 1200 firmware is written from the results of this test.

## Parts

| Part | Note |
|---|---|
| LOLIN S3 Mini | or an S2 Mini |
| 4-channel BSS138 level-shifter module | the common "I2C level converter": pins LV, HV, GND and LV1-4 / HV1-4, a 10 kohm pull-up on every pin of both sides. 3 channels are used |
| Optional: 1.5 kohm or 1.0 kohm resistor | only to see the keyboard being unplugged (R5 on the board); the note under "Wiring" |
| Optional: soldering iron, fine tweezers or a scalpel | only with the 1.5 kohm, to lift the module's 10 kohm on HV2 |
| Loose 6P6C socket with wires (type 623K) | for the keyboard's own cable |
| Breadboard and jumper wires | |
| Multimeter | volts, and amps up to at least 1 A |
| USB cable and a USB port that gives 500 mA or more | a powered hub is safer than a laptop port |

## Wiring

**Never a keyboard wire straight into the ESP32: 5 V on a pin can destroy it.** Every data wire goes
through the shifter.

> **Note: the 1.5 kohm from HV2 to GND is optional.**
> It does one thing: with no keyboard plugged in it pulls the line low, so the ESP32 can tell
> "unplugged" from "plugged in and idle" (both are high without it). Key codes, the power-up test and the
> reset test work the same with or without it. The board has it (R5) so the adapter can see a keyboard
> unplugged and plugged back in.
>
> - **Without it (simplest):** nothing to fit and nothing to solder. Type `a 0` in the probe once, or it
>   will run its keyboard test every 3 s whether a keyboard is there or not. Run the test by hand with `t`.
> - **With it:** the module's own 10 kohm from HV2 to 5 V spoils it (the line then sits at about 0.96 V
>   with no keyboard, not clearly low; "The module's extra pull-up" below). Either lift that 10 kohm:
>   module unplugged, find the resistor marked `103` that reads about 10 kohm between the HV2 pin and the
>   HV pin, lift one end with the iron (or cut its track), check HV2 to HV now reads open, write "HV2 10k
>   removed" on the module. Or keep the module as it is and use 1.0 kohm instead of 1.5 kohm (about
>   0.69 V). Step 2 checks it: IO13 below 0.8 V with no keyboard.

Positions and colours are the measured ones for Ronny's keyboard cable ([TDV1200-KEYBOARD.md, "Measured
pinout of the RJ12 socket"](TDV1200-KEYBOARD.md#measured-pinout-of-the-rj12-socket)). A loose socket
can have its contacts in another order: beep each wire to its position before connecting anything.

| RJ12 position | Wire | Signal | Shifter | S3 Mini | S2 Mini | Rev 1 board part |
|---|---|---|---|---|---|---|
| 1 | white | +5 V to the keyboard | HV | VBUS | VBUS | KBD_SUPPLY |
| 2 | yellow | data to the keyboard | HV1 / LV1 | IO11 | IO11 | Q1, R1, R2 |
| 3 | green | data from the keyboard | HV2 / LV2 (optional: 1.5 kohm from HV2 to GND, the note above) | IO13 | IO9 | Q3, R5, R6 |
| 4 | red | ground | GND (both sides) | GND | GND | GND |
| 5 | black | reset to the keyboard | HV3 / LV3 | IO12 | IO7 | Q2, R3, R4 |
| 6 | blue | case earth | not connected | - | - | JP1 open |

And: shifter LV to the module's 3V3 pin. HV4 / LV4 unused. The picture at the top shows the same.

### The module's extra pull-up on the green wire

Only with the optional 1.5 kohm. The board has no pull-up on the 5 V side of the green line, the module has one (10 kohm to 5 V on HV2).
With no keyboard plugged in, IO13 then sits at about

    (3.3 V / 10k + 5 V / 10k) / (1/10k + 1/10k + 1/1.5k) = 0.96 V

instead of the board's 0.43 V. That is above the ESP32's low limit (0.25 x 3.3 V = 0.83 V), so the probe
cannot tell reliably that the keyboard is unplugged. Worked out, not measured. Check it in step 2 below;
if IO13 reads above 0.8 V, do one of:

- remove the 10 kohm from HV2 to HV on the module (the board's circuit exactly: 0.43 V), or
- use 1.0 kohm instead of 1.5 kohm to GND (about 0.69 V; the keyboard then drives 5 mA into it, which its
  74HC244 can do).

This only matters for noticing an unplugged keyboard. Data from the keyboard passes either way.

The module's pull-ups on the other two channels are the board's R1/R2 and R3/R4: nothing to change.

## The probe program

Arduino IDE with the ESP32 core 3.x (3.3.12 is what the project builds with):

| Setting | S3 Mini | S2 Mini |
|---|---|---|
| Board | LOLIN S3 Mini | LOLIN S2 Mini |
| USB CDC On Boot | Enabled | Enabled |

Open `src/TDV1200Probe/TDV1200Probe.ino` and upload. If the upload does not start, hold the module's
button 0, press and release RST, release 0, and upload again; then press RST once when it is done.

Open the serial monitor (any speed, line ending "Newline"). `i` must answer:

```
TDV1200Probe 1
module: S3 Mini, data out IO11, data in IO13, reset IO12
OK
```

`?` lists the commands. The ones used here:

| Command | Does |
|---|---|
| `x` | settings and receive error counts |
| `r 0` / `r 1` | hold the reset wire low / high |
| `t` | the terminal's power-up test: sends 01, 11, 10 and waits for each answer |
| `s 05` | send bytes (hex) |
| `b 1200` | change the line speed |
| `a 0` / `a 1` | stop / start watching for the keyboard being plugged in and out |

Every byte from the keyboard prints as `RX <ms> <hex>`, every byte sent as `TX <ms> <hex>`. The probe
starts with the reset wire **high**.

## Steps

Do them in this order. Stop at the first one that does not come out as written.

### 1. Socket, no power

Nothing plugged into the module's USB. Meter on ohms across socket positions 1 and 4 (white, red), with
the keyboard plugged into the socket: not near 0 ohm. Then without the keyboard: open.

### 2. Module on USB, no keyboard

| Measure to GND | Expected |
|---|---|
| position 1, white | 4.75 to 5.25 V |
| position 2, yellow | about 5 V (the line to the keyboard rests high) |
| position 3, green | near 0 V with the 1.5 kohm; without it about 5 V (the module's pull-up) |
| position 5, black | about 5 V (reset high) |
| IO13 on the module | with the 1.5 kohm: below 0.8 V, else see "The module's extra pull-up". Without it: about 3.3 V |
| position 6, blue | nothing connected |

`r 0`: position 5 goes to near 0 V. `r 1`: back to 5 V. Leave it at `r 1`.

### 3. Power only

Unplug USB. Put the meter (amps) in series with the white wire, or plug the keyboard in with only white
and red connected. Plug in USB.

- Write down the current. MAMMUX's notes say it may be close to 500 mA (not measured).
- Measure the 5 V at the keyboard (U1 pins 40 and 20, or white to red at the socket). **Below 4.75 V:
  stop.** The keyboard resets itself below about 4.65 V. Use a stronger USB port or a powered hub.
- A short beep or a lamp at power-on is a good sign; write down what happens.

### 4. Green wire: the line's rest level

Connect green as in the table. Volts on position 3 with the keyboard plugged in:

- **near 5 V**: a normal serial line at rest. Go on.
- **near 0 V**: the line is inverted or the keyboard is not running. Try `r 0` and measure again. Still
  near 0 V: stop, the probe and the firmware assume a normal line.

With the 1.5 kohm and watching on, the probe prints `KEYBOARD ... BACK` when the line goes high and,
0.2 s later, runs the test by itself. With the reset wire not connected yet that test cannot pass;
`FAILED` and a retry every 3 s is expected. `a 0` stops the retries. Without the 1.5 kohm, watching
should already be off (`a 0`).

### 5. Reset wire

Connect black. The probe still holds it high.

1. `r 1`, then `t`. Expected if high is reset: no answers (`no answer in 500 ms`, `TEST result 6`).
2. `r 0`, wait a second (the keyboard starts; it may send bytes by itself, write them down), then `t`.

| Outcome | Meaning |
|---|---|
| `r 0` + `t` passes, `r 1` + `t` gets nothing | active-high reset, as worked out. The board is right as drawn |
| `r 1` + `t` passes, `r 0` + `t` gets nothing | active-low reset: the firmware must hold IO12 high, the board still works |
| both get answers | the wire is not a reset, or the keyboard ignores it |
| neither gets answers | go on to step 6 before deciding: the yellow wire is not connected yet |

### 6. Yellow wire: the power-up test

Connect yellow. Use the level from step 5 that lets the keyboard run (`r 0` if unsure), then `t`.

```
TX ... 01
RX ... 01          (or 06 to 0F)
TX ... 11
RX ... 12
TX ... 10
RX ... 10
TEST result 0: pass, as the terminal reads it
OK
```

If there is no pass:

- `x`: frame errors counting up mean a wrong speed. Try `b 1200`, `b 4800`, `b 600`, `b 9600`, each with
  `t`. The terminal ROM points at 2400 for data from the keyboard (guess: 600 for data to it).
- Answers but other values: write them down, they are the terminal's result numbers 2 to 6.
- No answers at any speed: swap nothing yet; check position 2 with the meter while sending `s 55 55 55`
  (the voltage should dip).

With the 1.5 kohm fitted: when `t` passes, `a 1` turns watching on: unplugging the keyboard must print `GONE`, plugging it back in
`BACK` and then `OK` (if the reset level stays as set), and the module's LED lights (S3 Mini: the RGB LED,
white). Without the resistor, skip this; the LED stays off.

### 7. Keys

Press each key below once and write down the `RX` bytes. Bit 7 set should mean "released" (read from the
terminal ROM, not tried).

### 8. Bytes to the keyboard

Send each and write down what the keyboard does (lamp, beep, an answer):

`s 05`, `s 06`, `s 07`, `s 08`, `s 09`, `s 0A`, `s 0B`, `s 12`, `s 27`, `s 02`, `s 04`

05/06 and 07/08 are sent in pairs by the terminal; a lamp on/off is the guess.

## Results

Copy this table into [TDV1200-KEYBOARD.md](TDV1200-KEYBOARD.md) when it is filled in, with the date.

| What | Result |
|---|---|
| Module, core version | |
| 1.5 kohm fitted? IO13 with no keyboard (V) | |
| Keyboard current (mA) | |
| 5 V at the keyboard (V) | |
| Green at rest (V) | |
| Reset level that lets it run | |
| Speed that works | |
| Answers to 01, 11, 10 | |
| Bytes sent by itself after reset | |
| A | |
| 1 | |
| Return | |
| STRYK | |
| P1 | |
| F1 | |
| Space | |
| Shift (alone) | |
| 05 / 06 | |
| 07 / 08 | |
| 09 / 0A / 0B | |
| 12 / 27 / 02 / 04 | |
| Unplug / replug seen (GONE / BACK / OK), only with the 1.5 kohm | |
