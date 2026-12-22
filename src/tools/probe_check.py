#!/usr/bin/env python3
"""
probe_check.py - checks the TDV1200Probe program on a module, before and after the keyboard.

    python src/tools/probe_check.py COM7                      the checks that need no wiring
    python src/tools/probe_check.py COM7 --loop module        and the loopback, jumper IO11-IO13
    python src/tools/probe_check.py COM7 --loop shifter       and the loopback, jumper HV1-HV2
    python src/tools/probe_check.py COM7 --keyboard           the keyboard test (docs/TESTPLAN.md, K tests)

Needs pyserial (pip install pyserial). Every line to and from the probe is written to a log file
(probe-log-<date>-<time>.txt in the current folder, or --log FILE), so a run can be read afterwards.
The test numbers are the ones in docs/TESTPLAN.md. The exit code is 0 when every check passed.

The probe ends every command with a line "OK" or a line starting "ERR"; lines starting RX, TX,
RESET, KEYBOARD, JUNK or TEST can come at any time (see the head of src/TDV1200Probe).
"""

import argparse
import datetime
import sys
import time

IDENTITY = "TDV1200Probe 1"
LOOP_BYTES = [0x55, 0xAA, 0x00, 0xFF, 0x01, 0x80]


class Probe:
    def __init__(self, port, log):
        import serial  # pyserial; imported here so --help works without it

        self.link = serial.Serial(port, 115200, timeout=0.05)
        self.log = log
        self.pending = []

    def _write_log(self, direction, text):
        stamp = datetime.datetime.now().strftime("%H:%M:%S.%f")[:-3]
        self.log.write(f"{stamp} {direction} {text}\n")
        self.log.flush()

    def _read_line(self, deadline):
        while time.monotonic() < deadline:
            raw = self.link.readline()
            if raw:
                line = raw.decode("ascii", "replace").strip()
                if line:
                    self._write_log("<", line)
                    return line
        return None

    def settle(self, seconds=1.0):
        """Read and log whatever the probe prints by itself (start-up, keyboard events)."""
        lines = []
        deadline = time.monotonic() + seconds
        while True:
            line = self._read_line(deadline)
            if line is None:
                return lines
            lines.append(line)

    def command(self, text, timeout=5.0, after=0.3):
        """Send one command. Returns (ok, reply lines, event lines seen up to `after` s past the end)."""
        self._write_log(">", text)
        self.link.write((text + "\n").encode("ascii"))
        replies, events = [], []
        deadline = time.monotonic() + timeout
        while True:
            line = self._read_line(deadline)
            if line is None:
                return False, replies + ["(no OK or ERR in time)"], events
            if line == "OK" or line.startswith("ERR"):
                events += self.settle(after)
                return line == "OK", replies + [line], events
            (events if line.split(" ")[0] in ("RX", "TX", "RESET", "KEYBOARD", "JUNK") else replies).append(line)

    def close(self):
        self.link.close()


class Run:
    def __init__(self, probe):
        self.probe = probe
        self.failed = 0
        self.passed = 0

    def check(self, number, title, condition, detail=""):
        mark = "PASS" if condition else "FAIL"
        if condition:
            self.passed += 1
        else:
            self.failed += 1
        line = f"{mark}  {number}  {title}" + (f"  -- {detail}" if detail and not condition else "")
        print(line)
        self.probe._write_log("#", line)
        return condition


def received(events):
    return [int(line.split()[2], 16) for line in events if line.startswith("RX ")]


def no_wiring_checks(run, probe):
    ok, replies, _ = probe.command("i")
    run.check("P-01", "identity", ok and replies[:1] == [IDENTITY], " / ".join(replies))
    module = next((line for line in replies if line.startswith("module:")), "module: unknown")
    print(f"      {module}")

    ok, _, _ = probe.command("a 0")
    run.check("P-02", "keyboard watching off", ok)

    ok, replies, _ = probe.command("x")
    text = " ".join(replies)
    run.check("P-03", "settings: 2400 baud, 8N1, no errors",
              ok and "speed 2400" in text and "frame 8N1" in text and "errors: frame 0, parity 0, overflow 0, other 0" in text,
              text)

    for command, title in (("b 10", "speed out of range"), ("s", "send with no bytes"), ("s 1FF", "byte above FF"),
                           ("p 1 0", "pulse of 0 ms"), ("f 7N1", "unknown frame"), ("q", "unknown command")):
        ok, replies, _ = probe.command(command)
        run.check("P-04", f"refused: {title} ({command})", (not ok) and replies[-1].startswith("ERR"), replies[-1])

    for level, title in ((0, "reset line low"), (1, "reset line high again")):
        ok, _, events = probe.command(f"r {level}")
        run.check("P-05", title, ok and any(e.startswith("RESET") and e.endswith(f"level {level}") for e in events),
                  " ".join(events))

    ok, _, events = probe.command("p 0 50")
    levels = [e.split()[-1] for e in events if e.startswith("RESET")]
    run.check("P-06", "reset pulse 0 for 50 ms, then back to 1", ok and levels[-2:] == ["0", "1"], " ".join(events))


