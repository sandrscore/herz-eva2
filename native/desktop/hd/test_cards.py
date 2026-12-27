"""Checks for the letter tracer and the text cards."""

import json
import unittest
from contextlib import redirect_stdout
from io import StringIO
from pathlib import Path
from tempfile import TemporaryDirectory

import cards
import numpy as np
import outlines
from catalog import digest
from PIL import Image

LINE, OFF, CURVE = "line", "off", "curve"


def box(left, top, right, bottom):
    return [(left, top, LINE), (right, top, LINE), (right, bottom, LINE), (left, bottom, LINE)]


class Outlines(unittest.TestCase):
    def test_coverage_is_exact(self):
        cover = outlines.coverage([box(1.25, 2, 4.5, 3.5)], (6, 7))
        want = np.zeros((6, 7))
        want[2, 1:5] = 0.75, 1, 1, 0.5
        want[3] = want[2] / 2
        np.testing.assert_allclose(cover, want, atol=1e-9)

    def test_a_hole_takes_away(self):
        shape = [box(1, 1, 9, 9), box(3, 3, 6, 6)[::-1]]
        self.assertAlmostEqual(outlines.coverage(shape, (10, 10)).sum(), 64 - 9)

    def test_corners_and_a_thin_gap_come_back(self):
        # Two strokes joined by a bar, with a gap between them that is thinner than a pixel.
        shape = [
            [(4.3, 3.2, LINE), (13.1, 3.2, LINE), (13.1, 30.6, LINE), (4.3, 30.6, LINE)],
            [(8.2, 8.4, LINE), (8.2, 26.4, LINE), (8.9, 26.4, LINE), (8.9, 8.4, LINE)],
        ]
        cover = np.round(outlines.coverage(shape, (36, 20)) * 15) / 15
        found, off = outlines.trace(cover)
        self.assertLess(off, 0.1)
        self.assertEqual(len(found), 2)
        outside = max(found, key=lambda o: np.ptp(outlines.spots([o])))
        self.assertEqual([p[2] for p in outside], [LINE] * 4)
        spots = outlines.spots([outside])
        np.testing.assert_allclose([*spots.min(0), *spots.max(0)], (4.3, 3.2, 13.1, 30.6), atol=0.06)

    def test_a_faint_gap_stays_whole(self):
        # Half a pixel wide and shared by two columns: a quarter grey in each.
        for left, wide in ((7.7, 0.7), (7.75, 0.5), (8.2, 0.5), (7.7, 1.0)):
            shape = [box(4.3, 3.2, 13.1, 30.6), box(left, 8.4, left + wide, 26.4)[::-1]]
            cover = np.round(outlines.coverage(shape, (36, 20)) * 15) / 15
            with self.subTest(left=left, wide=wide):
                found, _ = outlines.trace(cover)
                self.assertEqual(len(found), 2)
                gap = min(found, key=lambda o: np.ptp(outlines.spots([o])))
                self.assertEqual([p[2] for p in gap], [LINE] * 4)
                spots = outlines.spots([gap])
                np.testing.assert_allclose([*spots.min(0), *spots.max(0)], (left, 8.4, left + wide, 26.4), atol=0.35)

    def test_a_faint_stroke_stays_whole(self):
        # A frame with a bar across it that is half a pixel thick and shared by two rows.
        shape = [box(4, 4, 24, 34), box(9, 9, 19, 29)[::-1], box(9, 18.75, 19, 19.3)]
        cover = np.round(outlines.coverage(shape, (38, 28)) * 15) / 15
        found, off = outlines.trace(cover)
        self.assertLess(off, 0.15)
        line = min(found, key=lambda o: abs(outlines.turning(o)))
        spots = outlines.spots([line])
        # It reaches into the frame on both sides and turns the same way, so it is ink.
        np.testing.assert_allclose([*spots.min(0), *spots.max(0)], (8.7, 18.75, 19.3, 19.3), atol=0.25)
        self.assertGreater(outlines.turning(line) * sum(outlines.turning(o) for o in found), 0)

    def test_a_grey_edge_is_no_gap(self):
        # The border of the hole is soft: a full pixel of light grey.
        cover = np.zeros((40, 30))
        cover[4:36, 4:26] = 1
        cover[12:28, 11:19] = 0.7
        cover[13:27, 12:18] = 0
        self.assertEqual(len(outlines.trace(cover)[0]), 2)

    def test_steps_are_not_copied(self):
        y, x = np.mgrid[:44, :40]
        cover = ((x - y * 0.35 > 5) & (x - y * 0.35 < 15) & (y > 3) & (y < 40)).astype(float)
        (found,), _ = outlines.trace(cover)
        self.assertLess(len(outlines.segments(found)), 8)

    def test_a_slanted_stroke_stays_straight(self):
        shape = [[(4, 3, LINE), (9, 3, LINE), (19, 36, LINE), (14, 36, LINE)]]
        cover = np.round(outlines.coverage(shape, (40, 24)) * 15) / 15
        (found,), off = outlines.trace(cover)
        self.assertLess(off, 0.15)
        self.assertEqual([p[2] for p in found], [LINE] * 4)

    def test_hairline_spikes_are_counted(self):
        self.assertEqual(outlines.spikes(box(0, 0, 5, 5)), 0)
        spike = [(0, 0, LINE), (5, 0, LINE), (5, 5, LINE), (0, 5, LINE), (0, 2, LINE), (-0.1, 9, LINE), (-0.1, 2, LINE)]
        self.assertGreater(outlines.spikes(spike), 0)

    def test_pieces(self):
        cover = np.zeros((20, 30))
        cover[2:5, 3:6] = 1
        cover[10:15, 20:22] = 0.5
        cover[18, 1] = 0.1  # A speck.
        found = outlines.pieces(cover)
        self.assertEqual([(ink.shape, spot) for ink, spot in found], [((9, 9), (0, -1)), ((11, 8), (17, 7))])
        for ink, (x, y) in found:
            h, w = ink.shape
            inside = np.pad(cover, 9)[y + 9 : y + 9 + h, x + 9 : x + 9 + w]
            np.testing.assert_array_equal(ink, inside)

    def test_path(self):
        shape = [[(1, 2, OFF), (3, 4, OFF), (5, 6, CURVE), (7, 8, LINE)]]
        self.assertEqual(
            outlines.path(shape, 1, 0),
            "M8.000 8.000C2.000 2.000 4.000 4.000 6.000 6.000L8.000 8.000Z",
        )


