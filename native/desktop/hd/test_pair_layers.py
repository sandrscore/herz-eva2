"""Synthetic swatches for the layered color and sepia drawings."""

import unittest

import numpy as np
from pair_layers import finish, paint


class PairLayers(unittest.TestCase):
    def test_hidden_color_cannot_bleed_into_visible_paint(self):
        disc = np.full((17, 32, 3), [120, 80, 30], dtype=float)
        weight = np.ones((17, 32))
        weight[:, 16:] = 0
        disc[:, 16:] = [255, 255, 255]
        painted = paint(disc, weight, 1.35, 4)
        np.testing.assert_allclose(painted, np.full_like(painted, [120, 80, 30]))

    def test_broad_shading_without_checkerboard(self):
        y, x = np.indices((32, 48))
        disc = np.full((32, 48, 3), 130.0)
        disc += (((x + y) % 2) * 36 - 18)[..., None]
        art = np.full((128, 192, 3), 100.0)
        result = np.asarray(finish(art, disc, 4))
        self.assertGreater(result.mean(), 110)
        self.assertLess(result[12:-12, 12:-12].std(), 1)


if __name__ == "__main__":
    unittest.main()
