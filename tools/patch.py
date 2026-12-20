"""Extract, patch and reassemble Valis v1.0.2 from the Japanese source disc."""
import struct
import json
from configparser import ConfigParser, Error as ConfigError
from hashlib import file_digest, sha256
import subprocess
from pathlib import Path
import re
from shutil import copyfileobj
from tempfile import TemporaryDirectory
import sys
from contextlib import contextmanager
import os

ROOT = Path(__file__).resolve().parents[1]
NAME = "Valis-Korean-v1.0.2"
WORK = ROOT / "temp"
OUTPUT = ROOT / "outputs"
SOURCE = ROOT / "Import" / "asm"
TOOLS = ROOT / "tools"
IMAGE_DIR = ROOT / "img"
ORIGINAL_SHA256 = "90f4d6d4b654702de0782f1c2b307a809d1a09f67c05bd6002a1bc6ed2884d36"
ORIGINAL_TRACK_SHA256 = "dd1b969cb95997630d7aecd9fd5e576b956cf00c072af4a9b0dd1635a0723fc5"
# Includes the assembled combat modules as well as the editable assets.
RELEASE_INPUT_SHA256 = "77ec2c36da4b1bb6a4fb1aa9cb9be189a01edb195bf0ba85878be71724ceb5e4"
TRACK_SHA256 = "d4d87942569afe7ec834ae17aaa97b16414f23109d59bdcb6ef54ef4a70f1609"
LAYOUT_SHA256 = "baa44c39dfa4ff161b4c21027358673cce552b75a99eaf9ef17035448bb0fade"
RELEASE_SHA256 = "be5578abecaa1ab24dfe1c223d721e7904d04a79520a41699fe92da4f12b4377"
# Sorted section names in the v1.0.2 assembly. Update deliberately when changing the layout.
SECTION_NAMES_SHA256 = "67c51acb7b8fca0b61a7325f4a52e29d7d3049b825f62af523a21185aac7ed63"
RAW_SIZE = 2352
SIZE = 547199856
DATA_START, DATA_END = 3590, 16544
# M100..M107 in combat.inc order, relative to Track 02 INDEX 01.
STAGE_MODULES = (11522, 11650, 11778, 11906, 3714, 3970, 4482, 4226)
BOSS_SECTORS = {10: (12948, 2), 11: (12950, 3), 12: (12939, 3),
                13: (12942, 2), 14: (12944, 1), 15: (12946, 2)}
EVENT_SECTORS = {18: 2306, 19: 2562, 20: 3202, 21: 2690, 22: 2434,
                 23: 1794, 24: 1922, 25: 2050, 26: 2818, 27: 2178}
PAYLOAD_START, PAYLOAD_END = 16, 2064
CHUNK_SIZE = RAW_SIZE * 1024


# Reject a truncated or mismatched full-disc image before publication.
def check_image(path, expected):
    if path.stat().st_size != SIZE:
        raise ValueError(f"Unexpected image size: {path}")
    with path.open("rb") as stream:
        if file_digest(stream, "sha256").hexdigest() != expected:
            raise ValueError(f"Image SHA-256 mismatch: {path}")


# Check the generated media name and track sequence, then return the layout lines.
def cue_layout(path):
    lines = path.read_text(encoding="utf-8-sig").splitlines()
    media = re.fullmatch(r'FILE "([^"/\\]+)" BINARY', lines[0])
    if media is None or Path(media[1]).stem != path.stem:
        raise ValueError(f"Unexpected CUE media: {path}")
    tracks = [line.strip().split()[1] for line in lines[1:] if line.lstrip().startswith("TRACK ")]
    if tracks != [f"{i:02d}" for i in range(1, 30)]:
        raise ValueError(f"Unexpected CUE tracks: {path}")
    return lines[1:]


# Format an absolute sector number as a CUE index at 75 sectors per second.
def index_line(index, sector):
    return f"    INDEX {index:02d} {sector//4500:02d}:{sector//75%60:02d}:{sector%75:02d}"


