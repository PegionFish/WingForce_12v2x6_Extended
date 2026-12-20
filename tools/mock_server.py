#!/usr/bin/env python3
"""WingForce WebUI 本地模拟环境（纯标准库，无第三方依赖）。

用途：在 PC 上把 web/ 跑起来对着假数据看效果、调主题，不必刷固件。
- 静态资源：直接服务 web/ 目录（默认把 /sw.js 换成空实现，避免开发期缓存干扰）
- REST：/api/v1/status|telemetry|history|config|actions|ota|wifi/scan|wifi|screenshot
- WebSocket：/api/v1/ws（hello + 10 Hz telemetry + event）
- 仅模拟环境可用：POST /api/v1/_mock/scenario、GET /api/v1/_mock/state

数据由时间函数确定性生成（同一 uptime 永远得到同一组数），历史曲线可直接按时间回放。
本文件只服务开发，不参与固件构建（tools/embed_web.py 只读 web/）。

用法:
    python tools/mock_server.py                 # http://127.0.0.1:8765
    python tools/mock_server.py --port 9000 --scenario warning
    python tools/mock_server.py --real-sw       # 使用真实 sw.js（会缓存 shell）
"""

from __future__ import annotations

import argparse
import base64
import hashlib
import json
import math
import os
import socket
import struct
import sys
import threading
import time
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import parse_qs, urlsplit

ROOT = Path(__file__).resolve().parent.parent
WEB_DIR = ROOT / "web"

WS_GUID = "258EAFA5-E914-47DA-95CA-C5AB0DC85B11"
OTA_MAX_BYTES = 0x330000  # app0/app1 分区大小，与 web/app.js 的 OTA_MAX_BYTES 一致

CONTENT_TYPES = {
    ".html": "text/html; charset=utf-8",
    ".css": "text/css; charset=utf-8",
    ".js": "application/javascript; charset=utf-8",
    ".svg": "image/svg+xml",
    ".json": "application/json; charset=utf-8",
    ".webmanifest": "application/manifest+json",
}

NOOP_SW = (
    "// mock dev server: no service worker caching\n"
    "self.addEventListener('install', () => self.skipWaiting());\n"
    "self.addEventListener('activate', (e) => e.waitUntil(self.clients.claim()));\n"
)

PROFILES = {
    "compat": {"target_hz": 1, "avg": 64, "i2c_hz": 100000, "ct_us": 2116},
    "balanced": {"target_hz": 100, "avg": 4, "i2c_hz": 100000, "ct_us": 332},
    "performance": {"target_hz": 200, "avg": 1, "i2c_hz": 400000, "ct_us": 332},
    "experimental": {"target_hz": 400, "avg": 1, "i2c_hz": 400000, "ct_us": 204},
}

CH_BASE_V = [12.02, 11.98, 12.05, 11.95, 12.01, 11.99]
CH_BASE_I = [3.2, 2.8, 3.5, 2.1, 2.6, 1.9]

SCENARIOS = ("normal", "load", "warning", "protection", "sensor_fault")

TFT_THEMES = ["深色工业", "浅色纸感", "高对比", "灰阶告警", "夜视琥珀", "单色电子纸"]
TFT_LANGS = ["中文", "English"]


def round_to(v: float, div: float) -> float:
    return round(v * div) / div


class RateBucket:
    """令牌桶限流，参数与固件 http_api.cpp 的 bucket_init / bucket_allow 一致。"""

    def __init__(self, capacity: float, rate_per_s: float) -> None:
        self.capacity = capacity
        self.rate = rate_per_s
        self.tokens = capacity
        self.last = time.monotonic()
        self.lock = threading.Lock()

    def allow(self) -> bool:
        with self.lock:
            now = time.monotonic()
            dt = now - self.last
            if dt > 0:
                self.tokens = min(self.capacity, self.tokens + dt * self.rate)
                self.last = now
            if self.tokens >= 1.0:
                self.tokens -= 1.0
                return True
            return False


BUCKETS = {
    "telemetry": RateBucket(10.0, 2.0),
    "history": RateBucket(8.0, 2.0),
    "config_put": RateBucket(8.0, 1.0),
    "actions": RateBucket(8.0, 2.0),
    "wifi_scan": RateBucket(1.0, 0.2),
}


