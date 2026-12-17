"""Encode Korean SRT files directly at the verified v1.0.2 data locations."""
from hashlib import sha256
import re
import struct

from caption_font import (SYMBOL_TOKENS, glyph_rows, glyphs, add_letter_spacing,
                          render_sprite_caption, resolve_lines)
from collections import Counter
from struct import pack_into, unpack_from
from caption_font import milliseconds

from patch import BOSS_SECTORS, EVENT_SECTORS
RECORD = struct.Struct("<HHHBBBB")


def encode_planes(planes):
    """Encode the literal and zero runs read by unpackCaptionPlanes."""
    # Work backward so each run can reuse the shortest encoding of its suffix.
    best = [b""] * (len(planes) + 1)
    for first in range(len(planes) - 1, -1, -1):
        literal = [bytes((last - first,)) + planes[first:last] + best[last]
                   for last in range(first + 1, len(planes) + 1)]
        zero_runs = []
        for last in range(first + 1, len(planes) + 1):
            if planes[last - 1]:
                break
            zero_runs.append(bytes((0x80 | (last - first),)) + best[last])
        best[first] = min(literal + zero_runs, key=len)
    return best[0]


# Include adjacent ink bits when checking the compact boss outline across cells.
def compact_line(text, glyphs, cells, ink_rows):

    packed = bytearray()
    for column, cell in enumerate(cells):
        shift = 256 - 16 * (column + 1)
        horizontal = [0, 0]
        ink = bytearray(4)
        for row in ink_rows:
            center = row >> shift & 0xFFFF
            left = row >> (shift + 16) & 1
            right = row >> (shift - 1) & 1 if shift else 0
            word = struct.pack("<H", center)
            packed.extend(word + bytes((left | right << 1,)))
            ink.extend(word)
            horizontal.append((center | center << 1 | center >> 1 | left << 15 | right) & 0xFFFF)
        horizontal.extend((0, 0))
        ink.extend(bytes(4))
        outline = b"".join(struct.pack("<H", horizontal[y - 1] | horizontal[y] | horizontal[y + 1])
                           for y in range(16) if 0 < y < 15)
        if bytes(2) + outline + bytes(2) + ink != cell:
            raise ValueError("Compact boss cell does not match the line renderer")
    return packed


# Recover the twelve ink rows from rendered cells for the compact boss decoder.
def encode_line(text, glyphs, cells, _rows):
    # Compact boss tiles store the ink and one neighbor on each side.
    # Build the row from the same rendered cells that supply the outline.
    rows = []
    for y in range(2, 14):
        offset = 32 + y * 2
        row = b"".join(cell[offset:offset + 2][::-1] for cell in cells)
        rows.append(int.from_bytes(row.ljust(32, b"\0"), "big"))
    return compact_line(text, glyphs, cells, rows)


# Split SRT cues at blank lines while keeping line breaks within each cue.
def blocks(text):
    return [block.splitlines() for block in re.split(r"\n\s*\n", text.strip())]


# Split low/high tables in each event program. The school program has an
# extra metadata vector between pairs. The ending uses a separate field clock
# for CG preparation, which must never receive CD sectors.
CLOCKS = {19:0xc654, 20:0xc4e6, 21:0xc4f6, 22:0xc888, 23:0xfa00,
          24:0xc934, 25:0xfbd5, 26:0xc4a8, 27:0xbc39}


# INDEX 01 to the next INDEX 01, in 75 Hz sectors. patch.original_disc
# requires the same verified index layout for every supported dump.
AUDIO_SECTORS = {10:1533, 11:1888, 12:1937, 13:2271, 14:1052, 15:1853,
                 18:11710, 19:7349, 20:6005, 21:5267, 22:23720, 23:30198,
                 24:13717, 25:14984, 26:2536, 27:3449}


