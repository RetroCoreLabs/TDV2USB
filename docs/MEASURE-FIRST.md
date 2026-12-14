# Measure before the board is drawn

**For the TDV 2200 S keyboard.** For a TDV 1200, use only steps 1 and 2 here and then
[TDV1200-KEYBOARD.md](TDV1200-KEYBOARD.md#measure-this).

Keyboard **unplugged from everything** for steps 1 to 4. Multimeter on continuity (beep).

## 1. Look

| Question | Answer |
|---|---|
| Type and item number on the label under the keyboard (expected TDV 2200 S, 4580) | |
| Number of gold contacts in the RJ plug | |
| Width of the plug body in mm | |
| Does the cable come off at the keyboard end? What plug is there? | |
| Marking on the two line chips (expected AM26LS31 and AM26LS32) | |
| Marking on the crystal (expected 5.76 MHz) | |

Stop if the label says TDV 1200, or if there are no such line chips: the circuit in HARDWARE.md is
then wrong for this keyboard.

## 2. Contact numbers

Hold the plug with the gold contacts facing you, the latch on the back and the cable hanging down.
Contact 1 is on the left, 6 on the right.

### With a loose 6P6C socket with wires

Easier than holding a probe on the plug: push the plug into the socket and measure on the six wires.
The wire colours are not a standard, so first beep every wire to its contact inside the empty socket.
Look into the opening with the latch notch down: note the colours from left to right.

| Socket contact, left to right | Wire colour | RJ plug contact (beep with the plug in) |
|---|---|---|
| 1st | | |
| 2nd | | |
| 3rd | | |
| 4th | | |
| 5th | | |
| 6th | | |

Tape the bare wire ends apart before any power is on.

## 3. Beep each contact to the chips

Chip pin 1 is at the notch/dot end, and the numbers run counter-clockwise seen from above.

| Beep to | Signal | RJ contact |
|---|---|---|
| AM26LS31 pin 16 | +5 V | |
| AM26LS31 pin 8 | GND | |
| AM26LS31 pin 2 | TRANS+ | |
| AM26LS31 pin 3 | TRANS- | |
| AM26LS32 pin 2 | REC+ | |
| AM26LS32 pin 1 | REC- | |

A small resistor may sit between a contact and a chip pin. Then there is no beep, but the meter
shows a low value in ohms. Write that value down.

## 4. Check for a short

Resistance from the +5 V contact to the GND contact: ______ ohm. Near 0: stop.

## 5. Listening between a terminal and the keyboard (only if needed)

Steps 1 to 4 give the contact order without a terminal. To see the live signals as well:

```
terminal --cable with a plug at each end--> socket A ==six wires joined== socket B <-- keyboard plug
```

It takes two of the sockets and one 6P6C cable. **Beep the cable first:** many such cables have the
contacts reversed from one end to the other, which would put +5 V on the wrong contact. With
everything joined and the terminal off, contact 1 in the terminal's socket must reach contact 1 of
the keyboard plug, and so on to 6.

Measure signals against the GND wire. Do not connect an ESP32 pin straight to these wires: they can
carry more than the 3.3 V it stands. Go through the MAX3490E or use an oscilloscope.

## 6. Current (only when steps 1 to 4 are filled in)

Bench supply at 5.0 V with a current limit. Start at 300 mA and raise it slowly, to 700 mA at most.
Both limits are GUESSES, NOT VALIDATED. A steady beep means the voltage at the keyboard is too low.

| State | mA | Volts at AM26LS31 pin 16 to 8 |
|---|---|---|
| At rest | | |
| Caps lamp on | | |
| While beeping | | |
