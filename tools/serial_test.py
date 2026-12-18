#!/usr/bin/env python3
"""WingForce hardware serial test harness (115200 8N1)."""
import argparse
import re
import sys
import time

import serial


def read_until_line(ser, timeout, quiet=0.08):
    deadline = time.time() + timeout
    buf = bytearray()
    quiet_deadline = None
    while time.time() < deadline:
        if ser.in_waiting:
            buf.extend(ser.read(ser.in_waiting))
            quiet_deadline = time.time() + quiet
        elif quiet_deadline is not None and time.time() >= quiet_deadline:
            break
        if b"\n" in buf and quiet_deadline is None:
            quiet_deadline = time.time() + quiet
        time.sleep(0.01)
    return bytes(buf)


def send(ser, cmd, wait=0.7, line=True):
    ser.reset_input_buffer()
    time.sleep(0.02)
    ser.write((cmd + ("\r\n" if line else "\r\n")).encode("ascii"))
    ser.flush()
    return read_until_line(ser, wait)


def decode(data):
    return data.decode("utf-8", errors="replace").replace("\r", "\\r").replace("\n", "\\n")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--port", default="COM4")
    ap.add_argument("--baud", default=115200, type=int)
    ap.add_argument("--boot-wait", default=0.5, type=float)
    ap.add_argument("--allow-protection", action="store_true")
    ap.add_argument("--allow-config-write", action="store_true")
    ap.add_argument("--full", action="store_true")
    args = ap.parse_args()

    ser = serial.Serial(args.port, args.baud, timeout=0.1)
    failures = []

    def check(name, cond, detail):
        print(("PASS " if cond else "FAIL ") + name + (" :: " + detail if detail else ""))
        if not cond:
            failures.append(name)

    try:
        time.sleep(args.boot_wait)
        boot = ser.read(ser.in_waiting or 0)
        print("--- boot/residual ---")
        print(decode(boot))
        ser.reset_input_buffer()

        idn = send(ser, "*IDN?")
        txt = idn.decode("utf-8", errors="replace")
        check("*IDN?", "WINGSTUDIO 12V-2X6 Ti V1.0" in txt, decode(idn).strip())

        cfg_raw = send(ser, "READCONFIG?")
        cfg_txt = cfg_raw.decode("utf-8", errors="replace").strip()
        parts = cfg_txt.split(",")
        check("READCONFIG? field count", len(parts) == 10, f"fields={len(parts)} raw={decode(cfg_raw)}")
        if len(parts) == 10:
            fmt_ok = (
                re.match(r"^-?\d+$", parts[0]) is not None
                and re.match(r"^-?\d+$", parts[3]) is not None
                and all(re.match(r"^-?\d+\.\d{2}$", parts[i]) is not None for i in (1, 2, 4, 5, 6, 7, 8, 9))
            )
            check("READCONFIG? format", fmt_ok, cfg_txt)
            print(f"  config: ScreenRotation={parts[0]} ShuntResistance={parts[1]} CurrCorrectRate={parts[2]} FanControlType={parts[3]} FanOnTMP={parts[4]} AlarmTMP={parts[5]} AlarmCurrent={parts[6]} AlarmTimeOut={parts[7]} ProtectionCurr={parts[8]} ProtectionTMP={parts[9]}")

        sd_raw = send(ser, "SENSORDATA?")
        sd_txt = sd_raw.decode("utf-8", errors="replace").strip()
        fields = sd_txt.split(",")
        check("SENSORDATA? field count", len(fields) == 15, f"fields={len(fields)} raw={decode(sd_raw)}")
        bad = [f for f in fields if not re.match(r"^-?\d+\.\d{2}$", f)]
        check("SENSORDATA? 2-decimal fields", len(fields) == 15 and not bad, f"raw={decode(sd_raw)}")

        time.sleep(1.5)
        st_raw = send(ser, "WF:STATUS?", wait=1.0)
        st_txt = st_raw.decode("utf-8", errors="replace").strip()
        check("WF:STATUS?", st_txt.startswith("WF:STATUS ") and len(st_txt.splitlines()) == 1, st_txt)

        diag_raw = send(ser, "WF:DIAG?", wait=1.0)
        diag_txt = diag_raw.decode("utf-8", errors="replace").strip()
        check("WF:DIAG?", diag_txt.startswith("WF:DIAG "), diag_txt)
        m = re.search(r"rate=(\d+)", diag_txt)
        if m:
            print(f"  measured rate_hz={m.group(1)}")
            check("measured rate >= 90 Hz", int(m.group(1)) >= 90, f"rate={m.group(1)}")

        time.sleep(0.3)
        sd2 = send(ser, "SENSORDATA?")
        sd2_txt = sd2.decode("utf-8", errors="replace").strip()
        check("SENSORDATA? stable after sampling", len(sd2_txt.split(",")) == 15, decode(sd2))

        send(ser, "WARNINGON", wait=0.5)
        time.sleep(0.35)
        diag_warn = send(ser, "WF:DIAG?", wait=1.0).decode("utf-8", errors="replace")
        check("WARNINGON set test_warning", "test_warning=1" in diag_warn, diag_warn.strip())
        send(ser, "WARNINGOFF", wait=0.5)
        time.sleep(0.35)
        diag_warn2 = send(ser, "WF:DIAG?", wait=1.0).decode("utf-8", errors="replace")
        check("WARNINGOFF clear test_warning", "test_warning=0" in diag_warn2, diag_warn2.strip())
        if args.allow_protection:
            send(ser, "PROTECTIONON", wait=0.5)
            time.sleep(0.3)
            st = send(ser, "WF:STATUS?", wait=1.0).decode("utf-8", errors="replace")
            check("PROTECTIONON sense_cut", "sense_cut=true" in st or "protection=true" in st, st.strip())
            send(ser, "PROTECTIONOFF", wait=0.5)
            time.sleep(0.5)
            st2 = send(ser, "WF:STATUS?", wait=1.0).decode("utf-8", errors="replace")
            check("PROTECTIONOFF released", "sense_cut=false" in st2, st2.strip())

        if args.allow_config_write:
            orig = send(ser, "READCONFIG?").decode("utf-8", errors="replace").strip()
            vals = orig.split(",")
            if len(vals) == 10:
                # write same values back using legacy syntax to avoid calibration overwrite
                same = ",".join(vals)
                ser.reset_input_buffer()
                ser.write(("CONFIG:" + same + "\r\n").encode("ascii"))
                ser.flush()
                time.sleep(0.8)
                again = send(ser, "READCONFIG?").decode("utf-8", errors="replace").strip()
                check("CONFIG: same-values roundtrip", again == orig, f"before={orig} after={again}")

        if args.full:
            raw = send(ser, "WF:SCAN?", wait=11.0)
            print("--- WF:SCAN? ---")
            print(decode(raw))

        print(f"\nResult: {len(failures)} failure(s)")
        if failures:
            print("Failed:", ", ".join(failures))
            return 1
        return 0
    finally:
        ser.close()


if __name__ == "__main__":
    sys.exit(main())
