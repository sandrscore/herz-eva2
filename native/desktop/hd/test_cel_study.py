"""Exercise the full-frame tracer without game artwork."""

import unittest
from xml.etree import ElementTree

import cel_study
import numpy as np
import painting


class CelStudy(unittest.TestCase):
    def test_constant_color_at_edges(self):
        pixels = np.full((29, 33, 3), [90, 130, 170], dtype=float)
        np.testing.assert_allclose(cel_study.separate_glow(pixels, painting.GLOW), pixels)

    def test_ink_across_two_fills(self):
        palette = [("base", (155, 170, 225), None), ("shade", (80, 100, 150), None), ("ink", (30, 20, 42), None)]
        data = np.full((40, 60, 3), palette[0][1], dtype=float)
        data[:, 30:] = palette[1][1]
        data[17:21, 4:56] = palette[2][1]
        disc = painting.glow3(data, 1, painting.GLOW)
        labels, alpha = cel_study.segment(cel_study.separate_glow(disc, painting.GLOW), palette)
        svg = cel_study.vectorize(labels, alpha, palette)
        root = ElementTree.fromstring(svg)
        self.assertTrue(root.find("./*[@id='ink']").get("d"))
        self.assertNotIn("<image", svg)
        art = cel_study.render(svg, 2, painting.GLOW)
        self.assertEqual(art.shape, (80, 120, 3))
        self.assertTrue(np.all(art[38, 15:105, 1] < 75))
        np.testing.assert_allclose(art[5, 10], palette[0][1], atol=1)
        np.testing.assert_allclose(art[5, 110], palette[1][1], atol=1)


if __name__ == "__main__":
    unittest.main()