class Sim:
    """模拟设备状态。所有读数都是 uptime 的确定性函数，便于回放与比对。"""

    def __init__(self, scenario: str = "normal") -> None:
        self.lock = threading.RLock()
        self.t0 = time.time()
        self.scenario = scenario if scenario in SCENARIOS else "normal"
        self.unlocked = ["compat", "balanced"]
        self.seq = 0
        self.events: list[dict] = []
        self.event_seq = 0
        self.frozen: dict | None = None
        self.prev_warning = False
        self.prev_protection = False
        self.prev_fault = False
        self.prev_fan = False
        self.warning_count = 0
        self.test_warning = False
        self.test_protection = False
        self.ws_rate_hz = 10
        self.wifi = {
            "mode": "STA",
            "ssid": "Lab-2.4G",
            "ip": "192.168.6.50",
            "mdns": "wingforce-1234.local",
            "rssi_dbm": -52,
            "auth": "WPA2",
            "connected": True,
            "last_error": None,
            "ap_ssid": "WingForce-1234",
            "ap_window_remaining_s": 0,
        }
        self.wifi_pending: dict | None = None
        self.ota = {
            "state": "idle",
            "received_bytes": 0,
            "total_bytes": 0,
            "target_partition": "app1",
            "last_error": None,
            "can_rollback": True,
        }
        self.config = {
            "ScreenRotation": 1,
            "tft_theme": 0,
            "tft_lang": 0,
            "ShuntResistance": 2.0,
            "CurrCorrectRate": 1.0,
            "FanControlType": 0,
            "FanOnTMP": 45.0,
            "AlarmTMP": 90.0,
            "AlarmCurrent": 20.0,
            "AlarmTimeOut": 5.0,
            "ProtectionCurr": 25.0,
            "ProtectionTMP": 105.0,
            "sampling_profile": "balanced",
            "wifi_ssid": "Lab-2.4G",
            "ap_always": False,
            "ntp_enabled": False,
            "mqtt_enabled": False,
        }

    # ---------- 时间与事件 ----------
    def uptime_ms(self) -> int:
        return int((time.time() - self.t0) * 1000)

    def push_event(self, name: str, detail: dict | None = None) -> None:
        self.event_seq += 1
        ev = {"type": "event", "event": name, "uptime_ms": self.uptime_ms(), "seq": self.event_seq}
        if detail:
            ev["detail"] = detail
        self.events.append(ev)
        if len(self.events) > 200:
            del self.events[: len(self.events) - 200]

    def drain_events(self) -> list[dict]:
        out = self.events[:]
        self.events.clear()
        return out

    # ---------- 读数生成 ----------
    def _load(self, t: float) -> float:
        return 0.55 + 0.22 * math.sin(2 * math.pi * t / 37.0) + 0.08 * math.sin(2 * math.pi * t / 11.0)

    def raw_channels(self, t_s: float) -> tuple[list[float], list[float], list[bool]]:
        load = self._load(t_s)
        if self.scenario == "load":
            load *= 1.6
        vs, is_, valids = [], [], []
        fault_41 = self.scenario == "sensor_fault"
        for ch in range(6):
            valid = not (fault_41 and ch >= 3)
            phase = ch * 1.7
            v = CH_BASE_V[ch] - 0.03 * load + 0.004 * math.sin(t_s * 1.3 + phase)
            i = CH_BASE_I[ch] * load * (1.0 + 0.04 * math.sin(t_s * 0.9 + phase))
            if self.scenario == "warning" and ch == 2:
                i = self.config["AlarmCurrent"] * 1.06
            if self.scenario == "protection" and ch == 2:
                i = self.config["ProtectionCurr"] * 1.08
            vs.append(v)
            is_.append(i)
            valids.append(valid)
        return vs, is_, valids

    def temps(self, t_s: float) -> tuple[float, float]:
        cable = 41.0 + 5.0 * math.sin(2 * math.pi * t_s / 53.0) + 0.6 * math.sin(t_s * 0.7)
        board = 37.0 + 3.5 * math.sin(2 * math.pi * t_s / 71.0) + 0.4 * math.sin(t_s * 0.5)
        if self.scenario == "load":
            cable += 12.0
            board += 8.0
        if self.scenario == "warning":
            cable = self.config["AlarmTMP"] + 3.0
        if self.scenario == "protection":
            cable = self.config["ProtectionTMP"] + 2.0
        return cable, board

    def evaluate(self, t_ms: int) -> dict:
        t_s = t_ms / 1000.0
        vs, is_, valids = self.raw_channels(t_s)
        cable, board = self.temps(t_s)
        cfg = self.config
        fault = self.scenario == "sensor_fault"

        warning = (
            any(i > cfg["AlarmCurrent"] for i in is_)
            or cable > cfg["AlarmTMP"]
            or board > cfg["AlarmTMP"]
            or self.test_warning
        )
        protection = (
            any(i > cfg["ProtectionCurr"] for i in is_)
            or cable > cfg["ProtectionTMP"]
            or board > cfg["ProtectionTMP"]
            or self.test_protection
        )
        sense_cut = protection

        if warning and not self.prev_warning:
            self.warning_count += 1
            self.push_event("warning_on", {"alarm_flags": 1})
        elif not warning and self.prev_warning:
            self.push_event("warning_off", {"alarm_flags": 0})
        self.prev_warning = warning

        if protection and not self.prev_protection:
            self.push_event("protection_on", {"reason": "overcurrent" if not self.test_protection else "test"})
        elif not protection and self.prev_protection:
            self.push_event("protection_off")
        self.prev_protection = protection

        if fault and not self.prev_fault:
            self.push_event("sensor_fault", {"fault_mask": 2})
        elif not fault and self.prev_fault:
            self.push_event("sensor_recovered", {"fault_mask": 0})
        self.prev_fault = fault

        fan_mode = int(cfg["FanControlType"])
        fan_on = fan_mode == 2 or (fan_mode == 0 and cable >= cfg["FanOnTMP"])
        if fan_on != self.prev_fan:
            self.push_event("fan_on" if fan_on else "fan_off")
            self.prev_fan = fan_on

        total = sum(v * i for v, i, ok in zip(vs, is_, valids) if ok)
        return {
            "vs": vs,
            "is": is_,
            "valids": valids,
            "cable": cable,
            "board": board,
            "total": total,
            "warning": warning,
            "protection": protection,
            "sense_cut": sense_cut,
            "fan_on": fan_on,
            "fault": fault,
        }

    def snapshot(self) -> dict:
        with self.lock:
            if self.frozen is not None:
                return self.frozen
            t_ms = self.uptime_ms()
            st = self.evaluate(t_ms)
            self.seq += 1
            prof = PROFILES[self.config["sampling_profile"]]
            channels = []
            for ch in range(6):
                v = st["vs"][ch] if st["valids"][ch] else 0.0
                i = st["is"][ch] if st["valids"][ch] else 0.0
                shunt_uv = 0.0
                if st["valids"][ch]:
                    shunt_uv = float(
                        round(i / max(self.config["CurrCorrectRate"], 1e-3) * self.config["ShuntResistance"] * 1000.0)
                    )
                channels.append(
                    {
                        "ch": ch + 1,
                        "v": round_to(v, 1000.0),
                        "i": round_to(i, 1000.0),
                        "p": round_to(v * i, 100.0),
                        "shunt_uv": shunt_uv,
                        "valid": bool(st["valids"][ch]),
                    }
                )
            snap = {
                "seq": self.seq,
                "uptime_ms": t_ms,
                "profile": self.config["sampling_profile"],
                "channels": channels,
                "total_power_w": round_to(st["total"], 100.0),
                "cable_temp_c": round_to(st["cable"], 1000.0),
                "board_temp_c": round_to(st["board"], 1000.0),
                "temp_age_ms": 0,
                "skew_ms": 8 if prof["target_hz"] <= 100 else 2,
                "sense_cut": bool(st["sense_cut"]),
                "_alarm": {
                    "warning": bool(st["warning"]),
                    "protection": bool(st["protection"]),
                    "fault": bool(st["fault"]),
                    "fan_on": bool(st["fan_on"]),
                },
            }
            if st["protection"]:
                # 上游行为：保护触发后停止刷新并保留最终状态
                self.frozen = snap
            return snap

    def telemetry_json(self, with_type: bool = False) -> dict:
        snap = self.snapshot()
        out = {k: v for k, v in snap.items() if not k.startswith("_")}
        if with_type:
            out = {"type": "telemetry", **out}
        return out

    def history_sample(self, t_ms: int) -> dict:
        t_s = t_ms / 1000.0
        vs, is_, valids = self.raw_channels(t_s)
        cable, board = self.temps(t_s)
        channels = []
        total = 0.0
        for ch in range(6):
            ok = valids[ch]
            v = vs[ch] if ok else 0.0
            i = is_[ch] if ok else 0.0
            if ok:
                total += v * i
            channels.append(
                {
                    "ch": ch + 1,
                    "v": round_to(v, 1000.0),
                    "i": round_to(i, 1000.0),
                    "p": round_to(v * i, 100.0),
                    "valid": ok,
                }
            )
        return {
            "seq": int(t_ms),
            "uptime_ms": t_ms,
            "channels": channels,
            "total_power_w": round_to(total, 100.0),
            "cable_temp_c": round_to(cable, 1000.0),
            "board_temp_c": round_to(board, 1000.0),
            "sense_cut": False,
        }

    # ---------- 状态查询 ----------
    def alarm_json(self) -> dict:
        snap = self.snapshot()
        a = snap["_alarm"]
        return {
            "warning": a["warning"],
            "warning_count": self.warning_count,
            "protection": a["protection"],
            "sense_cut": bool(snap["sense_cut"]),
            "test_warning": bool(self.test_warning),
            "test_protection": bool(self.test_protection),
        }

    def status_json(self) -> dict:
        snap = self.snapshot()
        prof_name = self.config["sampling_profile"]
        prof = PROFILES[prof_name]
        measured = prof["target_hz"] * (0.98 + 0.02 * math.sin(self.uptime_ms() / 7000.0))
        alarm = snap["_alarm"]
        w = self.wifi
        ap_mode = w["mode"] in ("AP", "AP_STA")
        return {
            "api_version": "v1",
            "product": "WingForce 12V-2X6 Extended",
            "idn": "WingStudio,12V-2X6 Extended,1.0,SN-MOCK",
            "firmware": {
                "version": "1.0.0-mock",
                "build": "mock-" + time.strftime("%Y%m%d"),
                "arduino": "2.0.14",
                "idf": "4.4.6",
            },
            "device": {
                "chip": "ESP32-S3",
                "flash_bytes": 8388608,
                "psram_bytes": 0,
                "free_heap_bytes": 196608,
                "sketch_bytes": 1004480,
            },
            "sampling": {
                "profile": prof_name,
                "target_hz": prof["target_hz"],
                "measured_hz": round(measured, 1),
                "i2c_hz": prof["i2c_hz"],
                "avg": prof["avg"],
                "vshct_us": prof["ct_us"],
                "vbusct_us": prof["ct_us"],
                "mode": "continuous_shunt_bus",
                "unlocked_profiles": list(self.unlocked),
            },
            "wifi": {
                "mode": w["mode"],
                "ssid": w["ap_ssid"] if w["mode"] == "AP" else w["ssid"],
                "rssi_dbm": w["rssi_dbm"] if w["connected"] else None,
                "ip": w["ip"],
                "mdns": w["mdns"],
                "connected": w["connected"],
                "auth": w["auth"],
                "last_error": w["last_error"],
                "ap_ssid": w["ap_ssid"] if ap_mode else None,
                "ap_window_remaining_s": w["ap_window_remaining_s"] if ap_mode else None,
            },
            "uptime_ms": self.uptime_ms(),
            "millis_ms": self.uptime_ms() & 0xFFFFFFFF,
            "sensors": {
                "ina3221_0x40": not alarm["fault"],
                "ina3221_0x41": not alarm["fault"],
                "tmp117_0x49": not alarm["fault"],
                "tmp117_0x48": not alarm["fault"],
                "fault": alarm["fault"],
            },
            "fan": {"mode": int(self.config["FanControlType"]), "on": alarm["fan_on"]},
            "tft_theme": self.tft_theme_value(),
            "tft_themes": list(TFT_THEMES),
            "tft_lang": self.tft_lang_value(),
            "tft_langs": list(TFT_LANGS),
            "alarm": self.alarm_json(),
            "ota": {
                "state": self.ota["state"],
                "received_bytes": self.ota["received_bytes"],
                "total_bytes": self.ota["total_bytes"],
                "last_error": self.ota["last_error"],
                "target_partition": self.ota["target_partition"],
                "can_rollback": self.ota["can_rollback"],
            },
            "history": {"capacity_samples": 12000, "retention_ms": 120000},
        }

    def tft_theme_value(self) -> int:
        v = self.config.get("tft_theme", 0)
        if not isinstance(v, int) or isinstance(v, bool) or not 0 <= v <= 5:
            return 0
        return v

    def tft_lang_value(self) -> int:
        v = self.config.get("tft_lang", 0)
        if not isinstance(v, int) or isinstance(v, bool) or not 0 <= v <= 1:
            return 0
        return v

    def config_json(self) -> dict:
        out = dict(self.config)
        out["tft_theme"] = self.tft_theme_value()
        out["tft_lang"] = self.tft_lang_value()
        out["wifi_configured"] = bool(self.config.get("wifi_ssid"))
        return out

    # ---------- 动作 ----------
    def apply_action(self, action: str, enable: bool | None) -> tuple[int, dict]:
        if action in ("warning_test", "protection_test"):
            if enable is None:
                return 400, {"error": {"code": "BAD_REQUEST", "message": "enable must be a boolean"}}
            if action == "warning_test":
                self.test_warning = bool(enable)
                self.push_event("warning_on" if enable else "warning_off")
            else:
                self.test_protection = bool(enable)
                self.push_event("protection_test_on" if enable else "protection_test_off")
                if not enable:
                    self.frozen = None
            return 200, {"ok": True, "action": action, "enable": bool(enable)}
        if action == "release_protection":
            self.test_protection = False
            self.frozen = None
            self.push_event("protection_off")
            return 200, {"ok": True, "action": action}
        if action == "enter_provisioning":
            self.wifi.update({"mode": "AP_STA", "connected": False, "ap_window_remaining_s": 300})
            self.push_event("wifi_state")
            return 200, {"ok": True, "action": action}
        if action == "wifi_clear":
            self.wifi.update({"mode": "AP", "connected": False, "ssid": "", "ip": "", "last_error": None})
            self.config["wifi_ssid"] = ""
            self.push_event("wifi_state")
            return 200, {"ok": True, "action": action}
        return 400, {"error": {"code": "UNKNOWN_ACTION", "message": "Unknown action"}}

    def apply_config(self, payload: dict) -> tuple[int, dict]:
        applied, rejected = [], []
        cfg = self.config
        for key, val in payload.items():
            if key not in cfg and key != "wifi_password":
                rejected.append(key)
                continue
            if key == "sampling_profile":
                if val not in PROFILES:
                    return 422, {"error": {"code": "VALIDATION_FAILED", "message": "Unknown profile", "field": key}}
                if val not in self.unlocked:
                    return 409, {"error": {"code": "PROFILE_LOCKED", "message": "Profile not unlocked", "field": key}}
                cfg[key] = val
                applied.append(key)
                continue
            if key == "ScreenRotation":
                if not isinstance(val, int) or isinstance(val, bool) or not 0 <= val <= 3:
                    return 422, {"error": {"code": "VALIDATION_FAILED", "message": "Must be 0..3", "field": key}}
                cfg[key] = val
                applied.append(key)
                continue
            if key == "tft_theme":
                if not isinstance(val, int) or isinstance(val, bool) or not 0 <= val <= 5:
                    return 422, {"error": {"code": "VALIDATION_FAILED", "message": "Must be 0..5", "field": key}}
                cfg[key] = val
                applied.append(key)
                continue
            if key == "tft_lang":
                if not isinstance(val, int) or isinstance(val, bool) or not 0 <= val <= 1:
                    return 422, {"error": {"code": "VALIDATION_FAILED", "message": "Must be 0..1", "field": key}}
                cfg[key] = val
                applied.append(key)
                continue
            if key == "FanControlType":
                if not isinstance(val, int) or isinstance(val, bool) or not 0 <= val <= 2:
                    return 422, {"error": {"code": "VALIDATION_FAILED", "message": "Must be 0..2", "field": key}}
                cfg[key] = val
                applied.append(key)
                continue
            if key in ("ap_always", "ntp_enabled", "mqtt_enabled"):
                cfg[key] = bool(val)
                applied.append(key)
                continue
            if key == "wifi_ssid":
                if not isinstance(val, str) or len(val.encode()) > 32:
                    return 422, {"error": {"code": "VALIDATION_FAILED", "message": "SSID too long", "field": key}}
                cfg[key] = val
                applied.append(key)
                continue
            if key == "wifi_password":
                if not isinstance(val, str) or (val and not 8 <= len(val.encode()) <= 63):
                    return 422, {"error": {"code": "VALIDATION_FAILED", "message": "Password length", "field": key}}
                applied.append(key)
                continue
            try:
                num = float(val)
            except (TypeError, ValueError):
                return 422, {"error": {"code": "VALIDATION_FAILED", "message": "Not a number", "field": key}}
            if not math.isfinite(num) or num < 0 or num > 1000:
                return 422, {"error": {"code": "VALIDATION_FAILED", "message": "Out of range", "field": key}}
            cfg[key] = num
            applied.append(key)
        if applied:
            self.push_event("config_changed")
        return 200, {"config": self.config_json(), "applied": applied, "rejected": rejected}


