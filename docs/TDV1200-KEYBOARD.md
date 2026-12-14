# The TDV 1200 keyboard

Ronny's keyboard is a TDV 1200 type with an RJ12 plug. The circuit in [HARDWARE.md](HARDWARE.md) and
the firmware so far are for the TDV 2200 S keyboard. **Do not connect a TDV 1200 keyboard to them.**

No schematic, pinout or manual page for this connector has been found (searched 2026-12-14: both
TDV 1200 user guides, the programmer's guide, the TDV 2200 and 2215 papers, and the web).

## What is known

| Fact | Where it comes from |
|---|---|
| 6-contact RJ socket on the keyboard's board | Photo [KBD] |
| Board: "RUBY KEYBOARD MK2", order no. 967032, revision 2. Processor marked 967144-1, 11.0 MHz crystal | Photo [KBD] |
| Beside the socket sits a CD74HC244, an ordinary 5 V logic buffer. No RS-422 chip on the board | Photo [KBD] |
| "967032 needs firmware 967144, and uses a serial interface" | Deskthority wiki [DT] |
| Same key board (967043) as the later TDV 5010 PC keyboard | Deskthority wiki [DT] |
| The terminal sets its one single-line serial chip (MC68B50, U28) to 8 data bits, no parity, 1 stop bit, clock divided by 16 (value 95h) | Terminal ROM 967200, address F000:0D6C, and the chip's data sheet |
| Just before that it makes a 38400 Hz signal in the chip beside it (MC2681: 3.6864 MHz / 16 / 6) | ROM, F000:0D4D to 0D5E, and the data sheet |
| In the terminal, next to U28: a shielded connector J6, an open-collector buffer 7407 and two filter coils | Photo [CPU] |

## Guesses, NOT VALIDATED

- U28 is the keyboard line and J6 the keyboard socket. The photo and the ROM point that way.
- Speed from the keyboard: 38400 / 16 = **2400 baud**, the same as the TDV 2200. A 74LS107 beside
  U28 can divide by 4, which would give 600 baud to the keyboard, again as on the TDV 2200. The wire
  from the 38400 Hz signal to U28 has not been traced.
- The signals are single 5 V logic wires, not pairs. Then the RS-422 chip is not used at all, and the
  ESP32 needs a level shifter (3.3 V to 5 V) in its place.
- The key codes look like the TDV 2200's: the terminal ROM handles A0-A7, FB, CA and DE/DF.

## Measure this

Keyboard **unplugged**. Open it and find the 20-pin chip marked 74HC244 beside the RJ socket. If it
is not there, stop and take a photo: it is then another version.

First find the wire for each contact of the loose 6P6C socket: step 2 in
[MEASURE-FIRST.md](MEASURE-FIRST.md). Then beep, with the keyboard's own cable plugged in:

| Socket contact | Wire colour | Beeps to 74HC244 pin | Ohm to pin 20 (+5 V) | Ohm to pin 10 (GND) |
|---|---|---|---|---|
| 1 | | | | |
| 2 | | | | |
| 3 | | | | |
| 4 | | | | |
| 5 | | | | |
| 6 | | | | |

How to read it:

- A filter coil sits in the power wires: a few ohms or less to pin 20 or pin 10 is the supply.
- Pins 2, 4, 6, 8, 11, 13, 15, 17 are inputs: a contact there carries data **to** the keyboard.
- Pins 3, 5, 7, 9, 12, 14, 16, 18 are outputs: a contact there carries data **from** the keyboard.
- A resistor may sit in between: no beep, but some tens or hundreds of ohms. Write it down.
- Two contacts may be the same signal. Beep the contacts against each other too.

A sharp photo of both sides of the board around the socket helps as much as the table.

## Sources

- [KBD] [Photos of a TDV 1200 keyboard and terminal](https://terminals-wiki.org/wiki/index.php/Tandberg_TDV_1200), keyboard board photos of 2023-02-05
- [CPU] Same page, processor board photos of 2020-07-09
- [DT] [Deskthority wiki, TDV 5000 series](https://deskthority.net/wiki/Tandberg_Data_TDV_5000_Series), parts table
