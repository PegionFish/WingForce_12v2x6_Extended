#!/usr/bin/env python3
"""WingForce REST/WS smoke test against a live device (no third-party deps)."""
import argparse
import base64
import hashlib
import json
import os
import socket
import struct
import sys
import time
import urllib.error
import urllib.request
from urllib.parse import urlencode, urlparse


def req(method, url, body=None, headers=None, timeout=10):
    data = None
    hdrs = dict(headers or {})
    if body is not None:
        if isinstance(body, (dict, list)):
            data = json.dumps(body).encode()
            hdrs.setdefault("Content-Type", "application/json")
        elif isinstance(body, str):
            data = body.encode()
        else:
            data = body
    r = urllib.request.Request(url, data=data, headers=hdrs, method=method)
    try:
        with urllib.request.urlopen(r, timeout=timeout) as resp:
            raw = resp.read()
            return resp.status, raw, dict(resp.headers)
    except urllib.error.HTTPError as e:
        raw = e.read()
        return e.code, raw, dict(e.headers or {})


def j(raw):
    try:
        return json.loads(raw.decode("utf-8", errors="replace"))
    except Exception:
        return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--base", default="http://192.168.4.1")
    ap.add_argument("--allow-protection", action="store_true")
    ap.add_argument("--ota-bin")
    ap.add_argument("--ws", action="store_true")
    args = ap.parse_args()
    base = args.base.rstrip("/")
    fails = []

    def check(name, cond, detail=""):
        print(("PASS " if cond else "FAIL ") + name + (" :: " + str(detail) if detail else ""))
        if not cond:
            fails.append(name)

    # 1 status
    code, raw, _ = req("GET", base + "/api/v1/status")
    st = j(raw)
    check("GET /status 200", code == 200 and isinstance(st, dict), f"code={code}")
    if st:
        print("  status summary:", json.dumps({k: st.get(k) for k in ("api_version", "product", "sampling", "wifi", "alarm", "ota", "history")})[:600])

    # 2 telemetry
    code, raw, _ = req("GET", base + "/api/v1/telemetry")
    tel = j(raw)
    ok_tel = code == 200 and tel and len(tel.get("channels", [])) == 6 and all(c.get("ch") == i + 1 for i, c in enumerate(tel["channels"]))
    check("GET /telemetry 200 6 channels", bool(ok_tel), f"code={code} {raw[:200]!r}")
    if tel:
        print("  telemetry seq/rate:", tel.get("seq"), "skew_ms:", tel.get("skew_ms"), "sense_cut:", tel.get("sense_cut"))

    # 2b TFT screenshot (BMP, row stride 4-aligned; 480x320 or 320x480)
    code, raw, hdrs = req("GET", base + "/api/v1/screenshot", timeout=20)
    if code == 200 and len(raw) >= 54 and raw[:2] == b"BM":
        bw = int.from_bytes(raw[18:22], "little", signed=True)
        bh = int.from_bytes(raw[22:26], "little", signed=True)
        bpp = int.from_bytes(raw[28:30], "little")
        expected = 54 + ((bw * 3 + 3) & ~3) * bh
        check("GET /screenshot BMP", bpp == 24 and len(raw) == expected and {bw, bh} == {480, 320} and "image/bmp" in hdrs.get("Content-Type", ""), f"{bw}x{bh} {len(raw)} bytes")
    else:
        check("GET /screenshot BMP", False, f"code={code} len={len(raw)} {raw[:80]!r}")

    # 3 history
    code, raw, _ = req("GET", base + "/api/v1/history?limit=20&order=desc")
    hist = j(raw)
    check("GET /history 200", code == 200 and isinstance(hist, dict) and isinstance(hist.get("samples"), list), f"code={code} {raw[:160]!r}")
    if hist:
        print("  history count/truncated:", hist.get("count"), hist.get("truncated"))
    code, raw, _ = req("GET", base + "/api/v1/history?from_ms=2000000000&to_ms=1000")
    e = j(raw) or {}
    check("GET /history bad range 400 INVALID_RANGE", code == 400 and e.get("error", {}).get("code") == "INVALID_RANGE", f"code={code} {raw[:160]!r}")

    # 4 config get
    code, raw, _ = req("GET", base + "/api/v1/config")
    cfgresp = j(raw) or {}
    cfg = cfgresp.get("config", {})
    check("GET /config 200 10 legacy keys", code == 200 and all(k in cfg for k in ("ScreenRotation", "ShuntResistance", "CurrCorrectRate", "FanControlType", "FanOnTMP", "AlarmTMP", "AlarmCurrent", "AlarmTimeOut", "ProtectionCurr", "ProtectionTMP")), f"code={code}")
    check("GET /config hides password", "wifi_password" not in cfg, "")

    # 5 config PUT valid (same value for AlarmTMP to avoid changing device)
    alarm_tmp = cfg.get("AlarmTMP", 90)
    code, raw, _ = req("PUT", base + "/api/v1/config", {"AlarmTMP": alarm_tmp, "sampling_profile": "balanced"})
    r = j(raw) or {}
    check("PUT /config valid 200", code == 200 and isinstance(r.get("config"), dict), f"code={code} {raw[:200]!r}")

    # 6 invalid
    code, raw, _ = req("PUT", base + "/api/v1/config", {"ScreenRotation": 9})
    e = j(raw) or {}
    check("PUT /config invalid 422 VALIDATION_FAILED", code == 422 and e.get("error", {}).get("code") == "VALIDATION_FAILED" and e.get("error", {}).get("field") == "ScreenRotation", f"code={code} {raw[:200]!r}")

    # 7 locked profile (do not change the profile if the device is already unlocked)
    unlocked = ((st or {}).get("sampling", {}) or {}).get("unlocked_profiles", [])
    if "performance" in unlocked:
        print("SKIP PUT locked profile: device reports profile already unlocked")
    else:
        code, raw, _ = req("PUT", base + "/api/v1/config", {"sampling_profile": "performance"})
        e = j(raw) or {}
        check("PUT /config locked profile 409 PROFILE_LOCKED", code == 409 and e.get("error", {}).get("code") == "PROFILE_LOCKED", f"code={code} {raw[:200]!r}")

    # 8 warning test
    code, raw, _ = req("POST", base + "/api/v1/actions", {"action": "warning_test", "enable": True})
    check("POST warning_test on 200", code == 200 and j(raw) is not None, f"code={code} {raw[:200]!r}")
    time.sleep(0.2)
    code, raw, _ = req("POST", base + "/api/v1/actions", {"action": "warning_test", "enable": False})
    check("POST warning_test off 200", code == 200, f"code={code} {raw[:200]!r}")

    # 9 protection test (dangerous: really pulls GPIO8 low)
    if args.allow_protection:
        code, raw, _ = req("POST", base + "/api/v1/actions", {"action": "protection_test", "enable": True})
        check("POST protection_test on 200", code == 200, f"code={code} {raw[:200]!r}")
        time.sleep(0.3)
        code, raw, _ = req("GET", base + "/api/v1/status")
        st2 = j(raw) or {}
        check("status shows protection + sense_cut", st2.get("alarm", {}).get("protection") is True and st2.get("alarm", {}).get("sense_cut") is True, str(st2.get("alarm")))
        code, raw, _ = req("POST", base + "/api/v1/actions", {"action": "protection_test", "enable": False})
        check("POST protection_test off 200", code == 200, f"code={code}")
        time.sleep(0.3)
        code, raw, _ = req("POST", base + "/api/v1/actions", {"action": "release_protection"})
        check("POST release_protection 200", code == 200, f"code={code} {raw[:200]!r}")

    # 10 errors
    code, raw, _ = req("GET", base + "/api/v1/nope")
    check("unknown path 404 JSON", code == 404 and (j(raw) or {}).get("error", {}).get("code") == "NOT_FOUND", f"code={code} {raw[:160]!r}")
    code, raw, _ = req("POST", base + "/api/v1/actions", {"action": "rm -rf"})
    check("unknown action 400 UNKNOWN_ACTION", code == 400 and (j(raw) or {}).get("error", {}).get("code") == "UNKNOWN_ACTION", f"code={code} {raw[:160]!r}")

    # 11 rate limit telemetry
    codes = []
    for _ in range(50):
        c, _, _ = req("GET", base + "/api/v1/telemetry")
        codes.append(c)
    check("rate limit produces 429", 429 in codes, f"codes={sorted(set(codes))} n429={codes.count(429)}")

    # 12 OTA optional
    if args.ota_bin:
        raw_bin = open(args.ota_bin, "rb").read()
        code, raw, _ = req("POST", base + "/api/v1/ota", raw_bin, {"Content-Type": "application/octet-stream", "Content-Length": str(len(raw_bin))}, timeout=60)
        print("OTA POST:", code, raw[:300])
        check("POST /ota octet-stream 200", code == 200 and (j(raw) or {}).get("state") == "done", f"code={code}")

    # 13 WS
    if args.ws:
        parse = urlparse(base)
        host = parse.hostname
        port = parse.port or 80
        key = base64.b64encode(os.urandom(16)).decode()
        s = socket.create_connection((host, port), timeout=5)
        s.settimeout(3)
        handshake = (f"GET /api/v1/ws HTTP/1.1\r\nHost: {host}\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Key: {key}\r\nSec-WebSocket-Version: 13\r\n\r\n")
        s.sendall(handshake.encode())
        resp = s.recv(4096)
        check("WS handshake 101", b"101" in resp.split(b"\r\n")[0], resp[:120])
        frames = []
        deadline = time.time() + 3
        buf = b""
        while time.time() < deadline and len(frames) < 5:
            try:
                chunk = s.recv(4096)
            except socket.timeout:
                break
            if not chunk:
                break
            buf += chunk
            while len(buf) >= 2:
                fin_op = buf[0]
                ln = buf[1] & 0x7F
                off = 2
                if ln == 126:
                    if len(buf) < 4:
                        break
                    ln = struct.unpack(">H", buf[2:4])[0]
                    off = 4
                elif ln == 127:
                    if len(buf) < 10:
                        break
                    ln = struct.unpack(">Q", buf[2:10])[0]
                    off = 10
                if len(buf) < off + ln:
                    break
                payload = buf[off:off + ln]
                buf = buf[off + ln:]
                op = fin_op & 0x0F
                if op == 1:
                    frames.append(payload.decode("utf-8", errors="replace"))
        s.close()
        types = []
        for f in frames:
            try:
                types.append(json.loads(f).get("type"))
            except Exception:
                pass
        check("WS receives hello/telemetry", "hello" in types or "telemetry" in types, f"types={types} first={frames[:1]}")
        print("  ws frames:", types[:5])

    # 14 TFT theme (M2 contract)
    code, raw, _ = req("GET", base + "/api/v1/config")
    cfg2 = (j(raw) or {}).get("config", {})
    tft_cur = cfg2.get("tft_theme")
    tft_cur_ok = isinstance(tft_cur, int) and not isinstance(tft_cur, bool)
    check("GET /config has int tft_theme", code == 200 and tft_cur_ok, f"code={code} tft_theme={tft_cur!r}")

    code, raw, _ = req("GET", base + "/api/v1/status")
    st_tft = j(raw) or {}
    themes = st_tft.get("tft_themes")
    ok_themes = isinstance(themes, list) and len(themes) == 6 and all(isinstance(x, str) and x for x in themes)
    ok_tft_status = isinstance(st_tft.get("tft_theme"), int) and not isinstance(st_tft.get("tft_theme"), bool)
    check("GET /status tft_themes(6 strings) + tft_theme", code == 200 and ok_themes and ok_tft_status, f"code={code} tft_theme={st_tft.get('tft_theme')!r} tft_themes={themes!r}")

    code, raw, _ = req("PUT", base + "/api/v1/config", {"tft_theme": 6})
    e = j(raw) or {}
    check("PUT /config tft_theme=6 422 VALIDATION_FAILED", code == 422 and e.get("error", {}).get("code") == "VALIDATION_FAILED" and e.get("error", {}).get("field") == "tft_theme", f"code={code} {raw[:200]!r}")

    code, raw, _ = req("PUT", base + "/api/v1/config", {"tft_theme": 1.5})
    e = j(raw) or {}
    check("PUT /config tft_theme=1.5 422 VALIDATION_FAILED", code == 422 and e.get("error", {}).get("code") == "VALIDATION_FAILED" and e.get("error", {}).get("field") == "tft_theme", f"code={code} {raw[:200]!r}")

    if tft_cur_ok:
        code, raw, _ = req("PUT", base + "/api/v1/config", {"tft_theme": tft_cur})
        r = j(raw) or {}
        applied_ok = code == 200 and isinstance(r.get("applied"), list) and "tft_theme" in r["applied"]
        code_rb, raw_rb, _ = req("GET", base + "/api/v1/config")
        tft_readback = (j(raw_rb) or {}).get("config", {}).get("tft_theme")
        check("PUT /config tft_theme=current 200 applied + readback", applied_ok and code_rb == 200 and tft_readback == tft_cur, f"code={code} applied={r.get('applied')} readback={tft_readback!r} want={tft_cur!r}")
    else:
        check("PUT /config tft_theme=current 200 applied + readback", False, "GET /config has no int tft_theme")

    # 15 TFT language (M3 contract)
    code, raw, _ = req("GET", base + "/api/v1/config")
    cfg3 = (j(raw) or {}).get("config", {})
    lang_cur = cfg3.get("tft_lang")
    lang_cur_ok = isinstance(lang_cur, int) and not isinstance(lang_cur, bool)
    check("GET /config has int tft_lang", code == 200 and lang_cur_ok, f"code={code} tft_lang={lang_cur!r}")

    code, raw, _ = req("PUT", base + "/api/v1/config", {"tft_lang": 2})
    e = j(raw) or {}
    check("PUT /config tft_lang=2 422 VALIDATION_FAILED", code == 422 and e.get("error", {}).get("code") == "VALIDATION_FAILED" and e.get("error", {}).get("field") == "tft_lang", f"code={code} {raw[:200]!r}")

    code, raw, _ = req("PUT", base + "/api/v1/config", {"tft_lang": 0.5})
    e = j(raw) or {}
    check("PUT /config tft_lang=0.5 422 VALIDATION_FAILED", code == 422 and e.get("error", {}).get("code") == "VALIDATION_FAILED" and e.get("error", {}).get("field") == "tft_lang", f"code={code} {raw[:200]!r}")

    if lang_cur_ok:
        time.sleep(1.1)  # 令牌桶：本节是第 7-9 次 PUT（容量 8、1/s），避免 429
        code, raw, _ = req("PUT", base + "/api/v1/config", {"tft_lang": lang_cur})
        r = j(raw) or {}
        applied_ok = code == 200 and isinstance(r.get("applied"), list) and "tft_lang" in r["applied"]
        code_rb, raw_rb, _ = req("GET", base + "/api/v1/config")
        lang_readback = (j(raw_rb) or {}).get("config", {}).get("tft_lang")
        check("PUT /config tft_lang=current 200 applied + readback", applied_ok and code_rb == 200 and lang_readback == lang_cur, f"code={code} applied={r.get('applied')} readback={lang_readback!r} want={lang_cur!r}")
    else:
        check("PUT /config tft_lang=current 200 applied + readback", False, "GET /config has no int tft_lang")

    print(f"\nResult: {len(fails)} failure(s)")
    if fails:
        print("Failed:", ", ".join(fails))
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