# Normalize single-file and split CUE sheets to a single disc timeline.
def read_cue(path):
    media, layout = [], []
    base = total = 0
    for raw in path.read_text(encoding="utf-8-sig").splitlines():
        line = raw.strip()
        if not line or line.startswith(("CATALOG ", "REM ", "ISRC ")):
            continue
        if match := re.fullmatch(r'FILE "([^":/\\]+)" BINARY', line):
            name = path.parent / match[1]
            count, remainder = divmod(name.stat().st_size, RAW_SIZE)
            if remainder or not count or name in media:
                raise ValueError(f"Invalid CUE media: {name}")
            # Carry preceding file lengths into every file-relative INDEX time.
            media.append(name)
            base, total = total, total + count
        elif media and (match := re.fullmatch(r"TRACK (\d{2}) (AUDIO|MODE1/2352)", line)):
            layout.append(f"  TRACK {match[1]} {match[2]}")
        elif media and (match := re.fullmatch(r"INDEX (0[01]) (\d+):([0-5]\d):([0-7]\d)", line)):
            sector = base + int(match[2])*4500 + int(match[3])*75 + int(match[4])
            if int(match[4]) >= 75 or sector >= total:
                raise ValueError(f"Index outside CUE media: {line}")
            layout.append(index_line(int(match[1]), sector))
        else:
            raise ValueError(f"Unsupported CUE line: {line}")
    return media, layout


