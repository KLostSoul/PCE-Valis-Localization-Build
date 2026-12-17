"""Font lookup, 16-pixel sprite rasterization and subtitle positioning."""
from hashlib import sha256
from functools import lru_cache
import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
FONT_HEX = ROOT / "Import/font/reference-hangul-ascii-11x11.hex"
POSITIONS = ROOT / "Import/asm/subtitle-positions.json"
SYSTEM_CARD_SHA256 = "e11527b3b96ce112a037138988ca72fd117a6b0779c2480d9e03eaebece3d9ce"
SYSTEM_CARD_PATH = None
KOREAN_LETTER_SPACING = 1
SYMBOL_TOKENS = {"…": 1, "、": 2, "。": 3, "！": 4}


def resolve_lines(track, cue_number, lines, positions_path=None, *, advances=None, start_ms=None):
    """Return screen coordinates and HuC6270 SAT coordinates for each line.

    An omitted X centers that individual line. SRT text and line breaks are
    inputs, not layout decisions. Coordinates are never read from CG state.
    """
    path = Path(positions_path) if positions_path is not None else POSITIONS
    config = json.loads(path.read_text(encoding="utf-8"))
    if config.get("version") != 1:
        raise ValueError("Unsupported subtitle position format")
    profile = config.get("tracks", {}).get(str(track), {})
    defaults = {**config.get("default", {}), **profile.get("default", {})}
    # Apply timeline entries in file order before cue and line overrides.
    if start_ms is not None:
        for position in profile.get("timeline", ()):
            if start_ms >= position["start_ms"]:
                defaults.update(position["position"])
    cue = profile.get("cues", {}).get(str(cue_number), {})
    overrides = cue.get("lines", [])
    if len(overrides) > len(lines):
        raise ValueError(f"Track {track} cue {cue_number}: extra position lines")
    result = []
    for index, text in enumerate(lines):
        override = overrides[index] if index < len(overrides) else {}
        # Reserve two pixels for the outline when centering each line.
        width = 2 + (sum(advances[character] for character in text)
                     if advances is not None else len(text) * 12)
        x = override.get("x", cue.get("x", defaults.get("x")))
        if x is None:
            x = (256 - width) // 2
        step = override.get("line_step", cue.get("line_step", defaults.get("line_step", 16)))
        if type(step) is not int:
            raise ValueError(f"Track {track} cue {cue_number}: non-integer line_step")
        y = override.get("y", cue.get("y", defaults["y"]) + index * step)
        if type(x) is not int or type(y) is not int:
            raise ValueError(f"Track {track} cue {cue_number}: non-integer coordinate")
        intersects_display = x < 256 and x + width > 0 and y < 240 and y + 16 > 0
        # Hidden SAT records avoid reserving a scanline or wrapping a wholly
        # off-screen coordinate through the ten-bit hardware origin.
        result.append({"x": x, "y": y, "width": width,
                       "sat_x": (x + 32) & 0x3FF,
                       "sat_y": (y + 64) & 0x3FF if intersects_display else 0})
    return result


# Parse an SRT timestamp as integer milliseconds without rounding to a frame.
def milliseconds(stamp):
    match = re.fullmatch(r"(\d\d):([0-5]\d):([0-5]\d),(\d{3})", stamp)
    if not match:
        raise ValueError(f"Invalid SRT time {stamp!r}")
    h, m, s, ms = map(int, match.groups())
    return ((h * 60 + m) * 60 + s) * 1000 + ms


# Read a fallback glyph from the verified System Card and align its twelve rows.
def glyph(bios, character):
    # EX_GETFNT 12x12 glyphs occupy 18 packed bytes each.
    if character in " !?":
        index = {" ": 0, "!": 9, "?": 8}[character]
    else:
        lead, trail = character.encode("cp932")
        row = 0x21 + 2 * (lead - 0x81 - (0x40 if lead >= 0xA0 else 0))
        if trail >= 0x9F:
            row += 1
            cell = trail - 0x7E
        else:
            cell = trail - (0x1F if trail < 0x7F else 0x20)
        # Account for gaps omitted from the System Card's character rows.
        if row == 0x23:
            if cell >= 0x61:
                cell -= 6
            if cell >= 0x41:
                cell -= 7
            cell -= 0x0F
        elif row == 0x26 and cell >= 0x41:
            cell -= 8
        elif row == 0x27 and cell >= 0x51:
            cell -= 0x0F
        elif row >= 0x28:
            if not 0x30 <= row < 0x50:
                raise ValueError(f"Unsupported System Card glyph {character!r}")
            row -= 8
        pos = 0x127E + 2 * (row - 0x21)
        if not 0x127E <= pos < 0x12CC:
            raise ValueError(f"Invalid System Card table row for {character!r}")
        index = int.from_bytes(bios[pos:pos + 2], "little") + cell - 0x21
    address = 0x30000 + 18 * index
    packed = bios[address:address + 18].hex()
    return b"".join((int(packed[i:i + 3], 16) << 3).to_bytes(2, "big")
                    for i in range(0, 36, 3))


