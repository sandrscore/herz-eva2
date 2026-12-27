"""Checks for the glows and the fades of rooms.py, which must not pass through the models."""

import unittest
from unittest import mock

import numpy as np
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


if __name__ == "__main__":
    unittest.main()