# Recover track starts and pregaps from a single-session CloneCD image.
def read_ccd(path):
    ccd = ConfigParser()
    with path.open(encoding="utf-8-sig") as stream:
        ccd.read_file(stream)
    if ccd.getint("Disc", "Sessions") != 1 or ccd.getint("Disc", "DataTracksScrambled") != 0:
        raise ValueError("Expected one unscrambled CloneCD session")
    entries = {int(section["Point"], 0): section for section in ccd.values() if "Point" in section}
    image = path.with_suffix(".img")
    sectors = image.stat().st_size // RAW_SIZE
    sub = path.with_suffix(".sub").read_bytes()
    if len(sub) != sectors*96 or entries[0xA2].getint("PLBA") != sectors:
        raise ValueError("CCD, IMG and SUB lengths disagree")
    layout = []
    for track in range(1, 30):
        entry = entries[track]
        start = entry.getint("PLBA")
        track_bcd = (track//10 << 4) | track%10
        control = int(entry["Control"], 0)
        if not 0 <= start < sectors:
            raise ValueError(f"CCD track {track:02d} starts outside IMG")

        # Check the Q subchannel's position record for this track and index.
        def matches_index(sector, index):
            offset = sector*96 + 12
            # The control nibble can change inside the pregap.
            return sub[offset] & 15 == 1 and sub[offset+1:offset+3] == bytes([track_bcd, index])

        if not matches_index(start, 1):
            raise ValueError(f"CCD and SUB disagree on Track {track:02d} INDEX 01")
        mode = "MODE1/2352" if control & 4 else "AUDIO"
        layout.append(f"  TRACK {track:02d} {mode}")
        # Walk back through INDEX 00, allowing catalog and recording codes within the gap.
        gap = start
        if start > 0 and matches_index(start - 1, 0):
            gap -= 1
            while gap > 0:
                previous = gap - 1
                adr = sub[previous*96 + 12] & 15
                if adr not in (2, 3) and not matches_index(previous, 0):
                    break
                gap = previous
        if gap != start:
            layout.append(index_line(0, gap))
        layout.append(index_line(1, start))
    return [image], layout


# Resolve the descriptor and require the release disc geometry before reading data.
def original_disc(original):
    original = original.resolve()
    kind = original.suffix.lower()
    if kind == ".ccd":
        media, layout = read_ccd(original)
    elif kind == ".cue":
        media, layout = read_cue(original)
    elif kind in (".img", ".bin"):
        cue = original.with_suffix(".cue")
        if cue.is_file():
            media, layout = read_cue(cue)
        else:
            media, layout = read_ccd(original.with_suffix(".ccd"))
        if media != [original]:
            raise ValueError("Use the CUE or CCD path for this disc")
    else:
        raise ValueError("Expected an IMG, BIN, CUE or CCD")
    # Check layout independently of audio contents. Track 02 is authenticated separately.
    sizes = [path.stat().st_size for path in media]
    if sum(sizes) != SIZE or any(size % RAW_SIZE for size in sizes):
        raise ValueError("Unexpected disc size or incomplete sectors")
    if sha256("\n".join(layout).encode("ascii")).hexdigest() != LAYOUT_SHA256:
        raise ValueError("Input track and index layout differs from the verified disc")
    return list(zip(media, sizes, strict=True)), layout


def mode1_checks(sector):
    """Recompute Mode 1 EDC, reserved bytes and P/Q parity."""
    checksum = 0
    for byte in sector[:2064]:
        checksum ^= byte
        for _ in range(8):
            checksum = (checksum >> 1) ^ (0xD8018001 if checksum & 1 else 0)
    struct.pack_into("<I", sector, 2064, checksum)
    sector[2068:2076] = bytes(8)

    # Multiply a byte by two in the field used for CD error correction.
    def double(byte):
        return (byte << 1) ^ (0x11D if byte & 0x80 else 0)

    inverse = {byte ^ double(byte): byte for byte in range(256)}

    # Traverse the interleaved codewords and emit both parity bytes for each.
    def parity(major_count, minor_count, major_step, minor_step, end):
        source = sector[12:end]
        result = bytearray(major_count * 2)
        for major in range(major_count):
            index = (major >> 1) * major_step + (major & 1)
            first = second = 0
            for _ in range(minor_count):
                value = source[index]
                index = (index + minor_step) % (major_count * minor_count)
                first = double(first ^ value)
                second ^= value
            first = inverse[double(first) ^ second]
            result[major] = first
            result[major + major_count] = first ^ second
        return result

    # Compute P first because Q also covers the newly written P bytes.
    sector[2076:2248] = parity(86, 24, 2, 86, 2076)
    sector[2248:2352] = parity(52, 43, 86, 88, 2248)


def make_delta(media, image, expected):
    """Encode against the entire raw disc, then reconstruct and verify the BIN."""
    work = image.parent
    source = media[0][0]
    # Recreate the original byte stream in CUE order for the xdelta source.
    if len(media) > 1:
        source = work / "original.bin"
        with source.open("xb") as merged:
            for path, _ in media:
                with path.open("rb") as part:
                    copyfileobj(part, merged, CHUNK_SIZE)
    exe = TOOLS / "xdelta" / ("xdelta3-x64.exe" if sys.maxsize > 2**32 else "xdelta3.exe")
    delta = image.with_suffix(".xdelta")
    decoded = work / "decoded.bin"
    subprocess.run([exe, "-e", "-D", "-S", "none", "-A", "-s", source, image, delta], check=True)
    subprocess.run([exe, "-d", "-D", "-s", source, delta, decoded], check=True)
    check_image(decoded, expected)
    print("Verified XDELTA round trip")


@contextmanager
def publication_lock(output):
    # Keep the lock file in place so concurrent processes always lock the same file.
    with (output / ".valis-publish.lock").open("a+b") as lock:
        lock.seek(0)
        if os.name == "nt":
            import msvcrt
            msvcrt.locking(lock.fileno(), msvcrt.LK_NBLCK, 1)
        else:
            import fcntl
            fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        try:
            yield
        finally:
            lock.seek(0)
            if os.name == "nt":
                msvcrt.locking(lock.fileno(), msvcrt.LK_UNLCK, 1)
            else:
                fcntl.flock(lock, fcntl.LOCK_UN)


def recover_publication(output, pending, names):
    """Restore the previous set after an interrupted replacement."""
    if not pending.exists():
        return
    if pending.is_symlink() or not pending.is_dir():
        raise ValueError(f"Unexpected publication directory: {pending}")
    allowed = set(names) | {"old-" + n for n in names} | {"journal", "journal.tmp", "committed"}
    if any(p.name not in allowed or p.is_symlink() or not p.is_file() for p in pending.iterdir()):
        raise ValueError(f"Unexpected publication files: {pending}")
    journal = pending / "journal"
    if journal.exists() and not (pending / "committed").exists():
        previous = json.loads(journal.read_text(encoding="utf-8"))
        if set(previous) != set(names) or any(type(v) is not bool for v in previous.values()):
            raise ValueError("Invalid publication journal")
        for name in names:
            backup, dest = pending / ("old-" + name), output / name
            if backup.exists():
                backup.replace(dest)
            elif not previous[name] and not (pending / name).exists():
                dest.unlink(missing_ok=True)
    # Once recovery or commit is complete, cleanup must not trigger another rollback.
    journal.unlink(missing_ok=True)
    for path in pending.iterdir():
        path.unlink()
    pending.rmdir()


def publish_release(stage, output, expected):
    """Copy with destination permissions, then replace the set with recovery."""
    output.mkdir(parents=True, exist_ok=True)
    names = [NAME + suffix for suffix in (".bin", ".xdelta", ".cue")]
    pending = output / ".valis-publish"
    with publication_lock(output):
        recover_publication(output, pending, names)
        pending.mkdir()
        try:
            for name in names:
                with (stage / name).open("rb") as source, (pending / name).open("xb") as target:
                    copyfileobj(source, target, CHUNK_SIZE)
                if name.endswith(".bin"):
                    check_image(pending / name, expected)
                elif (pending / name).read_bytes() != (stage / name).read_bytes():
                    raise ValueError(f"Publication copy differs: {name}")
            previous = {}
            for name in names:
                dest = output / name
                if dest.is_symlink() or (dest.exists() and not dest.is_file()):
                    raise FileExistsError(dest)
                previous[name] = dest.exists()
            (pending / "journal.tmp").write_text(json.dumps(previous), encoding="utf-8")
            (pending / "journal.tmp").replace(pending / "journal")
            for name in names:
                if previous[name]:
                    (output / name).rename(pending / ("old-" + name))
            for name in names:
                (pending / name).rename(output / name)
            (pending / "committed").touch()
        finally:
            recover_publication(output, pending, names)


def find_original(directory=IMAGE_DIR):
    """Select one valid disc by its ordered media files, not its filename."""
    matches = {}
    failures = []
    # CUE and CCD carry the index data required for IMG and BIN inputs.
    for path in sorted(directory.rglob("*")):
        if path.suffix.lower() not in (".cue", ".ccd") or not path.is_file():
            continue
        try:
            media, _ = original_disc(path)
            # Count descriptors that resolve to the same ordered files only once.
            key = tuple(part.resolve() for part, _ in media)
            if key in matches:
                continue
            _read_track02(media)
        except (OSError, ValueError, ConfigError, KeyError, IndexError, TypeError) as exc:
            failures.append(f"{path}: {exc}")
            continue
        matches[key] = path
    if not matches:
        details = "".join(f"\n  {reason}" for reason in failures)
        raise ValueError(f"{directory}에서 유효한 원본을 찾지 못했습니다. CUE 또는 CCD와 연결된 파일을 확인하세요.{details}")
    if len(matches) > 1:
        choices = "".join(f"\n  {path}" for path in matches.values())
        raise ValueError(f"원본이 여러 개입니다. --original 옵션으로 하나를 지정하세요.{choices}")
    selected = next(iter(matches.values()))
    print(f"Original disc: {selected}")
    return selected


# Return the authenticated raw data track for the supplied disc descriptor.
def extract_track02(original):
    media, _ = original_disc(original)
    return _read_track02(media)


# Locate Track 02 across file boundaries and require it to fit in one file.
def _read_track02(media):
    size = (DATA_END - DATA_START) * RAW_SIZE
    offset = DATA_START * RAW_SIZE
    for path, length in media:
        if offset < length:
            if offset + size > length:
                raise ValueError("Track 02 must be contained in one media file")
            with path.open("rb") as stream:
                stream.seek(offset)
                track = stream.read(size)
            break
        offset -= length
    if len(track) != size:
        raise EOFError("The original Track 02 ended early")
    # Verify sector framing before accepting the hash of the complete raw track.
    for offset in range(0, size, RAW_SIZE):
        if track[offset:offset + 12] != b"\0" + b"\xff" * 10 + b"\0" or track[offset + 15] != 1:
            raise ValueError(f"Invalid Mode 1 sector {DATA_START + offset // RAW_SIZE}")
    if sha256(track).hexdigest() != ORIGINAL_TRACK_SHA256:
        raise ValueError("Original Track 02 SHA-256 mismatch")
    return track


def assemble_sections(source):
    """Use the linker's section table so gaps always retain the Japanese bytes."""
    # A missing section otherwise silently leaves the original Japanese bytes in place.
    section_pattern = r'(?im)^\s*\.section\s+"(M\d+_[0-9A-F]{6}_[0-9A-F]{4})"'
    declared = [name for path in source.glob("*.inc")
                for name in re.findall(section_pattern, path.read_text(encoding="utf-8-sig"))]
    if sha256("\n".join(sorted(declared)).encode()).hexdigest() != SECTION_NAMES_SHA256:
        raise ValueError("ASM section inventory differs from the verified layout")
    modules = {0: 0, **EVENT_SECTORS, **{100+i: s for i, s in enumerate(STAGE_MODULES)},
               **{n: s for n, (s, _) in BOSS_SECTORS.items()}}
    # Enable the Track 25 vertical position writer only when the layout requires it.
    positions = json.loads((source / "subtitle-positions.json").read_text(encoding="utf-8"))
    profile = positions.get("tracks", {}).get("25", {})
    defaults = {**positions.get("default", {}), **profile.get("default", {})}
    overrides = [item["position"] for item in profile.get("timeline", [])]
    for cue in profile.get("cues", {}).values():
        overrides.extend([cue, *cue.get("lines", [])])
    custom_y = (defaults.get("y", 200) != 200 or defaults.get("line_step", 16) != 16
                or any("y" in item or "line_step" in item for item in overrides))
    defines = ["-D", "T25_CUSTOM_Y=1"] if custom_y else []
    WORK.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=WORK, prefix="wla-") as folder:
        work = Path(folder)
        (work / "link").write_text("[objects]\nvalis.o\n", encoding="ascii")
        subprocess.run([TOOLS / "wla_dx_v10.7" / "wla-huc6280.exe", *defines, "-I", source, "-o", "valis.o",
                        source / "valis.asm"], cwd=work, check=True)
        subprocess.run([TOOLS / "wla_dx_v10.7" / "wlalink.exe", "-S", "link", "valis.bin"], cwd=work, check=True)
        data = (work / "valis.bin").read_bytes()
        symbols = (work / "valis.sym").read_text(encoding="utf-8")
    # Decode module, payload offset and byte count from each linked section name.
    result = []
    linked = []
    for row in symbols.split("[sections]", 1)[1].splitlines():
        if row.startswith("["):
            break
        if not row.strip():
            continue
        start, _, org, size, name = row.split()
        match = re.fullmatch(r"M(\d+)_([0-9A-F]{6})_([0-9A-F]{4})", name)
        if not match:
            raise ValueError(f"Unknown patch section {name}")
        module, offset, length = match.groups()
        linked.append(name)
        n, rel, length = int(module), int(offset, 16), int(length, 16)
        pos = int(start, 16)
        capacity = BOSS_SECTORS.get(n, (0, 128 if n else DATA_END-DATA_START))[1]*2048
        if (n not in modules or not length or int(size, 16) != length or rel+length > capacity
                or int(org, 16) != rel % 8192 or pos+length > len(data)):
            raise ValueError(f"Section size or location mismatch: {row}")
        result.append((modules[n]*2048 + rel, data[pos:pos+length]))
    if sorted(linked) != sorted(declared):
        raise ValueError("Linked ASM sections differ from the verified layout")
    return sorted(result)