SIM = Sim()


def make_screenshot_bmp(sim: Sim) -> bytes:
    """生成 480x320 24bpp BMP，内容与当前读数相关（模拟 TFT 截图接口）。"""
    w, h = 480, 320
    row_size = (w * 3 + 3) & ~3
    snap = sim.snapshot()
    bg = (0x16, 0x10, 0x0B)
    px = bytearray(bg * (w * h))
    for ch in range(6):
        cur = snap["channels"][ch]
        color = [(0xF7, 0xC3, 0x4F), (0x4D, 0xB7, 0xFF), (0x84, 0xC7, 0x81), (0x73, 0xE5, 0xE5), (0xC8, 0x68, 0xBA), (0x92, 0xF0, 0xF0)][ch]
        length = max(4, min(w - 80, int(cur["i"] / 8.0 * (w - 80))))
        y0 = 30 + ch * 44
        for y in range(y0, y0 + 28):
            base = (y * w + 40) * 3
            for x in range(length):
                o = base + x * 3
                px[o], px[o + 1], px[o + 2] = color[2], color[1], color[0]
    header = struct.pack("<2sIHHI", b"BM", 54 + row_size * h, 0, 0, 54)
    header += struct.pack("<IiiHHIIiiII", 40, w, h, 1, 24, 0, row_size * h, 2835, 2835, 0, 0)
    rows = [bytes(px[y * w * 3:(y + 1) * w * 3]).ljust(row_size, b"\x00") for y in range(h)]
    return header + b"".join(reversed(rows))


