# TDV2USB firmware

C11 for the LOLIN S2 Mini and S3 Mini, in `src/TDV2USB`. State: builds for both modules, key map
tested on the PC. **Not yet run on a module or with a keyboard.**

**This firmware is for the TDV 2200 S keyboard.** It is not the firmware for the rev 1 board, which
is drawn for the TDV 1200 keyboard ([hardware/README.md](../hardware/README.md)): that keyboard has
another protocol and a reset line, and its firmware is not written. What there is for the TDV 1200
is the bench program at the end of this page.

| File | What |
|---|---|
| `tdv_line.c` | Serial line: 2400 baud in, 600 baud out |
| `tdv_decoder.c` | Bytes from the keyboard to events |
| `tdv_keymap.c` | Key code to PC key |
| `tdv_control.c` | What a PC program has switched on over the serial port |
| `TDV2USB.ino` | Main program. C++ only because the Arduino USB classes are |
| `../tests/test_keymap.c` | Checks every key in keyboard ROM 965313, plain, with Shift and with Ctrl |

## How it behaves

- It is a USB keyboard and a USB serial port at once.
- Keys a PC keyboard also has (letters, digits, arrows, Return, TAB, Home, the number pad) always
  type.
- **Special keys send nothing at start.** These are the keys a PC keyboard does not have: STRYK,
  MERK, P1-P8, F1-F8, HJELP, FUNK, SLUTT and the rest marked `true` in `tdv_keymap.c`. A PC program
  switches them on over the serial port. They go silent again when it closes the port.
- Each byte becomes one press and release. The keyboard repeats by itself while a key is held
  (after about 0.8 s, then every 50 ms), so holding a key works for text. Programs that need to
  know how long a key is held, such as games, will not work.