# Apply timing edits as differences from the original SRT in each track's clock units.
def schedule(data, track, previous, current):
    # Convert cue timestamps into start and end pairs before quantization.
    def intervals(rows):
        return [tuple(map(milliseconds, r[1].split(" --> "))) for r in rows]

    original, edited = intervals(previous), intervals(current)
    if track in BOSS_SECTORS:
        base = BOSS_SECTORS[track][0]*2048 + (4 if track == 10 else 129)
        sample, lead = {11:(315,1), 13:(381,3), 14:(386,3), 15:(398,1)}.get(track,(227,1))
        phase = sample*487 - (13 if sample == 227 else 71)*1365

        # Convert milliseconds to boss display ticks using the track's phase and lead.
        def clock(ms):
            return -(-(ms*44100*487-phase*1000)//(263*1365*1000))-lead
    else:
        sector = EVENT_SECTORS[track]
        base = sector*2048

        # Quantize event times to CD sectors with the ending's five-sector lead.
        def clock(ms):
            return (ms*75+999)//1000-5 if track == 23 else (ms*75+774)//1000

    last_ms = last_tick = 0
    for i, ((old_start, old_end), (start, end)) in enumerate(zip(original, edited, strict=True)):
        if not last_ms <= start < end:
            raise ValueError(f"Track {track} cue {i+1} overlaps or has invalid times")
        if end * 75 > AUDIO_SECTORS[track] * 1000:
            raise ValueError(f"Track {track} cue {i+1} ends after the audio track")
        last_ms = end
        # Locate each timestamp in the track's interleaved records or split byte tables.
        if track <= 15:
            at = base+10*i
            pairs = [(at,at+1),(at+2,at+3)]
        elif track == 18:
            pairs = [(base+a+9*i,base+a+9*i+1) for a in (0xc000,0xc002,0xde02)]
        else:
            count = len(edited) + int(track in (24,25))
            at = base+CLOCKS[track]+i
            stride = (3 if track == 24 else 2)*count
            pairs = [(at+k*stride,at+k*stride+count) for k in range(2 if track in (22,23) else 3)]
        values = [data[lo]+256*data[hi] for lo,hi in pairs]
        # Preserve per-cue publication and preparation leads, including
        # the two one-sector exceptions in Track 22 and Track 18 corrections.
        shift = clock(start)-clock(old_start)
        values[0] += shift
        values[1] += clock(end)-clock(old_end)
        if len(values) == 3:
            values[2] += shift
        if not last_tick <= values[0] < values[1] < 65535 or min(values) < 0:
            raise ValueError(f"Track {track} cue {i+1} cannot be scheduled at this clock resolution")
        last_tick = values[1]
        for (lo,hi), value in zip(pairs, values, strict=True):
            data[lo], data[hi] = value & 255, value >> 8
        # Mirror Track 19 timing changes into its second set of tables.
        if track == 19:
            for k, value in enumerate(values):
                lo = base+0xee36+70*k+i
                data[lo], data[lo+35] = value & 255, value >> 8


# Check cue identities and line counts before dispatching to the track encoder.
def insert(data, changes, original):
    for name, (baseline, raw) in changes.items():
        if not name.endswith(".srt"):
            continue
        track = int(name[6:8])
        previous = baseline
        current = blocks(raw.decode("utf-8-sig"))
        fingerprints = [[row[0], row[1], sha256("\n".join(row[2:]).encode()).hexdigest()]
                        for row in current if len(row) >= 3]
        if [row[0] for row in previous] != [row[0] for row in current]:
            raise ValueError(f"{name} requires the released cue numbers")
        for row in current:
            if len(row) not in (3, 4) or not all(row[2:]):
                raise ValueError(f"{name} invalid cue {row[0]}")
        before = bytes(data)
        # Update timing first so packet rewrites retain the newly scheduled values.
        schedule(data, track, previous, current)
        if track <= 15:
            boss_packet(track, data, current)
        elif track == 18:
            opening(data, current)
        elif track in (24, 25):
            indexed_captions(track, data, current)
        else:
            event_captions(track, data, current, original)
        # Reject text edits that leave the entire payload unchanged.
        # The release hash check in build.apply_sources runs separately.
        if any(a[2] != b[2] for a,b in zip(previous,fingerprints)) and data == before:
            raise ValueError(f"{name} changed but produced identical data")


# Repack Tracks 10 through 15 within their existing sector and sprite limits.
def boss_packet(track, data, cues):
    record = RECORD
    first, sectors = BOSS_SECTORS[track]
    start = first * 2048
    packet = data[start:start+sectors*2048]
    header = 4 if track == 10 else 129
    if record.unpack_from(packet, header + len(cues)*10)[0] != 65535:
        raise ValueError(f"Track {track} cue table differs")
    chars = set("".join(line for row in cues for line in row[2:]))
    glyphs = glyph_rows(chars)
    limit = 23 if track == 10 else sum(packet[i:i+2] != b"\0\0" for i in range(4,54,2))
    begin = header + (len(cues)+1)*10
    ranges = [[begin, min(0x1600, len(packet))]]
    if track == 10:
        # Keep $CAEE and $CBDC–$CC19 for the resident uploader and decoder.
        ranges = [[begin, 0xaee], [0xaef, 0xbdc], [0xc1a, 0xdb9]]
    packets = []
    for i, row in enumerate(cues):
        pos = header + i*10
        layout = []
        pixels = bytearray()
        for line in row[2:]:
            advances = {c: (6 if c == " " else 12 if track == 10 and "가" <= c <= "힣" else 13)
                        for c in line}
            width, cells = render_sprite_caption(line, glyphs, advances)
            if width > 256:
                raise ValueError(f"Track {track} cue {i+1} exceeds 256 pixels")
            x = (256-width)//2 + 32
            # Track 12 can reclaim unused edge cells without shifting the visible text.
            if track == 12:
                cells, x = crop_cells(cells, x)
            layout.extend([len(cells), x])
            # Select the plane, compact or raw format expected by the resident boss decoder.
            if track == 10:
                pixels.extend(b"".join(encode_planes(bytes(tile)) for tile in cells))
            elif track in (13, 15):
                pixels.extend(encode_line(line, glyphs, cells, None))
            else:
                pixels.extend(b"".join(cells))
        if len(layout) == 2:
            layout.extend((0, 0))
        if layout[0]+layout[2] > limit:
            raise ValueError(f"Track {track} cue {i+1} exceeds sprite slots")
        packets.append((pos, layout, pixels))
    # Place the largest Track 10 packets first to fit around the resident code.
    if track == 10:
        packets.sort(key=lambda item: -len(item[2]))
    for pos, layout, pixels in packets:
        space = next((r for r in ranges if r[0]+len(pixels) <= r[1]), None)
        if space is None:
            raise ValueError(f"Track {track} exceeds subtitle storage")
        address = space[0]
        packet[address:address+len(pixels)] = pixels
        timing = record.unpack_from(packet, pos)[:2]
        record.pack_into(packet, pos, *timing, 0xc000+address, *layout)
        space[0] += len(pixels)
    data[start:start+len(packet)] = packet


# Trim empty columns only when doing so frees a cell, compensating the X origin.
def crop_cells(cells, x):
    width = len(cells)*16
    rows = [int.from_bytes(b"".join(cell[i:i+2][::-1] for cell in cells), "big")
            for i in range(0,64,2)]
    mask = 0
    for row in rows:
        mask |= row
    if not mask:
        raise ValueError("Empty boss line")
    left = width-mask.bit_length()
    right = width-(mask & -mask).bit_length()+1
    count = (right-left+15)//16
    if count == len(cells):
        return cells, x
    aligned = [row << (left+count*16) >> width for row in rows]
    result = [b"".join(((row >> shift) & 65535).to_bytes(2, "little") for row in aligned)
              for shift in range((count-1)*16, -1, -16)]
    return result, x+left


# Render line-wide coverage and ink before slicing them into 16-pixel cells.
def planes(text, bitmaps, advances, width):
    ink = set()
    origin = 1
    for char in text:
        glyph = bitmaps[char]
        for y in range(12):
            row = int.from_bytes(glyph[y * 2:y * 2 + 2], "big")
            ink.update((origin + x, y + 2) for x in range(12) if row & (0x8000 >> x))
        origin += advances[char]
    outline = {(x + dx, y + dy) for x, y in ink
               for dx in (-1, 0, 1) for dy in (-1, 0, 1)}
    return b"".join(
        sum(0x8000 >> x for x in range(16) if (left + x, y) in pixels).to_bytes(2, "little")
        for left in range(0, width, 16) for pixels in (outline, ink) for y in range(16)
    )


# Write Track 18 pixels and SAT coordinates into the opening's existing cue slots.
def opening(data, cues):
    base = EVENT_SECTORS[18]*2048 + 0xc000
    bitmaps, widths = glyphs({c for row in cues for line in row[2:] for c in line})
    widths = add_letter_spacing(widths)
    for index, row in enumerate(cues):
        lines = row[2:]
        layout = resolve_lines(18, index+1, lines, advances=widths)
        pointer, records, count = struct.unpack_from("<HHB", data, base+9*index+4)
        pixels = bytearray()
        coordinates = []
        for line, pos in zip(lines, layout, strict=True):
            if pos["width"] > 256:
                raise ValueError(f"Track 18 cue {index+1} is too wide")
            encoded = planes(line, bitmaps, widths, pos["width"])
            pixels.extend(encoded)
            for tile in range(len(encoded)//64):
                coordinates.append((pos["sat_y"], (pos["sat_x"]+tile*16) & 1023))
        if len(coordinates) > count or records-pointer != count*64:
            raise ValueError(f"Track 18 cue {index+1} exceeds {count} cells")
        pixels.extend(bytes(64*count-len(pixels)))
        coordinates.extend([(0x300,0)]*(count-len(coordinates)))
        start = base+pointer-0xa000
        data[start:start+len(pixels)] = pixels
        for tile, pair in enumerate(coordinates):
            struct.pack_into("<HH", data, base+records-0xa000+tile*8, *pair)


# Rebuild the indexed fonts and text packets for the school and Track 25 events.
def indexed_captions(track, data, cues):
    # Respect each cue's SAT budget, native pool and clock. Rebuild the glyph
    # dictionary and text streams in the final bank, including Track 24 spill.
    is_school = track == 24
    base = EVENT_SECTORS[track]*2048 + (0xc000 if is_school else 0x8000)
    origin = 0xa000 if is_school else 0xc000
    table = 0xac4 if is_school else 0x198
    stride = len(cues)+1
    text = table + (2 if is_school else 4)*stride
    chars = {c for row in cues for line in row[2:] for c in line}
    bitmaps, widths = glyphs(chars)
    widths = add_letter_spacing(widths)
    hangul = sorted(c for c in chars if "가" <= c <= "힣")
    other = sorted(chars.difference(hangul))
    atlas = b"".join(bitmaps[c] for c in hangul+other)
    font = 0x1054 if is_school else 0xd5b
    limit = 0x1fbd if is_school else 0x1f90
    if font+len(atlas) > limit:
        raise ValueError(f"Track {track} font exceeds storage")
    bank = bytearray(data[base:base+8192])
    # Read all line budgets before writing variable-length text or spill data.
    budgets = []
    for index in range(len(cues)):
        old = data[base+table+index] + 256*data[base+table+stride+index] - origin
        if not 0 <= old < limit:
            raise ValueError(f"Invalid Track {track} text offset at cue {index+1}")
        line_count = data[base+old]
        allocation = list(data[base+old+1:base+old+1+line_count])
        if line_count not in (1, 2) or not all(1 <= n <= 16 for n in allocation):
            raise ValueError(f"Invalid Track {track} line allocation at cue {index+1}")
        budgets.append(allocation)
        bank[old:old+1+line_count] = bytes(1+line_count)
    bank[font:font+len(atlas)] = atlas
    # Assign Hangul and symbol tokens separately to match the runtime lookup tables.
    tokens = {}
    if is_school:
        bank[0x1014:font] = bytes(64)
        for i, char in enumerate(hangul):
            tokens[char] = bytes((128, i))
        for i, char in enumerate(other, len(hangul)):
            code = SYMBOL_TOKENS.get(char, ord(char))
            if not 0 < code < 64:
                raise ValueError(f"Invalid Track 24 character {char!r}")
            tokens[char] = bytes([code])
            bank[0x1014+code] = i
    else:
        if len(other) > 16 or other[:1] != [" "]:
            raise ValueError("Track 25 requires space token zero and up to 16 builtins")
        bank[0xd3b:font] = bytes(32)
        for i, char in enumerate(hangul):
            tokens[char] = struct.pack(">H", origin+font+i*24)
        for i, char in enumerate(other):
            pointer = origin+font+(len(hangul)+i)*24
            tokens[char] = bytes([i])
            bank[0xd3b+i] = pointer & 255
            bank[0xd4b+i] = pointer >> 8
    spill = font+len(atlas)
    # Read the assembled writer to decide whether Track 25 expects explicit Y values.
    custom_y = False
    if not is_school:
        code = EVENT_SECTORS[25]*2048 + 0xc000
        writer = data[code+0x9b7:code+0x9c2]
        custom_y = writer == bytes.fromhex("da ae 48 aa ad 1b b3 20 93 bc fa")
        if not custom_y and writer != bytes.fromhex("ad 1b b3 99 4f aa a9 01 99 50 aa"):
            raise ValueError("Unexpected Track 25 SAT writer")
        y_table = bytearray(4*67)
        if custom_y and (len(cues) != 67 or any(data[code+0x1cc0:code+0x1dcc])):
            raise ValueError("Invalid Track 25 custom Y table layout")
    # Check per-line sprite capacity before choosing a text or spill address.
    for index, row in enumerate(cues):
        lines = row[2:]
        allocation = budgets[index]
        old_lines = len(allocation)
        packet = bytearray([len(lines)])
        needed = [(17+sum(widths[c] for c in line))//16 for line in lines]
        if len(lines) != old_lines or (sum(needed) <= sum(allocation) and
                                      any(a>b for a,b in zip(needed,allocation))):
            if sum(needed) > sum(allocation):
                raise ValueError(f"Track {track} cue {index+1} exceeds {sum(allocation)} cells")
            needed[-1] = min(16, needed[-1] + sum(allocation)-sum(needed))
            allocation = needed
        layout = resolve_lines(track, index+1, lines, advances=widths,
                               start_ms=milliseconds(row[1].split(" --> ")[0]))
        for line_no, (line, pos, slots) in enumerate(zip(lines, layout, allocation, strict=True)):
            if not 1 <= slots <= 16:
                raise ValueError(f"Track {track} cue {index+1} exceeds the per-line sprite limit")
            width = pos["width"]
            if width > 256:
                raise ValueError(f"Track {track} cue {index+1} is too wide")
            if width > slots*16:
                ink = planes(line, bitmaps, widths, width)
                if any(ink[slots*64:]):
                    raise ValueError(f"Track {track} cue {index+1} exceeds {slots} cells")
            if is_school:
                packet.extend(struct.pack("<BBHH", len(line), slots, pos["sat_x"], pos["sat_y"]))
            else:
                if not 0 <= pos["x"]+32 <= 255:
                    raise ValueError(f"Track 25 cue {index+1} X does not fit the SAT packet")
                if custom_y:
                    slot = line_no*67 + index
                    y_table[slot] = pos["sat_y"] & 255
                    y_table[134+slot] = pos["sat_y"] >> 8
                elif pos["sat_y"] != 264+16*line_no:
                    raise ValueError("Reassemble Track 25 with custom Y positions")
                packet.extend((len(line), slots, pos["sat_x"]))
            packet.extend(b"".join(tokens[c] for c in line))
        if is_school and text+len(packet) > 0x1014:
            offset = spill
            spill += len(packet)
            if spill > limit:
                raise ValueError("Track 24 text exceeds spill area")
        else:
            offset = text
            text += len(packet)
            if not is_school and text > bank[0x220] + 256*bank[0x264] - origin:
                raise ValueError("Track 25 text overlaps pattern pools")
        bank[table+index] = offset & 255
        bank[table+stride+index] = (offset+origin) >> 8
        bank[offset:offset+len(packet)] = packet
    if custom_y:
        data[code+0x1cc0:code+0x1dcc] = y_table
    data[base:base+8192] = bank


# These Track 23 cues place text inside CG patterns during the pan.
COMPOSED_CUES = {25, 26, 28, 29}


def pack_planes(data, *, compact=False):
    """Encode one 64-byte shared outline and ink pair."""
    if len(data) != 64:
        raise ValueError("The shared renderer requires two 32-byte planes")
    packed = bytearray()
    start = 0
    while start < len(data):
        zero = data[start] == 0
        stop = start + 1
        while stop < len(data) and (data[stop] == 0) == zero:
            stop += 1
        if compact and not zero:
            # Including an isolated zero in a literal run saves its two
            # neighbouring token boundaries.
            while stop + 1 < len(data) and data[stop + 1] != 0:
                stop += 2
                while stop < len(data) and data[stop] != 0:
                    stop += 1
        packed.append((stop - start) | (0x80 if zero else 0))
        if not zero:
            packed.extend(data[start:stop])
        start = stop
    return packed


def grouped_caption_tiles(planes):
    """Pack 16-pixel cells across transparent gaps without moving any ink."""
    planes = [bytes(plane) for plane in planes]
    while planes and not any(planes[-1]):
        planes.pop()
    rows = [int.from_bytes(b"".join(tile[i:i+2][::-1] for tile in planes), "big")
            for i in range(0, 64, 2)]
    width = 16 * len(planes)
    coverage = 0
    for row in rows[:16]:
        coverage |= row
    result = []
    x = 0
    while x < width and coverage & ((1 << (width-x)) - 1):
        front = width - (coverage & ((1 << (width-x)) - 1)).bit_length()
        # The record stores at most seven extra pixels between cells.
        x = min(front, x + 7) if result else x
        shift = width - x - 16
        values = (row >> shift if shift >= 0 else row << -shift for row in rows)
        cell = b"".join((word & 0xFFFF).to_bytes(2, "little") for word in values)
        result.append((x, cell))
        x += 16
    return result


# Plan adjacent cell pairs when the line layout exceeds the available SAT entries.
def plan_grouped_cues(cues, slots):
    bitmaps, advances = glyphs({char for cue in cues for line in cue["lines"] for char in line})
    advances = add_letter_spacing(advances)
    font_rows = {char: [int.from_bytes(data[i:i + 2], "big") << 1 for i in range(0, 24, 2)]
                 for char, data in bitmaps.items()}
    for cue in cues:
        offsets = []
        for line in cue["lines"]:
            _, planes = render_sprite_caption(line, font_rows, advances)
            starts = [x for x, _ in grouped_caption_tiles(planes)]
            if not starts:
                raise ValueError(f"Cue {cue['number']} has an empty rendered line")
            offsets.append(starts)
        counts = list(map(len, offsets))
        cue["tiles_per_line"] = counts
        cue["slots"] = sum(counts)
        pairs = max(0, cue["slots"] - slots)
        marks = [0] * cue["slots"]
        start = 0
        for starts in offsets:
            i = 0
            while pairs and i + 1 < len(starts):
                if starts[i+1] - starts[i] == 16:
                    marks[start+i:start+i+2] = [0x4000, 0x8000]
                    pairs -= 1
                    i += 1
                i += 1
            start += len(starts)
        if pairs:
            raise ValueError(f"Cue {cue['number']} exceeds the shared SAT prefix")
        cue["sprite_groups"] = marks


# Encode shared event packets against each cue's reserved VRAM pattern words.
def encode_shared(track, cues, leases, ranges, slots, grouped):
    tile_coordinates = not grouped
    characters = {char for cue in cues for line in cue["lines"] for char in line}
    bitmaps, advances = glyphs(characters)
    spacing = 1
    advances = add_letter_spacing(advances, spacing)
    font_rows = {char: [int.from_bytes(data[i:i + 2], "big") << 1 for i in range(0, 24, 2)]
                 for char, data in bitmaps.items()}
    banks = {bank: bytearray() for bank in ranges}
    packets = []
    for cue, lease in zip(cues, leases, strict=True):
        if cue["number"] != lease["cue"]:
            raise ValueError(f"Track {track} subtitle and VRAM lease numbering differ")
        lines = cue["lines"]
        layout = resolve_lines(track, cue["number"], lines, advances=advances)
        if grouped and [line["y"] for line in layout] != [200 + 16*i for i in range(len(lines))]:
            raise ValueError(f"Cue {cue['number']} must use the fixed Track {track} caption rows")
        records = []
        for line, position in zip(lines, layout, strict=True):
            _, planes = render_sprite_caption(line, font_rows, advances)
            tiles = grouped_caption_tiles(planes) if grouped else list(zip(range(0, 16*len(planes), 16), planes))
            if grouped and position["width"] > 256:
                opaque = [left + x for left, plane in tiles for x in range(16)
                          if any((int.from_bytes(plane[y:y+2], "little") >> (15-x)) & 1
                                 for y in range(0, 32, 2))]
                if not opaque or max(opaque) - min(opaque) >= 256:
                    raise ValueError(f"Cue {cue['number']} has ink wider than the display")
                position["x"] = (255 - max(opaque) - min(opaque)) // 2
                position["sat_x"] = position["x"] + 32
            previous_x = -16
            for left, planes_data in tiles:
                x = (position["sat_x"] + left) & 0x3FF
                records.append((x, position["sat_y"], planes_data, left - previous_x - 16))
                previous_x = left
        # Pair each rendered cell with its assigned pattern and sprite grouping flags.
        flags = cue["sprite_groups"] if grouped else [0] * len(records)
        words = lease["pattern_words"]
        if len(words) != len(records) or not 0 < sum(flag != 0x8000 for flag in flags) <= slots:
            raise ValueError(f"Cue {cue['number']} violates the reviewed SAT or VRAM allocation")
        if len(set(words)) != len(words) or any(word % 64 or not 0 <= word <= 0x7FC0 for word in words):
            raise ValueError(f"Cue {cue['number']} has an invalid VRAM pattern address")
        packet = bytearray()
        previous_y = records[0][1]
        for word, (x, y, tile, gap), flag in zip(words, records, flags, strict=True):
            marker = (flag >> 14) | (4 if grouped and y != previous_y else 0) | (gap << 3)
            packet.extend((word | marker).to_bytes(2, "little"))
            previous_y = y
            if tile_coordinates:
                packet.extend(x.to_bytes(2, "little"))
                packet.extend(y.to_bytes(2, "little"))
            packet.extend(pack_planes(tile, compact=bool(spacing) or grouped))
        packets.append((cue, packet))
        cue["line_positions"] = layout
        if grouped:
            cue["widths"] = [line["width"] for line in layout]
        cue["slots"] = len(records)

    # Fit larger packets first and retain the chosen bank and address for each cue.
    for cue, packet in sorted(packets, key=lambda item: -len(item[1])):
        for bank, (start, size) in ranges.items():
            if len(banks[bank]) + len(packet) <= size:
                cue["asset_bank"] = bank
                cue["asset_address"] = start + len(banks[bank])
                banks[bank].extend(packet)
                break
        else:
            raise ValueError(f"Cue {cue['number']} does not fit in the audited CD RAM ranges")

    return banks


# Build the Track 23 column dictionaries and packets for ordinary ending cues.
def ending_packets(cues, allocations, patterns):
    regular = [cue for cue in cues if cue["number"] not in COMPOSED_CUES]
    bitmaps, widths = glyphs({char for cue in regular for line in cue["lines"] for char in line})
    widths = add_letter_spacing(widths)
    font = {char: tuple(int.from_bytes(raw[i:i+2], "big") >> 3 for i in range(0, 24, 2))
            for char, raw in bitmaps.items()}
    oracle_font = {char: [row << 4 for row in rows] for char, rows in font.items()}
    word_ids = {word: index for index, word in enumerate(patterns)}
    layout = {}
    frequency = Counter()
    for cue, lease in zip(cues, allocations, strict=True):
        number = cue["number"]
        if number != lease["cue"]:
            raise ValueError(f"Unexpected VRAM lease for cue {number}")
        if number in COMPOSED_CUES:
            continue
        addresses = iter(lease["pattern_words"][:cue["slots"]])
        lines = []
        for line, coordinate, tiles in zip(cue["lines"], cue["line_positions"],
                                           cue["tiles_per_line"], strict=True):
            # After the native layers return during cue 24, the last
            # native 32-wide sprite needs both of its fetches. The four
            # empty columns in this line let nine cells cover its ink.
            offsets = list(range(0, tiles * 16, 16))
            if number == 24 and tiles == 9 and coordinate["width"] > 144:
                offsets = [0, 16, 32, 48, 64, 84, 100, 116, 132]
            stride = offsets[-1] + 20
            rows = [0] * 12
            x = 4
            for char in line:
                shift = stride - x - 12
                for y, row in enumerate(font[char]):
                    rows[y] |= row << shift if shift >= 0 else row >> -shift
                x += widths[char]
            columns = [tuple((row >> shift) & 15 for row in rows)
                       for shift in range(stride-4, -1, -4)]
            _, expected = render_sprite_caption(line, oracle_font, advances=widths)
            # Compare the reconstructed windows with a direct rendering before packing.
            expected_rows = [int.from_bytes(b"".join(tile[i:i+2][::-1] for tile in expected), "big")
                             for i in range(0, 64, 2)]
            actual_rows = [0] * 32
            tile_words = [word_ids[next(addresses)] for _ in range(tiles)]
            spans = []
            for offset in offsets:
                span = columns[offset//4:offset//4+5]
                spans.append(span)
                frequency.update(span)
                windows = [sum(part[y] << (16-4*i) for i, part in enumerate(span)) for y in range(12)]
                ink = [0, 0, *((row >> 1) & 65535 for row in windows), 0, 0]
                spread = [0, 0, 0, *((row | row >> 1 | row >> 2) & 65535 for row in windows), 0, 0, 0]
                outline = [spread[y] | spread[y+1] | spread[y+2] for y in range(16)]
                for row, value in enumerate(outline + ink):
                    shift = len(expected)*16-offset-16
                    actual_rows[row] |= value << shift if shift >= 0 else value >> -shift
            if actual_rows != expected_rows or len(offsets) != tiles:
                raise ValueError(f"Track 23 column encoding differs from the shared renderer at cue {number}")
            lines.append((coordinate, offsets, spans, tile_words))
        if next(addresses, None) is not None:
            raise ValueError(f"Extra VRAM patterns for cue {number}")
        layout[number] = lines

    # Give frequent columns short IDs and share repeated upper and lower halves.
    columns = [column for column, _ in frequency.most_common()]
    ids = {column: index for index, column in enumerate(columns)}
    top = list(dict.fromkeys(column[:6] for column in columns))
    bottom = list(dict.fromkeys(column[6:] for column in columns))
    top_ids = {half: index for index, half in enumerate(top)}
    bottom_ids = {half: index for index, half in enumerate(bottom)}
    if len(top) > 512 or len(bottom) > 256 or len(columns) > 1023:
        raise ValueError("The ending's column dictionary exceeds its index format")
    top_high = bytearray((len(columns) + 7) // 8)
    for index, column in enumerate(columns):
        if top_ids[column[:6]] & 256:
            top_high[index//8] |= 1 << (index % 8)

    # Store each six-row half as three bytes with the earlier row in the high nibble.
    def pack_halves(halves):
        return bytes(half[i] << 4 | half[i+1] for half in halves for i in (0, 2, 4))

    atlas = {
        "captionColumnTop": bytes(top_ids[column[:6]] & 255 for column in columns),
        "captionColumnBottom": bytes(bottom_ids[column[6:]] for column in columns),
        "captionColumnTopHigh": bytes(top_high),
        "captionHalfTop": pack_halves(top),
        "captionHalfBottom": pack_halves(bottom),
    }

    # Reserve prefixes 253 through 255 for column IDs that need a second byte.
    def column_id(column):
        index = ids[column]
        if index < 253:
            return bytes([index])
        return bytes((253 + (index-253)//256, (index-253) % 256))

    packets = {}
    for number, lines in layout.items():
        packet = bytearray()
        for coordinate, offsets, spans, words in lines:
            if not 0 <= coordinate["sat_x"] < 256 or not 0 <= coordinate["y"] < 240:
                raise ValueError(f"Unsupported Track 23 line coordinate at cue {number}")
            packet.extend((coordinate["sat_x"], coordinate["y"], len(words)))
            packet.extend(column_id(spans[0][0]))
            for i, (word, columns) in enumerate(zip(words, spans, strict=True)):
                gap = i > 0 and offsets[i] != offsets[i-1]+16
                packet.append(word | (128 if gap else 0))
                for column in columns[0 if gap else 1:]:
                    packet.extend(column_id(column))
        packets[number] = bytes(packet)
    return atlas, packets


# cueDataLow offset, cue count, SAT capacity, writable data ranges.
EVENTS = {
    19: (0xc720, 34, 14, {132: (0xc000, 8192), 133: (0xd400, 3072), 134: (0xa800, 5888)}),
    20: (0xc588, 27, 16, {132: (0xc000, 8192), 134: (0xa800, 5888)}),
    21: (0xc586, 24, 19, {132: (0xc000, 8192), 134: (0xa800, 5888)}),
    26: (0xc4cc, 6, 11, {134: (0xa800, 5888)}),
    27: (0xbcb1, 20, 17, {132: (0xc000, 8192)}),
}


# Convert the split pointer and bank tables to a byte offset in the event module.
def packet_offset(data, table, count, index):
    bank = data[table+2*count+index]
    address = data[table+index] + 256*data[table+count+index]
    return (bank-128)*8192 + (address & 8191)


# Update the low, high and bank entries for one relocated cue packet.
def point(data, table, count, index, bank, address):
    data[table+index] = address & 255
    data[table+count+index] = address >> 8
    data[table+2*count+index] = bank


def take_pattern_words(module, offset, count):
    """Consume the INC layout once, leaving no metadata in unused output space."""
    stop = offset + count*2
    if count <= 0 or offset < 0 or stop > len(module):
        raise ValueError(f"Invalid VRAM layout at {offset:#x}")
    words = list(unpack_from(f"<{count}H", module, offset))
    if len(set(words)) != count or any(w >= 0x8000 or w % 64 for w in words):
        raise ValueError(f"Invalid VRAM pattern words at {offset:#x}")
    module[offset:stop] = bytes(count*2)
    return words


# Read the assembled pattern reservations before replacing them with shared packets.
def update_shared(track, module, cues):
    table, count, slots, ranges = EVENTS[track]
    grouped = track in (19, 26)
    if grouped:
        plan_grouped_cues(cues, slots)
    leases = []
    for index, cue in enumerate(cues):
        offset = packet_offset(module, table, count, index)
        capacity = module[table+(5 if grouped else 3)*count+index]
        if cue["slots"] > capacity:
            raise ValueError(f"Track {track} cue {index+1} needs more VRAM cells than reserved")
        words = take_pattern_words(module, offset, capacity)
        if grouped:
            for i, flag in enumerate(cue["sprite_groups"]):
                if flag == 0x4000 and (words[i] % 128 or words[i+1] != words[i]+64):
                    raise ValueError(f"Track {track} cue {index+1} changes a paired sprite")
        leases.append(dict(cue=index+1, pattern_words=words[:cue["slots"]]))
    banks = encode_shared(track, cues, leases, ranges, slots, grouped)
    for bank, (address, size) in ranges.items():
        encoded = banks[bank]
        start = (bank-128)*8192 + (address & 8191)
        if len(encoded) > size:
            raise ValueError("Event bank capacity exceeded")
        module[start:start+len(encoded)] = encoded
    # Publish packet pointers and slot counts only after the encoded banks fit.
    for index, cue in enumerate(cues):
        point(module, table, count, index, cue["asset_bank"], cue["asset_address"])
        if grouped:
            module[table+3*count+index] = cue["line_positions"][0]["sat_x"]
            module[table+4*count+index] = cue["line_positions"][-1]["sat_x"]
        module[table+(5 if grouped else 3)*count+index] = cue["slots"]


# Rebuild Track 22's four-pixel columns within its fixed packet layout.
def update_track22(module, cues):
    bitmaps, widths = glyphs(set("".join(line for cue in cues for line in cue["lines"])))
    widths = add_letter_spacing(widths)
    font = {c: [int.from_bytes(b[i:i+2], "big") >> 3 for i in range(0,24,2)]
            for c, b in bitmaps.items()}
    # Keep packet addresses, VRAM words and the CG branch at $CC00.
    blank = bytes(6)
    columns = {blank: 0xcb8c}
    if module[0x8b8c:0x8b92] != blank:
        raise ValueError("Track 22 blank column is occupied")
    for index, cue in enumerate(cues):
        pos = packet_offset(module, 0xcae6, 101, index)
        capacity = module[0xcc15+index]
        size, = unpack_from("<H", module, pos)
        if size not in (7+10*capacity, 14+10*capacity):
            raise ValueError(f"Invalid Track 22 packet size at cue {index+1}")
        limit = pos + size
        words = take_pattern_words(module, pos+2, capacity)
        if pos+7*len(cue["lines"])+10*cue["slots"] > limit or cue["slots"] > len(words):
            raise ValueError(f"Track 22 cue {index+1} exceeds its packet or VRAM cells")
        module[0xcc15+index] = cue["slots"]
        destinations = iter(words)
        for line, coord, tiles in zip(cue["lines"], cue["line_positions"], cue["tiles_per_line"], strict=True):
            pack_into("<HHB", module, pos, coord["sat_x"], coord["sat_y"], tiles)
            pos += 5
            rows = [0]*12
            x = 0
            for char in line:
                shift = tiles*16-x-12
                for y, value in enumerate(font[char]):
                    rows[y] |= value << shift if shift >= 0 else value >> -shift
                x += widths[char]
            # Emit one extra column to supply the neighboring pixels used at the edge.
            for j in range(4*tiles+1):
                if j % 4 == 1:
                    pack_into("<H", module, pos, next(destinations))
                    pos += 2
                shift = 16*tiles-4*j
                key = bytes(((rows[y] >> shift & 15) << 4) | (rows[y+1] >> shift & 15)
                            for y in range(0,12,2))
                if key not in columns:
                    addr = 0xcc00+6*len(columns)
                    if addr+6 > 0xdb3c:
                        raise ValueError("Track 22 column dictionary exceeds reserved space")
                    columns[key] = addr
                    module[addr-0x4000:addr-0x4000+6] = key
                pack_into("<H", module, pos, columns[key])
                pos += 2


# Map the ending cue's ink and outline to screen coordinates for CG composition.
def pan_ink(cue):
    bitmaps, widths = glyphs(set("".join(cue["lines"])))
    font = {ch: [row << 1 for row, in struct.iter_unpack(">H", data)]
            for ch, data in bitmaps.items()}
    pixels = {}
    for line, pos in zip(cue["lines"], cue["line_positions"], strict=True):
        _, tiles = render_sprite_caption(line, font, add_letter_spacing(widths))
        for i, tile in enumerate(tiles):
            for y in range(16):
                stroke, = unpack_from("<H", tile, 2*y)
                fill, = unpack_from("<H", tile, 32+2*y)
                for x in range(16):
                    if stroke & (32768 >> x):
                        pixels[pos["x"] + 16*i + x, pos["y"] + y] = 511 if fill & (32768 >> x) else 0
    return pixels


# Expand one pan transfer and return the position of the next compressed cell.
def read_pan_cell(data, pos):
    raw = bytearray()
    while len(raw) < 128:
        token = data[pos]
        pos += 1
        if token < 128:
            raw.extend(data[pos:pos+token+1])
            pos += token + 1
        else:
            distance = data[pos]
            pos += 1
            if not 0 < distance <= len(raw):
                raise ValueError("Invalid pan backreference")
            for _ in range(token - 125):
                raw.append(raw[-distance])
    if len(raw) != 128:
        raise ValueError("Invalid pan cell size")
    return bytes(raw), pos


# Choose the shortest literal or back-reference sequence for a single pan cell.
def pack_pan_cell(data):
    # The decoder resets its history for each 128-byte transfer.
    best = [b""] * 129
    for i in reversed(range(128)):
        choices = [bytes([j-i-1]) + data[i:j] + best[j] for j in range(i+1, 129)]
        longest = 2
        for distance in range(1, i+1):
            length = 0
            while i+length < 128 and data[i+length] == data[i+length-distance]:
                length += 1
            for size in range(longest+1, length+1):
                choices.append(bytes([125+size, distance]) + best[i+size])
            longest = max(longest, length)
            if longest >= 128-i:
                break
        best[i] = min(choices, key=lambda item: (len(item), item))
    if read_pan_cell(best[0], 0) != (data, len(best[0])):
        raise ValueError("Track 23 pan cell round-trip failed")
    return best[0]


# Reconstruct successive SAT pages from dictionaries and copies of previous records.
def pan_pages(data, count):
    heights = data[0] or 256
    attrs = data[1]
    height_dict = [data[2 + i] | ((data[2 + heights + i // 4] >> (2 * (i % 4))) & 3) << 8
                   for i in range(heights)]
    cursor = 2 + heights + (heights + 3) // 4
    attr_dict = unpack_from(f"<{attrs}H", data, cursor)
    cursor += 2 * attrs
    previous = []
    for _ in range(count):
        band, size = unpack_from("<2B", data, cursor)
        cursor += 2
        records = []
        while len(records) < size:
            opcode = data[cursor]
            length = (opcode & 63) + 1
            cursor += 1
            if opcode & 0x40:
                for _ in range(length):
                    y, x, pattern, packed_attr = unpack_from("<4B", data, cursor)
                    cursor += 4
                    records.append((height_dict[y], x | (packed_attr & 0x60) << 3,
                                    (pattern | (packed_attr & 0x80) << 1) << 1,
                                    attr_dict[packed_attr & 31]))
            else:
                source = data[cursor]
                cursor += 1
                segment = previous[source:source + length]
                if len(segment) != length:
                    raise ValueError("Track 23 SAT delta references an incomplete page")
                records.extend(segment)
        if len(records) != size:
            raise ValueError("Track 23 SAT delta crosses a page boundary")
        yield [((y + band) & 1023, x, pattern, attr) for y, x, pattern, attr in records]
        previous = records
    if cursor != len(data):
        raise ValueError("Track 23 SAT delta contains trailing data")


# Intersect visible cell coverage across pages and track reused upload positions.
def moving_coverage(commands, sat):
    # Track each upload until its destination is reused. Only displayed pages
    # constrain the common area in which a replacement line can fit.
    destinations = unpack_from(f"<{commands[0]}H", commands, 2)
    pos = 4 + 2*len(destinations) + commands[1]
    active, pages = {}, {}
    while commands[pos] != 255:
        flags = commands[pos+1]
        pos += 2
        for _ in range(flags & 15):
            word, = unpack_from("<I", commands, pos)
            addr = destinations[word & 127]
            active[addr] = (pos, (word >> 16 & 15)*16, 184+(word >> 20 & 63), word >> 26)
            pos += 4
        if flags & 16:
            pos += 1
        if flags & 32:
            pages[commands[pos]] = active.copy()
            pos += 1
    if not pages or set(pages) != set(range(len(pages))):
        raise ValueError("Invalid Track 23 moving page schedule")

    common = [0xffff]*32
    aliases = {}
    for index, records in enumerate(pan_pages(sat, len(pages))):
        rows = [0]*32
        for sy, sx, pattern, attr in records:
            for half in range(1 + ((attr >> 8) & 1)):
                upload = pages[index].get(pattern*32 + half*64)
                if not upload or not upload[3]:
                    continue
                offset, old_x, old_y, _ = upload
                x, y = sx-32+16*half, sy-64
                if (x, y) != (old_x, old_y):
                    if aliases.setdefault(offset, (x, y)) != (x, y):
                        raise ValueError("Ambiguous Track 23 moving cell alias")
                for row in range(max(0, y-200), min(32, y-184)):
                    rows[row] |= 1 << (x//16)
        common = [a & b for a, b in zip(common, rows)]
    return common, aliases


def pan_edge_uploads(commands, sat, cue):
    """Prepare two transparent 32x16 edge sprites before the first SAT page."""
    count = 54 if cue == 25 else 57
    base = 0x7F00
    size = commands[0]
    end = 2 + 2*size
    dest = unpack_from(f"<{size}H", commands, 2)
    extra = tuple(base + 64*i for i in range(4))
    if set(dest).intersection(extra) or size + 4 > 128:
        raise ValueError("Pan edge destination collision")
    # Pan25BackupHigh maps 128-byte saves into the six free pages after
    # plane 456. A page above DF would read BIOS instead of the saved CG.
    if cue == 25:
        occupied = set()
        for word in (*dest, *extra):
            if word < 0x7800:
                continue
            slot = (word - 0x7000) // 64
            high = 0xD0 + (slot >> 2) + ((slot >> 1) & 1)
            address = (high if high < 0xE0 else 0xDD) * 256 + (slot & 1) * 128
            if not 0xDA00 <= address <= 0xDF80 or address in occupied:
                raise ValueError(f"Unsafe Track 23 pan backup for VRAM ${word:04X}")
            occupied.add(address)
    # Check SAT capacity and scanline fetch demand before inserting the edge sprites.
    for page in pan_pages(sat, count):
        if not 32 <= len(page) <= 62:
            raise ValueError("Unexpected moving SAT length")
        load = [4]*16
        for sy, sx, pattern, attr in page:
            width = 1 + (attr >> 8 & 1)
            height = 1 + (attr >> 12 & 3)
            if pattern*32 + 64*(2*(height-1)+width) > base:
                raise ValueError("Pan edge VRAM already in use")
            for row in range(max(0, sy-264), min(16, sy-264+16*height)):
                load[row] += width
        if max(load) > 16:
            raise ValueError("Pan edge scanline overflow")
    first = end + commands[1] + 2
    if commands[first:first+3] != bytes((0, 16, 0)):
        raise ValueError("Unexpected initial pan SAT command")
    # Tile zero has four blank planes. Overlay the caption before publishing.
    color = commands[end:end+commands[1]].index(0xF1)
    jobs = b"".join(struct.pack("<HH", size+i, col | (16 << 4) | (color << 10))
                    for i,col in enumerate((4,5,10,11)))
    commands[first+1] += 4
    commands[first+2:first+2] = jobs
    commands[end:end] = struct.pack("<4H", *extra)
    commands[0] += 4


# Check all four plane references in every packed pan tile.
def validate_pan_tiles(planes, tiles, cue):
    count, = unpack_from("<H", planes)
    if not 1 <= count <= 1024 or len(tiles) % 5:
        raise ValueError(f"Track 23 cue {cue}: invalid PanTile table or plane count")
    # PanTile packs four low bytes followed by four pairs of high bits.
    for i, record in enumerate(struct.iter_unpack("5B", tiles)):
        for k, low in enumerate(record[:4]):
            plane = low | (((record[4] >> (2*k)) & 3) << 8)
            if plane >= count:
                raise ValueError(f"Track 23 cue {cue} tile {i}: plane {plane} exceeds {count-1}")


# Rebuild the moving caption masks for Track 23 cues 25 and 26.
def moving_pan(module, inks):
    # Treat the five RAM windows as one logical stream. Start from the
    # assembled commands so only the caption-related fields need rewriting.
    windows = ((0x35235,0x36000), (0x38000,0x3a000), (0x3a000,0x3be00),
               (0x3d4a8,0x3e000), (0x3e400,0x40000))
    stream = bytearray().join(module[a:b] for a,b in windows)
    table = 0x373a2
    starts = [module[table+4*k+j] + 256*module[table+4*k+j+2]
              for j in range(2) for k in range(5)] + [28894]
    if starts != [0,4079,5579,6216,10213,13139,18407,19987,20689,25340,28894]:
        raise ValueError("Unexpected Track 23 moving section offsets")
    sections = [stream[a:b] for a,b in zip(starts, starts[1:])]
    masks = {}
    for n, index in ((25,2), (26,7)):
        validate_pan_tiles(sections[index-2], sections[index-1], n)
        pan_edge_uploads(sections[index+2], sections[index+1], n)
        coverage, aliases = moving_coverage(sections[index+2], sections[index+1])
        # Fixed slots 0 and 1 precede the decoded page. Their y is independent
        # of the actor scroll. Include their coverage when fitting the first line.
        for row in range(16):
            coverage[row] |= 0x0C30
        columns = [bytearray(128) for _ in range(16)]
        # The scrolling sprite pages do not all cover the same edge cells.
        # Fit each complete line, never crop individual strokes.
        fitted = {}
        for top in (200,216):
            line = {(x,y): c for (x,y),c in inks[n].items() if top <= y < top+16}
            shifts = sorted(((dx,dy) for dx in range(-8,9) for dy in range(-1,2)),
                            key=lambda p: (abs(p[0])+3*abs(p[1]), abs(p[1])))
            for dx,dy in shifts:
                if all(0 <= x+dx < 256 and top <= y+dy < top+16 and
                       coverage[y+dy-200] & (1 << ((x+dx)//16)) for x,y in line):
                    fitted.update({(x+dx,y+dy): c for (x,y),c in line.items()})
                    break
            else:
                raise ValueError(f"Track 23 cue {n} line {(top-200)//16+1} exceeds moving CG coverage")
        if len(fitted) != len(inks[n]):
            raise ValueError(f"Track 23 cue {n} exceeds the pan band")
        for (x,y), color in fitted.items():
            at = (y-200)*4 + 1-(x%16)//8
            columns[x//16][at] |= 128 >> (x%8)
            if color:
                columns[x//16][at+2] |= 128 >> (x%8)
        masks[index] = columns
        # The following SAT dictionary has a two-byte header before its entry point.
        sections[index] = b"".join(pack_pan_cell(bytes(c)) for c in columns) + sections[index][-2:]
        # Upload coordinates follow the displayed SAT cells for every text revision.
        commands = sections[index+2]
        for offset, (x, y) in aliases.items():
            value, = unpack_from("<I", commands, offset)
            pack_into("<I", commands, offset, (value & 0xfc00ffff) | (x//16 << 16) | ((y-184) << 20))
    encoded = b"".join(sections)
    if len(encoded) > len(stream):
        raise ValueError("Track 23 moving CG exceeds bank $7F")
    # Rebase section pointers before scattering the stream across the RAM windows.
    pos = 0
    for i, section in enumerate(sections):
        loc = table + 4*(i%5) + i//5
        module[loc], module[loc+2] = pos & 255, pos >> 8
        pos += len(section)
    stream[:pos] = encoded
    pos = 0
    for a,b in windows:
        module[a:b] = stream[pos:pos+b-a]
        pos += b-a
    # Read the installed stream back through its pointers and decode the caption masks.
    installed = b"".join(module[a:b] for a,b in windows)
    for i, section in enumerate(sections):
        loc = table + 4*(i%5) + i//5
        at = module[loc] + 256*module[loc+2]
        if installed[at:at+len(section)] != section:
            raise ValueError(f"Track 23 moving section {i} failed readback")
        for expected in masks.get(i, ()):
            actual, at = read_pan_cell(installed, at)
            if actual != expected:
                raise ValueError("Track 23 moving CG mask failed readback")


def native_pan(original):
    """Reconstruct the Japanese actor and the two background scroll positions."""
    from extract import decode, read_tile

    # Decode one original compressed bank and check the consumed stream length.
    def bank(offset):
        size, length = unpack_from("<II", original, offset)
        data, used = decode(original[offset:], length)
        if length != 8192 or used != size + 8:
            raise ValueError("Invalid native Track 23 pan graphics")
        return data

    background = bank(0x11bb9) + bank(0x132dc)
    sprites = bank(0x14931) + bank(0x151b6)
    palettes = [list(unpack_from("<15H", original, 0xe4e2+32*i)) for i in range(16)]
    bg_palette = unpack_from("<16H", original, 0xe080)
    # Original actor records are relative to (128,160), in sprite priority order.
    actor = {}
    for dy, dx, pattern, attr in struct.iter_unpack("<hhHH", original[0x7fe9:0x8049]):
        for y in range(16*(1+((attr >> 12) & 3))):
            for x in range(16*(1+((attr >> 8) & 1))):
                tile = (pattern-0x180)*64 + (y//16*2+x//16)*128
                off = tile + y%16*2 + 1-x%16//8
                code = sum(((sprites[off+32*p] >> (7-x%8)) & 1) << p for p in range(4))
                if code:
                    actor.setdefault((128+dx+x, 160+dy+y), palettes[attr & 15][code-1])

    # The 128-pixel backdrop is displayed at BYR 480. The final scroll
    # register (493) describes the uncovered background during composition.
    tiles = {}
    # Resolve a background pixel through the original tile bank and palette.
    def bg(x, y):
        number = y//8*16 + (x-64)//8
        if number not in tiles:
            tiles[number] = read_tile(background, number)
        return bg_palette[tiles[number][y%8*8+x%8]]

    pixels = {}
    for y in range(192, 240):
        for x in range(64, 192):
            value = actor.get((x, y), bg(x, y-32))
            if y >= 224 or not value:
                value = 0
            elif (x, y) not in actor:
                continue
            if value != bg(x, y-19):
                pixels[x, y] = value
    return palettes, pixels


# Expand each stationary SAT entry into its individual 16-pixel cells.
def stationary_cells(page, count):
    # Wide SAT entries consume two consecutive 16-pixel cells.
    cells = []
    for slot in range(count):
        sy, sx, _, attr = unpack_from("<4H", page, slot*8)
        for half in range(1 + ((attr >> 8) & 1)):
            cells.append((sx-32+16*half, sy-64, slot))
        if len(cells) >= count:
            break
    if len(cells) != count:
        raise ValueError("Invalid Track 23 stationary cell count")
    return cells


# Composite cues 28 and 29 with the original pixels and rebuild their animation pages.
def stationary_pan(module, inks, original):
    native_palettes, pixels = native_pan(original)
    # A page has four 128-byte chunks. The four animation phases share
    # caption cells but have distinct native sprite tails.
    chunks = {}
    refs = []
    for n, table, count in ((28,0x361de,40), (29,0x36282,44)):
        pointers = [0x2e000 + module[table+i] + 256*module[table+count+i] for i in range(count)]
        for i, ptr in enumerate(pointers):
            if ptr not in chunks:
                chunks[ptr] = bytearray(read_pan_cell(module, ptr)[0])
            refs.append((table+i, table+count+i, ptr))
        pages = [pointers[i:i+4] for i in range(count-16, count, 4)]
        palettes = [row.copy() for row in native_palettes]
        if n == 28:
            palettes[6][:7] = unpack_from("<7H", module, 0x361cc)
        page = b"".join(chunks[ptr] for ptr in pages[0])
        pending = inks[n].copy()
        groups = {}
        for i, (x, y, slot) in enumerate(stationary_cells(page, count-16)):
            colors = []
            for pixel in range(256):
                xy = (x+pixel%16, y+pixel//16)
                colors.append(pending.pop(xy, pixels.get(xy, 512)))
            groups.setdefault(slot, []).append((pointers[i], colors))
        if pending:
            raise ValueError(f"Track 23 cue {n} exceeds stationary CG coverage at {next(iter(pending))}")
        # All cells belonging to the same SAT entry must share one palette.
        for slot, cells in groups.items():
            chunk, offset = divmod(slot*8+6, 128)
            attr = chunks[pages[0][chunk]][offset]
            required = {color for _, colors in cells for color in colors} - {512}
            palette = next((k for k in [attr & 15,1,3,4,8,9,10,7] if required.issubset(palettes[k])), None)
            if palette is None:
                raise ValueError(f"Track 23 cue {n} sprite {slot} needs unavailable CG colors")
            for page in pages:
                chunks[page[chunk]][offset] = (attr & 240) | palette
            for ptr, colors in cells:
                tile = bytearray(128)
                for pixel, color in enumerate(colors):
                    if color == 512:
                        continue
                    value = 1 + palettes[palette].index(color)
                    for plane in range(4):
                        if value & (1 << plane):
                            tile[32*plane + 2*(pixel//16) + 1-(pixel%16)//8] |= 128 >> (pixel%8)
                chunks[ptr] = tile
    # Deduplicate complete chunks before calculating the space needed outside the pool.
    unique = dict.fromkeys(bytes(chunk) for _,chunk in sorted(chunks.items()))
    encoded = {raw: pack_pan_cell(raw) for raw in unique}
    overflow = sum(map(len, encoded.values())) - (0x373a2-0x36332)
    # Only whole cells can move to the unused tail after the $7B code.
    tails = {0: ()}
    if overflow > 0:
        for raw, packet in encoded.items():
            for size, group in list(tails.items()):
                if size+len(packet) <= 0x35:
                    tails.setdefault(size+len(packet), group+(raw,))
    if max(tails) < overflow:
        raise ValueError("Track 23 stationary CG exceeds bank $7B")
    spill = tails[min(size for size in tails if size >= overflow)]
    pool = {}
    cursor = 0x36332
    tail = 0x37fcb
    for raw, packet in encoded.items():
        at = tail if raw in spill else cursor
        pool[raw] = at-0x2e000
        module[at:at+len(packet)] = packet
        if raw in spill:
            tail += len(packet)
        else:
            cursor += len(packet)
    for lo, hi, ptr in refs:
        addr = pool[bytes(chunks[ptr])]
        module[lo], module[hi] = addr & 255, addr >> 8
    # Verify each relocated cell through the updated low and high pointer tables.
    for lo, hi, ptr in refs:
        at = 0x2e000 + module[lo] + 256*module[hi]
        if read_pan_cell(module, at)[0] != chunks[ptr]:
            raise ValueError("Track 23 stationary CG or SAT failed readback")


# Read the ending pattern dictionary and per-cue reservations from the assembly.
def ending_allocations(module):
    # Only ordinary subtitle packets use these cells. The four pan cues
    # have separate CG composition routines and do not own a regular packet.
    words = [module[0xfd18+i] | module[0xfd50+i] << 8 for i in range(56)]
    if words != sorted(set(words)) or any(w >= 0x8000 or w % 64 for w in words):
        raise ValueError("Invalid Track 23 VRAM dictionary")
    leases = []
    for i in range(72):
        addresses = []
        if i+1 not in COMPOSED_CUES:
            pos = packet_offset(module, 0xfbb0, 72, i)
            addresses = take_pattern_words(module, pos, module[0xfc88+i])
            if any(w not in words for w in addresses):
                raise ValueError(f"Unallocated Track 23 cell at cue {i+1}")
        leases.append({"cue": i+1, "pattern_words": addresses})
    return words, leases


# Install both pan variants and repack ordinary cues into the ending's free ranges.
def update_track23(module, cues, original):
    patterns, leases = ending_allocations(module)
    inks = {n: pan_ink(cues[n-1]) for n in COMPOSED_CUES}
    moving_pan(module, inks)
    stationary_pan(module, inks, original)
    for cue, lease in zip(cues, leases, strict=True):
        number = cue["number"]
        if number in COMPOSED_CUES:
            continue
        if cue["slots"] > len(lease["pattern_words"]):
            raise ValueError(f"Track 23 cue {number} exceeds the reserved cells")
        module[0xfc88+number-1] = cue["slots"]
    atlas, packets = ending_packets(cues, leases, patterns)
    # Keep dictionary sections at their fixed capacities so later tables stay aligned.
    start = 0xc200
    for encoded, capacity in zip(atlas.values(), (612,612,77,1116,609), strict=True):
        if len(encoded) > capacity:
            raise ValueError("Track 23 font exceeds the released dictionary")
        module[start:start+len(encoded)] = encoded
        start += capacity
    regions = [[0xcdd2,0xd800], [0xdc90,0xde00], [0x9a48,0x9e33]]
    for number, packet in packets.items():
        region = next((r for r in regions if r[0]+len(packet) <= r[1]), None)
        if region is None:
            raise ValueError("Track 23 packets exceed reserved space")
        offset = region[0]
        module[offset:offset+len(packet)] = packet
        point(module, 0xfbb0, 72, number-1, 128+offset//8192, 0xc000+offset%8192)
        region[0] += len(packet)



# Resolve cue geometry and update one 128-sector event module in isolation.
def event_captions(track, data, current, original):
    sector = EVENT_SECTORS[track]
    base = sector*2048
    module = data[base:base+128*2048]
    characters = {char for row in current for line in row[2:] for char in line}
    _, widths = glyphs(characters)
    advances = add_letter_spacing(widths)
    cues = []
    for number, span, *lines in current:
        start = milliseconds(span.split(" --> ")[0])
        positions = resolve_lines(track, int(number), lines, advances=advances, start_ms=start)
        if any(p["width"] > 256 for p in positions) and track not in (19,26):
            raise ValueError(f"Track {track} cue {number} exceeds 256 pixels")
        sizes = [(p["width"]+15)//16 for p in positions]
        # Limit cue 24 to the nine fetches available beside the original actor.
        if track == 23 and number == "24":
            if len(lines) != 1:
                raise ValueError("Track 23 cue 24 requires one line")
            sizes = [min(9,sizes[0])]
        cues.append(dict(number=int(number), lines=lines, line_positions=positions,
                         tiles_per_line=sizes, slots=sum(sizes)))
    if track in EVENTS:
        update_shared(track, module, cues)
    elif track == 22:
        update_track22(module, cues)
    else:
        update_track23(module, cues, original[base:base+128*2048])
    data[base:base+len(module)] = module



if __name__ == "__main__":
    from build import main
    main("subtitles")
