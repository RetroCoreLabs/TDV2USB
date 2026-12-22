# Test plan: the TDV 1200 keyboard on an ESP32-S3 breadboard

From an empty desk to a keyboard that answers the ESP32: what to install, how to load the code, how to
test the code before any keyboard wire is connected, then the keyboard itself. Every test has a number,
what to do, and what counts as a pass. Write the results in the sheet at the end.

**State, 2026-12-22: written, not yet run.** The probe program builds for the S3 Mini and the S2 Mini
(Arduino ESP32 core 3.3.12, no warnings). The check script `src/tools/probe_check.py` was tried only
against a simulated probe, not a real module.

| Phase | What | Needs | About |
|---|---|---|---|
| [A](#phase-a-load-the-code) | Load the probe program | the module and a USB cable | 20 min the first time |
| [B](#phase-b-test-the-code-on-the-bare-module) | Test the code on the bare module | one jumper wire | 5 min |
| [C](#phase-c-the-shifter-no-keyboard) | Wire the shifter, test it without the keyboard | the breadboard as in [BREADBOARD.md](BREADBOARD.md), a multimeter | 20 min |
| [D](#phase-d-the-keyboard) | The keyboard | the keyboard and its cable | 30 min |

Do the phases in order: each one only adds one new thing, so a fault shows up where it was made.

## Before you start

On the PC:

1. **Arduino IDE 2** (arduino.cc).
2. **The ESP32 boards**: File > Preferences > "Additional boards manager URLs", add
   `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`.
   Then Tools > Board > Boards Manager, search "esp32" (by Espressif Systems), install version
   **3.3.12** (what the project builds with; a later 3.x should also work).
3. **Python 3 with pyserial** for the check script: `pip install pyserial`.
4. **This repository**: `git clone https://github.com/RetroCoreLabs/TDV2USB.git`, or "Download ZIP" on
   GitHub.

On the bench: the parts list in [BREADBOARD.md](BREADBOARD.md#parts), one extra jumper wire for the
loopback tests, a multimeter.

## Phase A: load the code

| Test | Do | Pass |
|---|---|---|
| A-01 | Plug the S3 Mini into the PC (nothing else wired). | A new COM port appears (Device Manager > Ports, or the port list in the IDE). |
| A-02 | Open `src/TDV1200Probe/TDV1200Probe.ino`. Tools > Board: **LOLIN S3 Mini**. Tools > USB CDC On Boot: **Enabled**. Tools > Port: the new COM port. Sketch > Verify. | "Done compiling", no errors. |
| A-03 | Sketch > Upload. | "Hard resetting via RTS pin..." at the end. Press the module's RST button once. |
| A-04 | Tools > Serial Monitor, line ending **Newline**. Type `i`, Enter. | `TDV1200Probe 1`, `module: S3 Mini, data out IO11, data in IO13, reset IO12`, `OK`. |

S2 Mini instead: board **LOLIN S2 Mini**, same settings; A-04 then shows `module: S2 Mini ...`.

**From the command line** instead of the IDE (the same `arduino-cli` the IDE uses):

```
arduino-cli core update-index --additional-urls https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
arduino-cli core install esp32:esp32@3.3.12 --additional-urls https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
arduino-cli board list
arduino-cli compile --fqbn esp32:esp32:lolin_s3_mini:CDCOnBoot=cdc src/TDV1200Probe
arduino-cli upload  --fqbn esp32:esp32:lolin_s3_mini:CDCOnBoot=cdc -p COM7 src/TDV1200Probe
```

(`board list` shows the port; COM7 is an example. S2 Mini: `--fqbn esp32:esp32:lolin_s2_mini`.)

If the upload does not start, see the FAQ: "Upload fails".

## Phase B: test the code on the bare module

Nothing but the module and, for B-02, one jumper. **Close the IDE's serial monitor first**: only one
program can have the port open.

| Test | Do | Pass |
|---|---|---|
| B-01 | `python src/tools/probe_check.py COM7` | P-01 to P-06 all PASS: identity, watching off, settings 2400 8N1 with no errors, six wrong commands each answered `ERR`, the reset line set low and high, a reset pulse. |
| B-02 | `python src/tools/probe_check.py COM7 --loop module`; when asked, put a jumper from **IO11 to IO13** (S2 Mini: IO11 to IO9). Both are 3.3 V pins: this is safe. | L-01 (six bytes come back unchanged at 2400, 9600 and 600 baud), L-03 (the power-up test runs and stops at step 2, `TEST result 4`, because a wire only echoes), L-04 (no receive errors) all PASS. |
| B-03 | In the serial monitor: `r 0`, measure IO12 to GND; `r 1`, measure again. | about 0 V, then about 3.3 V. |

B-02 passing means the code, the UART and both data pins work. From here on a problem is in the wiring
or the keyboard, not in the code.

The script writes everything it sent and received to `probe-log-<date>-<time>.txt` in the folder it was
run from.

## Phase C: the shifter, no keyboard

Wire the shifter as in [BREADBOARD.md](BREADBOARD.md#wiring), **without the keyboard plugged in** and
**without the optional 1.5 kohm** (fit it after C-03 if you want it).

| Test | Do | Pass |
|---|---|---|
| C-01 | Before USB goes in: shifter **LV** goes to **3V3**, **HV** to **VBUS**. Check twice: swapped, they put 5 V on the ESP32's pins. | LV wire on 3V3, HV wire on VBUS. |
| C-02 | USB in. Measure each socket wire to GND (red). | white 4.75 to 5.25 V; yellow about 5 V; green about 5 V; black about 5 V; blue nothing. |
| C-03 | `python src/tools/probe_check.py COM7 --loop shifter`; when asked, a jumper from **HV1 to HV2** on the shifter (the 5 V side). | L-02 at all three speeds, L-03, L-04 PASS: both channels of the shifter pass data, 3.3 V to 5 V and back. |
| C-04 | Serial monitor: `r 0`, measure black to GND; `r 1`, again. | near 0 V, then about 5 V: the reset channel works. Leave it at `r 1`. |
| C-05 | Optional: fit the 1.5 kohm from HV2 to GND (and lift the module's 10 kohm on HV2, or use 1.0 kohm: [BREADBOARD.md](BREADBOARD.md#wiring)). Measure IO13 to GND. | below 0.8 V. |

## Phase D: the keyboard

Unplug USB before plugging in the keyboard; plug USB back in after. The steps are explained in more
detail in [BREADBOARD.md, "Steps"](BREADBOARD.md#steps).

| Test | Do | Pass, and what to write down |
|---|---|---|
| D-01 | Power only: keyboard on white and red, meter (amps) in series with white. | Write down the current. The keyboard beeps or lights a lamp once, or does nothing; it must not beep without end. |
| D-02 | Measure white to red at the socket with the keyboard on. | 4.75 V or more. Below: stop, use a stronger USB port or a powered hub (FAQ). |
| D-03 | Connect green. Measure green to red. | near 5 V (a normal serial line at rest). Near 0 V: try `r 0`; still 0 V: stop (FAQ). |
| D-04 | Connect black and yellow. `python src/tools/probe_check.py COM7 --keyboard` | K-05 PASS: the power-up test passes at one reset level. The script prints which level and what that means for the firmware. Write it down. |
| D-05 | (in the same run) press keys for 20 seconds when the script asks. | K-07 PASS: bytes arrive. |
| D-06 | Serial monitor, at the reset level that worked: press A, 1, Return, STRYK, P1, F1, Space, Shift, one at a time. | One or more `RX` lines per key. Write down each key's bytes. |
| D-07 | `s 05`, `s 06`, `s 07`, `s 08`, `s 09`, `s 0A`, `s 0B`, `s 12`, `s 27`, `s 02`, `s 04`, one at a time. | Write down what happens: a lamp, a beep, an answer (`RX`), or nothing. |
| D-08 | Only with the 1.5 kohm: `a 1`, unplug the keyboard, plug it back in. | `KEYBOARD ... GONE`, then `BACK`, then `OK`, and the module's LED lights. |

If D-04 fails at both levels: the FAQ, "The power-up test never passes".

## Results sheet

Copy into [TDV1200-KEYBOARD.md](TDV1200-KEYBOARD.md) with the date when done. Attach the log files.

| Test | Result | Value / notes |
|---|---|---|
| A-04 module and core version | | |
| B-01 | | |
| B-02 | | |
| B-03 IO12 at 0 / 1 (V) | | |
| C-02 white / yellow / green / black (V) | | |
| C-03 | | |
| C-04 black at 0 / 1 (V) | | |
| C-05 IO13, no keyboard (V), if fitted | | |
| D-01 current (mA), what the keyboard did | | |
| D-02 5 V at the keyboard (V) | | |
| D-03 green at rest (V) | | |
| D-04 reset level that runs the keyboard; bytes sent by itself | | |
| D-04 speed that works | | |
| D-06 A / 1 / Return / STRYK / P1 / F1 / Space / Shift | | |
| D-07 05 06 07 08 09 0A 0B 12 27 02 04 | | |
| D-08 GONE / BACK / OK | | |

## FAQ

**No COM port appears when the module is plugged in.**
The cable may be a charging-only cable: try another. Then put the S3 Mini in download mode: hold the
button marked 0, press and release RST, release 0. It should now show as a port ("USB JTAG/serial debug
unit" or similar). No driver is needed on Windows 10 and 11.

**Upload fails ("Failed to connect", "No serial data received", "port is busy").**
Close the serial monitor and any script using the port. Put the module in download mode (above) and
upload again. After the upload press RST once: the port may get a new number, pick it again.

**Compile error "Set USB CDC On Boot to Enabled".**
Tools > USB CDC On Boot > Enabled. The probe talks to the PC over that port.

**Compile error "The probe is wired for the LOLIN S2 Mini (ESP32-S2) or S3 Mini (ESP32-S3)".**
The wrong board is selected: Tools > Board > LOLIN S3 Mini (or LOLIN S2 Mini).

**The serial monitor shows nothing, commands get no answer.**
Line ending must be "Newline" (or "Both NL & CR"). Press RST on the module. Check the right port is
selected. The speed setting of the monitor does not matter.

**`i` says S2 Mini but I have an S3 Mini (or the other way round).**
The code was built for the other board. Select the right board, upload again. The pins differ, so the
wiring would not match.

**`probe_check.py` says "cannot open COM7".**
Wrong port name, the serial monitor is still open, or pyserial is missing (`pip install pyserial`).

**The loopback (B-02) gets nothing back.**
The jumper is on the wrong pins: check the silkscreen on the module (IO11 and IO13; S2 Mini IO11 and
IO9). If B-01 passed, the code itself runs.

**The loopback through the shifter (C-03) gets nothing back, but B-02 passed.**
The shifter is not powered right: LV must read 3.3 V and HV 5 V. The jumper must be on HV1 and HV2, not on
LV pins. The 1.5 kohm must not be fitted during this test: it pulls the joined line too low.

**The keyboard beeps without end.**
Its supply is too low: it stays in reset below about 4.65 V. Measure white to red. Use a USB port that
gives more current, a powered hub, or a short thick USB cable.

**The power-up test never passes, at either reset level.**
In this order:
1. Green at rest (D-03) must be near 5 V.
2. Speed: try `b 1200`, `b 4800`, `b 600`, `b 9600`, each followed by `t`. `x` shows the receive error
   counts: frame errors going up mean the speed or the frame is wrong.
3. Frame: `f 8N2`, `f 8E1`, `f 8O1`, each followed by `t`.
4. Yellow and green swapped: the keyboard's output would then meet the shifter's output. Unplug, check the
   socket positions with the meter against [the measured pinout](TDV1200-KEYBOARD.md#measured-pinout-of-the-rj12-socket).
5. Press a key: if `RX` lines come for keys but the test fails, the keyboard works and only the test
   bytes differ from the terminal ROM's. Write down what came back.

**Bytes arrive but look random, `x` counts frame errors.**
Wrong speed or frame: as above.

**`KEYBOARD GONE` and `BACK` flip back and forth.**
Watching is on without the 1.5 kohm, or with the module's 10 kohm still on HV2. Type `a 0`, or fix the
resistor ([BREADBOARD.md](BREADBOARD.md#wiring)).

**The S3 Mini's LED never lights.**
It lights only when watching is on (with the 1.5 kohm) and the test has passed. It needs the ESP32 core 3.x.

**Can I use the TDV2USB adapter firmware for this?**
No. `src/TDV2USB` is for the TDV 2200 S keyboard: it does not drive the reset wire and does not know this
keyboard's protocol.

**Can I use an S2 Mini?**
Yes: IO9 instead of IO13, IO7 instead of IO12, board "LOLIN S2 Mini". Everything else is the same.

**Can I damage something?**
Never connect a keyboard wire straight to an ESP32 pin: 5 V can destroy it. The shifter's LV side goes to
3.3 V, its HV side to 5 V; swapped, it puts 5 V on the ESP32. Unplug USB before changing wires.

**What do I send back after the test?**
The filled-in results sheet and the `probe-log-*.txt` files.