def assemble_template(track, source=SOURCE):
    """Internal WLA layout. Asset slots must be populated before publication."""
    patched = bytearray(track)
    changed = set()
    previous_end = 0
    # Check payload ranges before splitting sections across raw sector boundaries.
    for pos, block in assemble_sections(source):
        if pos < previous_end or pos + len(block) > len(track)//RAW_SIZE*2048:
            raise ValueError(f"Invalid or overlapping patch at {pos:#x}")
        previous_end = pos + len(block)
        while block:
            sector, offset = divmod(pos, 2048)
            chunk = block[:2048-offset]
            start = sector*RAW_SIZE + PAYLOAD_START + offset
            patched[start:start+len(chunk)] = chunk
            changed.add(sector)
            pos += len(chunk)
            block = block[len(chunk):]
    # Recompute parity once per touched sector, even when sections share it.
    for index in sorted(changed):
        start = index*RAW_SIZE
        sector = patched[start:start+RAW_SIZE]
        if sector[15] != 1:
            raise ValueError(f"Invalid Mode 1 sector {index}")
        mode1_checks(sector)
        patched[start:start+RAW_SIZE] = sector
    return patched


# Populate the linked template using the supplied editor or the default asset set.
def patch_track02(track, source=SOURCE, edit=None):
    patched = assemble_template(track, source)
    if edit is None:
        from build import apply_sources, sources
        with TemporaryDirectory(dir=WORK) as folder:
            apply_sources(track, patched, sources("build"), Path(folder))
    else:
        edit(track, patched)
    return patched


