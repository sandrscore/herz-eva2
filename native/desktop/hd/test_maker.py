"""Checks for the maker's logo and the ring, on a small ring with known shades."""

import unittest

import maker
import numpy as np
from PIL import Image


class Ring(unittest.TestCase):
    def shade(self, far):
        return np.where(far < 40, 60 * np.exp(-(((far - 40) / 8) ** 2)), 15 * np.exp(-(((far - 40) / 5) ** 2)))

    def test_ring(self):
        fine = self.shade(maker.distance(128, 128 * 8)).reshape(128, 8, 128, 8).mean((1, 3))
        disc = np.empty((128, 128, 4), np.uint8)
        disc[..., :3] = 59, 98, 115
        disc[..., 3] = fine.round()
        art = np.asarray(maker.ring(Image.fromarray(disc))).astype(float)
        self.assertEqual(art.shape, (512, 512, 4))
        self.assertTrue((art[..., :3] == (59, 98, 115)).all())
        self.assertTrue((art == art[::-1]).all() and (art == art.transpose(1, 0, 2)).all())
        far = maker.distance(128, 512)
        away = abs(art[..., 3] - self.shade(far))
        self.assertLess(away[abs(far - 40) > 0.5].max(), 4)
        self.assertLess(away.mean(), 0.5)


class Logo(unittest.TestCase):
    def test_line_reaches_both_sides(self):
        """In widescreen the outermost columns go on."""
        runs = maker.LINE[1]
        self.assertEqual((runs[0][0], runs[-1][1]), (0, 512))

    def test_print(self):
        """Words do not run into each other or off the picture."""
        em = maker.face(*maker.PRINT_FACE)["head"].unitsPerEm
        end = 0
        for text, x, _, wide, _, room in maker.PRINT:
            self.assertGreater(x, end)
            end = x + sum(maker.outline(c, *maker.PRINT_FACE)[2] for c in text) / em * wide * room
        self.assertLess(end, 400)


if __name__ == "__main__":
    unittest.main()
