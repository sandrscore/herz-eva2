"""Check edge-touching masks and lighting separation without the disc."""

import unittest

import numpy as np
from pair_study import contour, coverage, pigment, restore


class PairStudy(unittest.TestCase):
    def test_restore_thin_line_and_suppress_checkerboard(self):
        y, x = np.indices((31, 41))
        base = np.full((31, 41, 3), 150.0)
        disc = base.copy()
        disc[14:16, 6:35] -= 45
        disc += (2 * ((x + y) % 2) - 1)[..., None] * 8
        art = restore(disc, np.full((124, 164, 3), 150.0), 4)
        sampled = art.reshape(31, 4, 41, 4, 3).mean((1, 3))
        self.assertLess(sampled[14:16, 10:30].mean(), 110)
        self.assertLess(sampled[3:10].std(), 1)

    def test_keep_existing_subpixel_detail(self):
        art = np.tile([60.0, 60, 120, 120], (24, 8))[..., None].repeat(3, axis=2)
        disc = np.full((6, 8, 3), 90.0)
        np.testing.assert_array_equal(restore(disc, art.copy(), 4), art)

    def test_border_and_hole(self):
        field = np.full((32, 40), 200.0)
        field[:22, 7:35] = 0
        field[7:15, 15:21] = 200
        alpha = coverage(contour(field, 100), (40, 32), 4)
        self.assertEqual(alpha[0, 80], 1)
        self.assertEqual(alpha[42, 70], 0)
        self.assertEqual(alpha[-1, 80], 0)
        self.assertEqual(alpha[42, 100], 1)

    def test_separate_pigment(self):
        weights = np.zeros((16, 16))
        weights[:, :8] = 1
        for color in ([245, 251, 255], [180, 126, 70]):
            image = weights[:, :, None] * color
            paint = pigment(image, weights)
            np.testing.assert_allclose(paint[8, 8], color)


if __name__ == "__main__":
    unittest.main()
