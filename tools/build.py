"""Build a fresh Valis disc, including supported source edits."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
from tempfile import TemporaryDirectory

import patch as disc
import extract
import caption_font
from patch import mode1_checks


# Make an editable copy of the user data without raw sector headers or parity.
def payload(raw):
    return bytearray(extract.payload(raw))


# Validate the release inventory, then collect the inputs for the requested stage.
def sources(stage):
    baseline = json.loads((disc.ROOT / "Import/json/release-sources.json").read_bytes())
    expected_names = {f"Track {n}.srt" for n in (*range(10, 16), *range(18, 28))}
    expected_names.update(f"{i:02d}-credits.png" for i in range(1, 7))
    expected_names.update(("00-riot-logo.png", "title-logo-ko-subtitle-refined.png"))
    if set(baseline) != expected_names:
        raise ValueError("Incorrect v1.0.2 source inventory")
    # Keep the baseline beside each file so encoders can detect edits independently.
    changes = {}
    for name, expected in baseline.items():
        kind = "graphics" if name.endswith(".png") else "subtitles"
        if stage != "build" and stage != kind:
            continue
        folder = "GFX" if kind == "graphics" else "strings/srt"
        data = (disc.ROOT / "Import" / folder / name).read_bytes()
        changes[name] = (expected, data)
    if stage != "subtitles":
        from graphics import CREDITS
        # The credits CSV drives both the opening title and the ending roll.
        changes[CREDITS.name] = (None, CREDITS.read_bytes())
    return changes


def release_input_digest(template, changes):
    """Hash the assembled Track 02 template and editable assets, excluding source comments."""
    from caption_font import FONT_HEX, POSITIONS
    # Sort by name so manifest ordering cannot change the reference digest.
    digest = sha256(template)
    for name in sorted(changes):
        digest.update(sha256(changes[name][1]).digest())
    for path in (FONT_HEX, POSITIONS):
        digest.update(sha256(path.read_bytes()).digest())
    return digest.hexdigest()


# Apply asset edits to the assembled track and repair only the sectors they change.
def apply_sources(native, track, changes, work):
    import graphics
    import subtitles
    # Compare the template before asset generation to distinguish custom builds.
    reference = release_input_digest(track, changes) == disc.RELEASE_INPUT_SHA256
    # Keep the original payload available for title tiles and Track 23 CG reconstruction.
    original = payload(native)
    current = payload(track)
    before = bytes(current)
    edited_images = {name: pair for name, pair in changes.items()
                     if name.endswith(".png") and sha256(pair[1]).hexdigest() != pair[0]}
    if any(name.endswith(".png") for name in changes):
        graphics.insert(original, current, edited_images, work, changes)
    if graphics.CREDITS.name in changes:
        graphics.ending_credits(current, changes[graphics.CREDITS.name][1])
    subtitles.insert(current, changes, original)
    if len(current) != len(before):
        raise ValueError("Track 02 size changed")
    # Payload offsets advance by 2048 bytes, while raw sectors advance by 2352.
    count = 0
    for offset in range(0, len(current), 2048):
        block = current[offset:offset+2048]
        if block == before[offset:offset+2048]:
            continue
        start = offset // 2048 * 2352
        sector = track[start:start+2352]
        if sector[15] != 1:
            raise ValueError("Expected Mode 1 data")
        sector[16:2064] = block
        mode1_checks(sector)
        track[start:start+2352] = sector
        count += 1
    # Enforce the release hash only for the exact release inputs.
    if reference:
        actual = sha256(track).hexdigest()
        if actual != disc.TRACK_SHA256:
            raise ValueError(f"v1.0.2 Track 02 SHA-256 mismatch: {actual}")
        print("Verified v1.0.2 Track 02 SHA-256")
    else:
        print("Assembled template or assets differ from v1.0.2, skipping reference hash check")
    print(f"Generated assets in {count} data sectors")
    return count


# Run a complete build or exercise one encoder against a fresh assembly in memory.
def main(stage="build"):
    descriptions = {
        "build": "원본에 패치와 SRT·PNG를 적용해 BIN·CUE·XDELTA를 만듭니다.",
        "graphics": "오프닝과 타이틀 PNG 8개를 인코딩하고 메모리에서 삽입을 검사합니다.",
        "subtitles": "한글 SRT 16개를 인코딩하고 메모리에서 삽입을 검사합니다.",
    }
    parser = argparse.ArgumentParser(description=descriptions[stage])
    parser.add_argument("--original", type=Path, help="원본 경로 (생략하면 img 아래에서 자동 검색)")
    parser.add_argument("--bios", type=Path,
                        help="HEX에 없는 추가 문자용 System Card 3.0 파일 (선택)")
    if stage == "build":
        parser.add_argument("--output", type=Path, help="BIN/CUE/XDELTA directory (default: outputs)")
    args = parser.parse_args()
    if args.original is None:
        try:
            args.original = disc.find_original()
        except ValueError as exc:
            parser.error(str(exc))
    caption_font.SYSTEM_CARD_PATH = args.bios
    try:
        if args.bios is not None:
            caption_font.system_card()
    except (OSError, ValueError) as exc:
        parser.error(str(exc))
    changes = sources(stage)
    print(f"Checking {len(changes)} source files")
    disc.WORK.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=disc.WORK) as temp:
        # Bind this stage's inputs and temporary workspace to the disc builder's callback.
        def apply(native, track):
            return apply_sources(native, track, changes, Path(temp))

        if stage == "build":
            output = (args.output or disc.OUTPUT).resolve()
            if output != disc.OUTPUT and output.exists():
                raise FileExistsError(f"{output} already exists. Select a new directory with --output.")
        # Reopen the extracted files so both checks and builds use the same source bytes.
        resources = Path(temp) / "original-extracts"
        extract.extract(args.original, resources)
        native = extract.load_track(resources)
        if stage == "build":
            disc.build(args.original, native, output, apply)
        else:
            track = disc.assemble_template(native)
            apply(native, track)
            print(f"{stage} check passed")


if __name__ == "__main__":
    main()
