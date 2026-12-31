"""Synthetic tests. No disc files or prior artwork needed."""

import io
import json
import struct
import unittest
import zlib
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch
from xml.etree import ElementTree as ET

import bodies
import copies
import faces
import fitting
import grid
import models
import numpy as np
import packfile
import painting
import redraws
import rooms
import stills
import upscale
from catalog import cells, digest, members_of, read_image
from controls import arrow, button, window
from glyphs import COMBINED, Hft, bitmap, codes, mismatch, same_form
from hud import frame, prompt
from lettering import lettering
from menus import FACE, PLATES, SHEETS, gradient, ground, ink, patched, sheet
from pack import compile_pack, keep_clear_color, pixels, reference
from PIL import Image, ImageColor
from upscale import GROUND, MARGIN, SCALE, match_colors, prepare, shrink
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

    def test_upscale(self):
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

    def test_faces(self):
        # A mouth and eyes go onto the body, and come back out of its enlargement in their own cells.
        boxes = [(0, 0, 3, 1), (0, 10, 3, 1), (0, 20, 3, 1), (10, 0, 5, 3), (10, 10, 5, 3), (10, 20, 5, 3)]
        row = {"cells": [[-1, "f", k, *box] for k, box in enumerate([(0, 0, 20, 30), *boxes, (44, 60, 40, 50)])]}
        self.assertEqual(faces.parts(row)[1], ((0, 10, 4, 12), (44, 60)))
        self.assertEqual(faces.parts(row)[3], ((10, 0, 16, 4), (40, 50)))
        body, sheet = Image.new("RGBA", (100, 120), "white"), Image.new("RGBA", (20, 30))
        colors = ["red", "green", "blue", "cyan", "magenta", "yellow"]
        for color, (box, _) in zip(colors, faces.parts(row), strict=True):
            sheet.paste(color, box)
        sheet.putpixel((10, 0), (0, 0, 0, 0))
        shown = [faces.onto_body(body, sheet, row, n) for n in range(3)]
        self.assertEqual(shown[1].getpixel((44, 60)), (0, 128, 0, 255))
        box = faces.region(row, body.size)
        self.assertEqual(box, (40 - faces.AROUND, 50 - faces.AROUND, 48 + faces.AROUND, 62 + faces.AROUND))
        large = [i.crop(box).resize([v * 3 for v in (box[2] - box[0], box[3] - box[1])], 0) for i in shown]
        art = faces.cut_sheet(sheet, row, large, box)
        self.assertEqual(art.convert("RGBa").tobytes(), sheet.resize((60, 90), 0).convert("RGBa").tobytes())

    def test_copies(self):
        for name, (source, across, down, _, _) in copies.SOURCES.items():
            self.assertRegex(source, r"^f\d\d_\d\d$", name)
            self.assertLess(abs(across / down - 1), 0.2, name)
        self.assertEqual(set(PLATES), {f"plate{i:02}" for i in range(1, 28)})
        for name in PLATES:
            self.assertIn(copies.SAME.get(name, name), copies.SOURCES)
        # A square drawn at (40, 60) to (80, 100) lands where the numbers say.
        image = Image.new("RGBA", (300, 300))
        image.paste("red", (120, 180, 240, 300))
        art = np.asarray(copies.placed(image, 3, (2, 1, -50, -40), (150, 100)))[..., 3]
        self.assertTrue((art[25:55, 35:105] == 255).all())
        art = art.copy()
        art[19:61, 29:111] = 0
        self.assertEqual(art.max(), 0)

    def test_card_frame(self):
        for size, (gold, *_) in copies.FRAMES.items():
            seed = np.random.default_rng(1).integers(0, 256, (size[1] * 4, size[0] * 4, 3), "uint8")
            card = np.asarray(copies.framed(Image.fromarray(seed), size))
            alpha = card[..., 3]
            for turned in (alpha[::-1], alpha[:, ::-1]):
                self.assertTrue((turned == alpha).all())
            self.assertEqual(alpha[0, 0], 0)
            self.assertTrue(((alpha > 0) & (alpha < 255)).any())  # smooth, not in steps
            self.assertTrue((card[:8, 40:60] == (*ImageColor.getrgb(gold), 255)).all())
            self.assertTrue((card[16:-16, 16:-16, :3] == seed[16:-16, 16:-16]).all())

    def test_bodies(self):
        rows = [
            {"archive": "BODY/B02_06.ZPT", "member": "", "rgba": "aa"},
            {"archive": "BODY/B07_07.ZPT", "member": "", "rgba": "bb"},
            {"archive": "FACE/F01.HAR", "member": "f01_01_1.zpt", "rgba": "cc"},
        ]
        with TemporaryDirectory() as temp, patch("bodies.load_catalog", return_value=rows):
            folder = Path(temp)
            self.assertEqual(bodies.catalog(folder), {"B02_06": "aa", "B07_07": "bb"})
            self.assertEqual(bodies.finished(folder), [])
            (folder / "bodies").mkdir()
            bodies.file_of(folder, "B07_07").touch()
            self.assertEqual(bodies.finished(folder), [("bb", folder / "bodies" / "B07_07.png")])
            with self.assertRaises(ValueError):
                bodies.render(folder, folder, ["B99_01"])

    def test_mix(self):
        """`close` is used where `soft` has lost a faint line, and nowhere else."""
        disc = np.full((32, 32, 4), 200, "uint8")
        disc[..., 3] = 255
        disc[:, 8, :3] = 180
        disc[:, 24:, :3] = 20
        faithful = Image.fromarray(disc).resize((128, 128), Image.Resampling.NEAREST)
        soft = np.asarray(faithful).copy()
        soft[:, 32:36, :3] = 200
        close = np.asarray(faithful).copy()
        close[:, 100:, :3] = 90
        art = np.asarray(upscale.mix(Image.fromarray(disc), Image.fromarray(soft), Image.fromarray(close)))
        self.assertLess(art[64, 34, 0], 185)
        self.assertEqual([art[64, x, 0] for x in (70, 110)], [200, 20])

    def test_steady(self):
        """Each view is turned back before the average, whatever the picture's shape."""

        def enlarged(images, _, models):
            size = {n: (i.width * SCALE, i.height * SCALE) for n, i in images.items()}
            return {n: {m: i.resize(size[n], Image.Resampling.NEAREST) for m in models} for n, i in images.items()}

        image = Image.fromarray(np.random.default_rng(1).integers(0, 256, (5, 9, 4), dtype="uint8"), "RGBA")
        with patch("upscale.upscale", enlarged):
            art = upscale.steady({"sign": image}, None, ["soft"])["sign"]["soft"]
        self.assertTrue(np.array_equal(np.asarray(art)[::SCALE, ::SCALE], np.asarray(image)))

    def test_shared_pictures(self):
        """A picture in two places is drawn for the first one and not again for the second."""
        held = {"apartment": {"a": 1, "b": 1}, "school": {"b": 1, "c": 1}, "store": {"c": 1, "d": 1}}
        with patch("rooms.catalog", lambda _, place: held[place]):
            self.assertEqual(rooms.shared(None, "apartment"), set())
            self.assertEqual(rooms.shared(None, "school") & {"b", "c"}, {"b"})
            self.assertEqual(rooms.shared(None, "store") & {"c", "d"}, {"c"})

    def test_room_repairs(self):
        speckle = np.random.default_rng(1).normal(120, 6, (64, 64, 1)).repeat(4, 2).clip(0, 255).astype("uint8")
        speckle[..., 3] = 255
        art = rooms.pixels(rooms.speckled("3775e0", Image.fromarray(speckle)))
        self.assertLess(np.abs(upscale.shrink(art)[..., :3] - speckle[..., :3]).mean(), 3)
        self.assertLess(np.abs(art[0] - art[-1]).mean(), 8)
        # Every state of the television has the same frame, whatever the models do to it.
        off = Image.new("RGBA", (128, 64), (30, 60, 50, 255))
        framed = rooms.television(off, Image.new("RGBA", (512, 256), (255, 0, 0, 255)))
        self.assertEqual([framed.getpixel(p)[0] for p in ((20, 100), (300, 100), (500, 100))], [30, 255, 30])
        leaf = Image.new("RGBA", (8, 8), (0, 0, 0, 0))
        leaf.paste((10, 200, 10, 255), (0, 0, 4, 8))
        self.assertEqual(rooms.opaque(leaf).getpixel((7, 4)), (10, 200, 10, 255))

    def test_room_boxes(self):
        # A window's bars stay straight and keep their color, whatever the models make of the panes.
        window = Image.new("RGBA", (24, 24), (90, 120, 110, 255))
        window.paste((0, 0, 0, 0), (6, 6, 18, 18))
        art = rooms.framed(window, Image.new("RGBA", (96, 96), (255, 0, 0, 255)))
        self.assertEqual(art.getchannel("A").crop((24, 24, 72, 72)).getextrema(), (0, 0))
        self.assertEqual(art.getchannel("A").crop((0, 0, 96, 24)).getextrema(), (255, 255))
        self.assertEqual([art.getpixel(p) for p in ((20, 48), (0, 0))], [(90, 120, 110, 255), (255, 0, 0, 255)])
        red, blue = Image.new("RGBA", (32, 32), (255, 0, 0, 255)), Image.new("RGBA", (32, 32), (0, 0, 255, 255))
        part = rooms.patched(red, blue, [(2, 2, 6, 6)])
        self.assertEqual([part.getpixel(p)[:3] for p in ((16, 16), (2, 2))], [(0, 0, 255), (255, 0, 0)])
        self.assertIs(rooms.patched(red, blue, []), red)

    def test_room_letters(self):
        # Letters that lie on their side go to the models upright and come back to their place.
        key = "86abd3" + "0" * 58
        noise = np.random.default_rng(3).integers(0, 255, (128, 128, 4), "uint8")
        noise[..., 3] = 255
        sheet, seen = Image.fromarray(noise), {}

        def only_enlarge(images, tools, names):
            seen.update(images)
            big = {k: i.resize((i.width * 4, i.height * 4), Image.Resampling.NEAREST) for k, i in images.items()}
            return {k: dict.fromkeys(names, i) for k, i in big.items()}

        with (
            TemporaryDirectory() as temp,
            patch("rooms.catalog", lambda _, place: {key: "MAP/X_21.HAR:#24"} if place == "school" else {}),
            patch("rooms.original", return_value=sheet),
            patch("rooms.signs", return_value={}),
            patch("rooms.upscale", only_enlarge),
            patch("rooms.PLAIN", {}),
        ):
            rooms.render(Path(temp), None, "school")
            art = Image.open(rooms.file_of(Path(temp), key))
            self.assertEqual(art.tobytes(), sheet.resize((512, 512), Image.Resampling.NEAREST).tobytes())
        self.assertEqual(seen[f"{key}-0"].size, (50, 23))

    def test_room_catalog(self):
        rows = [
            {"archive": "MAP/MANSION.HAR", "member": "#59", "rgba": "aa" * 4, "lang": "base"},
            {"archive": "MAP/MAPOBJ01.HAR", "member": "01_leg.hpt", "rgba": "bb" * 4, "lang": "base"},
            {"archive": "MAP/MAPOBJ01.HAR", "member": "tv_b03.hpt", "rgba": "69137600", "lang": "base"},
            {"archive": "MAP/X_10.HAR", "member": "#1", "rgba": "cc" * 4, "lang": "base"},
            {"archive": "CHARA/M01.HAR", "member": "01_leg.hpt", "rgba": "bb" * 4, "lang": "base"},
            {"archive": "CHARA/M99.HAR", "member": "99_leg.hpt", "rgba": "dd" * 4, "lang": "base"},
        ]
        with (
            TemporaryDirectory() as temp,
            patch("rooms.load_catalog", return_value=rows),
            patch("models.load_catalog", return_value=rows),
        ):
            folder = Path(temp)
            self.assertEqual(list(rooms.catalog(folder, "apartment")), ["aa" * 4])
            (folder / "rooms").mkdir()
            (folder / "models").mkdir()
            wall, leg = rooms.file_of(folder, "aa" * 4), models.file_of(folder, "bb" * 4, "01_leg")
            for file in (wall, leg, models.file_of(folder, "dd" * 4, "99_leg")):
                file.touch()
            # The people of a place come along, and those who are never seen there do not.
            self.assertEqual(rooms.finished(folder), [("aa" * 4, wall), ("bb" * 4, leg)])

    def test_model_eyes(self):
        size = 128 * SCALE, 128 * SCALE
        art = {"soft": Image.new("RGBA", size, (0, 0, 0, 255)), "sharp": Image.new("RGBA", size, (200, 0, 0, 255))}
        art["close"] = art["sharp"]
        disc = Image.new("RGBA", (128, 128), (0, 0, 0, 255))
        face = models.finish(disc, art, "01_kao_a")
        self.assertEqual([face.getpixel((9, y * SCALE))[0] for y in (5, 60, 120)], [0, 100, 0])
        self.assertEqual(models.finish(disc, art, "01_leg").getpixel((9, 240))[0], 0)

    def test_grain(self):
        smooth = np.linspace(20, 230, 256)[None, :, None].repeat(128, 0).repeat(3, 2)
        self.assertIsNone(stills.grain(Image.fromarray(smooth.astype("uint8"))))
        noise = np.random.default_rng(2).normal(0, 6, (128, 256, 1))
        old = Image.fromarray((smooth + noise).clip(0, 255).astype("uint8"))
        amounts = stills.grain(old)
        self.assertTrue(4 < np.median(amounts) < 7)
        # Grain in the left half only stays in the left half.
        half = np.where(np.arange(256)[None, :, None] < 128, noise, 0) + 120
        amounts = stills.grain(Image.fromarray(half.repeat(3, 2).round().astype("uint8")))
        self.assertGreater(amounts[4][:, :12].min(), 3)
        self.assertLess(amounts[4][:, 20:].max(), 1)
        # Lines of a grid that stays in the picture are not grain.
        lines = np.zeros((256, 256))
        lines[::16] = 0.3
        lined = Image.fromarray((40 + 200 * lines).astype("uint8"))
        self.assertIsNotNone(stills.grain(lined))
        self.assertIsNone(stills.grain(lined, lines))
        art = Image.new("RGBA", (300, 300), (120, 90, 60, 255))
        result = np.asarray(stills.with_grain(art, np.full((8, 4, 4), 6.0), 1)).astype(float)
        self.assertLess(np.abs(result.mean((0, 1)) - (120, 90, 60, 255)).max(), 0.5)
        self.assertAlmostEqual(result[..., 0].std() / 6, stills.STRENGTH, delta=0.15)
        self.assertEqual(result[..., 3].min(), 255)

    def test_grid(self):
        opacity = np.zeros((256, 512))
        opacity[::40] = opacity[:, ::40] = 0.4
        x = np.linspace(20, 120, 512)[None, :, None].repeat(256, 0).repeat(3, 2)
        plain = Image.fromarray(x.astype("uint8")).convert("RGBA")
        lined = grid.lay(plain, opacity)
        self.assertEqual(lined.getpixel((3, 0))[0], round(20 + 235 * 0.4))
        found = grid.from_pairs([(plain, lined)])
        self.assertLess(np.abs(found - opacity).max(), 0.01)
        self.assertAlmostEqual(grid.strength(lined, found), 1, delta=0.05)
        clean = np.asarray(grid.lift(lined, found)).astype(int)
        self.assertLessEqual(np.abs(clean - np.asarray(plain)).max(), 2)
        self.assertEqual(grid.best(lined, [opacity / 2, opacity], found), 1)
        self.assertIsNone(grid.best(plain, [opacity / 2, opacity], found))
        self.assertLess(np.abs(grid.opacity_of(grid.picture(opacity)) - opacity).max(), 0.01)

    def test_fitting(self):
        # A letter that starts a little off finds its place and keeps upright stems upright.
        true = fitting.moved(fitting.glyph("R", "Bold"), 30, 40, 8.3, 50.6)
        target = fitting.coverage(true, (64, 64))
        found, miss = fitting.close_up(fitting.moved(fitting.glyph("R", "Bold"), 31, 39, 9, 50), target)
        self.assertLess(miss, 0.03)
        self.assertLess(np.abs(np.subtract(fitting.bounds(found), fitting.bounds(true))).max(), 0.1)
        points = found[0].contours[0]
        at = [i for i, p in enumerate(points) if p[2] == points[i - 1][2] == "line"]
        still = [abs(points[i][0] - points[i - 1][0]) for i in at if abs(points[i][1] - points[i - 1][1]) > 20]
        self.assertTrue(still)
        self.assertLess(max(still), 0.05)

        # A round-ended stroke finds its width too, and parts may overlap.
        true = fitting.drawn("M10 20 L50 20\nM30 8 C30 20 26 40 12 50", 7)
        found, miss = fitting.refine(
            fitting.drawn("M11 21 L49 21\nM30 9 C31 20 26 40 13 50", 6), fitting.coverage(true, (64, 64))
        )
        self.assertLess(miss, 0.03)
        for part in found:
            self.assertAlmostEqual(part.width, 7, delta=0.1)

        hole = fitting.drawn("M2 2 L22 2 L22 22 L2 22 Z M8 8 L8 16 L16 16 L16 8 Z")
        self.assertEqual(len(hole), 1)
        inside = fitting.depth(hole, np.array([5.0, 12, 30]), np.array([12.0, 12, 12]))
        np.testing.assert_allclose(inside, [3, -4, -8])

    def test_glow(self):
        # The solved light gives back a picture made of the same layers, without going green.
        inside = fitting.depths(fitting.drawn("M20 32 L44 32", 8), (64, 64), redraws.SCALE, reach=40)
        mask = np.clip(inside * redraws.SCALE + 0.5, 0, 1)
        light = redraws.gaussian_filter(mask, 0.9 * redraws.SCALE)
        disc = np.stack([redraws.shrink(light * v) for v in (250, 100, 0)], -1)
        art = redraws.glow(disc, inside)
        small = np.stack([redraws.shrink(art[..., i]) for i in range(3)], -1)
        self.assertLess(np.abs(small - disc).mean(), 2)
        self.assertTrue((art[..., 0] >= art[..., 1]).all())

    def test_painting(self):
        """A drawing that starts a little off finds its place, and each version its own colors."""
        shapes = """set base ground
set glow 0.4:1
set rounds 8
area box {}! {}! {}! {}!
line ink {} {}"""
        right = shapes.format("12,10", "40,10", "40,30", "12,30", "8,40,3", "56,44,3")
        start = shapes.format("13,11", "39,9", "41,31", "11,29", "8,41,2", "56,43,2")
        _, layers = painting.read(right)
        colors = lambda *v: {(p, 0): np.array(c, float) for p, c in zip(("ground", "box", "ink"), v, strict=True)}  # noqa: E731
        discs = {
            name: painting.render(layers, palette, (64, 56), 1, "ground", [(0.4, 1)])
            for name, palette in {
                "day": colors((200, 210, 220), (90, 40, 30), (10, 10, 10)),
                "night": colors((20, 20, 60), (60, 60, 160), (0, 0, 0)),
            }.items()
        }
        for name, picture in painting.paint(start, discs, 4, log=lambda _: None).items():
            self.assertEqual(picture.shape, (224, 256, 3))
            small = np.stack([redraws.shrink(picture[..., i]) for i in range(3)], 2)
            self.assertLess(np.abs(small - discs[name]).mean(), 1.5, name)

    def test_own_paint(self):
        """Paint inside an area is the disc's, and does not take on what lies beside the edge."""
        disc = np.zeros((40, 60, 3))
        disc[:, 30:] = np.linspace(100, 200, 40)[:, None, None]
        where = np.zeros((40, 60))
        where[:, 30:] = 1
        own = painting.own_paint(disc, where, np.ones((40, 60), bool), 0.6)
        self.assertLess(np.abs(own - disc)[2:-2, 30:].max(), 4)
        self.assertGreater(own[20, 27].min(), 130)

    def test_sharp_grid(self):
        place = 62.6, 75.5, 55.3, 77.4, 1.4, 0.59
        found = grid.place_of(grid.drawn((62.9, 75.48, 55.1, 77.42, 1.4, 0.59), 1))
        self.assertLess(np.abs(found[:4] - (62.9, 75.48, 55.1, 77.42)).max(), 0.05)
        self.assertAlmostEqual(grid.drawn(place, 4).max(), 0.59, 2)

    def test_specks(self):
        art = Image.new("RGBA", (3, 1), (200, 100, 50, 255))
        art.putpixel((1, 0), (200, 100, 50, 4))
        art = stills.without_specks(art)
        self.assertEqual(art.getpixel((0, 0)), (200, 100, 50, 255))
        self.assertLess(max(art.getpixel((1, 0))[:3]), 16)

    def test_recolor(self):
        noise = np.random.default_rng(1).integers(40, 200, (8, 8, 3)).repeat(4, 0).repeat(4, 1).astype("uint8")
        small = Image.fromarray(noise)
        art = Image.fromarray((noise * 0.5 + 60).astype("uint8")).resize((32 * SCALE, 32 * SCALE), 0).convert("RGBA")
        result = np.asarray(copies.recolor(art, small, np.ones((32, 32), bool)).convert("RGB")).astype(float)
        self.assertLess(np.abs(shrink(result) - noise).mean(), 3)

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

    def test_plate_ground(self):
        # The plate brightens to the right. Hair that reaches the row under the face is filled in.
        x = np.arange(432)
        plate = np.zeros((50, 432, 4), "uint8")
        plate[..., 0], plate[..., 1], plate[..., 3] = x // 4 + 60, x // 5 + 40, 255
        clean = plate[48, :, :3].copy()
        plate[48, FACE[0] + 10 : FACE[2] - 10, :3] = 20
        self.assertLess(np.abs(ground(plate) - clean).max(), 1.5)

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
            source = bytes([2, 3, 4, 128]) * 9
            entry = 3, 3, 3, packfile.marks(source, 3, 3), bytes([6, 7, 8, 64]) * 81
            self.assertNotIn(source, data)
            self.assertEqual(list(packfile.read(io.BytesIO(data))), [entry])
            with self.assertRaises(ValueError):
                compile_pack(folder, ["bad"], [], output)
            self.assertEqual(output.read_bytes(), data)
            glyphs = folder / "glyphs.bin"
            payload = bytes([16]) + bytes([255]) * 32 + bytes([128]) * 4096
            glyphs.write_bytes(
                struct.pack("<III", 1, len(payload), zlib.crc32(payload)) + payload
            )
            compile_pack(folder, [], [(key, file)], output, glyphs)
            fonts = output.read_bytes()
            self.assertEqual(list(packfile.read(io.BytesIO(fonts))), [entry])
            self.assertEqual(fonts[packfile.HEADER.size :], data[packfile.HEADER.size :] + packfile.pack_letters(glyphs.read_bytes()))
            self.assertNotIn(payload[1:33], fonts)

    def test_marks(self):
        """The same sums as in hd.c, one pixel pair after the other"""
        def total(start, values):
            for value in values:
                start = (start ^ value) * 0x9E3779B97F4A7C15 & 0xFFFFFFFFFFFFFFFF
                start ^= start >> 32
            return start

        random = np.random.default_rng(2)
        for w, h in (1, 1), (2, 3), (7, 5), (54, 66):
            data = random.integers(0, 256, w * h * 4, "uint8").tobytes()
            rows = [data[y * w * 4 :][: w * 4] for y in range(h)]
            sums = [total(w, (int.from_bytes(row[x : x + 8], "little") for x in range(0, w * 4, 8))) for row in rows]
            self.assertEqual(packfile.marks(data, w, h), (total(h, sums), sums[h // 4], sums[h // 2], sums[h * 3 // 4]))

    def test_packing(self):
        """Nothing is lost, whatever the size: strips have 64 rows and the last one may be short."""
        random = np.random.default_rng(1)
        for w, h in (1, 1), (5, 63), (17, 64), (16, 65), (33, 200):
            noise = random.integers(0, 256, (h, w, 4), "uint8")
            smooth = (np.add.outer(np.arange(h), np.arange(w))[..., None] * (1, 2, 3, 0)).astype("uint8")
            for image in noise, smooth:
                data = packfile.pack_picture(image.tobytes(), w, h)
                self.assertEqual(packfile.unpack_picture(data, w, h), image.tobytes())
            for bad in data[:-1], data + b"x", data[:2]:
                with self.assertRaises(ValueError):
                    packfile.unpack_picture(bad, w, h)


if __name__ == "__main__":
    unittest.main()
