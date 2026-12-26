"""Synthetic geometry checks for the two-character still."""

import unittest

import numpy as np
from pair_contours import draw, faces
from PIL import Image


class PairContours(unittest.TestCase):
    def test_keep_asymmetric_stroke(self):
        y, x = np.indices((27, 41))
        center = 14 - 4 * (x / 40) ** 3
        line = 215 - 132 * np.exp(-0.5 * ((y - center) / 0.9) ** 2)
        disc = np.repeat(line[..., None], 3, axis=2)
        result = draw(disc, 4)
        self.assertEqual(result.shape, (108, 164, 3))
        dark = (215 - result[..., 0]).clip(0)
        positions = (np.arange(108) + 0.5) / 4 - 0.5
        measured = positions @ dark / dark.sum(axis=0)
        np.testing.assert_allclose(measured.reshape(41, 4).mean(1), center[0], atol=0.3)

    def test_corresponding_crops(self):
        original = Image.new("RGB", (512, 256))
        original.putpixel((175, 67), (255, 0, 0))
        original.putpixel((392, 155), (0, 255, 0))
        larger = original.resize((2048, 1024), Image.Resampling.NEAREST)
        close = faces(larger)
        self.assertEqual(close.size, (1088, 560))
        np.testing.assert_array_equal(close, faces(original).resize(close.size, Image.Resampling.NEAREST))


if __name__ == "__main__":
    unittest.main()
