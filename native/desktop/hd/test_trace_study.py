"""Synthetic selections for the offline drawing assistant."""

import unittest

import numpy as np
import painting
from trace_study import islands, rails, strokes


class TraceStudy(unittest.TestCase):
    def test_closed_regions(self):
        field = np.full((40, 60), 180.0)
        field[5:15, 10:42] = 30
        field[20:35, 15:45] = 120
        field[:12, 50:] = 35
        _, layers = painting.read("\n".join(islands(field)))
        self.assertEqual(len(layers), 2)
        self.assertTrue(all(not k.line for k in layers))

    def test_parallel_strokes(self):
        y, x = np.indices((60, 45))
        field = 160 - sum(75 * np.exp(-((y - x * 0.4 - c) ** 2) / 2) for c in (10, 24))
        _, layers = painting.read("\n".join(strokes(field)))
        self.assertEqual(len(layers), 2)
        for k, c in zip(layers, (10, 24), strict=True):
            x, y, width = k.points.T
            self.assertTrue(k.line)
            np.testing.assert_allclose(y, x * 0.4 + c + 0.3, atol=0.75)
            self.assertTrue(np.all(width > 0))

    def test_crossing(self):
        field = np.full((80, 60), 200.0)
        field[40:51] = 90
        field[:, 32:39] = 30
        _, (cross, post) = painting.read("\n".join(rails(field)))
        np.testing.assert_allclose(cross.points[:, 1], [40, 51, 51, 40])
        np.testing.assert_allclose(post.points[:, 0], [32, 39, 39, 32])
        with self.assertRaises(ValueError):
            rails(np.ones_like(field))


if __name__ == "__main__":
    unittest.main()