def loopback_checks(run, probe, where):
    jumper = "IO11 to IO13 on the module (S2 Mini: IO11 to IO9)" if where == "module" else "HV1 to HV2 on the shifter"
    input(f"\nFit a jumper from {jumper}, nothing else on those pins, then press Enter ")
    probe.command("a 0")
    for speed in (2400, 9600, 600):
        probe.command(f"b {speed}")
        ok, _, events = probe.command("s " + " ".join(f"{value:02X}" for value in LOOP_BYTES), after=0.6)
        back = received(events)
        run.check("L-01" if where == "module" else "L-02", f"loopback at {speed} baud: {len(LOOP_BYTES)} bytes back unchanged",
                  ok and back == LOOP_BYTES, f"got {' '.join(f'{v:02X}' for v in back) or 'nothing'}")
    probe.command("b 2400")
    ok, replies, events = probe.command("t", timeout=8.0)
    text = " ".join(replies)
    run.check("L-03", "power-up test runs its steps (on a loopback it stops at step 2: result 4)",
              ok and "TEST result 4" in text, text)
    ok, replies, _ = probe.command("x")
    run.check("L-04", "no receive errors", ok and "errors: frame 0, parity 0, overflow 0, other 0" in " ".join(replies),
              " ".join(replies))
    input("Remove the jumper, then press Enter ")


def keyboard_checks(run, probe):
    input("\nKeyboard plugged in and every wire connected (docs/BREADBOARD.md)? Press Enter ")
    probe.command("a 0")
    probe.command("b 2400")
    results = {}
    for level in (0, 1):
        probe.command(f"r {level}")
        events = probe.settle(1.5)
        sent_by_itself = received(events)
        ok, replies, _ = probe.command("t", timeout=8.0)
        passed = ok and "TEST result 0" in " ".join(replies)
        results[level] = passed
        print(f"      reset {level}: test {'passes' if passed else 'does not pass'}"
              + (f"; sent by itself: {' '.join(f'{v:02X}' for v in sent_by_itself)}" if sent_by_itself else ""))
    run.check("K-05", "the power-up test passes at one reset level", results[0] or results[1],
              "try the other speeds by hand (docs/TESTPLAN.md, FAQ)")
    if results[0] and not results[1]:
        print("      -> reset is active high, as worked out: the firmware must hold IO12 / IO7 low")
    elif results[1] and not results[0]:
        print("      -> reset is active low: the firmware must hold IO12 / IO7 high")
    elif results[0] and results[1]:
        print("      -> the keyboard answers at both levels: the wire is not a reset, or it is ignored")
    probe.command("r 0" if results[0] or not results[1] else "r 1")
    print("\nPress keys now; 20 seconds. Every byte is logged.")
    events = probe.settle(20.0)
    codes = received(events)
    run.check("K-07", "keys send bytes", len(codes) > 0, "no RX in 20 s")
    print("      " + (" ".join(f"{v:02X}" for v in codes) or "nothing"))


def main():
    parser = argparse.ArgumentParser(description="Checks the TDV1200Probe program (docs/TESTPLAN.md).")
    parser.add_argument("port", help="the module's serial port, for example COM7 or /dev/ttyACM0")
    parser.add_argument("--loop", choices=("module", "shifter"), help="also run the loopback test")
    parser.add_argument("--keyboard", action="store_true", help="also run the keyboard test")
    parser.add_argument("--log", help="log file (default probe-log-<date>-<time>.txt)")
    arguments = parser.parse_args()

    name = arguments.log or datetime.datetime.now().strftime("probe-log-%Y%m%d-%H%M%S.txt")
    with open(name, "w", encoding="utf-8") as log:
        try:
            probe = Probe(arguments.port, log)
        except Exception as error:  # pyserial missing, port busy or wrong
            raise SystemExit(f"cannot open {arguments.port}: {error}")
        probe.settle(1.5)
        run = Run(probe)
        no_wiring_checks(run, probe)
        if arguments.loop:
            loopback_checks(run, probe, arguments.loop)
        if arguments.keyboard:
            keyboard_checks(run, probe)
        probe.close()
    print(f"\n{run.passed} passed, {run.failed} failed. Log: {name}")
    return 1 if run.failed else 0


if __name__ == "__main__":
    sys.exit(main())
