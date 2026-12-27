"""Checks for the glows and the fades of rooms.py, which must not pass through the models, and for prints.py."""

import unittest
from unittest import mock

import numpy as np
import prints
import rooms
from PIL import Image
from upscale import pixels, shrink


class Glows(unittest.TestCase):
    def setUp(self):
        across = 128 + 100 * np.sin(np.arange(64) / 64 * 2 * np.pi)
        self.band = np.empty((16, 64, 4), np.uint8)
        self.band[..., :3] = across[:, None]
        self.band[..., 3] = np.linspace(0, 255, 16)[:, None]

    def test_colors_and_fade_stay(self):
        art = pixels(rooms.evenly("", Image.fromarray(self.band)))
        self.assertEqual(art.shape, (64, 256, 4))
        self.assertLess(abs(shrink(art) - self.band).max(), 8)

    def test_bands_have_no_seam(self):
        with mock.patch.object(rooms, "BANDS", {"abc"}):
            art = pixels(rooms.evenly("abc", Image.fromarray(self.band)))
        self.assertEqual(art.shape, (64, 256, 4))
        self.assertLessEqual(abs(art[:, 0] - art[:, -1]).max(), abs(np.diff(art, axis=1)).max() + 1)

    def test_each_picture_has_one_treatment(self):
        self.assertFalse(rooms.GLOWS & (rooms.SMOKE | rooms.LEAVE))
        self.assertFalse(rooms.SMOKE & rooms.LEAVE)


class Prints(unittest.TestCase):
    def test_only_the_print_is_drawn(self):
        paper = Image.new("RGBA", (256, 256), (245, 245, 240, 255))
        paper.paste((245, 245, 240, 90), (200, 0, 256, 60))
        art = paper.resize((1024, 1024), 0)
        for name, box in (("55235c", (0, 128, 150, 256)), ("4fdda8", (117, 62, 177, 69))):
            done = np.asarray(prints.drawn(name, paper, art)).astype(int)
            off = abs(done - np.asarray(art)).max(2)
            self.assertGreater(off.max(), 60)
            left, top, right, bottom = (v * 4 for v in box)
            off[top:bottom, left:right] = 0
            self.assertEqual(off.max(), 0)

    def test_a_digit_always_looks_the_same(self):
        size = 40, 20
        ink = []
        for at in (10, 25):
            body = prints.number("8", at, 5, prints.DIGIT, prints.INK, prints.WEIGHT)
            ink.append(np.asarray(prints.draw(prints.sheet(body, 8, size)))[..., 3])
        self.assertTrue((ink[0][:, 40:120] == ink[1][:, 160:240]).all())


if __name__ == "__main__":
    unittest.main()
