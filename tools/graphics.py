"""Encode the seven opening cards and the title into the v1.0.2 data track."""
from struct import pack, unpack, unpack_from
from PIL import Image
from caption_font import font_table, glyphs
from extract import FIRST_TILES, SECOND_TILES, SECOND_SIZE, TILE_PAGE_SIZE, OPENING_MODULE, ROOT, decode

MODULE = OPENING_MODULE
# Start of each LDA immediate / STA pair that sets the $587A source.
CARDS = (
    ("00-riot-logo.png", 0x876C, 0x8572, 0),
    ("01-credits.png", 0x89A3, 0x8423, 32),
    ("02-credits.png", 0x8B2B, 0x84A4, 32),
    ("03-credits.png", 0x8D24, 0x84E5, 32),
    ("04-credits.png", 0x8FA9, 0x85B7, 0),
    ("05-credits.png", 0x91B8, 0x8614, 32),
    ("06-credits.png", 0x9398, 0x8679, 32),
)


# Crop a monochrome card to the visible area and encode its nonempty BAT rows.
def card_data(path, page, tiles):
    with Image.open(path) as source:
        rgba = source.convert("RGBA")
        image = Image.new("RGB", rgba.size, "black")
        image.paste(rgba, mask=rgba.getchannel("A"))
    colors = image.getcolors(2)
    if image.size != (292, 242) or not colors or {rgb for _, rgb in colors} - {(0, 0, 0), (255, 255, 255)}:
        raise ValueError(f"{path.name} must be a black and white 292×242 PNG")
    box = image.getbbox()
    if not box or not (18 <= box[0] < box[2] <= 274 and 3 <= box[1] < box[3] <= 243):
        raise ValueError(f"{path.name} has no ink or ink outside the VDC screen")
    pixels = image.crop((18, 3, 274, 243)).convert("1")
    table = bytearray()
    rows = []
    for row in range(30):
        masks = [pixels.crop((col * 8, row * 8, col * 8 + 8, row * 8 + 8)).tobytes()
                 for col in range(32)]
        # Keep internal blank cells so the row's first and last marks stay aligned.
        columns = [col for col, mask in enumerate(masks) if any(mask)]
        if not columns:
            continue
        start, end = columns[0], columns[-1]
        # The $04 row handler at $C950 adds $700 to each tile index.
        table.extend((4, start, page + row))
        for mask in masks[start:end + 1]:
            index = tiles.setdefault(mask, len(tiles))
            if index >= 255:
                raise ValueError("BG tile index $FF is reserved by the BAT record format")
            table.append(index)
        table.append(255)
        rows.append(row)
    table.append(255)
    return bytes(table), rows


# Expand each one-bit mask into the four planes of a white background tile.
def patterns(tiles):
    # Pixel index 15 follows the existing white credit palette and its fades.
    return b"".join(bytes(value for row in mask for value in (row, row)) * 2
                    for mask in tiles)


def compress(data):
    """Encode the game's 4 KiB ring, with back references limited to emitted data."""
    index = {}
    stream = bytearray()
    at = 0
    while at < len(data):
        # Reserve one flag byte for each group of up to eight tokens.
        flags = len(stream)
        stream.append(0)
        for bit in range(8):
            if at == len(data):
                break
            key = data[at:at + 3]
            best = 2
            max_length = min(18, len(data) - at)
            match = 0
            if max_length >= 3:
                # Search recent matches first and stay within the decoder's history window.
                for source in reversed(index.get(key, ())):
                    if at - source > 4096:
                        break
                    length = 3
                    while length < max_length and data[source + length] == data[at + length]:
                        length += 1
                    if length > best:
                        best, match = length, source
                    if length == max_length:
                        break
            if best >= 3:
                ring = (0xFEE + match) & 0xFFF
                stream.extend((ring & 255, ((ring >> 8) << 4) | (best - 3)))
                size = best
            else:
                stream[flags] |= 1 << bit
                stream.append(data[at])
                size = 1
            for cursor in range(at, at + size):
                index.setdefault(data[cursor:cursor + 3], []).append(cursor)
            at += size
    return pack("<II", len(stream), len(data)) + stream


ART = ROOT / "Import/GFX/title-logo-ko-subtitle-refined.png"
PAYLOAD = 2048
TILES = 2 * PAYLOAD
BAT = 2946 * PAYLOAD
PALETTE = 3074 * PAYLOAD
LOGO = {row * 32 + col for row in range(3, 18) for col in range(4, 28)}


# Map display RGB values back to indices within one 16-color palette.
def palette_map(words):
    colors = {}
    for index, color in enumerate(words):
        if index:
            rgb = ((color >> 3 & 7) * 36, (color >> 6 & 7) * 36, (color & 7) * 36)
            colors.setdefault(rgb, index)
    return colors