class Cards(unittest.TestCase):
    def test_colors(self):
        clear = Image.new("RGBA", cards.SIZE)
        self.assertEqual(cards.colors(clear), (None, (255, 255, 255)))
        red = Image.new("RGBA", cards.SIZE, (174, 28, 24, 255))
        red.putpixel((9, 9), (3, 7, 7, 255))
        red.putpixel((10, 9), (88, 18, 16, 255))
        self.assertEqual(cards.colors(red), ((174, 28, 24), (3, 7, 7)))
        cover = cards.ink(red, *cards.colors(red))
        self.assertAlmostEqual(cover[9, 9], 1)
        self.assertAlmostEqual(cover[9, 10], 0.5, delta=0.02)
        self.assertEqual(cover[0, 0], 0)

    def test_shrunk_japanese_matches_the_translation(self):
        layer = {"mode": "patch", "at": [1, 34], "size": [510, 381], "fill": "shrink:0.9,1,#080808ff"}
        move = cards.shrunk(layer)
        body = f'<rect x="101" y="134" width="50" height="60"{move}/>'
        x0, y0, x1, y1 = cards.draw(cards.sheet(body)).getchannel("A").getbbox()
        self.assertAlmostEqual(x1 - x0, 45, delta=1)
        self.assertAlmostEqual(y1 - y0, 54, delta=1)
        # The scaled art is centred in the patch and starts one row down.
        self.assertAlmostEqual(x0, 1 + 25 + 100 * 0.9, delta=1)
        self.assertAlmostEqual(y0, 34 + 1 + 100 * 0.9, delta=1)
        self.assertEqual(cards.shrunk({"mode": "over"}), "")

    def test_a_clear_card_with_english(self):
        layers = json.loads((cards.MOD / "mod.json").read_text())["textures"]
        layer = next(e for e in layers if e["member"] == "st_t03.zpt" and e["archive"] == "EVENT/S003.HAR")
        shape = [box(100.5, 50, 130.5, 120)]
        cover = np.round(outlines.coverage(shape, cards.SIZE[::-1]) * 255).astype(np.uint8)
        solid = np.where(cover > 0, 255, 0).astype(np.uint8)
        disc = Image.fromarray(np.dstack([cover, cover, cover, solid]))
        both = disc.copy()
        with Image.open(cards.MOD / layer["image"]) as image:
            both.alpha_composite(image.convert("RGBA"), tuple(layer["at"]))
        with TemporaryDirectory() as tmp:
            folder = Path(tmp)
            (folder / "original").mkdir()
            (folder / "cards/letters").mkdir(parents=True)
            disc.save(folder / "original/ja-512.png")
            both.save(folder / "original/en-512.png")
            for part, _ in outlines.pieces(cards.ink(disc, None, (255, 255, 255))):
                cards.trace_letter(part, folder / "cards/letters" / (cards.fingerprint(part) + ".json"))
            path = folder / "cards/card.png"
            report = cards.render_card(folder, cards.Card("en", "card", "ja", layer), path)
            self.assertEqual(report["off"], 0)
            with Image.open(path) as art:
                self.assertEqual(art.size, (2048, 1792))
                self.assertEqual(art.getpixel((460, 300)), (255, 255, 255, 255))
                self.assertEqual(art.getpixel((400, 300)), (0, 0, 0, 255))  # The rim.
                self.assertEqual(art.getpixel((390, 300))[3], 0)

    def test_resume_and_rebuild(self):
        disc = Image.new("RGBA", cards.SIZE, (8, 8, 8, 255))
        disc.paste((255, 255, 255, 255), (100, 50, 130, 120))
        key = digest(disc.tobytes())
        row = {"archive": "EVENT/A.HAR", "member": "a.zpt", "index": 0, "rgba": key, "lang": "base", "bits": 4}
        with TemporaryDirectory() as tmp:
            folder = Path(tmp)
            (folder / "original").mkdir()
            disc.save(folder / f"original/{key}-512.png")
            rows = {"rows": [row | {"size": [512, 448]}]}
            (folder / "catalog.js").write_text("const library=" + json.dumps(rows) + ";\n")
            self.assertEqual(cards.finished(folder), [])
            said = [StringIO(), StringIO(), StringIO()]
            for out, rebuild in zip(said, (False, False, True), strict=True):
                with redirect_stdout(out):
                    cards.render(folder, 1, rebuild)
            traced = [out.getvalue().splitlines()[0].split(", ")[-1] for out in said]
            self.assertEqual(traced, ["1 to trace", "0 to trace", "1 to trace"])
            ((found, path),) = cards.finished(folder)
            self.assertEqual((found, path.name), (key, f"a-{key[:8]}.png"))


if __name__ == "__main__":
    unittest.main()