# Stream the original media in order, substituting only the verified Track 02 span.
def assemble_disc(media, track, output):
    if len(track) != (DATA_END - DATA_START) * RAW_SIZE:
        raise ValueError("Unexpected patched Track 02 size")
    start, end = DATA_START * RAW_SIZE, DATA_END * RAW_SIZE
    disc_offset = 0
    digest = sha256()
    original_digest = sha256()
    with output.open("xb") as target:
        for path, length in media:
            with path.open("rb") as source:
                remaining = length
                while remaining:
                    # Recheck the source bytes in case the disc changed after extraction.
                    if disc_offset == start:
                        if len(track) > remaining:
                            raise ValueError("Track 02 must be contained in one media file")
                        original_track = source.read(len(track))
                        if sha256(original_track).hexdigest() != ORIGINAL_TRACK_SHA256:
                            raise ValueError("Original Track 02 changed during assembly")
                        original_digest.update(original_track)
                        del original_track
                        block = track
                        disc_offset = end
                    else:
                        count = min(remaining, CHUNK_SIZE)
                        if disc_offset < start:
                            count = min(count, start - disc_offset)
                        block = source.read(count)
                        if len(block) != count:
                            raise EOFError(f"Original media ended early: {path}")
                        original_digest.update(block)
                        disc_offset += count
                    target.write(block)
                    digest.update(block)
                    remaining -= len(block)
    result = digest.hexdigest()
    # A different audio dump can share Track 02 but have a different full-disc digest.
    if original_digest.hexdigest() == ORIGINAL_SHA256 and sha256(track).hexdigest() == TRACK_SHA256:
        if result != RELEASE_SHA256:
            raise ValueError(f"v1.0.2 BIN SHA-256 mismatch: {result}")
        print("Verified v1.0.2 BIN SHA-256")
    return result