# Interleave the two plane pairs of one 8-by-8 title tile in VDC order.
def tile_bytes(pixels):
    planes = [[0] * 8 for _ in range(4)]
    for y in range(8):
        for x in range(8):
            value = pixels[y * 8 + x]
            for bit in range(4):
                planes[bit][y] |= ((value >> bit) & 1) << (7 - x)
    return bytes(v for pair in (0, 2) for y in range(8) for v in (planes[pair][y], planes[pair + 1][y]))


# Fit the translated logo into the original tile and palette budgets.
def encode_title(art, old_tiles, old_bat, words):
    if old_bat[:2] != b"\x20\x20":
        raise ValueError("Native title BAT is not 32×32")
    if old_tiles[:32] != bytes([255]) * 32:
        raise ValueError("Native blank title tile does not use palette entry 15")
    # The title animates entry $0C. Its orange in the supplied art is the
    # observed VCE value $00F8, while the disc table initializes it to $00F9.
    if words[12] != 0x00F9:
        raise ValueError("Unexpected native title palette entry $0C")
    gold = list(words[:16])
    gold[12] = 0x00F8
    colors = {0: palette_map(gold), 14: palette_map(words[14 * 16:15 * 16])}
    bat = list(unpack("<1024H", old_bat[2:]))
    # Only recycle patterns that no cell outside the logo still references.
    used = {bat[i] & 4095 for i in range(1024) if i not in LOGO}
    pool = iter(sorted({bat[i] & 4095 for i in LOGO} - used))
    with Image.open(art) as image:
        if image.size != (648, 405):
            raise ValueError("Expected the supplied 648×405 title art")
        artwork = image.convert("RGBA").resize((192, 120), Image.Resampling.NEAREST)

    # Original export is at screen (50,28). BAT row 3 starts at y=27.
    # The first row of artwork is transparent and the subtitle starts in row 18.
    bounds = artwork.getchannel("A").getbbox()
    if not bounds or bounds[3] > 119:
        raise ValueError("Logo crosses into the native English subtitle")
    sheet = Image.new("RGBA", (192, 120))
    sheet.paste(artwork.crop((0, 0, 192, 119)), (0, 1))
    # Deduplicate encoded patterns after selecting a palette for each BAT cell.
    generated = {}
    for row in range(15):
        for col in range(24):
            group = sheet.crop((col * 8, row * 8, col * 8 + 8, row * 8 + 8))
            pixels = list(group.get_flattened_data())
            visible = {pixel[:3] for pixel in pixels if pixel[3]}
            slot = (row + 3) * 32 + col + 4
            if not visible:
                bat[slot] = 0x100
                continue
            banks = [bank for bank, palette in colors.items() if visible <= palette.keys()]
            if len(banks) != 1:
                raise ValueError(f"Title tile at ({col}, {row}) has no unique native palette: {visible}")
            bank = banks[0]
            # The PNG alpha selects the native background index, which the
            # title changes during the flash along with its blank tiles.
            tile = tile_bytes([colors[bank][pixel[:3]] if pixel[3] else 15 for pixel in pixels])
            if tile not in generated:
                ident = next(pool, None)
                if ident is None or not 0x100 <= ident < 0x800:
                    raise ValueError("Not enough existing logo tile slots")
                generated[tile] = ident
            bat[slot] = (bank << 12) | generated[tile]

    return generated, bat