def ws_frame(payload: bytes, opcode: int = 0x1) -> bytes:
    n = len(payload)
    if n < 126:
        head = bytes([0x80 | opcode, n])
    elif n < 65536:
        head = bytes([0x80 | opcode, 126]) + struct.pack(">H", n)
    else:
        head = bytes([0x80 | opcode, 127]) + struct.pack(">Q", n)
    return head + payload


class Handler(BaseHTTPRequestHandler):
    server_version = "WingForceMock/1.0"
    protocol_version = "HTTP/1.1"

    def log_message(self, fmt: str, *args) -> None:
        if not getattr(self.server, "quiet", False):
            sys.stderr.write("[mock] %s - %s\n" % (self.address_string(), fmt % args))

    # ---------- 响应工具 ----------
    def send_json(self, code: int, obj: dict) -> None:
        body = json.dumps(obj, ensure_ascii=False).encode("utf-8")
        self.send_response(code)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(body)

    def send_error_json(self, code: int, err_code: str, message: str, field: str | None = None) -> None:
        err = {"code": err_code, "message": message}
        if field:
            err["field"] = field
        self.send_json(code, {"error": err})

    def read_body(self, limit: int = 8 * 1024 * 1024) -> bytes | None:
        try:
            n = int(self.headers.get("Content-Length") or 0)
        except ValueError:
            return None
        if n < 0 or n > limit:
            return None
        return self.rfile.read(n) if n else b""

    # ---------- 路由 ----------
    def do_GET(self) -> None:
        path = urlsplit(self.path).path
        if path == "/api/v1/ws":
            self.handle_ws()
            return
        if path == "/api/v1/status":
            self.send_json(200, SIM.status_json())
        elif path == "/api/v1/telemetry":
            if not BUCKETS["telemetry"].allow():
                self.send_error_json(429, "TOO_MANY_REQUESTS", "Rate limit exceeded")
                return
            self.send_json(200, SIM.telemetry_json())
        elif path == "/api/v1/history":
            self.handle_history()
        elif path == "/api/v1/config":
            self.send_json(200, {"config": SIM.config_json()})
        elif path == "/api/v1/ota":
            self.send_json(200, dict(SIM.ota))
        elif path == "/api/v1/wifi/scan":
            if not BUCKETS["wifi_scan"].allow():
                self.send_error_json(429, "TOO_MANY_REQUESTS", "Rate limit exceeded")
                return
            self.send_json(200, {"aps": fake_aps()})
        elif path == "/api/v1/screenshot":
            body = make_screenshot_bmp(SIM)
            self.send_response(200)
            self.send_header("Content-Type", "image/bmp")
            self.send_header("Content-Length", str(len(body)))
            self.send_header("Cache-Control", "no-store")
            self.end_headers()
            self.wfile.write(body)
        elif path == "/api/v1/_mock/state":
            self.send_json(200, {"scenario": SIM.scenario, "unlocked": SIM.unlocked, "frozen": SIM.frozen is not None})
        else:
            self.serve_static(path)

    def do_HEAD(self) -> None:
        self.serve_static(urlsplit(self.path).path, head_only=True)

    def do_PUT(self) -> None:
        path = urlsplit(self.path).path
        if path != "/api/v1/config":
            self.send_error_json(404, "NOT_FOUND", "Path not found")
            return
        if not BUCKETS["config_put"].allow():
            self.send_error_json(429, "TOO_MANY_REQUESTS", "Rate limit exceeded")
            return
        raw = self.read_body()
        try:
            payload = json.loads(raw.decode("utf-8")) if raw else {}
        except Exception:
            self.send_error_json(400, "INVALID_JSON", "Request body is not valid JSON")
            return
        if not isinstance(payload, dict):
            self.send_error_json(400, "BAD_REQUEST", "Request body must be a JSON object")
            return
        code, body = SIM.apply_config(payload)
        self.send_json(code, body)

    def do_POST(self) -> None:
        path = urlsplit(self.path).path
        if path == "/api/v1/actions":
            if not BUCKETS["actions"].allow():
                self.send_error_json(429, "TOO_MANY_REQUESTS", "Rate limit exceeded")
                return
            raw = self.read_body()
            try:
                body = json.loads(raw.decode("utf-8")) if raw else {}
            except Exception:
                self.send_error_json(400, "INVALID_JSON", "Request body is not valid JSON")
                return
            action = body.get("action")
            if not isinstance(action, str):
                self.send_error_json(400, "BAD_REQUEST", "action must be a string")
                return
            with SIM.lock:
                code, resp = SIM.apply_action(action, body.get("enable"))
            self.send_json(code, resp)
        elif path == "/api/v1/wifi":
            raw = self.read_body()
            try:
                body = json.loads(raw.decode("utf-8")) if raw else {}
            except Exception:
                self.send_error_json(400, "INVALID_JSON", "Request body is not valid JSON")
                return
            ssid, password = body.get("ssid"), body.get("password") or ""
            if not isinstance(ssid, str) or not 1 <= len(ssid.encode()) <= 32:
                self.send_error_json(422, "VALIDATION_FAILED", "SSID length", "ssid")
                return
            if password and not 8 <= len(str(password).encode()) <= 63:
                self.send_error_json(422, "VALIDATION_FAILED", "Password length", "password")
                return
            if SIM.wifi["mode"] == "AP" and SIM.wifi["ap_window_remaining_s"] <= 0:
                self.send_error_json(409, "WIFI_AP_WINDOW_EXPIRED", "Provisioning window closed")
                return
            SIM.wifi_pending = {"ssid": ssid, "at": time.time()}
            self.send_json(202, {"pending": "wifi_reconnect", "ssid": ssid})
        elif path == "/api/v1/ota":
            self.handle_ota_upload()
        elif path == "/api/v1/_mock/scenario":
            raw = self.read_body()
            try:
                body = json.loads(raw.decode("utf-8")) if raw else {}
            except Exception:
                self.send_error_json(400, "INVALID_JSON", "Request body is not valid JSON")
                return
            with SIM.lock:
                if "scenario" in body and body["scenario"] in SCENARIOS:
                    SIM.scenario = body["scenario"]
                    SIM.frozen = None
                    SIM.test_warning = SIM.test_protection = False
                if isinstance(body.get("unlock"), list):
                    SIM.unlocked = [p for p in body["unlock"] if p in PROFILES]
            self.send_json(200, {"ok": True, "scenario": SIM.scenario, "unlocked": SIM.unlocked})
        else:
            self.send_error_json(404, "NOT_FOUND", "Path not found")

    def do_DELETE(self) -> None:
        self.send_error_json(405, "METHOD_NOT_ALLOWED", "Method not allowed")

    # ---------- 具体处理 ----------
    def handle_history(self) -> None:
        if not BUCKETS["history"].allow():
            self.send_error_json(429, "TOO_MANY_REQUESTS", "Rate limit exceeded")
            return
        q = parse_qs(urlsplit(self.path).query)
        try:
            limit = int(q.get("limit", ["1000"])[0])
        except ValueError:
            self.send_error_json(400, "BAD_REQUEST", "Invalid limit")
            return
        if limit <= 0 or limit > 5000:
            self.send_error_json(400, "LIMIT_EXCEEDED", "limit must be between 1 and 5000")
            return
        order = q.get("order", ["asc"])[0]
        if order not in ("asc", "desc"):
            self.send_error_json(400, "BAD_REQUEST", "order must be asc or desc")
            return
        has_from, has_to = "from_ms" in q, "to_ms" in q
        try:
            from_ms = int(q["from_ms"][0]) if has_from else None
            to_ms = int(q["to_ms"][0]) if has_to else None
        except ValueError:
            self.send_error_json(400, "BAD_REQUEST", "Invalid range")
            return
        if has_from and has_to and from_ms > to_ms:
            self.send_error_json(400, "INVALID_RANGE", "from_ms must be less than or equal to to_ms")
            return

        prof = PROFILES[SIM.config["sampling_profile"]]
        step = max(1, int(1000 / prof["target_hz"]))
        newest = SIM.uptime_ms()
        oldest = max(0, newest - 120000)
        start = max(oldest, from_ms if from_ms is not None else oldest)
        end = min(newest, to_ms if to_ms is not None else newest)
        times = list(range(start, end + 1, step))
        if order == "desc":
            times.reverse()
        truncated = len(times) > limit
        times = times[:limit]
        samples = [SIM.history_sample(t) for t in times]
        self.send_json(
            200,
            {
                "samples": samples,
                "count": len(samples),
                "truncated": truncated,
                "oldest_uptime_ms": times[-1] if times else oldest,
                "newest_uptime_ms": times[0] if times else newest,
            },
        )

    def handle_ota_upload(self) -> None:
        ct = (self.headers.get("Content-Type") or "").lower()
        if not ct:
            self.send_error_json(415, "UNSUPPORTED_MEDIA_TYPE", "Content-Type is required")
            return
        if "application/octet-stream" not in ct and "multipart/form-data" not in ct:
            self.send_error_json(415, "UNSUPPORTED_MEDIA_TYPE", "Unsupported Content-Type")
            return
        raw = self.read_body(limit=OTA_MAX_BYTES + 4096)
        if raw is None:
            self.send_error_json(413, "PAYLOAD_TOO_LARGE", "Firmware too large")
            return
        size = len(raw)
        if size > OTA_MAX_BYTES:
            SIM.ota.update({"state": "failed", "last_error": "PAYLOAD_TOO_LARGE"})
            self.send_error_json(413, "PAYLOAD_TOO_LARGE", "Firmware too large")
            return
        if size == 0:
            self.send_error_json(400, "BAD_REQUEST", "Empty body")
            return
        SIM.ota.update(
            {
                "state": "done",
                "received_bytes": size,
                "total_bytes": size,
                "last_error": None,
                "can_rollback": True,
            }
        )
        SIM.push_event("ota_state", {"state": "done"})
        self.send_json(200, {**SIM.ota, "reboot_in_ms": 1500})

    def serve_static(self, path: str, head_only: bool = False) -> None:
        if path in ("/", "/index.html"):
            rel = "index.html"
        elif path == "/sw.js" and not getattr(self.server, "real_sw", False):
            body = NOOP_SW.encode("utf-8")
            self.send_response(200)
            self.send_header("Content-Type", "application/javascript; charset=utf-8")
            self.send_header("Content-Length", str(len(body)))
            self.send_header("Cache-Control", "no-store")
            self.end_headers()
            if not head_only:
                self.wfile.write(body)
            return
        else:
            rel = path.lstrip("/")
        target = (WEB_DIR / rel).resolve()
        if not str(target).startswith(str(WEB_DIR.resolve())) or not target.is_file():
            if path.startswith("/api/"):
                self.send_error_json(404, "NOT_FOUND", "Path not found")
            else:
                self.send_error_json(404, "NOT_FOUND", "Path not found")
            return
        body = target.read_bytes()
        ctype = CONTENT_TYPES.get(target.suffix, "application/octet-stream")
        self.send_response(200)
        self.send_header("Content-Type", ctype)
        self.send_header("Content-Length", str(len(body)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        if not head_only:
            self.wfile.write(body)

    # ---------- WebSocket ----------
    def handle_ws(self) -> None:
        key = self.headers.get("Sec-WebSocket-Key")
        if not key or "websocket" not in (self.headers.get("Upgrade") or "").lower():
            self.send_error_json(400, "BAD_REQUEST", "Expected WebSocket upgrade")
            return
        accept = base64.b64encode(hashlib.sha1((key + WS_GUID).encode()).digest()).decode()
        self.wfile.write(
            (
                "HTTP/1.1 101 Switching Protocols\r\n"
                "Upgrade: websocket\r\n"
                "Connection: Upgrade\r\n"
                f"Sec-WebSocket-Accept: {accept}\r\n\r\n"
            ).encode()
        )
        self.wfile.flush()
        self.close_connection = True
        self.connection.settimeout(1.0)

        def send_obj(obj: dict) -> None:
            self.wfile.write(ws_frame(json.dumps(obj, ensure_ascii=False).encode("utf-8")))

        try:
            send_obj(
                {
                    "type": "hello",
                    "api_version": "v1",
                    "product": "WingForce 12V-2X6 Extended",
                    "rate_hz": SIM.ws_rate_hz,
                    "uptime_ms": SIM.uptime_ms(),
                }
            )
            interval = 1.0 / max(1, SIM.ws_rate_hz)
            next_send = time.time() + interval
            while True:
                if not self.ws_pump():
                    break
                now = time.time()
                if now >= next_send:
                    send_obj(SIM.telemetry_json(with_type=True))
                    for ev in SIM.drain_events():
                        send_obj(ev)
                    next_send = now + interval
        except (BrokenPipeError, ConnectionResetError, socket.timeout, OSError):
            pass

    def ws_pump(self) -> bool:
        """读一帧（若有），处理 ping/close。返回 False 表示应结束连接。"""
        try:
            head = self.rfile.read(2)
        except socket.timeout:
            return True
        if not head or len(head) < 2:
            return False
        b1, b2 = head[0], head[1]
        opcode = b1 & 0x0F
        masked = bool(b2 & 0x80)
        length = b2 & 0x7F
        if length == 126:
            length = struct.unpack(">H", self.rfile.read(2))[0]
        elif length == 127:
            length = struct.unpack(">Q", self.rfile.read(8))[0]
        mask = self.rfile.read(4) if masked else b""
        payload = self.rfile.read(length) if length else b""
        if masked and payload:
            payload = bytes(b ^ mask[i % 4] for i, b in enumerate(payload))
        if opcode == 0x8:
            return False
        if opcode == 0x9:
            self.wfile.write(ws_frame(payload, opcode=0xA))
            self.wfile.flush()
        return True


def fake_aps() -> list[dict]:
    return [
        {"ssid": "Lab-2.4G", "auth": "WPA2", "rssi_dbm": -52, "channel": 6},
        {"ssid": "Lab-5G", "auth": "WPA2", "rssi_dbm": -41, "channel": 36},
        {"ssid": "Neighbor-IoT", "auth": "WPA2_WPA3", "rssi_dbm": -71, "channel": 11},
        {"ssid": "Guest-Open", "auth": "OPEN", "rssi_dbm": -80, "channel": 1},
    ]


def main() -> int:
    ap = argparse.ArgumentParser(description="WingForce WebUI 本地模拟环境")
    ap.add_argument("--host", default="127.0.0.1")
    ap.add_argument("--port", type=int, default=8765)
    ap.add_argument("--scenario", default="normal", choices=SCENARIOS)
    ap.add_argument("--real-sw", action="store_true", help="使用真实 sw.js（默认换成空实现避免缓存）")
    ap.add_argument("--quiet", action="store_true")
    args = ap.parse_args()

    if not (WEB_DIR / "index.html").is_file():
        print(f"error: 找不到 {WEB_DIR / 'index.html'}", file=sys.stderr)
        return 1
    SIM.scenario = args.scenario

    httpd = ThreadingHTTPServer((args.host, args.port), Handler)
    httpd.daemon_threads = True
    httpd.real_sw = args.real_sw
    httpd.quiet = args.quiet
    print(f"WingForce mock 已启动: http://{args.host}:{args.port}/  (scenario={SIM.scenario})")
    print("  切换场景: curl -X POST http://%s:%d/api/v1/_mock/scenario -d '{\"scenario\":\"protection\"}'" % (args.host, args.port))
    try:
        httpd.serve_forever()
    except KeyboardInterrupt:
        print("\n已停止")
    finally:
        httpd.server_close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
