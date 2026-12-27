"""Selection and mask checks for the production stills."""

import json
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory

import contour_stills
import numpy as np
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
            row("nmap_b01", "card") | {"archive": "GAME/NERVMAP.HAR"},
            row("wmap_a01", "backdrop") | {"archive": "GAME/WORLDMAP.HAR"},
            row("wmap_et0", "lettering") | {"archive": "GAME/WORLDMAP.HAR"},
            row("dogma_a1", "shaft") | {"archive": "GAME/DOGMA.HAR"},
            row("dogma_key", "digits", height=64) | {"archive": "GAME/DOGMA.HAR"},
            row("fm033a", "briefing", height=448) | {"archive": "BTL/BRIEF.HAR"},
        ]
        with TemporaryDirectory() as tmp:
            folder = Path(tmp)
            (folder / "catalog.js").write_text(
                "const library=" + json.dumps({"rows": rows}) + ";\n"
            )
            paths = contour_stills.targets(folder)
            self.assertEqual(set(paths), {"original", "translated", "bath", "card", "backdrop", "shaft", "briefing"})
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

    def test_frame(self):
        gold, black = (253, 231, 115), (8, 8, 8)
        disc = np.zeros((40, 60, 3), np.uint8)
        for edge, paint in ((0, gold), (2, black), (5, gold), (7, (40, 90, 160))):
            disc[edge : 40 - edge, edge : 60 - edge] = paint
        art = np.asarray(contour_stills.framed(Image.fromarray(disc).convert("RGBA"), "wmap_b01"))
        # The rings keep their color and width, and none of it gets into the painting.
        for x, paint in ((0, gold), (7, gold), (8, black), (19, black), (20, gold), (27, gold)):
            self.assertEqual(tuple(art[80, x]), (*paint, 255))
        self.assertLess(np.abs(art[44:-44, 28:-28, :3].astype(int) - (40, 90, 160)).max(), 4)
        self.assertEqual([art[0, 0, 3], art[-1, -1, 3], art[0, 120, 3]], [0, 0, 255])

    def test_tiles_still_meet(self):
        y, x = np.mgrid[:48, :48] * 2 * np.pi / 48
        wave = 120 + 50 * np.sin(x + 1) * np.cos(2 * y + 1)
        disc = Image.fromarray(np.stack([wave, wave / 2, 200 - wave], 2).astype(np.uint8))
        art = np.asarray(contour_stills.tiled(disc)).astype(int)
        self.assertEqual(art.shape, (192, 192, 3))
        for a in (art, art.swapaxes(0, 1)):
            step = np.abs(np.diff(a, axis=0)).mean((1, 2)).max()
            self.assertLessEqual(np.abs(a[0] - a[-1]).mean(), step * 1.2)

    def test_cut_out(self):
        disc = np.zeros((40, 40, 4), np.uint8)
        y, x = np.mgrid[:40, :40]
        disc[np.hypot(x - 19.5, y - 19.5) < 12] = (200, 60, 40, 255)
        art = np.asarray(contour_stills.cut_out(Image.fromarray(disc), False)).astype(int)
        # The round edge is smooth and moves by less than a fifth of a disc pixel. No black gets into it.
        grown = (art[..., 3] / 255).sum() / 16 - (disc[..., 3] > 0).sum()
        self.assertLess(abs(grown) / (2 * np.pi * 12), 0.2)
        edge = (art[..., 3] > 0) & (art[..., 3] < 255)
        self.assertGreater(edge.sum(), 100)
        self.assertLess(np.abs(art[edge][:, :3] - (200, 60, 40)).max(), 6)


if __name__ == "__main__":
    unittest.main()