# Install title graphics and rebuild the opening cards from their two tile groups.
def insert(original, data, changes, work, sources):
    path = work / ART.name
    path.write_bytes(sources[path.name][1])
    tiles, bat = encode_title(
        path, original[TILES:TILES+28*2048],
        original[BAT:BAT+2050], unpack_from("<256H", original, PALETTE))
    for pattern, tile in tiles.items():
        offset = TILES + (tile - 0x100) * 32
        data[offset:offset+32] = pattern
    data[BAT:BAT+2050] = pack("<BB1024H", 32, 32, *bat)
    first_slots = {}
    # A single edited card can change shared pattern numbers throughout its group.
    rebuild_cards = any(name in changes for name, *_ in CARDS)
    second_page, _ = decode(original[SECOND_TILES:SECOND_TILES+SECOND_SIZE], TILE_PAGE_SIZE)
    groups = [{}, {}]
    address = 0xAB00
    base = MODULE - 0x2000
    for index, (name, pc, _, page) in enumerate(CARDS):
        path = work / name
        path.write_bytes(sources[name][1])
        table, rows = card_data(path, page, groups[index >= 4])
        if index == 0 and max(rows) > 24:
            raise ValueError("RIOT logo exceeds cleanup area")
        pointer = MODULE + pc - 0x4000
        code = data[pointer:pointer+8]
        if code[::4] != b"\xa9\xa9" or code[2:4] != b"\x85\xf8" or code[6:] != b"\x85\xf9":
            raise ValueError(f"Unexpected pointer for {name}")
        # For unchanged cards, verify the installed row structure and reuse its tile IDs.
        if not rebuild_cards:
            installed = base + code[1] + 256*code[5]
            masks = list(groups[index >= 4])
            cursor = 0
            while table[cursor] != 255:
                if data[installed+cursor:installed+cursor+3] != table[cursor:cursor+3]:
                    raise ValueError(f"{name} BAT row differs")
                cursor += 3
                while table[cursor] != 255:
                    tile = data[installed+cursor]
                    mask = masks[table[cursor]]
                    if index < 4:
                        if tile == 255 or first_slots.setdefault(tile, mask) != mask:
                            raise ValueError(f"Conflicting BAT tile in {name}")
                    elif tile != table[cursor]:
                        raise ValueError(f"Compressed tile index mismatch in {name}")
                    cursor += 1
                if data[installed+cursor] != 255:
                    raise ValueError(f"{name} row terminator missing")
                cursor += 1
            if data[installed+cursor] != 255:
                raise ValueError(f"{name} BAT terminator missing")
            continue
        # Relocate edited row lists within the reserved bank and patch both pointer bytes.
        if address + len(table) > 0xAF00:
            raise ValueError("Opening BAT exceeds bank")
        data[pointer+1] = address & 255
        data[pointer+5] = address >> 8
        data[base+address:base+address+len(table)] = table
        address += len(table)
    if rebuild_cards:
        first = patterns(groups[0])
        data[FIRST_TILES:FIRST_TILES+len(first)] = first
    else:
        # The release BAT has a different allocation order from PNG traversal.
        for tile, mask in first_slots.items():
            offset = FIRST_TILES + tile*32
            data[offset:offset+32] = patterns([mask])
    # Replace only the used prefix. The Japanese page supplies the unused tiles.
    prefix = patterns(groups[1])
    second = prefix + second_page[len(prefix):]
    encoded = compress(second)
    # If the original suffix prevents a fit, retry with a zero-filled unused tail.
    if len(encoded) > SECOND_SIZE:
        second = prefix.ljust(TILE_PAGE_SIZE, b"\0")
        encoded = compress(second)
    if len(encoded) > SECOND_SIZE or decode(encoded, len(second)) != (second, len(encoded)):
        raise ValueError("Opening graphics exceed compressed space or failed decoding")
    data[SECOND_TILES:SECOND_TILES+SECOND_SIZE] = encoded.ljust(SECOND_SIZE, b"\0")


CREDITS = ROOT / "Import/strings/Credits_Kor.csv"


