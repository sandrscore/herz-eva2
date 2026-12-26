"""Check edge-touching masks and lighting separation without the disc."""

import unittest

import numpy as np
from pair_study import contour, coverage, pigment


class PairStudy(unittest.TestCase):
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
