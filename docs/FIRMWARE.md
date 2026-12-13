# TDV2USB firmware

C11 for the LOLIN S2 Mini and S3 Mini, in `src/TDV2USB`. State: builds for both modules, key map
tested on the PC. **Not yet run on a module or with a keyboard.**

| File | What |
|---|---|
| `tdv_line.c` | Serial line: 2400 baud in, 600 baud out |
| `tdv_decoder.c` | Bytes from the keyboard to events |
| `tdv_keymap.c` | Key code to PC key |
| `TDV2USB.ino` | Main program. C++ only because the Arduino USB classes are |
| `../tests/test_keymap.c` | Checks every key in keyboard ROM 965313, plain, with Shift and with Ctrl |

## How it behaves

- It is a USB keyboard and a USB serial port at once. While a PC program has the serial port open,
  that program gets the raw bytes and nothing is typed. Bytes it sends go to the keyboard (lamps,
  beep).
- Each byte becomes one press and release. The keyboard repeats by itself while a key is held
  (after about 0.8 s, then every 50 ms), so holding a key works for text. Programs that need to
  know how long a key is held, such as games, will not work.
- Ctrl and Shift alone send nothing from the keyboard, so the PC never sees them alone.
- Keys go by position; the PC's keyboard layout picks the character. With a Norwegian layout the
  Tandberg signs that sit elsewhere on a PC ($ on Shift+4, ^ ~ and @ `) give the PC's sign.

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
arduino-cli compile --fqbn esp32:esp32:lolin_s2_mini TDV2USB
arduino-cli compile --fqbn esp32:esp32:lolin_s3_mini:USBMode=default TDV2USB
cmake -S tests -B <build folder> -G Ninja && cmake --build <build folder> && ctest --test-dir <build folder>
```

The S3 must use `USBMode=default`; in the other mode it cannot be a USB keyboard, and the build stops.
