"""Synthetic tests. No disc files or prior artwork needed."""

import json
import struct
import unittest
import zlib
from pathlib import Path
from tempfile import TemporaryDirectory
from xml.etree import ElementTree as ET

import numpy as np
from catalog import cells, digest, members_of, read_image
from controls import arrow, button, window
from glyphs import COMBINED, Hft, bitmap, codes, mismatch, same_form
from hud import frame, prompt
from lettering import lettering
from menus import PLATES, SHEETS, gradient, ink, patched, sheet
from pack import compile_pack, keep_clear_color, pixels, reference
from PIL import Image
from portraits import (
    FACE,
    FIXES,
    GROUND,
    MARGIN,
    MODELS,
    SAME,
    SCALE,
    cut_out,
    fixed,
    ground,
    match_colors,
    prepare,
    shrink,
)
from retouch import NOSTRIL, PLACED, SHAPES, TOJI_SKIN, outline, retouch
from tracing import area, contours, curves, polygon
from validate import describe


class TestReview(unittest.TestCase):
    def test_records(self):
        header = struct.pack("<4sHHHBx", b"HGPT", 36, 1, 1, 1)
        record = struct.pack("<iHxx8s4h", -1, 1, b"digit", 8, 3, 20, 30)
        self.assertEqual(cells(header + record), [[-1, "digit", 0, 8, 3, 20, 30]])
        with self.assertRaises(ValueError):
            cells(header + record[:-1])

    def test_old_archive(self):
        payload = struct.pack("<4sHHHBx", b"HGPT", 12, 0, 0, 0)
        payload += struct.pack("<2sHHH", b"PP", 20, 2, 1) + b"\x10"
        payload += bytes([255, 0, 0, 128, 0, 255, 0, 64]) + bytes(56)
        archive = struct.pack("<4sHHIII", b"HGAR", 0, 1, 0, 0, len(payload)) + payload
        image, bits, *_ = read_image(members_of(archive)[0].data)
        self.assertEqual(bits, 4)
        self.assertEqual(image.tobytes(), bytes([255, 0, 0, 255, 0, 255, 0, 128]))

    def test_validation(self):
        native = Image.new("RGBA", (10, 10))
        row = {"size": [10, 10], "cells": []}
        with self.assertRaises(ValueError):
            describe(row, native, Image.new("RGBA", (20, 30)))
        art = Image.new("RGBA", (40, 40))
        art.putpixel((7, 36), (255, 255, 255, 255))
        flags = describe(row, native, art)["cells"][0]["flags"]
        self.assertIn("empty cell changed", flags)
        self.assertIn("isolated bottom edge", flags)

    def test_hud_geometry(self):
        clock = Image.new("RGBA", (144, 34), (0, 0, 0, 199))
        clock.putpixel((72, 0), (249, 210, 47, 255))
        svg = frame(clock)
        self.assertEqual(svg.get("fill"), "#f9d22f")
        self.assertEqual(svg.get("height"), "136")
        self.assertEqual(svg.find("rect").get("height"), "31")
        self.assertAlmostEqual(float(svg.find("rect").get("opacity")) * 255, 199)
        for i, size in enumerate([(236, 58), (194, 120)] * 2):
            source = Image.new("RGBA", size, (249, 210, 47, 255))
            source.paste((59, 85, 87, 255), (0, 0, 2, 2))
            source.putpixel((1, 1), (247, 102, 98, 255))
            panel = prompt(source, i)
            self.assertEqual(panel.find("g/circle").get("fill"), "#3b5557")
            self.assertEqual(panel.find("g/g").get("stroke"), "#f76662")
            self.assertEqual(panel.get("width"), str(4 * size[0]))
            with self.assertRaises(ValueError):
                prompt(clock, i)

    def test_system_controls(self):
        sheet = Image.new("RGBA", (64, 32), (249, 210, 47, 255))
        sheet.putpixel((12, 12), (0, 0, 0, 219))
        self.assertEqual(window(sheet).find("rect").get("fill-opacity"), str(219 / 255))
        icon = Image.new("RGBA", (22, 22), (59, 85, 87, 255))
        icon.putpixel((10, 10), (247, 102, 98, 255))
        self.assertEqual(button(icon, 1).find("g").get("stroke"), "#f76662")
        self.assertEqual(arrow(icon, 7).find("path").get("transform"), "rotate(180 10.52 10.52)")
        with self.assertRaises(ValueError):
            window(icon)

    def test_font_cells(self):
        # In a 22x22 glyph only four bits of the last byte are visible.
        info = struct.pack("<4sBBBBHHH", b"HGFT", 0, 1, 22, 22, 1, 0x889F, 7)
        font = Hft(info + bytes(60) + bytes([255]))
        self.assertEqual(bitmap(font, 0), bytes(60) + b"\xf0")
        mapping = {ch: idx for idx, ch in codes(font)}
        self.assertTrue(same_form("Ａ", "A"))
        self.assertTrue(same_form("T", "Τ"))
        self.assertFalse(same_form(":", ";"))
        self.assertEqual(mapping["A"], 33)
        self.assertEqual(mapping["亜"], 7)
        self.assertEqual(mapping["あ"], 5 * 32 + (0x82A0 - 0x8140) - 64)
        with self.assertRaises(ValueError):
            bitmap(font, 1)

    def test_combined_signs(self):
        # The disc's Mincho draws A. and N² in Greek places, so these are not letters.
        self.assertEqual((COMBINED["Α"], COMBINED["Ν"]), ("A.", "N²"))
        self.assertFalse(same_form("A.", "A"))
        self.assertFalse(same_form("A.", "S²"))
        # One pixel in a corner of a 16px cell, drawn there and drawn elsewhere.
        source = bytes([128]) + bytes(31)
        near, far = bytearray(4096), bytearray(4096)
        for y in range(4):
            near[y * 64 : y * 64 + 4] = bytes([128]) * 4
            far[(y + 40) * 64 + 40 : (y + 40) * 64 + 44] = bytes([128]) * 4
        self.assertEqual(mismatch(source, 16, bytes(near)), 0)
        self.assertEqual(mismatch(source, 16, bytes(far)), 1)

    def test_menus(self):
        coverage = np.zeros((20, 30))
        coverage[5:10, 8:20] = 1
        coverage[5:10, 20] = 0.5
        self.assertEqual(ink(coverage, (4, 2, 24, 16)), (8, 5, 12.5, 5))
        with self.assertRaises(ValueError):
            ink(coverage, (0, 12, 30, 8))
        tile = Image.new("RGBA", (64, 64), (82, 105, 125, 255))
        self.assertEqual(sheet("tile01", tile, {"lang": "base"}).find("rect").get("fill"), "#52697d")
        with self.assertRaises(ValueError):
            sheet("title00", tile, {"lang": "base"})
        svg = ET.Element("svg")
        line = lettering(svg, "MI", (0, 0, 20, 10), "#fff", pitch=500, outlined=("#000", 1))
        wide, narrow = (p.get("transform") for p in line.iter("path"))
        self.assertIn("scale", wide)
        self.assertNotIn("scale", narrow)
        self.assertEqual(line.get("paint-order"), "stroke")

    def test_menu_colors(self):
        row = np.zeros((40, 4))
        row[:, 0] = np.arange(40) + 0.5
        row[:, 3] = 100
        svg = ET.Element("svg")
        self.assertEqual(gradient(svg, "x", row, at=5), "url(#x)")
        stops = list(svg.iter("stop"))
        self.assertEqual((stops[0].get("stop-color"), stops[-1].get("stop-color")), ("#000000", "#280000"))
        self.assertEqual(stops[8].get("stop-opacity"), "0.3922")
        self.assertEqual(svg[0].get("x2"), "45")

    def test_menu_translation(self):
        # Patches can start just outside the cell they replace.
        english = [{"rect": [9, 0, 10, 10], "text": "A"}, {"rect": [30, 0, 10, 10], "text": "B"}]
        self.assertEqual(patched(english, (10, 0, 12, 12))["text"], "A")
        self.assertIsNone(patched(english, (0, 0, 9, 12)))
        self.assertNotIn("used", english[1])
        names = [n for sheets in SHEETS.values() for n in sheets]
        self.assertEqual({n for n in names if names.count(n) > 1}, {"status01", "keepout"})

    def test_tracing(self):
        y, x = np.indices((40, 60))
        # A slanted bar with a hole, as antialiased coverage
        edge = 10.25 + 0.4 * y
        bar = (x + 1 - edge).clip(0, 1) * (edge + 25 - x).clip(0, 1) * ((y >= 5) & (y < 35))
        bar[15:25, 25:32] = 0
        outer, hole = sorted(contours(bar), key=area, reverse=True)
        self.assertAlmostEqual(area(hole), 70, delta=2)
        corners = polygon(outer)
        self.assertEqual(len(corners), 4)
        self.assertAlmostEqual(area(corners), bar.sum() + 70, delta=15)
        self.assertAlmostEqual(corners[:, 1].min(), 5, delta=0.1)
        self.assertNotIn("C", curves(outer))
        disc = (12.5 - np.hypot(x - 30, y - 20)).clip(0, 1)
        (ring,) = contours(disc)
        self.assertNotIn("L", curves(ring))
        # Two pixels that touch at a corner stay two outlines, or one if the middle is covered.
        pair = np.array([[0.8, 0.1], [0.1, 0.8]])
        self.assertEqual(len(contours(pair)), 2)
        self.assertEqual(len(contours(pair + 0.15)), 1)

    def test_portraits(self):
        native = Image.new("RGBA", (24, 24))
        native.paste((250, 220, 190, 255), (4, 4, 20, 20))
        native.putpixel((3, 10), (0, 0, 0, 128))
        color, alpha = prepare(native)
        self.assertEqual(color.size, (24 + 2 * MARGIN,) * 2)
        self.assertEqual(color.getpixel((0, 0)), GROUND)
        self.assertEqual(color.getpixel((MARGIN + 10, MARGIN + 10)), (250, 220, 190))
        self.assertEqual(alpha.getpixel((MARGIN + 3, MARGIN + 10))[0], 128)
        # A color shift goes away in flat areas, and no edge gets worse than it was.
        source = np.asarray(color).astype(float)
        art = source.repeat(SCALE, 0).repeat(SCALE, 1)
        shifted = (art + np.where(art > 100, (-9, -6, 5), 0)).clip(0, 255)
        repaired = match_colors(shifted, source)
        self.assertLess(np.abs(shrink(repaired) - source)[MARGIN + 6 : MARGIN + 18, MARGIN + 6 : MARGIN + 18].max(), 1)
        self.assertLess(np.abs(repaired - art).max(), np.abs(shifted - art).max())

    def test_portrait_fixes(self):
        size = 180 * SCALE, 340 * SCALE
        art = {"sharp": Image.new("RGBA", size, "red"), "soft": Image.new("RGBA", size, "blue")}
        result = fixed(art, [("soft", (10, 10, 30, 30))])
        self.assertEqual(result.getpixel((20 * SCALE, 20 * SCALE)), (0, 0, 255, 255))
        self.assertEqual(result.getpixel((40 * SCALE, 20 * SCALE)), (255, 0, 0, 255))
        for name, fixes in FIXES.items():
            x0, y0, x1, y1 = FACE if name.startswith("plate") else (0, 0, 180, 340)
            w, h = x1 - x0, y1 - y0
            for model, (x0, y0, x1, y1) in fixes:
                self.assertIn(model, MODELS, name)
                self.assertTrue(0 <= x0 < x1 <= w and 0 <= y0 < y1 <= h, name)

    def test_clear_color(self):
        native = Image.new("RGBA", (2, 1), (252, 227, 125, 0))
        art = Image.new("RGBA", (4, 2))
        art.putpixel((0, 0), (1, 2, 3, 9))
        kept = keep_clear_color(native, art)
        self.assertEqual(kept.getpixel((0, 0)), (1, 2, 3, 9))
        self.assertEqual(kept.getpixel((3, 1)), (252, 227, 125, 0))

    def test_black_is_clear(self):
        image = Image.new("RGBA", (2, 1), (0, 0, 0, 255))
        image.putpixel((1, 0), (0, 0, 1, 255))
        self.assertEqual(reference(image, 24), bytes([0, 0, 0, 0, 0, 0, 1, 128]))
        self.assertEqual(reference(image, 8), pixels(image))

    def test_plate_face(self):
        # A face on a plate that brightens to the right: only the face stays.
        x = np.arange(432)
        plate = np.zeros((50, 432, 4), "uint8")
        plate[..., 0], plate[..., 1], plate[..., 3] = x // 4 + 60, x // 5 + 40, 255
        clean = plate.copy()
        plate[48, 300:390, :3] = 20
        row = ground(plate)
        self.assertLess(np.abs(row - clean[48, :, :3]).max(), 1.5)
        face = Image.fromarray(clean).crop(FACE).resize((512, 184), Image.Resampling.BILINEAR)
        face.paste((255, 220, 190, 255), (200, 40, 300, 140))
        alpha = np.asarray(cut_out(face, row))[..., 3]
        self.assertTrue((alpha[40:140, 200:300] == 255).all())
        alpha = alpha.copy()
        alpha[40:140, 200:300] = 0
        self.assertEqual(alpha.max(), 0)

    def test_retouch(self):
        square = outline("1,1! 3,1! 3,3! 1,3!")
        self.assertEqual((square.min(), square.max()), (1, 3))
        art = Image.new("RGBA", (128 * SCALE, 46 * SCALE), (254, 223, 198, 90))
        self.assertIs(retouch(art, "stface01", SCALE), art)
        result = retouch(art, "plate01", SCALE)
        self.assertEqual(result.getpixel((65 * SCALE, 34 * SCALE)), (*NOSTRIL, 90))
        self.assertEqual(result.getpixel((20 * SCALE, 20 * SCALE)), (254, 223, 198, 90))
        places = {name: (name, 1, 0, 0) for name in SHAPES} | PLACED
        for name, (source, size, x, y) in places.items():
            x0, y0, x1, y1 = FACE if name.startswith("plate") else (0, 0, 180, 340)
            shapes, lids = SHAPES[source]
            for text in [t for _, t in shapes] + lids:
                points = outline(text) * size + (x, y)
                self.assertTrue((points >= 0).all() and (points <= (x1 - x0, y1 - y0)).all(), name)

    def test_shared_faces(self):
        self.assertEqual(set(PLATES), {f"plate{i:02}" for i in range(1, 28)})
        for name in PLATES:
            self.assertIn(SAME.get(name, name), FIXES)
        art = Image.new("RGBA", (180 * SCALE, 340 * SCALE), (*TOJI_SKIN, 255))
        first, second, status = (retouch(art, n, SCALE) for n in ("plate07", "plate24", "stface13"))
        self.assertTrue((np.roll(np.asarray(first), -SCALE, 1) == np.asarray(second)).all())
        source, size, x, y = PLACED["stface13"]
        self.assertEqual(source, "plate07")
        nostril = 65.5, 33
        self.assertEqual(first.getpixel(tuple(round(v * SCALE) for v in nostril)), (*NOSTRIL, 255))
        spot = (nostril[0] * size + x) * SCALE, (nostril[1] * size + y) * SCALE
        self.assertEqual(status.getpixel(tuple(map(round, spot))), (*NOSTRIL, 255))

    def test_pack(self):
        with TemporaryDirectory() as tmp:
            folder = Path(tmp)
            (folder / "original").mkdir()
            original = Image.new("RGBA", (3, 3), (2, 3, 4, 255))
            key = digest(original.tobytes())
            original.save(folder / "original" / f"{key}-3.png")
            art = Image.new("RGBA", (9, 9), (6, 7, 8, 128))
            file = folder / "art.png"
            art.save(file)
            row = {
                "size": [3, 3],
                "cells": [],
                "rgba": key,
                "refs": {"base": {"reg": "bad", "issue": "mismatch"}},
            }
            (folder / "catalog.js").write_text(
                "const library=" + json.dumps({"rows": [row]}) + ";\n"
            )
            output = folder / "test.hd"
            compile_pack(folder, [], [(key, file)], output)
            data = output.read_bytes()
            self.assertEqual(data[32:68], bytes([2, 3, 4, 128]) * 9)
            self.assertEqual(data[68:], bytes([6, 7, 8, 64]) * 81)
            self.assertEqual(
                struct.unpack("<8s6I", data[:32]),
                (
                    b"EVA2HD01",
                    1,
                    3,
                    3,
                    3,
                    zlib.crc32(pixels(original)),
                    zlib.crc32(pixels(art)),
                ),
            )
            with self.assertRaises(ValueError):
                compile_pack(folder, ["bad"], [], output)
            self.assertEqual(output.read_bytes(), data)
            glyphs = folder / "glyphs.bin"
            payload = bytes([16]) + bytes([255]) * 32 + bytes([128]) * 4096
            glyphs.write_bytes(
                struct.pack("<III", 1, len(payload), zlib.crc32(payload)) + payload
            )
            compile_pack(folder, [], [(key, file)], output, glyphs)
            self.assertEqual(
                output.read_bytes(), b"EVA2HD02" + data[8:] + glyphs.read_bytes()
            )


if __name__ == "__main__":
    unittest.main()
