"""Selection and mask checks for the production stills."""

import json
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory

import contour_stills
from PIL import Image


class ContourStills(unittest.TestCase):
    def test_selection(self):
        def row(name, key, lang="base", height=256):
            return {
                "archive": "EVENT/A.HAR",
                "member": name + ".zpt",
                "rgba": key,
                "lang": lang,
                "size": [512, height],
            }

        rows = [
            row("b094_01a", "password"),
            row("b094_01a", "translated-password", "en"),
            row("a002_01a", "painting"),
            row("e001_06a", "excluded"),
            row("map", "background", height=448),
            row("s002_11a", "original"),
            row("s002_11a", "original"),
            row("s002_11a", "translated", "en"),
            row("fm017a", "bath", height=448) | {"archive": "MAP/MAP17.HAR"},
            row("wall", "room") | {"archive": "MAP/MAP17.HAR"},
        ]
        with TemporaryDirectory() as tmp:
            folder = Path(tmp)
            (folder / "catalog.js").write_text(
                "const library=" + json.dumps({"rows": rows}) + ";\n"
            )
            paths = contour_stills.targets(folder)
            self.assertEqual(set(paths), {"original", "translated", "bath"})
            self.assertNotEqual(paths["original"], paths["translated"])
            (folder / "contours").mkdir()
            paths["original"].touch()
            paths["translated"].with_suffix(".tmp").touch()
            self.assertEqual(
                contour_stills.finished(folder), [("original", paths["original"])]
            )

    def test_mask(self):
        with TemporaryDirectory() as tmp:
            folder = Path(tmp)
            (folder / "original").mkdir()
            disc = Image.new("RGBA", (25, 18), (206, 143, 103, 255))
            disc.putpixel((21, 4), (0, 0, 0, 0))
            disc.putpixel((4, 12), (18, 39, 53, 120))
            disc.save(folder / "original/test-25.png")
            path = folder / "result.png"
            contour_stills.render_one(folder, "test", path)
            with Image.open(path) as art:
                self.assertEqual(art.size, (100, 72))
                expected = disc.getchannel("A").resize(
                    art.size, Image.Resampling.NEAREST
                )
                self.assertEqual(art.getchannel("A").tobytes(), expected.tobytes())


if __name__ == "__main__":
    unittest.main()
