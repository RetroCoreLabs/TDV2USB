# Measure before the board is drawn

Keyboard **unplugged from everything** for steps 1 to 4. Multimeter on continuity (beep).

## 1. Look

| Question | Answer |
|---|---|
| Item number on the label under the keyboard (expected 4580) | |
| Number of gold contacts in the RJ plug | |
| Width of the plug body in mm | |
| Does the cable come off at the keyboard end? What plug is there? | |
| Marking on the two line chips (expected AM26LS31 and AM26LS32) | |
| Marking on the crystal (expected 5.76 MHz) | |

Stop if there are no such line chips: the circuit in HARDWARE.md is then wrong for this keyboard.

## 2. Contact numbers

Hold the plug with the gold contacts facing you, the latch on the back and the cable hanging down.
Contact 1 is on the left, 6 on the right.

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

## 5. Current (only when steps 1 to 4 are filled in)

Bench supply at 5.0 V with a current limit. Start at 300 mA and raise it slowly, to 700 mA at most.
Both limits are GUESSES, NOT VALIDATED. A steady beep means the voltage at the keyboard is too low.

| State | mA | Volts at AM26LS31 pin 16 to 8 |
|---|---|---|
| At rest | | |
| Caps lamp on | | |
| While beeping | | |
