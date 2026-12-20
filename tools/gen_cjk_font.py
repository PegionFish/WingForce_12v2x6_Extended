#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""gen_cjk_font.py - rasterize Chinese screen glyphs to firmware/src/cjk_font_data.h.

Font source (not committed; listed in .git/info/exclude):
    tools/fonts/NotoSansSC-Regular.otf
    Origin : https://github.com/notofonts/noto-cjk/blob/main/Sans/SubsetOTF/SC/NotoSansSC-Regular.otf
    License: SIL Open Font License 1.1 (licenses/NotoSansSC-OFL.txt)
    Size   : 8,331,336 bytes
    SHA-256: FAA6C9DF652116DDE789D351359F3D7E5D2285A2B2A1F04A2D7244DF706D5EA9

What it does:
  * scans .workbuddy/design/tft-themes.json for every Chinese screen string
    (classic table, state texts, template literals, format strings, branch
    texts, i18n language labels) and collects all non-ASCII characters;
  * renders each character with PIL at 16 px, 1-bit monochrome (Pillow 12.x:
    a mode "1" mask, the equivalent of the legacy fontmode="1"), with the
    baseline on row 13 (same as TFT_eSPI font 2's baseline); each glyph takes
    a full 16 px cell;
  * writes firmware/src/cjk_font_data.h with ascending kCjkCodepoints[],
    kCjkOffsets[] (value = uint16_t word offset into kCjkBitmaps) and
    kCjkBitmaps[] (16 rows x 2 bytes per glyph, MSB = leftmost pixel, stored
    as 16 uint16_t words per glyph).

Any missing glyph, unrenderable/empty glyph or non-BMP character aborts with
a non-zero exit code.
"""
import hashlib
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, ".."))
SPEC_PATH = os.path.join(ROOT, ".workbuddy", "design", "tft-themes.json")
FONT_PATH = os.path.join(ROOT, "tools", "fonts", "NotoSansSC-Regular.otf")
OUT_PATH = os.path.join(ROOT, "firmware", "src", "cjk_font_data.h")

FONT_URL = "https://github.com/notofonts/noto-cjk/blob/main/Sans/SubsetOTF/SC/NotoSansSC-Regular.otf"
FONT_SIZE = 8331336
FONT_SHA256 = "FAA6C9DF652116DDE789D351359F3D7E5D2285A2B2A1F04A2D7244DF706D5EA9"
CJK_W = 16
CJK_H = 16
CJK_BASELINE = 13


class FontGenError(Exception):
    pass


def fail(msg):
    raise FontGenError(msg)


def is_bilingual(v):
    return (isinstance(v, dict) and set(v.keys()) == {"zh", "en"}
            and isinstance(v.get("zh"), str) and isinstance(v.get("en"), str))


def collect_screen_chars(spec):
    """Collect non-ASCII characters from all Chinese screen strings in the JSON.

    Covers: classic table, sources (template / text / format / invalid_text /
    default / max_text / ok_text / na_text / map / cases), theme state strip
    texts, element text / max_text, theme display names (registry / boot) and
    the i18n language labels + fallback_ascii list.
    """
    chars = set()

    def add_str(s, where):
        if not isinstance(s, str):
            return
        for ch in s:
            o = ord(ch)
            if o > 127:
                if o > 0xFFFF:
                    fail("%s: non-BMP character U+%05X cannot be stored in uint16_t" % (where, o))
                chars.add(ch)

    def walk(v, where):
        if isinstance(v, dict):
            if is_bilingual(v):
                add_str(v["zh"], where + ".zh")
                return
            for k, vv in v.items():
                walk(vv, where + "." + str(k) if where else str(k))
        elif isinstance(v, list):
            for i, vv in enumerate(v):
                walk(vv, "%s[%d]" % (where, i))
        # Plain strings (notes / trigger prose / rule descriptions) are design
        # metadata, not screen strings, and are intentionally not collected.

    classic = spec.get("classic")
    if not isinstance(classic, dict) or not classic:
        fail("tft-themes.json: classic table missing")
    for key, v in classic.items():
        if not is_bilingual(v):
            fail("classic.%s is not a {zh,en} bilingual string" % key)
        add_str(v["zh"], "classic.%s.zh" % key)

    sources = spec.get("sources")
    if not isinstance(sources, dict):
        fail("tft-themes.json: sources missing")
    for name, s in sources.items():
        walk(s, "sources.%s" % name)

    themes = spec.get("themes")
    if not isinstance(themes, list):
        fail("tft-themes.json: themes missing")
    for t in themes:
        tid = t.get("id", "?")
        if isinstance(t.get("name_zh"), str):
            add_str(t["name_zh"], "themes[%s].name_zh" % tid)
        st = t.get("state") or {}
        walk(st, "themes[%s].state" % tid)
        for orient in ("landscape", "portrait"):
            lay = (t.get("layout") or {}).get(orient) or {}
            pv = (t.get("provision") or {}).get(orient) or {}
            boot = (t.get("boot") or {}).get(orient) or []
            for gname, elems in (("layout.static", lay.get("static") or []),
                                 ("layout.dynamic", lay.get("dynamic") or []),
                                 ("provision.static", pv.get("static") or []),
                                 ("provision.dynamic", pv.get("dynamic") or []),
                                 ("boot", boot)):
                for e in elems:
                    if not isinstance(e, dict):
                        continue
                    for k in ("text", "max_text"):
                        if k in e:
                            if not is_bilingual(e[k]):
                                fail("themes[%s].%s.%s.%s is not a {zh,en} bilingual string"
                                     % (tid, orient, gname, k))
                            add_str(e[k]["zh"], "themes[%s].%s.%s.%s.zh" % (tid, orient, gname, k))
        # state strip texts are bilingual and already walked above
        # (walk() only descends into bilingual dicts and ignores prose notes).

    i18n = spec.get("i18n") or {}
    for i, lang_name in enumerate(i18n.get("langs") or []):
        add_str(lang_name, "i18n.langs[%d]" % i)
    for i, item in enumerate(i18n.get("fallback_ascii") or []):
        add_str(item, "i18n.fallback_ascii[%d]" % i)

    if not chars:
        fail("no Chinese characters found in tft-themes.json")
    return sorted(chars, key=ord)


def load_font_checksum():
    if not os.path.exists(FONT_PATH):
        fail("missing font file: %s" % FONT_PATH)
    size = os.path.getsize(FONT_PATH)
    with open(FONT_PATH, "rb") as f:
        digest = hashlib.sha256(f.read()).hexdigest().upper()
    if size != FONT_SIZE or digest != FONT_SHA256:
        fail("font checksum/size mismatch: got %d B SHA-256 %s (expected %d B %s)"
             % (size, digest, FONT_SIZE, FONT_SHA256))
    return size, digest


def load_cmap():
    try:
        from fontTools.ttLib import TTFont
    except Exception:
        return None
    try:
        return TTFont(FONT_PATH, lazy=True).getBestCmap()
    except Exception as ex:
        fail("cannot read font cmap with fontTools: %s" % ex)


def rasterize(chars, cmap):
    try:
        from PIL import Image, ImageDraw, ImageFont
    except Exception as ex:
        fail("Pillow is required to rasterize the CJK font: %s" % ex)

    try:
        font = ImageFont.truetype(FONT_PATH, CJK_W)
    except Exception as ex:
        fail("cannot load font %s with PIL: %s" % (FONT_PATH, ex))

    glyphs = []
    missing = []
    empty = []
    for ch in chars:
        cp = ord(ch)
        if cmap is not None and cp not in cmap:
            missing.append((ch, cp))
            continue
        # 1-bit monochrome cell; baseline on row 13 (anchor "ls" = left/baseline).
        mask = Image.new("1", (CJK_W, CJK_H), 0)
        ImageDraw.Draw(mask).text((0, CJK_BASELINE), ch, font=font, fill=1, anchor="ls")
        px = mask.load()
        rows = []
        ink = 0
        for y in range(CJK_H):
            b0 = 0
            b1 = 0
            for x in range(CJK_W):
                bit = 1 if px[x, y] else 0
                if bit:
                    ink += 1
                if x < 8:
                    b0 |= bit << (7 - x)
                else:
                    b1 |= bit << (15 - x)
            rows.append((b0 << 8) | b1)
        if ink == 0:
            empty.append((ch, cp))
            continue
        glyphs.append((cp, ch, rows))
    if missing or empty:
        parts = []
        if missing:
            parts.append("missing glyphs (%d): %s" % (
                len(missing), " ".join("%s(U+%04X)" % (c, cp) for c, cp in missing)))
        if empty:
            parts.append("empty renders (%d): %s" % (
                len(empty), " ".join("%s(U+%04X)" % (c, cp) for c, cp in empty)))
        fail("; ".join(parts))
    # ascending codepoint order + uniqueness
    cps = [g[0] for g in glyphs]
    if cps != sorted(set(cps)):
        fail("internal error: codepoints not strictly ascending")
    return glyphs


def render_header(glyphs, chars, font_size, font_sha):
    with open(SPEC_PATH, "rb") as f:
        spec_sha = hashlib.sha256(f.read()).hexdigest()
    n = len(glyphs)
    lines = []
    add = lines.append
    add("// AUTO-GENERATED FILE - DO NOT EDIT BY HAND.")
    add("// Generator: tools/gen_cjk_font.py")
    add("// Source SHA-256: %s (deterministic output: no timestamp)" % spec_sha)
    add("// Source JSON: .workbuddy/design/tft-themes.json (all Chinese screen strings)")
    add("// Font: tools/fonts/NotoSansSC-Regular.otf (Noto Sans SC Regular, 16 px 1-bit raster)")
    add("// Font origin: %s" % FONT_URL)
    add("// Font license: SIL Open Font License 1.1 (licenses/NotoSansSC-OFL.txt)")
    add("// Font file: %d bytes, SHA-256 %s (original font file is not committed)" % (font_size, font_sha))
    add("// Raster: %dx%d, baseline row %d, monochrome 1-bit (Pillow mode \"1\" mask; legacy fontmode=\"1\")" % (CJK_W, CJK_H, CJK_BASELINE))
    add("// Glyph count: %d; bitmap payload: %d glyphs x 32 B = %d B" % (n, n, n * 32))
    add("// Each glyph: 16 rows x 2 bytes, MSB = leftmost pixel, stored as 16 uint16_t words.")
    add("#pragma once")
    add("#include <stdint.h>")
    add("")
    add("#define CJK_FONT_WIDTH %du" % CJK_W)
    add("#define CJK_FONT_HEIGHT %du" % CJK_H)
    add("#define CJK_FONT_BASELINE %du" % CJK_BASELINE)
    add("#define CJK_FONT_COUNT %du" % n)
    add("#define CJK_FONT_BITMAP_BYTES %du" % (n * 32))
    add("")
    add("// Ascending Unicode codepoints (uint16_t).")
    add("static const uint16_t kCjkCodepoints[CJK_FONT_COUNT] = {")
    per = 8
    for i in range(0, n, per):
        chunk = glyphs[i:i + per]
        add("  " + ", ".join("0x%04X" % g[0] for g in chunk) + ",  // " + "".join(g[1] for g in chunk))
    add("};")
    add("")
    add("// Offset of each glyph in kCjkBitmaps, in uint16_t words (glyph i at i * 16).")
    add("static const uint16_t kCjkOffsets[CJK_FONT_COUNT] = {")
    for i in range(0, n, 8):
        chunk = glyphs[i:i + 8]
        add("  " + ", ".join(str((i + j) * 16) for j in range(len(chunk))) + ",  // %d..%d" % (i, i + len(chunk) - 1))
    add("};")
    add("")
    add("// 16 rows x 16 bits per glyph (MSB = leftmost pixel; row r at kCjkBitmaps[offset + r]).")
    add("static const uint16_t kCjkBitmaps[CJK_FONT_COUNT * 16] = {")
    for cp, ch, rows in glyphs:
        add("  " + ", ".join("0x%04X" % w for w in rows) + ",  // U+%04X %s" % (cp, ch))
    add("};")
    add("")
    return "\n".join(lines) + "\n"


def main():
    if not os.path.exists(SPEC_PATH):
        print("gen_cjk_font.py: ERROR: missing %s" % SPEC_PATH, file=sys.stderr)
        return 2
    try:
        with open(SPEC_PATH, "r", encoding="utf-8") as f:
            spec = json.load(f)
        chars = collect_screen_chars(spec)
        size, digest = load_font_checksum()
        cmap = load_cmap()
        glyphs = rasterize(chars, cmap)
        header = render_header(glyphs, chars, size, digest)
    except FontGenError as ex:
        print("gen_cjk_font.py: ERROR: %s" % ex, file=sys.stderr)
        return 1
    with open(OUT_PATH, "w", encoding="utf-8", newline="\n") as f:
        f.write(header)
    n = len(glyphs)
    print("gen_cjk_font.py: wrote %s (%d bytes)" % (os.path.relpath(OUT_PATH, ROOT), len(header.encode("utf-8"))))
    print("  glyphs=%d  bitmaps=%d B (%d x 32 B)  offsets=%d B  codepoints=%d B"
          % (n, n * 32, n, n * 2, n * 2))
    return 0


if __name__ == "__main__":
    sys.exit(main())