# Stage the integrated image, cue sheet and verified delta before replacing outputs.
def build(original, native_track, output=None, edit=None):
    output = OUTPUT if output is None else output.resolve()
    media, layout = original_disc(original)
    if output != OUTPUT and output.exists():
        raise FileExistsError(f"{output} already exists. Select a new directory with --output.")
    # Protect source descriptors and media even when an output path resolves through a link.
    inputs = {original.resolve(), *(path.resolve() for path, _ in media)}
    if original.suffix.lower() in (".img", ".bin"):
        inputs.add(original.with_suffix(".cue").resolve())
    if any((output / (NAME + ext)).resolve() in inputs for ext in (".bin", ".cue", ".xdelta")):
        raise ValueError("Output would replace an original disc file")
    output.parent.mkdir(parents=True, exist_ok=True)
    patched_track = patch_track02(native_track, edit=edit)
    with TemporaryDirectory(prefix="build-", dir=WORK) as temporary:
        stage = Path(temporary)
        image = stage / f"{NAME}.bin"
        expected = assemble_disc(media, patched_track, image)
        check_image(image, expected)
        cue = stage / f"{NAME}.cue"
        cue.write_text("\n".join([f'FILE "{image.name}" BINARY', *layout]) + "\n", encoding="ascii")
        if cue_layout(cue) != layout:
            raise ValueError("Generated CUE failed validation")
        make_delta(media, image, expected)
        publish_release(stage, output, expected)
    print(f"Verified {output / f'{NAME}.cue'}")
    print(f"BIN SHA-256: {expected}")