# Cache decoded masks by file contents so HEX edits invalidate the previous table.
@lru_cache(maxsize=1)
def _font_table(raw):
    table = {}
    for line in raw.decode("utf-8-sig").splitlines():
        if not line or line.startswith("#"):
            continue
        code, bitmap = line.split(":")
        char = chr(int(code, 16))
        data = bytes.fromhex(bitmap)
        if char in table or len(data) not in (22, 24) or any(row & 15 for row in data[1::2]):
            raise ValueError(f"Invalid or duplicate HEX glyph U+{code}")
        table[char] = data
    return table


def font_table():
    """Return raw 11- or 12-row masks. Each renderer supplies its own alignment."""
    return _font_table(FONT_HEX.read_bytes())


# Require an 11-by-11 HEX mask for every requested precomposed Hangul syllable.
def complete_hangul(characters):
    wanted = {c for c in characters if "가" <= c <= "힣"}
    font = font_table()
    result = {c: font[c] for c in wanted if c in font}
    for c, bitmap in result.items():
        if len(bitmap) != 22 or any(row & 31 for row in bitmap[1::2]):
            raise ValueError(f"Invalid Hangul bitmap U+{ord(c):04X}")
    if len(result) != len(wanted):
        raise ValueError("Missing Korean font glyph")
    return result


# Add tracking to printable glyphs while preserving the configured space width.
def add_letter_spacing(advances, spacing=KOREAN_LETTER_SPACING):
    return {char: width + (spacing if char != " " else 0)
            for char, width in advances.items()}


# Use narrower spaces when the character set contains Hangul.
def letter_advances(characters):
    korean = any(0xAC00 <= ord(char) <= 0xD7A3 for char in characters)
    return {char: (11 if 0xAC00 <= ord(char) <= 0xD7A3
                   else 6 if korean and char == " " else 12)
            for char in set(characters)}


def system_card():
    """Read the verified System Card only for its built-in font."""
    if SYSTEM_CARD_PATH is None or not SYSTEM_CARD_PATH.is_file():
        raise FileNotFoundError("--bios로 지정한 시스템 카드가 없습니다.")
    bios = SYSTEM_CARD_PATH.read_bytes()
    if sha256(bios).hexdigest() != SYSTEM_CARD_SHA256:
        raise ValueError(f"시스템 카드 SHA-256이 일치하지 않습니다. 기준값은 {SYSTEM_CARD_SHA256}입니다.")
    return bios, SYSTEM_CARD_SHA256


# Prefer fullwidth HEX forms and consult the optional BIOS only on a lookup miss.
def caption_bitmap(char, table):
    # Map printable ASCII to its fullwidth code point before trying the literal key.
    key = chr(ord(char) + 0xFEE0) if "!" <= char <= "~" else char
    source = table.get(key, table.get(char))
    if source is None and SYSTEM_CARD_PATH is not None:
        return glyph(system_card()[0], key)
    if source is None:
        raise ValueError(f"Missing HEX glyph {char!r} U+{ord(key):04X}")
    # One leading bit for the outline. Only 11-row glyphs need a blank row.
    return b"".join((int.from_bytes(source[i:i+2], "big") >> 1).to_bytes(2, "big")
                    for i in range(0, len(source), 2)).ljust(24, bytes(1))


# Resolve all glyphs and their unspaced advances for one character set.
def glyphs(characters):
    table = font_table()
    bitmaps = {char: caption_bitmap(char, table) for char in sorted(characters)}
    return bitmaps, letter_advances(characters)


# Rasterize a line into 16-pixel sprite cells with separate coverage and ink masks.
def render_sprite_caption(text, glyphs, advances=None):
    width = 2
    ink = set()
    for character in text:
        for y, row in enumerate(glyphs[character]):
            ink.update((width - 1 + x, y + 2) for x in range(12)
                       if row & (0x8000 >> x))
        width += advances[character] if advances is not None else 12
    # Expand the full line before slicing it so outlines cross cell boundaries.
    outline = {(x + dx, y + dy) for x, y in ink
               for dx in (-1, 0, 1) for dy in (-1, 0, 1)} - ink
    tiles = []
    for left in range(0, width, 16):
        planes = bytearray()
        # VDC planes 1–3 share the ink bitmap. Store it once.
        for layer in (outline | ink, ink):
            for y in range(16):
                word = sum(0x8000 >> x for x in range(16) if (left + x, y) in layer)
                planes.extend(word.to_bytes(2, "little"))
        tiles.append(planes)
    return width, tiles


# Align Hangul and padded symbol rows to the same left edge for sprite rendering.
def glyph_rows(characters):
    table = font_table()
    hangul = complete_hangul(characters)
    rows = {}
    for char in characters:
        if char in hangul:
            bitmap, shift = hangul[char], 0
        else:
            bitmap, shift = caption_bitmap(char, table), 1
        rows[char] = [int.from_bytes(bitmap[index:index + 2], "big") << shift
                      for index in range(0, len(bitmap), 2)]
    return rows


