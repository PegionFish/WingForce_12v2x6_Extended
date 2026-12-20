#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""gen_tft_themes.py - generate firmware/src/display_theme_data.h from
.workbuddy/design/tft-themes.json (the single machine-readable spec).

Usage (from repo root):
    python tools/gen_tft_themes.py

M3 (bilingual): every screen string in the JSON is {"zh", "en"}.  The
generated tables are parallel (same index = same semantic slot):
  * kTftStringsZh[] / kTftStringsEn[] pair every literal, format string,
    invalid/default text, branch text and template literal fragment.
  * kTftStateTexts[][3] indexes that pair pool (normal/warning/protected).
  * kTftClassicStrings[2][TFT_CLASSIC_KEY_COUNT] holds theme 0's table in
    JSON "classic" key order (lang 0 = zh, lang 1 = en).
Themes 1-5 are emitted as element arrays kTftElems_* (en geometry, original)
and, when any element in the group carries lang_geom.zh, a matching
kTftElems_*_zh array (zh geometry / font override).  Theme 0 stays
handwritten in display_theme.cpp; only its string table is generated here.

Any unknown element kind / palette role / condition / font / data source /
shape / pattern / align / key, missing bilingual field, or non-ASCII text on
a font 1 / font 6 element aborts with a non-zero exit code (nothing is
silently skipped).  Dynamic area budget: English <= 25%, Chinese <= 27%
(main-session ruling recorded in .workbuddy/design/tft-themes.md §8.3).
"""
import collections
import hashlib
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, ".."))
SPEC_PATH = os.path.join(ROOT, ".workbuddy", "design", "tft-themes.json")
OUT_PATH = os.path.join(ROOT, "firmware", "src", "display_theme_data.h")

NONE16 = 0xFFFF
COND_NONE = 0xFF
LANGS = ("zh", "en")


class GenError(Exception):
    pass


def fail(msg):
    raise GenError(msg)


ROLE_ORDER = [
    "bg", "header", "panel", "fg", "dim", "dim_ok", "border", "rule",
    "ok", "alarm", "warn", "test", "low", "off", "accent", "warn_dim",
]
ROLES = {name: i for i, name in enumerate(ROLE_ORDER)}

KINDS = {
    "rect": "TFT_KIND_RECT",
    "text": "TFT_KIND_TEXT",
    "bar": "TFT_KIND_BAR",
    "indicator": "TFT_KIND_INDICATOR",
    "line": "TFT_KIND_LINE",
}
ALIGNS = {"tl": "TFT_ALIGN_TL", "tr": "TFT_ALIGN_TR", "mc": "TFT_ALIGN_MC"}
PATTERNS = {
    "hstripe": "TFT_PAT_HSTRIPE",
    "vstripe": "TFT_PAT_VSTRIPE",
    "checker": "TFT_PAT_CHECKER",
}
LINE_SHAPES = {"frame": "TFT_LINE_FRAME", "h": "TFT_LINE_H", "v": "TFT_LINE_V"}
SHAPES = {
    "none": "TFT_SHAPE_NONE",
    "square": "TFT_SHAPE_SQUARE",
    "hollow_square": "TFT_SHAPE_HOLLOW_SQUARE",
    "cross": "TFT_SHAPE_CROSS",
    "triangle": "TFT_SHAPE_TRIANGLE",
}
ALLOWED_FONTS = {1, 2, 4, 6}
FONT6_ALLOWED = set("0123456789:-.=mp ")

CONDS = {
    "invalid": "TFT_COND_INVALID",
    "ch_valid==0": "TFT_COND_CH_VALID_ZERO",
    "i>=alarm_current": "TFT_COND_I_GE_ALARM_CURRENT",
    "i>=0.75*alarm_current": "TFT_COND_I_GE_075_ALARM_CURRENT",
    "i<0.5*avg_i": "TFT_COND_I_LT_HALF_AVG",
    "v<11.2": "TFT_COND_V_LT_112",
    "v>12.7": "TFT_COND_V_GT_127",
    "t>=alarm_tmp": "TFT_COND_T_GE_ALARM_TMP",
    "t>=alarm_tmp-10": "TFT_COND_T_GE_ALARM_TMP_M10",
    "p_total>=675": "TFT_COND_P_TOTAL_GE_675",
    "p_total>=600": "TFT_COND_P_TOTAL_GE_600",
    "state==protected": "TFT_COND_STATE_PROTECTED",
    "state==warning": "TFT_COND_STATE_WARNING",
    "alarm_flags!=0": "TFT_COND_ALARM_FLAGS_NE_ZERO",
    "protection_flag": "TFT_COND_PROTECTION_FLAG",
    "fault!=0": "TFT_COND_FAULT_NE_ZERO",
    "sense_cut": "TFT_COND_SENSE_CUT",
    "fan_on": "TFT_COND_FAN_ON",
    "fan_forced_on": "TFT_COND_FAN_FORCED_ON",
    "fan_forced_off": "TFT_COND_FAN_FORCED_OFF",
    "test_warning": "TFT_COND_TEST_WARNING",
    "test_protection": "TFT_COND_TEST_PROTECTION",
    "test_both": "TFT_COND_TEST_BOTH",
    "wifi_off": "TFT_COND_WIFI_OFF",
    "wifi_provisioning": "TFT_COND_WIFI_PROVISIONING",
    "wifi_connecting": "TFT_COND_WIFI_CONNECTING",
    "wifi_connected": "TFT_COND_WIFI_CONNECTED",
    "wifi_ap": "TFT_COND_WIFI_AP",
    "ap_direct": "TFT_COND_AP_DIRECT",
    "secs<=15": "TFT_COND_SECS_LE_15",
    "secs<=60": "TFT_COND_SECS_LE_60",
    "temp_invalid_cable": "TFT_COND_TEMP_INVALID_CABLE",
    "temp_invalid_board": "TFT_COND_TEMP_INVALID_BOARD",
    "blink": "TFT_COND_BLINK",
}

FIELDS = {
    "v": "TFT_FIELD_V",
    "i": "TFT_FIELD_I",
    "p_total": "TFT_FIELD_P_TOTAL",
    "t_cable": "TFT_FIELD_T_CABLE",
    "t_board": "TFT_FIELD_T_BOARD",
}

TEMPLATE_VARS = {
    "version": ("TFT_VAR_VERSION", "TFT_VFMT_STR", None),
    "fault_mask": ("TFT_VAR_FAULT_MASK", "TFT_VFMT_HEX2", "02X"),
    "fault_detail": ("TFT_VAR_FAULT_DETAIL", "TFT_VFMT_STR", None),
    "ap_ssid13": ("TFT_VAR_AP_SSID13", "TFT_VFMT_STR", None),
    "ap_ssid20": ("TFT_VAR_AP_SSID20", "TFT_VFMT_STR", None),
    "ap_pass15": ("TFT_VAR_AP_PASS15", "TFT_VFMT_STR", None),
    "ip": ("TFT_VAR_IP", "TFT_VFMT_STR", None),
    "rssi": ("TFT_VAR_RSSI", "TFT_VFMT_INT", None),
    "mdns": ("TFT_VAR_MDNS", "TFT_VFMT_STR", None),
    "mdns15": ("TFT_VAR_MDNS15", "TFT_VFMT_STR", None),
    "profile": ("TFT_VAR_PROFILE", "TFT_VFMT_STR", None),
    "rate_hz": ("TFT_VAR_RATE_HZ", "TFT_VFMT_UINT", None),
    "target_hz": ("TFT_VAR_TARGET_HZ", "TFT_VFMT_UINT", None),
    "alarm_flags": ("TFT_VAR_ALARM_FLAGS", "TFT_VFMT_HEX4", "04X"),
    "secs": ("TFT_VAR_SECS", "TFT_VFMT_UINT", None),
    "chip": ("TFT_VAR_CHIP", "TFT_VFMT_STR", None),
    "rev": ("TFT_VAR_REV", "TFT_VFMT_UINT", None),
    "cores": ("TFT_VAR_CORES", "TFT_VFMT_UINT", None),
    "flash": ("TFT_VAR_FLASH", "TFT_VFMT_STR", None),
    "psram": ("TFT_VAR_PSRAM", "TFT_VFMT_STR", None),
    "heap": ("TFT_VAR_HEAP", "TFT_VFMT_UINT", None),
}
DECIMAL_VARS = {"rate_hz", "target_hz", "secs", "rev", "cores", "heap", "rssi"}

CHANNEL_FORMATS = {"%.2f V", "%.2f A", "%.2f"}
SCALAR_FORMATS = {"%.2f W", "%.2f", "%.1f", "%.2f C"}

SRC_KINDS = {
    "literal": "TFT_SRC_LITERAL",
    "template": "TFT_SRC_TEMPLATE",
    "state_text": "TFT_SRC_STATE_TEXT",
    "channel": "TFT_SRC_CHANNEL",
    "channel_status": "TFT_SRC_CHANNEL_STATUS",
    "channel_valid": "TFT_SRC_CHANNEL_VALID",
    "channel_ratio": "TFT_SRC_CHANNEL_RATIO",
    "scalar": "TFT_SRC_SCALAR",
    "enum": "TFT_SRC_ENUM",
    "composite": "TFT_SRC_COMPOSITE",
}

STATE_TEXT_EXPECT = {
    "normal": {"zh": "正常", "en": "NORMAL"},
    "warning": {"zh": "警告", "en": "WARNING"},
    "protected": {"zh": "已触发保护", "en": "PROTECTION TRIGGERED"},
}
DEFAULT_OK_TEXT = {"zh": "OK", "en": "OK"}
DEFAULT_NA_TEXT = {"zh": "NA", "en": "NA"}


def is_int(v):
    return isinstance(v, int) and not isinstance(v, bool)


def is_ascii(s, lo=32, hi=126):
    return all(lo <= ord(c) <= hi for c in s)


def c_str(s):
    """C string literal preserving UTF-8 Chinese characters."""
    return json.dumps(s, ensure_ascii=False)


class Metrics(object):
    def __init__(self, spec):
        self.fonts = spec["fonts"]
        cjk = self.fonts.get("cjk")
        if not isinstance(cjk, dict):
            fail("spec.fonts.cjk missing")
        if cjk.get("w") != 16 or cjk.get("h") != 16 or cjk.get("baseline") != 13:
            fail("spec.fonts.cjk must be {w:16, h:16, baseline:13}, got %r" % (cjk,))
        self.cjk_w = cjk["w"]

    def height(self, font):
        return self.fonts[str(font)]["height"]

    def width(self, s, font, lang="en"):
        tbl = self.fonts[str(font)]["widths"]
        n = 0
        for ch in s:
            o = ord(ch)
            if 32 <= o <= 126:
                n += tbl[o - 32]
            elif o < 32 or o == 127:
                fail("unsupported control character 0x%02X in %r (%s)" % (o, s, lang))
            else:
                if font in (1, 6):
                    fail("font %d cannot contain non-ASCII character %r in %r (%s)"
                         % (font, ch, s, lang))
                if o > 0xFFFF:
                    fail("non-BMP character U+%05X cannot be stored in uint16_t (%s)"
                         % (o, lang))
                n += self.cjk_w
        return n


class StringPool(object):
    """Parallel zh/en pool: index i pairs items_zh[i] with items_en[i]."""

    def __init__(self):
        self.items = []
        self.zh = []
        self.en = []
        self.index = {}

    def add(self, zh, en):
        if not isinstance(zh, str) or not isinstance(en, str):
            fail("string pool: expected (zh, en) strings, got (%r, %r)" % (zh, en))
        for ch in zh:
            o = ord(ch)
            if o < 32 or o == 127:
                fail("string pool: unsupported character 0x%02X in zh %r" % (o, zh))
            if o > 0xFFFF:
                fail("string pool: non-BMP character U+%05X in zh %r" % (o, zh))
        for ch in en:
            o = ord(ch)
            if o < 32 or o > 126:
                fail("string pool: English string must be printable ASCII, got 0x%02X in %r"
                     % (o, en))
        key = (zh, en)
        if key not in self.index:
            self.index[key] = len(self.items)
            self.items.append(key)
            self.zh.append(zh)
            self.en.append(en)
        return self.index[key]


class Builder(object):
    def __init__(self, spec, label, check_fit=True, check_area=True):
        self.spec = spec
        self.label = label
        self.m = Metrics(spec)
        self.check_fit = check_fit
        self.check_area = check_area
        self.pool = StringPool()
        self.color_specs = []
        self.color_spec_map = {}
        self.color_rules = []
        self.shape_specs = []
        self.shape_spec_map = {}
        self.shape_rules = []
        self.templates = []
        self.template_map = {}
        self.tpl_parts = []
        self.state_texts = []
        self.state_text_map = {}
        self.sources = []
        self.source_index = {}
        self.src_cases = []
        self.elems = collections.OrderedDict()
        self.elems_zh = collections.OrderedDict()
        self.theme_data = collections.OrderedDict()
        self.classic_items = []

    # ------------------------------------------------------------ helpers
    def role(self, v, where):
        if not isinstance(v, str) or v not in ROLES:
            fail("%s: unknown palette role %r" % (where, v))
        return ROLES[v]

    def cond(self, v, where):
        if not isinstance(v, str):
            fail("%s: condition must be a string, got %r" % (where, v))
        key = v.strip()
        if key not in CONDS:
            fail("%s: unknown condition %r" % (where, v))
        return CONDS[key]

    def shape_id(self, v, where):
        if not isinstance(v, str) or v not in SHAPES:
            fail("%s: unknown shape %r" % (where, v))
        return SHAPES[v]

    def bstr(self, v, where):
        if not isinstance(v, dict):
            fail("%s: expected bilingual string {zh,en}, got %r" % (where, v))
        if set(v.keys()) != {"zh", "en"}:
            fail("%s: bilingual string must have exactly zh+en keys, got %s"
                 % (where, sorted(v.keys())))
        zh = v["zh"]
        en = v["en"]
        if not isinstance(zh, str) or not isinstance(en, str):
            fail("%s: zh/en must be strings, got (%r, %r)" % (where, zh, en))
        return zh, en

    # ------------------------------------------------------------ value specs
    def add_color_spec(self, default_role, rules):
        key = (default_role, tuple(rules))
        if key in self.color_spec_map:
            return self.color_spec_map[key]
        first = len(self.color_rules)
        self.color_rules.extend(rules)
        idx = len(self.color_specs)
        self.color_specs.append((first, default_role, len(rules)))
        self.color_spec_map[key] = idx
        return idx

    def compile_color(self, v, where):
        if isinstance(v, str):
            return self.add_color_spec(self.role(v, where), [])
        if isinstance(v, dict):
            extra = set(v.keys()) - {"default", "rules"}
            if extra:
                fail("%s: unknown keys in color rule spec: %s" % (where, sorted(extra)))
            if "default" not in v:
                fail("%s: color rule spec missing default" % where)
            d = self.role(v["default"], where + ".default")
            rules = []
            for i, r in enumerate(v.get("rules", [])):
                rw = "%s.rules[%d]" % (where, i)
                if not isinstance(r, dict):
                    fail("%s: rule must be an object" % rw)
                rk = set(r.keys())
                if rk != {"when", "color"}:
                    fail("%s: rule keys must be when+color, got %s" % (rw, sorted(rk)))
                rules.append((self.cond(r["when"], rw), self.role(r["color"], rw)))
            return self.add_color_spec(d, rules)
        fail("%s: color must be a role string or rule object, got %r" % (where, v))

    def add_shape_spec(self, default_shape, rules):
        key = (default_shape, tuple(rules))
        if key in self.shape_spec_map:
            return self.shape_spec_map[key]
        first = len(self.shape_rules)
        self.shape_rules.extend(rules)
        idx = len(self.shape_specs)
        self.shape_specs.append((first, SHAPES[default_shape], len(rules)))
        self.shape_spec_map[key] = idx
        return idx

    def compile_shape(self, v, where):
        if isinstance(v, str):
            self.shape_id(v, where)
            return self.add_shape_spec(v, [])
        if isinstance(v, dict):
            extra = set(v.keys()) - {"default", "rules"}
            if extra:
                fail("%s: unknown keys in shape rule spec: %s" % (where, sorted(extra)))
            if "default" not in v:
                fail("%s: shape rule spec missing default" % where)
            self.shape_id(v["default"], where + ".default")
            rules = []
            for i, r in enumerate(v.get("rules", [])):
                rw = "%s.rules[%d]" % (where, i)
                if not isinstance(r, dict):
                    fail("%s: rule must be an object" % rw)
                rk = set(r.keys())
                if rk != {"when", "shape"}:
                    fail("%s: rule keys must be when+shape, got %s" % (rw, sorted(rk)))
                rules.append((self.cond(r["when"], rw), self.shape_id(r["shape"], rw)))
            return self.add_shape_spec(v["default"], rules)
        fail("%s: shape must be a shape string or rule object, got %r" % (where, v))

    # ------------------------------------------------------------ templates
    def _parse_template(self, tpl, where, lang):
        if not isinstance(tpl, str):
            fail("%s: template must be a string" % where)
        stripped = re.sub(r"\{[^{}]*\}", "", tpl)
        if "{" in stripped or "}" in stripped:
            fail("%s: malformed template %r" % (where, tpl))
        parts = []
        pos = 0
        for m in re.finditer(r"\{([^{}]*)\}", tpl):
            if m.start() > pos:
                parts.append(("lit", tpl[pos:m.start()], None, None))
            expr = m.group(1)
            if ":" in expr:
                var_name, fmt_str = expr.split(":", 1)
            else:
                var_name, fmt_str = expr, None
            if var_name not in TEMPLATE_VARS:
                fail("%s: unknown template variable {%s}" % (where, expr))
            var_enum, fmt_enum, expect_fmt = TEMPLATE_VARS[var_name]
            if fmt_str is not None and fmt_str != expect_fmt:
                fail("%s: unsupported format {%s} (expected %r)" % (where, expr, expect_fmt))
            parts.append(("var", None, var_enum, fmt_enum))
            pos = m.end()
        if pos < len(tpl):
            parts.append(("lit", tpl[pos:], None, None))
        if not parts:
            parts.append(("lit", "", None, None))
        return parts

    def compile_template(self, tpl, where):
        zh, en = self.bstr(tpl, where)
        key = (zh, en)
        if key in self.template_map:
            return self.template_map[key]
        pz = self._parse_template(zh, where + ".zh", "zh")
        pe = self._parse_template(en, where + ".en", "en")
        sig_z = [(p[0], p[2], p[3]) for p in pz]
        sig_e = [(p[0], p[2], p[3]) for p in pe]
        if sig_z != sig_e:
            fail("%s: zh/en template structure differs: %r vs %r" % (where, zh, en))
        first = len(self.tpl_parts)
        for pz_part, pe_part in zip(pz, pe):
            if pz_part[0] == "lit":
                lit_idx = self.pool.add(pz_part[1], pe_part[1])
                self.tpl_parts.append((lit_idx, "TFT_VAR_NONE", "TFT_VFMT_STR"))
            else:
                self.tpl_parts.append((NONE16, pz_part[2], pz_part[3]))
        idx = len(self.templates)
        self.templates.append((first, len(pz)))
        self.template_map[key] = idx
        return idx

    # ------------------------------------------------------------ sources
    def compile_sources(self):
        sources = self.spec["sources"]
        for name, s in sources.items():
            idx = len(self.sources)
            self.source_index[name] = idx
            self.sources.append(self.compile_source(name, s))
        return idx if sources else None

    def compile_source(self, name, s):
        where = "source %r" % name
        if not isinstance(s, dict):
            fail("%s: must be object" % where)
        kind = s.get("kind")
        if kind not in SRC_KINDS:
            fail("%s: unknown source kind %r" % (where, kind))
        str_a = NONE16
        str_b = NONE16
        str_c = NONE16
        case_first = 0
        case_cnt = 0
        tpl_idx = NONE16
        states_idx = NONE16
        invalid_cond = COND_NONE
        field = "TFT_FIELD_NONE"
        known_extra = {"kind", "max_text", "note"}
        if "max_text" in s:
            self.bstr(s["max_text"], where + ".max_text")
        if kind == "literal":
            self._check_keys(s, known_extra | {"text"}, where)
            if "text" not in s:
                fail("%s: literal source missing text" % where)
            str_a = self.pool.add(*self.bstr(s["text"], where + ".text"))
        elif kind == "template":
            self._check_keys(s, known_extra | {"template"}, where)
            if "template" not in s:
                fail("%s: template source missing template" % where)
            tpl_idx = self.compile_template(s["template"], where + ".template")
        elif kind == "state_text":
            self._check_keys(s, known_extra | {"map"}, where)
            mp = s.get("map")
            if mp is None:
                mp = STATE_TEXT_EXPECT
            if not isinstance(mp, dict) or set(mp.keys()) != {"normal", "warning", "protected"}:
                fail("%s: state_text map must have normal/warning/protected" % where)
            trip = []
            for k in ("normal", "warning", "protected"):
                zh, en = self.bstr(mp[k], "%s.map.%s" % (where, k))
                trip.append(self.pool.add(zh, en))
            trip = tuple(trip)
            if trip in self.state_text_map:
                states_idx = self.state_text_map[trip]
            else:
                states_idx = len(self.state_texts)
                self.state_texts.append(trip)
                self.state_text_map[trip] = states_idx
        elif kind == "channel":
            self._check_keys(s, known_extra | {"field", "format", "invalid_text"}, where)
            fld = s.get("field")
            if fld not in ("v", "i"):
                fail("%s: channel field must be v/i, got %r" % (where, fld))
            fmt = self.bstr(s.get("format"), where + ".format")
            if fmt[0] not in CHANNEL_FORMATS or fmt[1] not in CHANNEL_FORMATS:
                fail("%s: unsupported channel format %r" % (where, s.get("format")))
            if "invalid_text" not in s:
                fail("%s: channel source missing invalid_text" % where)
            inv = self.bstr(s["invalid_text"], where + ".invalid_text")
            field = FIELDS[fld]
            str_a = self.pool.add(*fmt)
            str_b = self.pool.add(*inv)
        elif kind == "channel_status":
            self._check_keys(s, known_extra | {"ok_text", "na_text"}, where)
            ok = self.bstr(s.get("ok_text", DEFAULT_OK_TEXT), where + ".ok_text")
            na = self.bstr(s.get("na_text", DEFAULT_NA_TEXT), where + ".na_text")
            str_a = self.pool.add(*ok)   # ok text
            str_b = self.pool.add(*na)   # na text
        elif kind == "channel_valid":
            self._check_keys(s, known_extra, where)
        elif kind == "channel_ratio":
            self._check_keys(s, known_extra | {"field", "scale"}, where)
            if s.get("field") != "i":
                fail("%s: channel_ratio only supports field i, got %r" % (where, s.get("field")))
            if s.get("scale") != "alarm_current":
                fail("%s: unsupported channel_ratio scale %r" % (where, s.get("scale")))
            field = FIELDS["i"]
        elif kind == "scalar":
            self._check_keys(s, known_extra | {"field", "format", "invalid_text", "invalid_when"}, where)
            fld = s.get("field")
            if fld not in ("p_total", "t_cable", "t_board"):
                fail("%s: scalar field must be p_total/t_cable/t_board, got %r" % (where, fld))
            fmt = self.bstr(s.get("format"), where + ".format")
            if fmt[0] not in SCALAR_FORMATS or fmt[1] not in SCALAR_FORMATS:
                fail("%s: unsupported scalar format %r" % (where, s.get("format")))
            field = FIELDS[fld]
            str_a = self.pool.add(*fmt)
            if "invalid_when" in s:
                invalid_cond = self._cond_value(s["invalid_when"], where + ".invalid_when")
                if "invalid_text" not in s:
                    fail("%s: scalar with invalid_when requires invalid_text" % where)
                str_b = self.pool.add(*self.bstr(s["invalid_text"], where + ".invalid_text"))
            elif "invalid_text" in s:
                str_b = self.pool.add(*self.bstr(s["invalid_text"], where + ".invalid_text"))
        elif kind in ("enum", "composite"):
            self._check_keys(s, known_extra | {"cases", "default"}, where)
            cases = s.get("cases")
            if not isinstance(cases, list) or not cases:
                fail("%s: %s requires non-empty cases" % (where, kind))
            case_first = len(self.src_cases)
            for i, c in enumerate(cases):
                cw = "%s.cases[%d]" % (where, i)
                if not isinstance(c, dict):
                    fail("%s: case must be object" % cw)
                keys = set(c.keys())
                if "when" not in c:
                    fail("%s: case missing when" % cw)
                if ("text" in c) == ("template" in c):
                    fail("%s: case must have exactly one of text/template" % cw)
                if keys - {"when", "text", "template"}:
                    fail("%s: unknown case keys %s" % (cw, sorted(keys - {"when", "text", "template"})))
                cond_enum = self.cond(c["when"], cw)
                if "template" in c:
                    tpl_i = self.compile_template(c["template"], cw + ".template")
                    self.src_cases.append((tpl_i, NONE16, cond_enum, 1))
                else:
                    zh, en = self.bstr(c["text"], cw + ".text")
                    self.src_cases.append((NONE16, self.pool.add(zh, en), cond_enum, 0))
            case_cnt = len(cases)
            if "default" in s:
                dzh, den = self.bstr(s["default"], where + ".default")
            else:
                dzh, den = "", ""
            str_c = self.pool.add(dzh, den)
        else:
            fail("%s: unhandled source kind %r" % (where, kind))
        return {
            "str_a": str_a, "str_b": str_b, "str_c": str_c,
            "case_first": case_first, "case_cnt": case_cnt,
            "tpl_idx": tpl_idx, "states_idx": states_idx,
            "kind": SRC_KINDS[kind], "field": field,
            "invalid_cond": invalid_cond,
        }

    def _cond_value(self, v, where):
        key = v.strip() if isinstance(v, str) else None
        if key not in CONDS:
            fail("%s: unknown condition %r" % (where, v))
        return list(CONDS.keys()).index(key)

    def _check_keys(self, obj, allowed, where):
        extra = set(obj.keys()) - allowed
        if extra:
            fail("%s: unknown keys %s" % (where, sorted(extra)))

    # ------------------------------------------------------------ states
    def compile_state(self, theme):
        tid = theme["id"]
        st = theme.get("state")
        if not isinstance(st, dict):
            fail("theme %d: missing state" % tid)
        allowed = {"trigger", "blink_hz", "phase", "normal", "warning", "protected", "note", "border_layer"}
        extra = set(st.keys()) - allowed
        if extra:
            fail("theme %d state: unknown keys %s" % (tid, sorted(extra)))
        styles = []
        for key in ("normal", "warning", "protected"):
            if key not in st:
                fail("theme %d state: missing %s" % (tid, key))
            sw = "theme %d state.%s" % (tid, key)
            entry = st[key]
            if not isinstance(entry, dict):
                fail("%s: must be object" % sw)
            self._check_keys(entry, {"strip", "border", "border_thickness", "blink"}, sw)
            strip = entry.get("strip")
            if not isinstance(strip, dict):
                fail("%s: missing strip" % sw)
            self._check_keys(strip, {"bg", "fg", "text"}, sw + ".strip")
            bg = self._role_pair(strip.get("bg"), sw + ".strip.bg")
            fg = self._role_pair(strip.get("fg"), sw + ".strip.fg")
            border = self._role_pair(entry.get("border"), sw + ".border")
            bt = entry.get("border_thickness", 1)
            if not is_int(bt) or bt < 1 or bt > 8:
                fail("%s: border_thickness must be int 1..8" % sw)
            if "text" not in strip:
                fail("%s: strip.text missing" % sw)
            self.bstr(strip["text"], sw + ".strip.text")
            styles.append({"bg": bg, "fg": fg, "border": border, "border_thickness": bt})
        return styles

    def _role_pair(self, v, where):
        if isinstance(v, str):
            r = self.role(v, where)
            return (r, r)
        if isinstance(v, list):
            if len(v) == 1:
                r = self.role(v[0], where)
                return (r, r)
            if len(v) == 2:
                return (self.role(v[0], where + "[0]"), self.role(v[1], where + "[1]"))
        fail("%s: must be role string or 2-role list, got %r" % (where, v))

    # ------------------------------------------------------------ elements
    def _resolve_lang_elem(self, el, lang, where):
        """Return element dict with lang_geom.zh applied for lang == 'zh'.

        lang_geom.zh may carry any subset of geometry keys: text elements may
        also override font / ax / ay / align; non-text elements (line / rect /
        bar / indicator) may override x / y / w / h (e.g. a rule line moved
        down in the Chinese layout).  English always uses the original fields.
        """
        if "lang_geom" not in el:
            return el
        kind = el.get("kind")
        lg = el.get("lang_geom")
        if not isinstance(lg, dict):
            fail("%s: lang_geom must be an object" % where)
        extra = set(lg.keys()) - {"zh"}
        if extra:
            fail("%s: unknown lang_geom keys %s" % (where, sorted(extra)))
        zg = lg.get("zh")
        if not isinstance(zg, dict):
            fail("%s: lang_geom.zh must be an object" % where)
        allowed = {"x", "y", "w", "h"}
        if kind == "text":
            allowed |= {"font", "ax", "ay", "align"}
        extra2 = set(zg.keys()) - allowed
        if extra2:
            fail("%s: unknown/invalid lang_geom.zh keys %s for kind %r"
                 % (where, sorted(extra2), kind))
        for k in allowed - {"align"}:
            if k in zg and not is_int(zg[k]):
                fail("%s: lang_geom.zh.%s must be integer" % (where, k))
        if "font" in zg and zg["font"] not in ALLOWED_FONTS:
            fail("%s: lang_geom.zh.font %r not in 1/2/4/6" % (where, zg["font"]))
        if "align" in zg and zg["align"] not in ALIGNS:
            fail("%s: lang_geom.zh.align unknown %r" % (where, zg["align"]))
        if lang != "zh":
            return el
        merged = dict(el)
        for k in allowed:
            if k in zg:
                merged[k] = zg[k]
        merged.pop("lang_geom", None)
        return merged

    def compile_group(self, elems, tid, orient, group, sw, sh, static_elems=None):
        if not isinstance(elems, list):
            fail("theme %d %s %s: group must be list" % (tid, orient, group))
        en_list = []
        zh_list = []
        for e in elems:
            en_list.append(self.compile_elem(e, tid, orient, group, sw, sh, static_elems, "en"))
            zh_list.append(self.compile_elem(e, tid, orient, group, sw, sh, static_elems, "zh"))
        name = "kTftElems_t%d_%s_%s" % (tid, "L" if orient == "landscape" else "P", group)
        self.elems[name] = en_list
        has_zh = any(isinstance(e, dict) and "lang_geom" in e for e in elems)
        if has_zh:
            self.elems_zh[name] = zh_list
        return len(en_list), has_zh

    def compile_elem(self, el0, tid, orient, group, sw, sh, static_elems, lang):
        if not isinstance(el0, dict):
            fail("theme %d %s %s: element must be object" % (tid, orient, group))
        eid = el0.get("id")
        if not isinstance(eid, str) or not eid:
            fail("theme %d %s %s: element missing id" % (tid, orient, group))
        where = "t%d/%s/%s/%s[%s]" % (tid, orient, group, eid, lang)
        el = self._resolve_lang_elem(el0, lang, where)
        layer = el.get("layer")
        want_layer = "dynamic" if "ynamic" in group else "static"
        if layer is not None and layer != want_layer:
            fail("%s: layer %r does not match group %s" % (where, layer, group))
        kind = el.get("kind")
        if kind not in KINDS:
            fail("%s: unknown element kind %r" % (where, kind))
        for key in ("x", "y", "w", "h"):
            if not is_int(el.get(key)):
                fail("%s: %s must be integer" % (where, key))
        x, y, w, h = el["x"], el["y"], el["w"], el["h"]
        if w <= 0 or h <= 0:
            fail("%s: non-positive size (%d,%d)" % (where, w, h))
        if x < 0 or y < 0 or x + w > sw or y + h > sh:
            fail("%s: outside screen (%d,%d,%d,%d) screen %dx%d" % (where, x, y, w, h, sw, sh))

        flags = 0
        state_ref_s = el.get("state_ref")
        if state_ref_s is None:
            state_ref = 0
        elif state_ref_s == "strip":
            state_ref = 1
        elif state_ref_s == "border":
            state_ref = 2
        else:
            fail("%s: unknown state_ref %r" % (where, state_ref_s))
        flags |= state_ref
        if group == "layoutDynamic" and eid in ("strip", "strip_shape"):
            flags |= 0x10
        src_name = el.get("source")
        temp_sel = 0
        if isinstance(src_name, str):
            if src_name.startswith("t_cable"):
                temp_sel = 1
            elif src_name.startswith("t_board"):
                temp_sel = 2
        flags |= temp_sel << 2
        index = el.get("index", 0)
        if not is_int(index) or index < 0 or index > 5:
            fail("%s: index must be int 0..5, got %r" % (where, index))

        color_spec = NONE16
        bg_spec = NONE16
        shape_spec = NONE16
        tick_color = NONE16
        tick_permille = 0
        source = NONE16
        text_idx = NONE16
        font = 0
        align = "TFT_ALIGN_TL"
        ax, ay = x, y
        pattern = "TFT_PAT_NONE"
        line_shape = "TFT_LINE_FRAME"
        thickness = 0

        if kind == "text":
            if state_ref == 2:
                fail("%s: state_ref border is only valid on line elements" % where)
            font = el.get("font")
            if not is_int(font) or font not in ALLOWED_FONTS:
                fail("%s: invalid font %r (allowed 1/2/4/6)" % (where, font))
            align_s = el.get("align")
            if align_s not in ALIGNS:
                fail("%s: unknown align %r" % (where, align_s))
            align = ALIGNS[align_s]
            for key in ("ax", "ay"):
                if not is_int(el.get(key)):
                    fail("%s: text %s must be integer" % (where, key))
            ax, ay = el["ax"], el["ay"]
            if state_ref == 1:
                if el.get("color") is not None or el.get("bg") is not None:
                    fail("%s: state_ref strip text must not set color/bg" % where)
            else:
                if "color" not in el or "bg" not in el or el.get("color") is None or el.get("bg") is None:
                    fail("%s: text requires color and bg" % where)
                color_spec = self.compile_color(el["color"], where + ".color")
                bg_spec = self.compile_color(el["bg"], where + ".bg")
            fit_checks = []  # list of (string, label)
            if "source" in el:
                if not isinstance(src_name, str) or src_name not in self.source_index:
                    fail("%s: unknown data source %r" % (where, src_name))
                source = self.source_index[src_name]
                fit_s = self._fit_candidate(src_name, lang)
                if fit_s is not None:
                    self._check_font_chars(fit_s, font, where + " source fit")
                    fit_checks.append((fit_s, "source " + src_name))
                if font in (1, 6):
                    self._check_source_font(src_name, font, where, lang)
                if "max_text" in el:
                    mzh, men = self.bstr(el["max_text"], where + ".max_text")
                    ms = mzh if lang == "zh" else men
                    self._check_font_chars(ms, font, where + ".max_text")
                    fit_checks.append((ms, "max_text"))
            else:
                if "text" not in el:
                    fail("%s: text element requires text or source" % where)
                tzh, ten = self.bstr(el["text"], where + ".text")
                ts = tzh if lang == "zh" else ten
                text_idx = self.pool.add(tzh, ten)
                self._check_font_chars(ts, font, where + ".text")
                fit_checks.append((ts, "text"))
                if "max_text" in el:
                    mzh, men = self.bstr(el["max_text"], where + ".max_text")
                    ms = mzh if lang == "zh" else men
                    self._check_font_chars(ms, font, where + ".max_text")
                    fit_checks.append((ms, "max_text"))
            if self.check_fit:
                for fs, flabel in fit_checks:
                    self._check_text_fit(fs, font, align_s, ax, ay, x, y, w, h, sw, sh,
                                         where + " " + flabel, lang)
        elif kind == "rect":
            if "color" not in el:
                fail("%s: rect requires color" % where)
            color_spec = self.compile_color(el["color"], where + ".color")
            pat = el.get("pattern")
            if pat is not None:
                if pat not in PATTERNS:
                    fail("%s: unknown pattern %r" % (where, pat))
                pattern = PATTERNS[pat]
        elif kind == "line":
            if "shape" not in el or el.get("shape") not in LINE_SHAPES:
                fail("%s: unknown line shape %r" % (where, el.get("shape")))
            line_shape = LINE_SHAPES[el["shape"]]
            thickness = el.get("thickness", 1)
            if not is_int(thickness) or thickness < 1 or thickness > 8:
                fail("%s: line thickness must be int 1..8" % where)
            if state_ref == 2:
                if el.get("color") is not None:
                    fail("%s: state_ref border line must not set color" % where)
            else:
                if state_ref == 1:
                    fail("%s: state_ref strip is only valid on text elements" % where)
                if "color" not in el:
                    fail("%s: line requires color" % where)
                color_spec = self.compile_color(el["color"], where + ".color")
        elif kind == "bar":
            if state_ref != 0:
                fail("%s: state_ref not supported on bar" % where)
            if "color" not in el or "bg" not in el:
                fail("%s: bar requires color and bg" % where)
            color_spec = self.compile_color(el["color"], where + ".color")
            bg_spec = self.compile_color(el["bg"], where + ".bg")
            if not isinstance(src_name, str) or src_name not in self.source_index:
                fail("%s: unknown bar data source %r" % (where, src_name))
            if self.spec["sources"][src_name]["kind"] != "channel_ratio":
                fail("%s: bar source %r must be kind channel_ratio" % (where, src_name))
            source = self.source_index[src_name]
            tk = el.get("tick")
            if tk is not None:
                if not isinstance(tk, dict) or set(tk.keys()) != {"ratio", "color"}:
                    fail("%s: tick must be {ratio, color}" % where)
                ratio = tk["ratio"]
                if not isinstance(ratio, (int, float)) or isinstance(ratio, bool) or not (0.0 <= ratio <= 1.0):
                    fail("%s: tick ratio must be 0..1" % where)
                tick_permille = int(round(ratio * 1000.0))
                tick_color = self.role(tk["color"], where + ".tick.color")
        elif kind == "indicator":
            if state_ref != 0:
                fail("%s: state_ref not supported on indicator" % where)
            if "color" not in el:
                fail("%s: indicator requires color" % where)
            color_spec = self.compile_color(el["color"], where + ".color")
            if "shape" in el:
                shape_spec = self.compile_shape(el["shape"], where + ".shape")
            else:
                shape_spec = self.add_shape_spec("none", [])
            bg_role = self._indicator_bg_role(static_elems or [], x, y, w, h, where, lang)
            bg_spec = self.add_color_spec(bg_role, [])
        else:
            fail("%s: unhandled kind %r" % (where, kind))

        return {
            "id": eid, "x": x, "y": y, "w": w, "h": h, "ax": ax, "ay": ay,
            "color_spec": color_spec, "bg_spec": bg_spec, "shape_spec": shape_spec,
            "tick_color": tick_color, "tick_permille": tick_permille,
            "source": source, "text_idx": text_idx,
            "kind": KINDS[kind], "font": font, "align": align,
            "index": index, "flags": flags, "pattern": pattern,
            "line_shape": line_shape, "thickness": thickness,
        }

    def _indicator_bg_role(self, static_elems, x, y, w, h, where, lang="en"):
        cx = x + w // 2
        cy = y + h // 2
        role = "bg"
        for e0 in static_elems:
            if e0.get("kind") != "rect" or e0.get("pattern"):
                continue
            e = self._resolve_lang_elem(e0, lang, where + ".indicator-bg")
            if e["x"] <= cx < e["x"] + e["w"] and e["y"] <= cy < e["y"] + e["h"]:
                c = e.get("color")
                if isinstance(c, str):
                    if c not in ROLES:
                        fail("%s: unknown static role %r under indicator" % (where, c))
                    role = c
                elif isinstance(c, dict):
                    d = c.get("default")
                    if d not in ROLES:
                        fail("%s: bad rule rect under indicator" % where)
                    role = d
        return ROLES[role]

    def _fit_candidate(self, src_name, lang):
        src = self.spec["sources"][src_name]
        if "max_text" in src:
            return src["max_text"][lang]
        k = src["kind"]
        if k == "channel_valid":
            return "1"
        if k == "channel_status":
            t = src.get("na_text") or src.get("ok_text")
            if isinstance(t, dict):
                return t.get(lang, "")
            return "NA"
        if k == "channel_ratio":
            return "1.000"
        if k in ("enum", "composite"):
            d = src.get("default")
            if isinstance(d, dict):
                return d.get(lang, "")
            return ""
        if k == "state_text":
            mp = src.get("map") or STATE_TEXT_EXPECT
            return mp["protected"][lang]
        return None

    def _check_font_chars(self, s, font, where):
        if font in (1, 6):
            for ch in s:
                if not (32 <= ord(ch) <= 126):
                    fail("%s: font %d element must not contain non-ASCII character %r in %r"
                         % (where, font, ch, s))
        if font == 6:
            bad = set(s) - FONT6_ALLOWED
            if bad:
                fail("%s: font 6 only allows digits/punctuation (0-9 : - . = m p space), got %r"
                     % (where, sorted(bad)))

    def _template_lit_indices(self, tpl_idx):
        out = []
        first, cnt = self.templates[tpl_idx]
        for p in self.tpl_parts[first:first + cnt]:
            if p[0] != NONE16:
                out.append(p[0])
        return out

    def _source_string_indices(self, src):
        idx = set()
        k = src["kind"]
        if k == "literal":
            if src["str_a"] != NONE16:
                idx.add(src["str_a"])
        elif k == "template":
            if src["tpl_idx"] != NONE16:
                idx.update(self._template_lit_indices(src["tpl_idx"]))
        elif k == "state_text":
            if src["states_idx"] != NONE16:
                idx.update(self.state_texts[src["states_idx"]])
        elif k in ("channel", "scalar"):
            if src["str_a"] != NONE16:
                idx.add(src["str_a"])
            if src["str_b"] != NONE16:
                idx.add(src["str_b"])
        elif k == "channel_status":
            if src["str_a"] != NONE16:
                idx.add(src["str_a"])
            if src["str_b"] != NONE16:
                idx.add(src["str_b"])
        elif k in ("enum", "composite"):
            for i in range(src["case_cnt"]):
                tpl_i, text_i, _c, is_tpl = self.src_cases[src["case_first"] + i]
                if is_tpl:
                    idx.update(self._template_lit_indices(tpl_i))
                elif text_i != NONE16:
                    idx.add(text_i)
            if src["str_c"] != NONE16:
                idx.add(src["str_c"])
        return idx

    def _check_source_font(self, src_name, font, where, lang):
        if font not in (1, 6):
            return
        src = self.sources[self.source_index[src_name]]
        strings = self.pool.en if lang == "en" else self.pool.zh
        for i in sorted(self._source_string_indices(src)):
            self._check_font_chars(strings[i], font, where + " source %s %s" % (src_name, lang))
        if font == 6 and not self._font6_source_ok(self.spec["sources"][src_name], lang):
            fail("%s: font 6 only allows digits/punctuation (0-9 : - . = m p space); source %s (%s) is not numeric-only"
                 % (where, src_name, lang))

    def _check_text_fit(self, s, font, align, ax, ay, x, y, w, h, sw, sh, where, lang):
        tw = self.m.width(s, font, lang)
        th = self.m.height(font)
        if align == "tl":
            x0, y0 = ax, ay
        elif align == "tr":
            x0, y0 = ax - tw, ay
        else:
            x0, y0 = ax - tw // 2, ay - th // 2
        if x0 < x or y0 < y or x0 + tw > x + w or y0 + th > y + h:
            fail("%s: text %r (%d,%d,%d,%d) exceeds element rect (%d,%d,%d,%d)"
                 % (where, s, x0, y0, tw, th, x, y, w, h))
        ex_l = 1 if align == "mc" else 0
        ex_r = 2 if align == "tr" else (1 if align == "mc" else 0)
        if x0 - ex_l < 0 or y0 < 0 or x0 + tw + ex_r > sw or y0 + th > sh:
            fail("%s: text %r datum erase exceeds screen" % (where, s))

    def _font6_template_ok(self, tpl):
        stripped = re.sub(r"\{[^{}]*\}", "", tpl)
        if not set(stripped) <= FONT6_ALLOWED:
            return False
        for m in re.finditer(r"\{([^{}]*)\}", tpl):
            name = m.group(1).split(":", 1)[0]
            if name not in DECIMAL_VARS:
                return False
        return True

    def _font6_source_ok(self, src, lang):
        k = src["kind"]
        if k == "literal":
            return set(src["text"][lang]) <= FONT6_ALLOWED
        if k == "template":
            return self._font6_template_ok(src["template"][lang])
        if k in ("channel", "scalar"):
            skel = re.sub(r"%[-+ 0-9.]*[fF]", "", src["format"][lang])
            if not set(skel) <= FONT6_ALLOWED:
                return False
            inv = src.get("invalid_text")
            if inv is not None and not set(inv[lang]) <= FONT6_ALLOWED:
                return False
            return True
        if k == "channel_ratio" or k == "channel_valid":
            return True
        if k == "channel_status":
            ok = src.get("ok_text", DEFAULT_OK_TEXT)[lang]
            na = src.get("na_text", DEFAULT_NA_TEXT)[lang]
            return set(ok) <= FONT6_ALLOWED and set(na) <= FONT6_ALLOWED
        if k in ("enum", "composite"):
            d = src.get("default", {"zh": "", "en": ""})
            if not set(d[lang]) <= FONT6_ALLOWED:
                return False
            for c in src["cases"]:
                if "text" in c:
                    if not set(c["text"][lang]) <= FONT6_ALLOWED:
                        return False
                else:
                    if not self._font6_template_ok(c["template"][lang]):
                        return False
            return True
        if k == "state_text":
            mp = src.get("map") or STATE_TEXT_EXPECT
            for key in ("normal", "warning", "protected"):
                if not set(mp[key][lang]) <= FONT6_ALLOWED:
                    return False
            return True
        return False

    # ------------------------------------------------------------ themes
    def compile_all(self, theme_ids):
        if not isinstance(self.spec.get("sources"), dict):
            fail("spec.sources missing")
        self.compile_sources()
        themes = self.spec.get("themes")
        if not isinstance(themes, list):
            fail("spec.themes missing")
        ids = [t.get("id") for t in themes]
        if ids != [0, 1, 2, 3, 4, 5]:
            fail("theme ids must be 0..5 in order, got %r" % (ids,))
        for role in ROLE_ORDER:
            if role not in self.spec.get("roles", {}):
                fail("spec.roles missing %s" % role)
        extra_roles = set(self.spec["roles"].keys()) - set(ROLE_ORDER)
        if extra_roles:
            fail("unexpected spec.roles entries: %s" % sorted(extra_roles))
        # classic (theme 0 string table) - keys in JSON order
        classic = self.spec.get("classic")
        if not isinstance(classic, dict) or not classic:
            fail("spec.classic missing or empty")
        self.classic_items = []
        for key, v in classic.items():
            if not isinstance(key, str) or not re.match(r"^[a-z][a-z0-9_]*$", key):
                fail("classic key %r is not a stable lowercase identifier" % (key,))
            zh, en = self.bstr(v, "classic.%s" % key)
            self.classic_items.append((key, zh, en))
        if len(self.classic_items) > 255:
            fail("classic table too large for uint8_t enum (%d)" % len(self.classic_items))

        for t in themes:
            tid = t["id"]
            palette = t.get("palette")
            if not isinstance(palette, dict):
                fail("theme %d: missing palette" % tid)
            if set(palette.keys()) != set(ROLE_ORDER):
                fail("theme %d: palette roles mismatch: %s" % (tid, sorted(set(palette.keys()) ^ set(ROLE_ORDER))))
            for name in ROLE_ORDER:
                if not re.match(r"^#[0-9a-fA-F]{6}$", str(palette[name])):
                    fail("theme %d: role %s color %r is not #rrggbb" % (tid, name, palette[name]))
            for orient in ("landscape", "portrait"):
                if orient not in t.get("layout", {}):
                    fail("theme %d: layout.%s missing" % (tid, orient))
            if tid not in theme_ids:
                self.compile_state(t)
                for orient in ("landscape", "portrait"):
                    sc = self.spec["screen"][orient]
                    lay = t["layout"][orient]
                    pv = t["provision"][orient]
                    self._compile_group_throwaway(lay.get("static"), tid, orient, "layoutStatic", sc["w"], sc["h"], None)
                    self._compile_group_throwaway(lay.get("dynamic"), tid, orient, "layoutDynamic", sc["w"], sc["h"], lay.get("static"))
                    self._compile_group_throwaway(pv.get("static"), tid, orient, "provStatic", sc["w"], sc["h"], None)
                    self._compile_group_throwaway(pv.get("dynamic"), tid, orient, "provDynamic", sc["w"], sc["h"], None)
                    self._compile_group_throwaway(t.get("boot", {}).get(orient), tid, orient, "boot", sc["w"], sc["h"], None)
                continue
            styles = self.compile_state(t)
            orient_data = []
            for orient in ("landscape", "portrait"):
                sc = self.spec["screen"][orient]
                sw, sh = sc["w"], sc["h"]
                lay = t["layout"][orient]
                pv = t["provision"][orient]
                if "static" not in lay or "dynamic" not in lay:
                    fail("theme %d %s: layout needs static+dynamic" % (tid, orient))
                O = "L" if orient == "landscape" else "P"
                n_ls, zh_ls = self.compile_group(lay["static"], tid, orient, "layoutStatic", sw, sh, None)
                n_ld, zh_ld = self.compile_group(lay["dynamic"], tid, orient, "layoutDynamic", sw, sh, lay["static"])
                base_dyn = "kTftElems_t%d_%s_layoutDynamic" % (tid, O)
                strip_keep = sum(1 for e in self.elems[base_dyn] if e["flags"] & 0x10)
                if strip_keep != 2:
                    fail("theme %d %s: expected strip+strip_shape in dynamic (found %d)" % (tid, orient, strip_keep))
                if not isinstance(pv, dict):
                    fail("theme %d %s: provision missing" % (tid, orient))
                clear = self._compile_overlay_rect(pv.get("clear"), sw, sh, "theme %d %s provision.clear" % (tid, orient))
                panel = self._compile_overlay_rect(pv.get("panel"), sw, sh, "theme %d %s provision.panel" % (tid, orient))
                n_ps, zh_ps = self.compile_group(pv.get("static"), tid, orient, "provStatic", sw, sh, None)
                n_pd, zh_pd = self.compile_group(pv.get("dynamic"), tid, orient, "provDynamic", sw, sh, None)
                boot = t.get("boot", {}).get(orient)
                if not isinstance(boot, list):
                    fail("theme %d %s: boot missing" % (tid, orient))
                for e in boot:
                    if not isinstance(e, dict) or e.get("kind") != "text":
                        fail("theme %d %s boot: only text elements are supported" % (tid, orient))
                n_bt, zh_bt = self.compile_group(boot, tid, orient, "boot", sw, sh, None)
                if self.check_area:
                    area_en = dyn_area(lay["dynamic"])
                    pct = 100.0 * area_en / float(sw * sh)
                    if pct > 25.0:
                        fail("theme %d %s: dynamic area %.1f%% exceeds 25%%" % (tid, orient, pct))
                    # Chinese text uses 16 px glyphs; the design doc (tft-themes.md
                    # §8.3) records the main-session ruling: zh dynamic area <= 27%,
                    # while English keeps the original <= 25% budget.
                    area_zh = dyn_area_lang(lay["dynamic"], "zh")
                    pct_zh = 100.0 * area_zh / float(sw * sh)
                    if pct_zh > 27.0:
                        fail("theme %d %s: zh dynamic area %.1f%% exceeds 27%%" % (tid, orient, pct_zh))
                groups = [
                    ("layoutStatic", n_ls, zh_ls), ("layoutDynamic", n_ld, zh_ld),
                    ("provStatic", n_ps, zh_ps), ("provDynamic", n_pd, zh_pd),
                    ("boot", n_bt, zh_bt),
                ]
                lists = []
                for gname, cnt, has_zh in groups:
                    en_name = "kTftElems_t%d_%s_%s" % (tid, O, gname)
                    zh_name = (en_name + "_zh") if has_zh else en_name
                    lists.append((en_name, zh_name, cnt))
                orient_data.append({
                    "orient": orient,
                    "lists": lists,
                    "clear": clear, "panel": panel,
                })
            self.theme_data[tid] = {"state": styles, "orient": orient_data}

    def _compile_group_throwaway(self, elems, tid, orient, group, sw, sh, static_elems):
        if not isinstance(elems, list):
            fail("theme %d %s %s: group must be list" % (tid, orient, group))
        for e in elems:
            self.compile_elem(e, tid, orient, group, sw, sh, static_elems, "en")
            self.compile_elem(e, tid, orient, group, sw, sh, static_elems, "zh")
        return len(elems)

    def _compile_overlay_rect(self, r, sw, sh, where):
        if not isinstance(r, dict):
            fail("%s: missing" % where)
        self._check_keys(r, {"x", "y", "w", "h", "color"}, where)
        for k in ("x", "y", "w", "h"):
            if not is_int(r.get(k)):
                fail("%s: %s must be integer" % (where, k))
        x, y, w, h = r["x"], r["y"], r["w"], r["h"]
        if w <= 0 or h <= 0 or x < 0 or y < 0 or x + w > sw or y + h > sh:
            fail("%s: rect outside screen (%d,%d,%d,%d)" % (where, x, y, w, h))
        return {"x": x, "y": y, "w": w, "h": h, "role": self.role(r.get("color"), where + ".color")}

    # ------------------------------------------------------------ render
    def max_active_dyn(self):
        # lists order: 0 layoutStatic, 1 layoutDynamic, 2 provStatic, 3 provDynamic, 4 boot
        best = 0
        for _tid, td in self.theme_data.items():
            for o in td["orient"]:
                best = max(best, o["lists"][1][2], 2 + o["lists"][3][2])
        return best

    def render_header(self, spec):
        with open(SPEC_PATH, "rb") as f:
            spec_sha = hashlib.sha256(f.read()).hexdigest()
        lines = []
        add = lines.append
        add("// AUTO-GENERATED FILE - DO NOT EDIT BY HAND.")
        add("// Source: .workbuddy/design/tft-themes.json (schema %s)" % spec.get("schema", "?"))
        add("// Generator: tools/gen_tft_themes.py")
        add("// Source SHA-256: %s (deterministic output: no timestamp)" % spec_sha)
        add("// Scope: themes 1-5 (PAPER LIGHT / HIGH CONTRAST / GRAY ALARM / NIGHT AMBER / MONO E-PAPER).")
        add("// Theme 0 (CLASSIC DARK) layout stays handwritten in display_theme.cpp; only kTftClassicStrings is generated for it.")
        add("// Bilingual: kTftStringsZh[] / kTftStringsEn[] are parallel (same index = same slot); template literals, state texts,")
        add("// branch texts and format strings all index that pair pool. Element arrays kTftElems_*_zh exist only for groups with lang_geom.zh.")
        add("#pragma once")
        add("#include <stdint.h>")
        add('#include "display_theme.h"')
        add("")
        add("#define TFT_NONE16 0xFFFFu")
        add("#define TFT_COND_NONE 0xFFu")
        add("#define TFT_DATA_MAX_DYN %du" % self.max_active_dyn())
        add("")
        add("enum TftRole : uint8_t {")
        for i, name in enumerate(ROLE_ORDER):
            add("  TFT_ROLE_%s = %d," % (name.upper(), i))
        add("  TFT_ROLE_COUNT = %d" % len(ROLE_ORDER))
        add("};")
        add("")
        add("enum TftElemKind : uint8_t { TFT_KIND_RECT = 0, TFT_KIND_TEXT = 1, TFT_KIND_BAR = 2, TFT_KIND_INDICATOR = 3, TFT_KIND_LINE = 4 };")
        add("enum TftAlign : uint8_t { TFT_ALIGN_TL = 0, TFT_ALIGN_TR = 1, TFT_ALIGN_MC = 2 };")
        add("enum TftPattern : uint8_t { TFT_PAT_NONE = 0, TFT_PAT_HSTRIPE = 1, TFT_PAT_VSTRIPE = 2, TFT_PAT_CHECKER = 3 };")
        add("enum TftLineShape : uint8_t { TFT_LINE_FRAME = 0, TFT_LINE_H = 1, TFT_LINE_V = 2 };")
        add("enum TftShape : uint8_t { TFT_SHAPE_NONE = 0, TFT_SHAPE_SQUARE = 1, TFT_SHAPE_HOLLOW_SQUARE = 2, TFT_SHAPE_CROSS = 3, TFT_SHAPE_TRIANGLE = 4 };")
        add("enum TftCond : uint8_t {")
        items = list(CONDS.items())
        for i, (expr, name) in enumerate(items):
            add("  %s = %d,  // %s" % (name, i, expr))
        add("  TFT_COND_COUNT = %d" % len(items))
        add("};")
        add("enum TftSrcKind : uint8_t {")
        for i, (k, name) in enumerate(SRC_KINDS.items()):
            add("  %s = %d," % (name, i))
        add("  TFT_SRC_COUNT = %d" % len(SRC_KINDS))
        add("};")
        add("enum TftSrcField : uint8_t { TFT_FIELD_NONE = 0, TFT_FIELD_V = 1, TFT_FIELD_I = 2, TFT_FIELD_P_TOTAL = 3, TFT_FIELD_T_CABLE = 4, TFT_FIELD_T_BOARD = 5 };")
        add("enum TftVar : uint8_t {")
        add("  TFT_VAR_NONE = 0xFF,")
        for i, (name, (enum_name, _, _)) in enumerate(TEMPLATE_VARS.items()):
            add("  %s = %d," % (enum_name, i))
        add("  TFT_VAR_COUNT = %d" % len(TEMPLATE_VARS))
        add("};")
        add("enum TftVarFmt : uint8_t { TFT_VFMT_STR = 0, TFT_VFMT_UINT = 1, TFT_VFMT_INT = 2, TFT_VFMT_HEX2 = 3, TFT_VFMT_HEX4 = 4 };")
        add("")
        add("// Theme 0 (handwritten) string table keys, in .workbuddy/design/tft-themes.json classic order.")
        add("enum TftClassicKey : uint8_t {")
        for i, (key, _zh, _en) in enumerate(self.classic_items):
            add("  TFT_CLASSIC_%s = %d," % (key.upper(), i))
        add("  TFT_CLASSIC_KEY_COUNT = %d" % len(self.classic_items))
        add("};")
        add("")
        add("""struct TftRule { uint8_t cond; uint8_t val; };
