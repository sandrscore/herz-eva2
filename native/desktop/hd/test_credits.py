"""Checks for the credits."""

import unittest

import credits
import numpy as np
from fitting import Part, bounds, coverage, moved

SQUARE = [Part(([(0.1, -0.9, "line"), (0.9, -0.9, "line"), (0.9, -0.1, "line"), (0.1, -0.1, "line")],))]


class Setting(unittest.TestCase):
    def test_spaces_are_the_widest_gaps(self):
        ink = np.zeros((4, 60))
        for left, right in ((3, 12), (20, 28), (30, 40), (52, 55)):
            ink[1:3, left:right] = 1
        self.assertEqual(credits.split(ink, "a bc d"), [(3, 11), (20, 39), (52, 54)])

    def test_japanese_gets_an_even_pitch(self):
        places = [10.4, 31.7, 54.2, 75.9]
        fitted = [moved(SQUARE, 21.5, 21.5, x, 31) for x in places]
        letters = credits.evened([SQUARE] * 4, fitted, 21.5, 31)
        lefts = [bounds(shape)[0] for shape in letters]
        self.assertLess(np.ptp(np.diff(lefts)), 1e-6)
        self.assertLess(max(abs(a - bounds(b)[0]) for a, b in zip(lefts, fitted, strict=True)), 0.6)

    def test_latin_is_squeezed_into_even_squares(self):
        bar = moved(SQUARE, 0.3, 1, 0.35)
        shapes = [SQUARE, bar, SQUARE, SQUARE, bar]
        middles = [17 + 15.5 * i for i in range(5)]
        wide = [21.5 if shape is bar else 0.98 * 15.5 / 0.8 for shape in shapes]
        places = [moved(s, w, 21.5, m - w / 2, 31) for s, w, m in zip(shapes, wide, middles, strict=True)]
        disc = sum(coverage(shape, (100, 40)) for shape in places)
        letters = credits.pitched(shapes, disc, 21.5, 31)
        found = [sum(bounds(shape)[::2]) / 2 for shape in letters]
        np.testing.assert_allclose(found, middles, atol=0.3)


class Glow(unittest.TestCase):
    def test_matches_the_disc_beside_a_line(self):
        """The rule under a heading: the disc's alpha at 1, 3, 5, 7 and 9 pixels from it."""
        ink = np.zeros((24 * 4, 256 * 4))
        x, y, w, h = (v * 4 for v in credits.RULE)
        ink[y : y + h, x : x + w] = 1
        alpha = np.asarray(credits.composed(ink, credits.RULE_GLOW).convert("RGBa").reduce(4))[..., 3].astype(int)
        for row, disc in ((10, 149), (8, 120), (6, 88), (4, 52), (2, 12)):
            self.assertLess(abs(alpha[row, 128] - disc), 16)
        self.assertEqual(alpha[11, 128], 255)


if __name__ == "__main__":
    unittest.main()
