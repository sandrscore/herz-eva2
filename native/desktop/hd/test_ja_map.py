"""Checks for the street map, on lines with known places."""

import unittest

import ja_map
import numpy as np


class Map(unittest.TestCase):
    def setUp(self):
        self.disc = np.zeros((90, 100, 3))
        self.disc[..., 1] = 60
        a, b = np.array([20.0, 15.0]), np.array([70.0, 71.0])
        place, cover = ja_map.covered((100, 90), a, b, 1.5)
        large = np.zeros((360, 400))
        large[place] = cover
        self.line = large
        small = large.reshape(90, 4, 100, 4).mean((1, 3))[..., None]
        self.disc += small * (255 - self.disc)
        self.disc[80, 10:90] = 255
        self.disc[5:75, 85] = 255

    def test_lines_are_found_once(self):
        ink = ((self.disc[..., 0] - 2) / 253).clip(0, 1)
        rows, columns = ja_map.straight(ink, ja_map.RUN[0]), ja_map.straight(ink.T, ja_map.RUN[1]).T
        self.assertEqual((rows.sum(), columns.sum()), (80, 70))
        lines, left = ja_map.slanted(np.where(rows | columns, 0, ink))
        self.assertEqual(len(lines), 1)
        self.assertLess(left.max(), ja_map.INK)
        start, end, width, shade = lines[0]
        self.assertAlmostEqual(width, 1.5, delta=0.1)
        self.assertEqual(shade, 1)
        # Both ends lie on the line that was drawn.
        for spot in (start, end):
            self.assertAlmostEqual((spot[1] - 15) / 56, (spot[0] - 20) / 50, delta=0.005)

    def test_drawing(self):
        art, _ = ja_map.draw(self.disc)
        self.assertEqual(art.shape, (360, 400, 3))
        self.assertTrue((art[320:324, 40:360] == 255).all())
        self.assertLess(np.abs(art[60:270, :300, 0] - 255 * self.line[60:270, :300]).mean(), 1)
        self.assertLess(np.abs(art[10:40, 10:40, 1] - 60).max(), 1)


if __name__ == "__main__":
    unittest.main()
