# Plan

**Next:** beep the six contacts of the RJ socket:
[TDV1200-KEYBOARD.md](TDV1200-KEYBOARD.md#step-1-find-the-six-signals). Everything below waits for it.

1. Contact order and current measured. Needed for the socket, its wiring and the power part.
2. Circuit, firmware and key map for the TDV 1200, from the measurements. Then a breadboard test: module and the real keyboard. Key codes arrive, a lamp lights, it beeps.
3. Firmware on a real module: the PC sees the keyboard and the serial port with the names in
   [FIRMWARE.md](FIRMWARE.md#the-serial-port). Then with the keyboard.
4. RetroTerm and ndterm find the adapter by its port name and switch the special keys on.
5. Own USB product number: [USB-NUMBER.md](USB-NUMBER.md).
6. KiCad 9 schematic, starting from the HDLCGW module symbol and footprint. Electrical check clean.
7. RJ socket chosen as a real part with an LCSC number. Footprint printed 1:1 and tried with the plug.
8. Board layout: USB at one edge, RJ socket at the other, no copper under the antenna. Design check clean.
9. JLCPCB files: Gerber and drill zip, parts list, placement list. Check chip rotation in their preview.
10. Order a small first batch. Test +5 V and GND on the socket before a keyboard is plugged in.
