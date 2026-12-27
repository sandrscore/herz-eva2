"""Checks for the loading screen's strip."""

import unittest

import loading
import numpy as np


class Strip(unittest.TestCase):
    def setUp(self):
        self.art = np.asarray(loading.strip((276, 10)).convert("L")).astype(int)

    def test_words_repeat(self):
        step = loading.STEP * loading.SCALE
        self.assertEqual(self.art.shape, (40, 1104))
        self.assertLessEqual(abs(self.art[:, step:] - self.art[:, :-step]).max(), 1)

    def test_gap_between_words(self):
        scale = loading.SCALE
        self.assertLess(self.art[:, 89 * scale : 92 * scale].max(), 16)
        self.assertGreater(self.art[:, : 88 * scale].max(0).min(), 16)

    def test_strokes_are_solid(self):
        """Where strokes and serifs lie over each other, they do not cancel out."""
        x = (31.4 + loading.SHIFT) * loading.SCALE
        self.assertGreater(self.art[8:32, int(x)].min(), 240)


if __name__ == "__main__":
    unittest.main()
