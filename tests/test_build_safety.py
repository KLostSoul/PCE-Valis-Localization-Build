"""Regression checks for build input and publication failures."""
import json
from pathlib import Path
import sys
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import extract
import patch as disc


class BuildSafetyTests(unittest.TestCase):
    def test_missing_assembly_section(self):
        with TemporaryDirectory() as folder:
            source = Path(folder)
            (source / "events.inc").write_text('.section "M19_000001_0015" force\n')
            with self.assertRaisesRegex(ValueError, "inventory"):
                disc.assemble_sections(source)

    def test_cue_isrc(self):
        with TemporaryDirectory() as folder:
            root = Path(folder)
            (root / "a.bin").write_bytes(bytes(2352))
            cue = root / "a.cue"
            cue.write_text('FILE "a.bin" BINARY\n  TRACK 01 AUDIO\n'
                           '    ISRC USABC1234567\n    INDEX 01 00:00:00\n')
            media, layout = disc.read_cue(cue)
            self.assertEqual(media, [root / "a.bin"])
            self.assertEqual(layout, ["  TRACK 01 AUDIO", "    INDEX 01 00:00:00"])

    def test_export_never_publishes_partial_file(self):
        with TemporaryDirectory() as folder:
            target = Path(folder) / "asset.bin"
            with patch("os.link", side_effect=OSError("interrupted")):
                with self.assertRaises(OSError):
                    extract.write_verified_export(target, b"data")
            self.assertEqual(list(target.parent.iterdir()), [])
            extract.write_verified_export(target, b"data")
            with self.assertRaises(FileExistsError):
                extract.write_verified_export(target, b"other")
            self.assertEqual(target.read_bytes(), b"data")

    def test_interrupted_publication_restores_previous_set(self):
        with TemporaryDirectory() as folder:
            root = Path(folder)
            pending = root / ".valis-publish"
            pending.mkdir()
            names = [disc.NAME + suffix for suffix in (".bin", ".xdelta", ".cue")]
            (pending / ("old-" + names[0])).write_bytes(b"old")
            (root / names[0]).write_bytes(b"new")
            (pending / names[1]).write_bytes(b"new")
            (root / names[2]).write_bytes(b"new")
            (pending / "journal").write_text(json.dumps(
                dict(zip(names, (True, False, False), strict=True))))
            disc.recover_publication(root, pending, names)
            self.assertEqual((root / names[0]).read_bytes(), b"old")
            self.assertFalse((root / names[2]).exists())
            self.assertFalse(pending.exists())

    def test_publication_failure_restores_previous_set(self):
        with TemporaryDirectory() as folder:
            root = Path(folder)
            stage, output = root / "stage", root / "out"
            stage.mkdir()
            output.mkdir()
            names = [disc.NAME + suffix for suffix in (".bin", ".xdelta", ".cue")]
            for name in names:
                (stage / name).write_bytes(b"new")
                (output / name).write_bytes(b"old")
            rename = Path.rename

            def fail_install(path, destination):
                if path.parent.name == ".valis-publish" and path.name == names[1]:
                    raise OSError("locked")
                return rename(path, destination)

            with patch.object(disc, "check_image"), patch.object(Path, "rename", fail_install):
                with self.assertRaises(OSError):
                    disc.publish_release(stage, output, "unused")
            self.assertTrue(all((output / name).read_bytes() == b"old" for name in names))


if __name__ == "__main__":
    unittest.main()
