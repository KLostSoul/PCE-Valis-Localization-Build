"""Extract the original Valis disc inputs into the v1.0.2 work directory."""
import argparse
from hashlib import sha256
from io import BytesIO
import json
from pathlib import Path
import patch
from struct import pack, unpack
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]
TRACK02_ISO_OUTPUT = ROOT / "export" / "valis-jp-original-track02-data.iso"
BAT_OUTPUT = ROOT / "export" / "BAT"
OPENING_BAT_OUTPUT = BAT_OUTPUT / "opening-and-title"
OPENING_GFX_OUTPUT = ROOT / "export" / "GFX" / "opening-credits"
TITLE_SCREEN_OUTPUT = ROOT / "export" / "GFX" / "valis-jp-original-title-screen.png"
BIN_OUTPUT = ROOT / "export" / "BIN"
TRACK23_TILES_OUTPUT = BIN_OUTPUT / "track23-first-wide-original-tiles.bin"
TRACK23_PROGRAM_OUTPUT = BIN_OUTPUT / "track23-original-program.bin"
BAT_RECIPE = ROOT / "Import/json/scene-bats.json"
PAYLOAD_SIZE = 2048


# Decode a Valis LZ stream and return the bytes consumed including its header.
def decode(data, length):
    if not 0 < length <= 65536:
        raise ValueError("Unexpected decompressed size")
    # Seed the 4 KiB history with the same repeated byte runs as the game.
    ring = bytearray(b"".join(bytes([i])*13 for i in range(256)))
    ring.extend(bytes(range(256)) + bytes(reversed(range(256))) + bytes(128) + b" "*128)
    output = bytearray()
    cursor = 8
    write = 0xfee
    while len(output) < length:
        flags = data[cursor]
        cursor += 1
        for bit in range(8):
            literal = flags & (1 << bit)
            if literal:
                size = 1
                value = data[cursor]
                cursor += 1
            else:
                low, high = data[cursor:cursor+2]
                cursor += 2
                read = low | (high & 0xf0) << 4
                size = (high & 15) + 3
            # Copy one byte at a time so a match may reuse bytes it just produced.
            for i in range(size):
                if not literal:
                    value = ring[(read+i) & 4095]
                output.append(value)
                ring[write] = value
                write = (write+1) & 4095
                if len(output) == length:
                    return bytes(output), cursor


# Decode an 8-by-8 background pattern into four-bit palette indices.
def read_tile(data, number):
    start = (number & 0x7ff)*32
    pixels = []
    for row in range(8):
        planes = [data[start+row*2+offset] for offset in (0,1,16,17)]
        for bit in range(7, -1, -1):
            pixels.append(sum(((value >> bit) & 1) << plane for plane, value in enumerate(planes)))
    return pixels


OPENING_MODULE = patch.EVENT_SECTORS[18] * PAYLOAD_SIZE
FIRST_TILES = 0x8D000
SECOND_TILES = 0x4B9844
SECOND_SIZE = 2224
TILE_PAGE_SIZE = 8192
TITLE_BAT_OFFSET = 2946 * 2048


# Translate a Track 18 CPU address into the opening module's payload offset.
def opening_code(iso, address, size):
    start = OPENING_MODULE + address - 0x4000
    return iso[start:start + size]