- Ctrl and Shift alone send nothing from the keyboard, so the PC never sees them alone.
- Keys go by position; the PC's keyboard layout picks the character. With a Norwegian layout the
  Tandberg signs that sit elsewhere on a PC ($ on Shift+4, ^ ~ and @ `) give the PC's sign.

## The serial port

A program finds the adapter by these USB names, not by the COM number:

| What | Text |
|---|---|
| Product | `TDV2USB` |
| Manufacturer | `RetroCore Labs` |
| Serial number | the chip's own number, different on every module |
| Name of the serial port itself | `TDV2USB Tandberg TDV 2200 S keyboard` |

Do not look at the USB vendor and product numbers: they are the defaults of the ESP32 core, not
ours, and differ between the S2 and the S3.

Where a program should find the port name (not tried yet with this adapter): on Windows the device
property `DEVPKEY_Device_BusReportedDeviceDesc`, on Linux the file `interface` of the USB interface
under `/sys`. Windows' own list is expected to show only "USB Serial Device".

Open the port with DTR and RTS on, at any speed except 1200 baud. Then send single bytes:

| Byte | What it does |
|---|---|
| `I` | Answers with one line, see below |
| `S` / `s` | Special keys on / off |
| `R` / `r` | Raw codes on / off. While on, key codes go to the port and nothing is typed |
| 00-3F | Passed on to the keyboard (lamps, beep) |
| other | Ignored |

The answer to `I`:

```
TDV2USB protocol=1 firmware=0.1.0 keyboard=TDV2200S-4580 line=ok special=0 raw=0
```

`line=ok` means the adapter's own serial line started. It does not mean a keyboard is plugged in.

## More from MAMMUX, not yet checked or used

Read 2026-12-19 in https://github.com/Mammux/tdv2200kbd (`docs/protocol.md`, `docs/hardware.md`,
`firmware/README.md`). Their facts, not tried with this adapter:

- **Junk bytes at plug-in.** Plugging the 9-pin plug in while powered gives a few junk bytes; the
  keyboard may restart more than once. This firmware would type them. Not handled yet.
- **Is a keyboard there?** Command `2D` makes ROM 965313 answer `AA` (ROM checksum). `2E` is a RAM
  test: `AA` good, `EE` bad. Could turn `line=ok` into "keyboard answers". Not checked in the ROM listing.
- **More commands to the keyboard:** `11`-`18` lamp 1-8 blinks, `20` reset, `21`/`22` click on/off,
  `23` Caps on, `24` beep, `25` all lamps off, `26` lamps 5-8 off, `28`/`29` repeat on/off.
- **A replacement keyboard ROM with press and release codes.** MAMMUX made two images for the 2716 in
  socket U8 (an AT28C16 fits): `965313-0-rawmode.bin` (original, plus raw mode on command `31`) and
  `tdv2200-raw.bin` (raw only). In raw mode, `00`-`7F` is key k pressed and `k + 80` released, and
  `00 xx` gives Shift, Ctrl, Caps, Lock and SLUTT. This would allow games and Ctrl or Shift alone. The
  raw-only ROM is reported working on a real keyboard; the patched one only in their emulator.
- **Licence.** Their Rust programs are now marked MIT in `Cargo.toml`; the repository still has no
  licence file. Read for facts; copy nothing.

Their work is for the 4580 keyboard with the 9-pin plug only, not the TDV 1200 keyboard with the RJ plug.

## PC keys

RetroTerm's own TDV 2200 key map, read backwards: STRYK is Alt+S, MERK Alt+M, P1-P8 are F1-F8,
HJELP F11, FUNK F10, SLUTT End. The full list is in `tdv_keymap.c`.

Chosen here, not in that map: F1-F8 become F13-F20, pad ENTER and pad space the matching PC keys.
LineFeed (D13) has no PC key.

## Limits from the keyboard itself

- Code FE means both "Shift+SLUTT let go" and "Shift+NewParagraph". The decoder goes by what came
  before it. Right after Ctrl+SLUTT, Shift+NewParagraph is therefore lost once.
- Shift+SLUTT sends two codes (B9 and F9), so the PC gets Shift+End and Ctrl+End. Read from the
  ROM, not tried.
- The card reader port is not supported: card data would be typed as keys.
- Keyboards with ROM 965313-1 send `FF` codes for Ctrl+F1 and Ctrl+SLUTT and other codes for
  Shift+arrows (MAMMUX). Those are not in the map: the exact codes are not known.

## Build and test

Arduino ESP32 core 3.3.12, from `src`:

```
arduino-cli compile --fqbn esp32:esp32:esp32s2 TDV2USB
arduino-cli compile --fqbn esp32:esp32:lolin_s3_mini:USBMode=default TDV2USB
cmake -S tests -B <build folder> -G Ninja && cmake --build <build folder> && ctest --test-dir <build folder>
```

The S2 is built as the general `esp32s2` board. The `lolin_s2_mini` choice always starts USB before
our program runs, and then the names above cannot be set.

The S3 must use `USBMode=default`; in the other mode it cannot be a USB keyboard, and the build stops.

## The TDV 1200 probe

`src/TDV1200Probe` is a bench tool, not adapter firmware: it lets a person or a program send any byte
to a TDV 1200 keyboard, change the speed and the frame, drive the reset line, run the terminal's
power-up test, and see every byte that comes back with its time. It also watches whether a keyboard
is plugged in. The wiring and the command list are in the head of
`src/TDV1200Probe/TDV1200Probe.ino`; what is known of the protocol is in
[TDV1200-KEYBOARD.md](TDV1200-KEYBOARD.md).

S2 Mini only, built as the `lolin_s2_mini` board, from `src`:

```
arduino-cli compile --fqbn esp32:esp32:lolin_s2_mini TDV1200Probe
```

It talks to the PC on the module's own USB serial port, so "USB CDC On Boot" must be enabled (the
`lolin_s2_mini` default); the build stops otherwise. It uses the same module pads as the rev 1 board
for the two data lines and reset. Its keyboard LED is the module's own LED (IO15), not the board's
KBD LED.
