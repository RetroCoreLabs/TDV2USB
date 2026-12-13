# Plan

**Next:** fill in [MEASURE-FIRST.md](MEASURE-FIRST.md) on the real keyboard.

1. Contact order and current measured. Needed for the socket, its wiring and the power part.
2. Breadboard test: module, MAX3490E and the real keyboard. Key codes arrive, a lamp lights, it beeps.
3. Firmware on a real module: the PC sees the keyboard and the serial port with the names in
   [FIRMWARE.md](FIRMWARE.md#the-serial-port). Then with the keyboard.
4. RetroTerm and ndterm find the adapter by its port name and switch the special keys on.
5. Own USB product number, so the adapter does not share the ESP32 default with other devices.
6. KiCad 9 schematic, starting from the HDLCGW module symbol and footprint. Electrical check clean.
7. RJ socket chosen as a real part with an LCSC number. Footprint printed 1:1 and tried with the plug.
8. Board layout: USB at one edge, RJ socket at the other, no copper under the antenna. Design check clean.
9. JLCPCB files: Gerber and drill zip, parts list, placement list. Check chip rotation in their preview.
10. Order a small first batch. Test +5 V and GND on the socket before a keyboard is plugged in.