struct TftValueSpec { uint16_t first; uint8_t def; uint8_t count; };
struct TftSrcCase { uint16_t tpl_idx; uint16_t text_idx; uint8_t cond; uint8_t is_tpl; };
struct TftSource {
  uint16_t str_a;
  uint16_t str_b;
  uint16_t str_c;
  uint16_t case_first;
  uint16_t tpl_idx;
  uint16_t states_idx;
  uint8_t kind;
  uint8_t field;
  uint8_t invalid_cond;
  uint8_t case_cnt;
};
struct TftTplPart { uint16_t lit_idx; uint8_t var; uint8_t fmt; };
struct TftTemplate { uint16_t part_first; uint8_t part_cnt; uint8_t pad; };
struct TftStateStyle { uint8_t strip_bg[2]; uint8_t strip_fg[2]; uint8_t border[2]; uint8_t border_thickness; };
struct TftElem {
  int16_t x, y, w, h;
  int16_t ax, ay;
  uint16_t color_spec;
  uint16_t bg_spec;
  uint16_t shape_spec;
  uint16_t tick_color;
  uint16_t tick_permille;
  uint16_t source;
  uint16_t text_idx;
  uint8_t kind;
  uint8_t font;
  uint8_t align;
  uint8_t index;
  uint8_t flags;
  uint8_t pattern;
  uint8_t line_shape;
  uint8_t thickness;
};
struct TftElemList { const TftElem *elems; uint16_t count; };
struct TftThemeOrient {
  TftElemList layout_static[2];
  TftElemList layout_dynamic[2];
  TftElemList prov_static[2];
  TftElemList prov_dynamic[2];
  TftElemList boot[2];
  int16_t clear_x, clear_y, clear_w, clear_h;
  int16_t panel_x, panel_y, panel_w, panel_h;
  uint8_t clear_role;
  uint8_t panel_role;
};
struct TftThemeData { TftThemeOrient orient[2]; TftStateStyle state[3]; };""")
        add("")
        # classic string table [lang][key]
        add("// Theme 0 string table: kTftClassicStrings[lang][TftClassicKey], lang 0 = zh, lang 1 = en.")
        add("static const char *const kTftClassicStrings[2][TFT_CLASSIC_KEY_COUNT] = {")
        add("  {  // 0 zh")
        for key, zh, _en in self.classic_items:
            add("    %s,  // TFT_CLASSIC_%s" % (c_str(zh), key.upper()))
        add("  },")
        add("  {  // 1 en")
        for key, _zh, en in self.classic_items:
            add("    %s,  // TFT_CLASSIC_%s" % (c_str(en), key.upper()))
        add("  }")
        add("};")
        add("")
        # palettes
        add("// RGB565 palettes for all 6 themes (theme 0 row is informational; theme 0 uses handwritten palette_init).")
        add("static const uint16_t kTftPalettes[TFT_THEME_COUNT][TFT_ROLE_COUNT] = {")
        for t in spec["themes"]:
            pal = t["palette"]
            vals = ["0x%04X" % rgb565(pal[name]) for name in ROLE_ORDER]
            add("  { %s },  // %d %s" % (", ".join(vals), t["id"], t["name_en"]))
        add("};")
        add("")
        # parallel strings
        add("// Parallel bilingual string tables: kTftStringsZh[i] <-> kTftStringsEn[i] (same index).")
        add("static const char *const kTftStringsZh[] = {")
        for i, s in enumerate(self.pool.zh):
            add("  %s,  // %d" % (c_str(s), i))
        add("};")
        add("")
        add("static const char *const kTftStringsEn[] = {")
        for i, s in enumerate(self.pool.en):
            add("  %s,  // %d" % (c_str(s), i))
        add("};")
        add("")
        add("// State texts: indices into kTftStringsZh/En for normal, warning, protected (same index both languages).")
        add("static const uint16_t kTftStateTexts[][3] = {")
        for i, trip in enumerate(self.state_texts):
            add("  { %d, %d, %d },  // %d" % (trip[0], trip[1], trip[2], i))
        add("};")
        add("")
        add("static const TftTplPart kTftTplParts[] = {")
        for i, (lit, var, fmt) in enumerate(self.tpl_parts):
            lit_s = "TFT_NONE16" if lit == NONE16 else str(lit)
            add("  { %s, %s, %s },  // %d" % (lit_s, var, fmt, i))
        add("};")
        add("")
        add("static const TftTemplate kTftTemplates[] = {")
        for i, (first, cnt) in enumerate(self.templates):
            add("  { %d, %d },  // %d" % (first, cnt, i))
        add("};")
        add("")
        add("static const TftSrcCase kTftSrcCases[] = {")
        for i, (tpl_i, text_i, cond_n, is_tpl) in enumerate(self.src_cases):
            add("  { %s, %s, %s, %d },  // %d" % (
                "TFT_NONE16" if tpl_i == NONE16 else str(tpl_i),
                "TFT_NONE16" if text_i == NONE16 else str(text_i),
                cond_n, is_tpl, i))
        add("};")
        add("")
        add("static const TftSource kTftSources[] = {")
        for i, s in enumerate(self.sources):
            add("  { %s, %s, %s, %d, %s, %s, %s, %s, %s, %d }," % (
                s16(s["str_a"]), s16(s["str_b"]), s16(s["str_c"]),
                s["case_first"], s16(s["tpl_idx"]), s16(s["states_idx"]),
                s["kind"], s["field"], s16(s["invalid_cond"], TFT_NONE16=True), s["case_cnt"])
            )
        add("};")
        add("")
        add("static const TftRule kTftColorRules[] = {")
        for i, (c, r) in enumerate(self.color_rules):
            add("  { %s, %d },  // %d" % (c, r, i))
        add("};")
        add("static const TftValueSpec kTftColorSpecs[] = {")
        for i, (first, d, cnt) in enumerate(self.color_specs):
            add("  { %d, %d, %d },  // %d" % (first, d, cnt, i))
        add("};")
        add("static const TftRule kTftShapeRules[] = {")
        for i, (c, sh) in enumerate(self.shape_rules):
            add("  { %s, %s },  // %d" % (c, sh, i))
        add("};")
        add("static const TftValueSpec kTftShapeSpecs[] = {")
        for i, (first, d, cnt) in enumerate(self.shape_specs):
            add("  { %d, %s, %d },  // %d" % (first, d, cnt, i))
        add("};")
        add("")
        # element arrays (en + zh variants)
        def emit_elems(name, elems):
            add("static const TftElem %s[] = {" % name)
            if not elems:
                add("  { 0, 0, 0, 0, 0, 0, TFT_NONE16, TFT_NONE16, TFT_NONE16, TFT_NONE16, 0, TFT_NONE16, TFT_NONE16, TFT_KIND_TEXT, 0, TFT_ALIGN_TL, 0, 0, TFT_PAT_NONE, TFT_LINE_FRAME, 0 },  // empty")
            for e in elems:
                add("  { %d, %d, %d, %d, %d, %d, %s, %s, %s, %s, %d, %s, %s, %s, %d, %s, %d, 0x%02X, %s, %s, %d },  // %s" % (
                    e["x"], e["y"], e["w"], e["h"], e["ax"], e["ay"],
                    s16(e["color_spec"]), s16(e["bg_spec"]), s16(e["shape_spec"]),
                    s16(e["tick_color"]), e["tick_permille"], s16(e["source"]), s16(e["text_idx"]),
                    e["kind"], e["font"], e["align"], e["index"], e["flags"], e["pattern"], e["line_shape"], e["thickness"], e["id"]))
            add("};")
            add("")
        for name, elems in self.elems.items():
            emit_elems(name, elems)
        for name, elems in self.elems_zh.items():
            emit_elems(name + "_zh", elems)
        # theme table
        add("// Theme table: entry 0 is reserved for the handwritten theme 0 (never referenced by it).")
        add("// TftElemList[2]: index 0 = zh arrays, index 1 = en arrays.")
        add("static const TftThemeData kTftThemeDataTable[TFT_THEME_COUNT] = {")
        add("  {},  // theme 0 CLASSIC DARK - handwritten path in display_theme.cpp")
        for t in spec["themes"]:
            tid = t["id"]
            if tid not in self.theme_data:
                continue
            td = self.theme_data[tid]
            add("  {  // theme %d %s" % (tid, t["name_en"]))
            add("    {  // orient[0] landscape, orient[1] portrait")
            for o in td["orient"]:
                add("      {  // %s" % o["orient"])
                for en_name, zh_name, cnt in o["lists"]:
                    add("        { { %s, %d }, { %s, %d } },  // [zh, en]" % (zh_name, cnt, en_name, cnt))
                add("        %d, %d, %d, %d, %d, %d, %d, %d, %d, %d" % (
                    o["clear"]["x"], o["clear"]["y"], o["clear"]["w"], o["clear"]["h"],
                    o["panel"]["x"], o["panel"]["y"], o["panel"]["w"], o["panel"]["h"],
                    o["clear"]["role"], o["panel"]["role"]))
                add("      },")
            add("    },")
            add("    {")
            for st in td["state"]:
                add("      { { %d, %d }, { %d, %d }, { %d, %d }, %d }," % (
                    st["bg"][0], st["bg"][1], st["fg"][0], st["fg"][1], st["border"][0], st["border"][1], st["border_thickness"]))
            add("    }")
            add("  },")
        add("};")
        add("")
        return "\n".join(lines) + "\n"


def s16(v, TFT_NONE16=False):
    return "TFT_NONE16" if v == NONE16 else str(v)


def hex2rgb(h):
    return int(h[1:3], 16), int(h[3:5], 16), int(h[5:7], 16)


def rgb565(h):
    r, g, b = hex2rgb(h)
    return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)


def geom_lang(el, lang):
    if lang != "zh":
        return el
    lg = el.get("lang_geom")
    if not isinstance(lg, dict):
        return el
    zg = lg.get("zh")
    if not isinstance(zg, dict):
        return el
    out = dict(el)
    out.update(zg)
    return out


def dyn_area(elems, lang="en"):
    total = 0
    for e0 in elems:
        e = geom_lang(e0, lang)
        if e.get("kind") == "line" and e.get("shape") == "frame":
            t = e.get("thickness", 1)
            total += 2 * (e["w"] + e["h"]) * t - 4 * t * t
        else:
            total += e["w"] * e["h"]
    return total


def dyn_area_lang(elems, lang):
    return dyn_area(elems, lang)


def main():
    if not os.path.exists(SPEC_PATH):
        print("gen_tft_themes.py: ERROR: missing %s" % SPEC_PATH, file=sys.stderr)
        return 2
    with open(SPEC_PATH, "r", encoding="utf-8") as f:
        spec = json.load(f)
    try:
        throwaway = Builder(spec, "validate-all", check_fit=False, check_area=False)
        throwaway.compile_all([])
        b = Builder(spec, "generate", check_fit=True, check_area=True)
        b.compile_all([1, 2, 3, 4, 5])
        header = b.render_header(spec)
    except GenError as ex:
        print("gen_tft_themes.py: ERROR: %s" % ex, file=sys.stderr)
        return 1
    with open(OUT_PATH, "w", encoding="utf-8", newline="\n") as f:
        f.write(header)
    print("gen_tft_themes.py: wrote %s (%d bytes)" % (os.path.relpath(OUT_PATH, ROOT), len(header.encode("utf-8"))))
    total = 0
    zh_arrays = 0
    for t in spec["themes"]:
        tid = t["id"]
        if tid == 0:
            print("  theme 0 %-14s handwritten + classic table (%d keys)" % (t["name_en"], len(b.classic_items)))
            continue
        td = b.theme_data[tid]
        n = 0
        for o in td["orient"]:
            for _en, zh_name, cnt in o["lists"]:
                n += cnt
        total += n
        print("  theme %d %-14s elements=%d" % (tid, t["name_en"], n))
    zh_arrays = len(b.elems_zh)
    print("  generated elements total=%d; zh override arrays=%d; max dynamic slots=%d" % (total, zh_arrays, b.max_active_dyn()))
    print("  strings=%d (zh/en parallel); classic=%d; color_specs=%d color_rules=%d shape_specs=%d shape_rules=%d sources=%d cases=%d templates=%d tpl_parts=%d" % (
        len(b.pool.items), len(b.classic_items), len(b.color_specs), len(b.color_rules), len(b.shape_specs), len(b.shape_rules),
        len(b.sources), len(b.src_cases), len(b.templates), len(b.tpl_parts)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