# Replay the verified clear and draw records for one 32-by-32 BAT page.
def opening_card_bat(iso, clear_call, pointer, draw_call, table, size, page):
    fill = bytes.fromhex("a9 00 85 d0 a9 00 85 d1 a9 00 85 d4 a9 04 85 d5 "
                         "a9 ff 8d 76 28 a9 00 8d 77 28 20 0c 58")
    fill = fill[:5] + bytes((page // 8,)) + fill[6:]
    source = bytes((0xA9, table & 255, 0x85, 0xF8, 0xA9, table >> 8, 0x85, 0xF9))
    if (opening_code(iso, clear_call - 26, len(fill)) != fill
            or opening_code(iso, pointer, len(source)) != source
            or opening_code(iso, draw_call, 3) != b"\x20\x7a\x58"):
        raise ValueError(f"Unexpected original opening-card BAT setup at ${draw_call:04X}")
    # Start with the clear tile and replace only the spans named by the row list.
    records = opening_code(iso, table, size)
    words = [0x00FF] * (32 * 32)
    cursor = 0
    while cursor < len(records) and records[cursor] != 0xFF:
        header, x, y = records[cursor:cursor + 3]
        if header != 4 or x >= 32 or not page <= y < page + 32:
            raise ValueError("Invalid opening-card BAT row header")
        cursor += 3
        end = records.index(0xFF, cursor)
        if x + end - cursor > 32:
            raise ValueError("Opening-card BAT record exceeds its row")
        start_word = (y - page) * 32 + x
        words[start_word:start_word + end - cursor] = [
            0x0700 + tile for tile in records[cursor:end]
        ]
        cursor = end + 1
    if cursor != len(records) - 1 or records[cursor] != 0xFF:
        raise ValueError("Invalid opening-card BAT list terminator")
    return pack("<1024H", *words)


# Reconstruct the first opening page from the RIOT logo draw list.
def riot_bat(iso):
    return opening_card_bat(iso, 0x8759, 0x876C, 0x8774, 0x8572, 69, 0)


# Strip the two dimension bytes from the original title tile map.
def title_bat(iso):
    block = iso[TITLE_BAT_OFFSET:TITLE_BAT_OFFSET + 2050]
    if len(block) != 2050 or block[:2] != b"\x20\x20":
        raise ValueError("Unexpected original title BAT dimensions")
    return bytes(block[2:])


# Read the validated Japanese Track 02 as contiguous user data.
def extract_data_track(original):
    return payload(patch.extract_track02(original))


# Join the 2048 user bytes of each raw Mode 1 sector in disc order.
def payload(raw):
    sector_size = patch.RAW_SIZE
    payload_start, payload_end = patch.PAYLOAD_START, patch.PAYLOAD_END
    return b"".join(
        raw[offset + payload_start:offset + payload_end]
        for offset in range(0, len(raw), sector_size)
    )


# Generate the 52 scene tile maps from their tile bases and palette recipes.
def scene_bat_assets(iso):
    rules = json.loads(BAT_RECIPE.read_bytes())
    if len(rules) != 52:
        raise ValueError("Expected 52 scene BAT recipes")
    for name, rule in rules.items():
        path = Path(name)
        if (len(path.parts) != 2 or path.parts[0] not in
                ("scene-bat-initial-bank-templates", "scene-bat-palette-flow-templates")
                or path.suffix != ".bat"):
            raise ValueError(f"Invalid scene BAT path: {name}")
        # Packed palette pairs assign the low nibble to the earlier tile.
        if "offset" in rule:
            pos = rule["offset"]
            palettes = [v for b in iso[pos:pos+128] for v in (b & 15, b >> 4)]
        else:
            palettes = [rule["palette"]] * 256
        bat = pack("<256H", *((rule["first"]+i) | (v << 12) for i,v in enumerate(palettes)))
        yield name, bat, rule["sha256"]


# Check every scene map for conflicts before creating missing files.
def write_scene_bats(iso, output):
    assets = list(scene_bat_assets(iso))
    for name, data, expected in assets:
        if sha256(data).hexdigest() != expected:
            raise ValueError(f"Original BAT differs from verified metadata: {name}")
        destination = output / name
        if destination.exists() and destination.read_bytes() != data:
            raise FileExistsError(f"Different BAT already exists: {destination}")
    for name, data, _ in assets:
        destination = output / name
        destination.parent.mkdir(parents=True, exist_ok=True)
        if not destination.exists():
            with destination.open("xb") as stream:
                stream.write(data)
    print(f"Verified {len(assets)} original scene BATs: {output}")
    return {name: expected for name, _, expected in assets}


# Export only the scene maps derived from the selected disc.
def extract_scene_bats(original, output):
    write_scene_bats(extract_data_track(original), output)


# Reuse identical exports and reject conflicting files without replacing them.
def write_verified_export(path, data, expected=None):
    digest = sha256(data).hexdigest()
    if expected is not None and digest != expected:
        raise ValueError(f"Unexpected original data for {path.name}")
    path.parent.mkdir(parents=True, exist_ok=True)
    if path.exists():
        if path.read_bytes() != data:
            raise FileExistsError(f"Different export already exists: {path}")
    else:
        # Publish only a complete file, without overwriting a concurrent export.
        from tempfile import NamedTemporaryFile
        import os
        temporary = None
        try:
            with NamedTemporaryFile(dir=path.parent, delete=False) as stream:
                temporary = Path(stream.name)
                stream.write(data)
            os.link(temporary, path)
        finally:
            if temporary is not None:
                temporary.unlink(missing_ok=True)
    print(f"Verified original data: {path}")
    return digest


# Decode the first wide Track 23 tile bank and verify its compressed extent.
def write_track23_tiles(iso, decode):
    # Native program 1794 calls the LZ decoder at $7E70 with this stream.
    start, size = 0x391000, 4954
    tiles, consumed = decode(iso[start:start + size], 8192)
    if consumed != size:
        raise ValueError("Unexpected original Track 23 first wide tile stream length")
    return write_verified_export(
        TRACK23_TILES_OUTPUT, tiles,
        "3fe7578b575bba4750c63ff96fb28920ead9fb371c0977280134cf59cf4b7992",
    )


def original_regions():
    """Track 02 payload byte ranges, in reconstruction order."""
    for track, sector in patch.EVENT_SECTORS.items():
        yield BIN_OUTPUT / f"track{track}-original-program.bin", sector * PAYLOAD_SIZE, 128 * PAYLOAD_SIZE
    for sector in patch.STAGE_MODULES:
        yield BIN_OUTPUT / f"stage-gameplay-sector-{sector}-original-program.bin", sector * PAYLOAD_SIZE, 128 * PAYLOAD_SIZE
    for track, (sector, count) in patch.BOSS_SECTORS.items():
        yield BIN_OUTPUT / f"track{track}-boss-caption-original-region.bin", sector * PAYLOAD_SIZE, count * PAYLOAD_SIZE
    yield BIN_OUTPUT / "title-screen-original-tiles.bin", 2 * PAYLOAD_SIZE, 28 * PAYLOAD_SIZE
    yield BIN_OUTPUT / "title-screen-original-palette.bin", 3074 * PAYLOAD_SIZE, 256 * 2
    # The Japanese text, F0 delays and terminator are nested in Track 23.
    yield BIN_OUTPUT / "track23-ending-credits-original-sjis.bin", patch.EVENT_SECTORS[23] * PAYLOAD_SIZE + 0x523F, 2199


# Export the requested program and asset ranges and record their content hashes.
def write_regions(iso, only=None):
    # The entire ISO has already been authenticated against the Japanese disc.
    known = {
        TRACK23_PROGRAM_OUTPUT: "4c944257c42849072e2e74d54ec20296c7596a9a2c9e2abfa4e48f210c88273c",
        BIN_OUTPUT / "track23-ending-credits-original-sjis.bin": "c1648f5cd548bbfa01c89dd24280011c81b5e4c5e1ae743d1f0541c85e4501e4",
    }
    hashes = {}
    for path, start, size in original_regions():
        if only is not None and path != only:
            continue
        data = iso[start:start + size]
        if len(data) != size:
            raise ValueError(f"Incomplete original region: {path}")
        hashes[path.relative_to(ROOT).as_posix()] = write_verified_export(path, data, known.get(path))
    return hashes


# Save the Japanese data track without the raw sector framing.
def write_track02_iso(iso):
    return write_verified_export(
        TRACK02_ISO_OUTPUT, iso,
        "94cd1a5a7f7bd54daf012ef8dcff3383cc06ef37644648c45ccb706a4ec83c3f",
    )


# Compare decoded pixels so different PNG compression settings remain acceptable.
def write_screen_png(path, screen):
    from PIL import Image

    path.parent.mkdir(parents=True, exist_ok=True)
    if path.exists():
        with Image.open(path) as existing:
            if existing.size != screen.size or existing.convert(screen.mode).tobytes() != screen.tobytes():
                raise FileExistsError(f"Different screen image already exists: {path}")
    else:
        png = BytesIO()
        screen.save(png, format="PNG")
        write_verified_export(path, png.getvalue())
    print(f"Verified original screen PNG: {path}")
    return sha256(path.read_bytes()).hexdigest()


# Reconstruct opening and title maps and render reference screens from disc tiles.
def write_logo_assets(iso):
    from PIL import Image

    riot = riot_bat(iso)
    title = title_bat(iso)
    bat_hashes = {
        "riot-logo-rows-00-31.bat": write_verified_export(
            OPENING_BAT_OUTPUT / "riot-logo-rows-00-31.bat", riot,
            "efa008fe9d2cc039f5f7889dcc2dbeb847b17dc884100b064bf2bcf215c0fb68",
        ),
        "title-screen-original.bat": write_verified_export(
            OPENING_BAT_OUTPUT / "title-screen-original.bat", title,
            "8855042eb78c7f9534a69654222607306b4ca4608092af86be2d64d2721f628c",
        ),
    }
    first = FIRST_TILES
    second = SECOND_TILES
    size = SECOND_SIZE
    later_tiles, consumed = decode(iso[second:second + size], 8192)
    if consumed != size:
        raise ValueError("Unexpected original second credit tile stream length")
    first_tiles = iso[first:first + 8192]
    # Each tuple identifies the original clear, pointer and draw sites plus the row list.
    credit_cards = (
        (0x8981, 0x89A3, 0x89AB, 0x8423, 129, 32, "aa8b4fc61cf4f5dbc226fc406cbc47c0d2aa0d3f7442737f5505d39f9dc78dc8"),
        (0x8B0C, 0x8B2B, 0x8B36, 0x84A4, 65, 32, "9df35c732584673e68adfd9d412e7ad15b2642d82426c76879ae8348d667df11"),
        (0x8D09, 0x8D24, 0x8D2C, 0x84E5, 141, 32, "f6781c5ac47009a6dc13970af378b9e94e9d873af89845971b714641df602339"),
        (0x8F81, 0x8FA9, 0x8FB1, 0x85B7, 93, 0, "7bad0a3215b62c8c6e15410af77aacd33b78cf4d23b0a9007d65c799abebfb7e"),
        (0x9193, 0x91B8, 0x91C0, 0x8614, 101, 32, "97cb4fee03809128a390a35bee01e0b062497cac4bbf3ced8621540370b70154"),
        (0x9395, 0x9398, 0x93A0, 0x8679, 113, 32, "ab41f6cae4f747b6be0973c2c3d46c15b9c441171029a80531425507dbacc63b"),
    )
    png_hashes = {}
    for number, (clear, pointer, draw, source, length, page, expected) in enumerate(credit_cards, 1):
        bat = opening_card_bat(iso, clear, pointer, draw, source, length, page)
        name = f"opening-credits-{number:02d}-original"
        bat_hashes[f"{name}.bat"] = write_verified_export(OPENING_BAT_OUTPUT / f"{name}.bat", bat, expected)
        bat = (OPENING_BAT_OUTPUT / f"{name}.bat").read_bytes()
        # Cards 1 through 3 use the raw page. Cards 4 through 6 use the decoded page.
        tiles = first_tiles if number < 4 else later_tiles
        screen = Image.new("L", (256, 256))
        for index, word in enumerate(unpack("<1024H", bat)):
            if word == 0x00FF:
                continue
            pixels = read_tile(tiles, word - 0x0700)
            if set(pixels) - {0, 15}:
                raise ValueError(f"Unexpected palette indices in opening credits card {number}")
            tile = Image.frombytes("L", (8, 8), bytes(255 if value else 0 for value in pixels))
            screen.paste(tile, ((index % 32) * 8, (index // 32) * 8))
        out = OPENING_GFX_OUTPUT / f"{name}.png"
        png_hashes[out.relative_to(ROOT).as_posix()] = write_screen_png(out, screen)
    # Reconstruct the title from its own pattern bank and per-entry palette numbers.
    tile_start = 2 * PAYLOAD_SIZE
    tiles = iso[tile_start:tile_start + 28 * PAYLOAD_SIZE]
    palette_start = 3074 * PAYLOAD_SIZE
    colors = [
        (((word >> 3) & 7) * 36, ((word >> 6) & 7) * 36, (word & 7) * 36)
        for word in unpack("<256H", iso[palette_start:palette_start + 512])
    ]
    screen = Image.new("RGB", (256, 256))
    tile_images = {}
    title = (OPENING_BAT_OUTPUT / "title-screen-original.bat").read_bytes()
    for index, entry in enumerate(unpack("<1024H", title)):
        if entry not in tile_images:
            tile_index = (entry & 0x0FFF) - 0x100
            if not 0 <= tile_index < len(tiles) // 32:
                raise ValueError("Original title BAT references a tile outside the extracted bank")
            palette = (entry >> 12) * 16
            tile = Image.new("RGB", (8, 8))
            tile.putdata([colors[palette + pixel] for pixel in read_tile(tiles, tile_index)])
            tile_images[entry] = tile
        screen.paste(tile_images[entry], ((index % 32) * 8, (index // 32) * 8))
    png_hashes[TITLE_SCREEN_OUTPUT.relative_to(ROOT).as_posix()] = write_screen_png(TITLE_SCREEN_OUTPUT, screen)
    return bat_hashes, png_hashes


# Forward the selected disc and extraction directory to the resource exporter.
def extract(original, output):
    extract_resources(original, output)


# Separate reusable exports from the framing and manifest needed for reconstruction.
def extract_resources(original, output):
    if output.exists():
        raise FileExistsError(output)
    output.parent.mkdir(parents=True, exist_ok=True)
    raw = patch.extract_track02(original)
    iso = payload(raw)
    framing = b"".join(raw[i:i+16] + raw[i+2064:i+2352] for i in range(0,len(raw),2352))
    asset_hashes = {}

    with TemporaryDirectory(prefix="original-", dir=output.parent) as temporary:
        stage = Path(temporary) / "original-extracts"
        stage.mkdir()

        # Record a staged asset's digest under its path relative to the extraction root.
        def write(path, data, expected=None):
            digest = sha256(data).hexdigest()
            if expected is not None and digest != expected:
                raise ValueError(f"Original data differs from verified metadata: {path}")
            destination = stage / path
            destination.parent.mkdir(parents=True, exist_ok=True)
            destination.write_bytes(data)
            asset_hashes[path] = digest

        write("track02-sector-framing.bin", framing)
        track02_iso_hash = write_track02_iso(iso)
        # Read back the persistent ISO before deriving the remaining assets.
        iso = TRACK02_ISO_OUTPUT.read_bytes()
        if sha256(iso).hexdigest() != track02_iso_hash:
            raise ValueError("Extracted Track 02 ISO failed readback")
        # Reproduce the original tile bytes used by the opening builder, without
        # treating those bytes as a full emulator VRAM snapshot.
        write("resources/opening-staff-roll/first-card-patterns.bin", iso[0x8D000:0x8D000 + 8192])
        second, consumed = decode(iso[0x4B9844:0x4B9844 + 2224], 8192)
        if consumed != 2224:
            raise ValueError("Unexpected opening graphics stream length")
        write("resources/opening-staff-roll/second-card-patterns.bin", second)
        bat_hashes = write_scene_bats(iso, BAT_OUTPUT)
        track23_tiles_hash = write_track23_tiles(iso, decode)
        region_hashes = write_regions(iso)
        logo_bat_hashes, png_hashes = write_logo_assets(iso)
        (stage / "extraction.json").write_text(json.dumps({
            "track02_raw_sha256": sha256(raw).hexdigest(),
            "source_data_track_sectors": [patch.DATA_START, patch.DATA_END],
            "assets_sha256": asset_hashes,
            "scene_bat_directory": BAT_OUTPUT.relative_to(ROOT).as_posix(),
            "scene_bat_sha256": bat_hashes,
            "logo_bat_sha256": logo_bat_hashes,
            "logo_bat_directory": OPENING_BAT_OUTPUT.relative_to(ROOT).as_posix(),
            "exported_png_sha256": png_hashes,
            "exported_iso_sha256": {
                TRACK02_ISO_OUTPUT.relative_to(ROOT).as_posix(): track02_iso_hash,
            },
            "exported_bin_sha256": {
                TRACK23_TILES_OUTPUT.relative_to(ROOT).as_posix(): track23_tiles_hash,
                **region_hashes,
            },
        }, indent=2) + "\n", encoding="utf-8")
        stage.rename(output)
    print(f"Generated {len(asset_hashes)} original resources: {output}")


def load_track(output):
    """Construct the patch input exclusively from the extracted track and its framing."""
    manifest = json.loads((output / "extraction.json").read_bytes())

    # Verify each file against the extraction manifest before using its contents.
    def read(path, expected):
        data = path.read_bytes()
        if sha256(data).hexdigest() != expected:
            raise ValueError(f"Extracted file changed: {path}")
        return data

    # Look up persistent exports by project-relative path in the appropriate hash table.
    def exported(path, key):
        return read(path, manifest[key][path.relative_to(ROOT).as_posix()])

    if manifest["track02_raw_sha256"] != patch.ORIGINAL_TRACK_SHA256:
        raise ValueError("Unexpected Track 02 in extraction manifest")
    iso = bytearray(exported(TRACK02_ISO_OUTPUT, "exported_iso_sha256"))
    # Restore regions in declaration order so nested Track 23 data is applied last.
    for path, start, size in original_regions():
        region = exported(path, "exported_bin_sha256")
        memoryview(iso)[start:start + size] = region
    tiles = exported(TRACK23_TILES_OUTPUT, "exported_bin_sha256")
    if decode(iso[0x391000:0x391000+4954], 8192) != (tiles, 4954):
        raise ValueError("Track 23 tiles do not match the exported program")
    for name, digest in manifest["scene_bat_sha256"].items():
        read(BAT_OUTPUT / name, digest)
    for name, digest in manifest["logo_bat_sha256"].items():
        if name != "title-screen-original.bat":
            read(OPENING_BAT_OUTPUT / name, digest)
    first = "resources/opening-staff-roll/first-card-patterns.bin"
    iso[FIRST_TILES:FIRST_TILES+TILE_PAGE_SIZE] = read(output / first, manifest["assets_sha256"][first])
    second = "resources/opening-staff-roll/second-card-patterns.bin"
    later = read(output / second, manifest["assets_sha256"][second])
    if decode(iso[SECOND_TILES:SECOND_TILES+SECOND_SIZE], TILE_PAGE_SIZE) != (later, SECOND_SIZE):
        raise ValueError("Opening tiles do not match the exported data track")
    title = "title-screen-original.bat"
    iso[TITLE_BAT_OFFSET+2:TITLE_BAT_OFFSET+2050] = read(
        OPENING_BAT_OUTPUT / title, manifest["logo_bat_sha256"][title])
    # Interleave each payload with its original 16-byte header and 288-byte trailer.
    key = "track02-sector-framing.bin"
    framing = read(output / key, manifest["assets_sha256"][key])
    track = bytearray()
    for sector in range(patch.DATA_END - patch.DATA_START):
        i, j = sector*304, sector*PAYLOAD_SIZE
        track.extend(framing[i:i+16])
        track.extend(iso[j:j+PAYLOAD_SIZE])
        track.extend(framing[i+16:i+304])
    if sha256(track).hexdigest() != manifest["track02_raw_sha256"]:
        raise ValueError("Extracted input does not reproduce the original data track")
    return bytes(track)


# Select a targeted export or run the full extraction from a CUE or CCD.
def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--original", type=Path, help="원본 경로 (생략하면 img 아래에서 자동 검색)")
    parser.add_argument("--output", type=Path, help="Keep intermediate files in a new directory")
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--bat-output", type=Path, nargs="?", const=BAT_OUTPUT,
                      help="Extract only scene BATs (default directory: export/BAT)")
    mode.add_argument("--track23-tiles-only", action="store_true",
                      help="Extract only the first wide Track 23 tiles to export/BIN")
    mode.add_argument("--track23-program-only", action="store_true",
                      help="Extract only the original Track 23 program to export/BIN")
    mode.add_argument("--track02-iso-only", action="store_true",
                      help="Extract only the Japanese Track 02 data ISO to export")
    mode.add_argument("--logos-only", action="store_true",
                      help="Extract the original opening cards and title BATs and screen PNGs")
    args = parser.parse_args()
    if args.original is None:
        try:
            args.original = patch.find_original()
        except ValueError as exc:
            parser.error(str(exc))
    if args.bat_output is not None:
        extract_scene_bats(args.original, args.bat_output)
    elif args.track23_tiles_only:
        write_track23_tiles(extract_data_track(args.original), decode)
    elif args.track23_program_only:
        write_regions(extract_data_track(args.original), only=TRACK23_PROGRAM_OUTPUT)
    elif args.track02_iso_only:
        write_track02_iso(extract_data_track(args.original))
    elif args.logos_only:
        write_logo_assets(extract_data_track(args.original))
    elif args.output is not None:
        extract(args.original, args.output)
    else:
        patch.WORK.mkdir(parents=True, exist_ok=True)
        with TemporaryDirectory(dir=patch.WORK, prefix="extract-") as folder:
            extract(args.original, Path(folder) / "original-extracts")


if __name__ == "__main__":
    main()