def ending_credits(data, raw):
    """Generate the $923F roll and F0 delays from the credit rows."""
    import csv
    import io
    import re
    reader = csv.DictReader(io.StringIO(raw.decode("utf-8-sig"), newline=""), strict=True)
    columns = reader.fieldnames or []
    required = {"track", "entry", "source_address", "japanese", "korean"}
    if len(set(columns)) != len(columns) or set(columns) - {"delay_before"} != required:
        raise ValueError("Invalid credit CSV columns (only delay_before is optional)")
    # Keep the opening title row separate from the numbered ending entries.
    rows = []
    try:
        for row in reader:
            if None in row or None in row.values():
                raise ValueError(f"Credit CSV line {reader.line_num}: wrong column count")
            rows.append(row)
    except csv.Error as exc:
        raise ValueError(f"Invalid credit CSV near line {reader.line_num}: {exc}") from exc
    if (len(rows) != 90 or not rows[0]["korean"].strip()
            or [r["entry"] for r in rows[1:]] != [str(i) for i in range(1,87)]+[""]*3):
        raise ValueError("Keep the Track 18 title and all 89 ending rows in CSV order")
    for i, row in enumerate(rows):
        expected = "18" if i == 0 else "23"
        # The three appended copyright rows have no original track metadata.
        if row["track"] != expected and not (i >= 87 and row["track"] == ""):
            raise ValueError(f"Credit CSV data row {i+1}: expected Track {expected}, got {row['track']!r}")
    base = 1794*2048
    cursor = base+0x523f
    stop = base+0x5842
    original = bytes(data[cursor:stop])
    # Default delay is one tick. A zero means no F0 record for this row.
    delays = {1:0, 25:7, 26:0, 22:3, 45:4, 46:15, 61:3, 63:8, 64:0,
              68:8, 76:8, 81:5, 84:10, 87:10}
    delays.update(dict.fromkeys((3,6,8,10,13,16,18,20,29,33,38,51,54,82),12))
    needed = set("".join(row["korean"] for row in rows) + "(주유Ｃ)") - {" ", "·", "　"}
    table = font_table()
    font = {c: table[c]+bytes(2) for c in needed if c in table and len(table[c]) == 22}
    missing = needed.difference(font)
    if missing:
        font.update(glyphs(missing)[0])
    font["·"] = bytes(10)+bytes.fromhex("06000600")+bytes(10)
    font["　"] = bytes(24)
    for char, shift in (("(",4),(")",1)):
        font[char] = b"".join((int.from_bytes(font[char][i:i+2],"big") >> shift).to_bytes(2,"big")
                              for i in range(0,24,2))
    # Two adjacent cells share the compact parenthesized credit glyph.
    left, right = (unpack(">12H", font[c]) for c in "()")
    last = max(16 - (r & -r).bit_length() for r in right if r)
    for char in "주유Ｃ":
        middle = unpack(">12H", font[char])
        shift = max(17 - (r & -r).bit_length() for r in middle if r)
        move = 8 + last + shift - 19
        combined = [((l << 8) | m | (r >> shift)) << move
                    for l,m,r in zip(left,middle,right)]
        font[f"({char})"] = pack(">12H", *(r >> 8 for r in combined))
        font[f"({char}) tail"] = pack(">12H", *((r & 255) << 8 for r in combined))
    # Ten native title tokens: a half space and nine 16-pixel cells at X=48.
    title = rows[0]["korean"]
    scanlines = [0]*12
    for char in title:
        if char == " ":
            scanlines = [r << 8 for r in scanlines]
            continue
        scanlines = [(r << 16) | w for r,w in zip(scanlines, unpack(">12H",font[char]))]
    ink = 0
    for row in scanlines:
        ink |= row
    if not ink:
        raise ValueError("Track 18 title is blank")
    trim = (ink & -ink).bit_length()-1
    width = ink.bit_length()-trim
    indent = (256-width)//2 - 48
    if indent < 0 or width+indent > 144:
        raise ValueError("Track 18 title exceeds nine cells")
    scanlines = [(r >> trim) << (144-indent-width) for r in scanlines]
    for cell in range(9):
        start = MODULE+0x89bf+24*cell
        data[start:start+24] = pack(">12H", *((r >> (128-cell*16)) & 65535 for r in scanlines))
    parts = []
    used = {}
    # Emit delays and text tokens in display order, tracking half-width cells.
    for i,row in enumerate(rows[1:],1):
        delay = int(row.get("delay_before") or delays.get(i, 1))
        if not 0 <= delay <= 255:
            raise ValueError(f"Invalid credit delay at row {i}")
        if delay:
            parts.append(bytes((0xf0, delay)))
        cells = []
        for part in re.split(r"(\([주유Ｃ]\))", row["korean"]):
            cells.extend([part,part+" tail"] if re.fullmatch(r"\([주유Ｃ]\)",part) else part)
        width = 0
        for cell in cells:
            half = cell in (" ","(",")") or cell.endswith(" tail")
            width += 1 if half else 2
            if cell != " " and cell not in used:
                used[cell] = half
            parts.append(cell)
        if not row["korean"].strip() or width > 32:
            raise ValueError(f"Ending credit {i} must fit 32 half-width cells")
        parts.append(b"\0")
    parts.append(bytes((0xf0,7)))
    # The native renderer reads 24 bytes from an absolute pointer, so
    # adjacent glyphs may share identical trailing and leading rows.
    packed = bytearray()
    tokens = {" ":0x0101}
    pending = used.copy()
    compact = len(used)*24 > 0xea0
    while pending:
        cell = next(iter(pending))
        overlap = 0
        if compact:
            for k in range(min(24,len(packed)), 0, -2):
                match = next((c for c in pending if font[c].startswith(packed[-k:])), None)
                if match is not None:
                    cell, overlap = match, k
                    break
        half = pending.pop(cell)
        bitmap = font[cell]
        tokens[cell] = (0x40a0+len(packed)-overlap) | (0x8000 if half else 0)
        packed.extend(bitmap[overlap:])
    text = b"".join(tokens[p].to_bytes(2,"big") if isinstance(p,str) else p for p in parts)
    if len(packed) > 0xea0 or len(text) > len(original):
        raise ValueError(f"Ending credits need {len(packed)}/3744 font bytes and {len(text)}/{len(original)} text bytes")
    data[base+0xa0:base+0xa0+len(packed)] = packed
    data[base+0x523f:stop] = text.ljust(len(original),b"\0")
    # Follow the installed tokens back to the font and verify each control record.
    at = base+0x523f
    for part in parts:
        if isinstance(part, bytes):
            if data[at:at+len(part)] != part:
                raise ValueError("Ending credit control record mismatch")
            at += len(part)
        else:
            token = int.from_bytes(data[at:at+2],"big")
            start = base+(token & 0x7fff)-0x4000
            if token != tokens[part] or (part != " " and data[start:start+24] != font[part]):
                raise ValueError(f"Ending credit glyph mismatch for {part!r}")
            at += 2


if __name__ == "__main__":
    from build import main
    main("graphics")
