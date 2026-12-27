"""Checks for the lettering and panels."""

import unittest

import numpy as np
import outlines
import panels
from PIL import Image

CREAM = (253, 241, 141)


def covered(size, *boxes):
    """How much of each pixel some boxes cover."""
    shape = [[(a, b, "line"), (c, b, "line"), (c, d, "line"), (a, d, "line")] for a, b, c, d in boxes]
    return sum(outlines.coverage([o], size) for o in shape).round(6)


class Separation(unittest.TestCase):
    def setUp(self):
        self.cover = covered((40, 60), (10.5, 8.25, 14, 30), (20, 8, 22.5, 30), (30, 12, 50, 14.5))
        ramp = np.linspace(40, 90, 60)[None, :, None] * np.ones((40, 1, 3))
        self.ground = np.dstack([ramp, np.full((40, 60), 255.0)])
        ink = np.array((*CREAM, 255.0))
        self.data = self.ground + self.cover[..., None] * (ink - self.ground)

    def test_ink_and_ground_come_apart(self):
        (part,), ground = panels.separated(self.data, [CREAM])
        self.assertLess(np.abs(part - self.cover).max(), 0.08)
        self.assertLess(np.abs(ground - self.ground).max(), 6)

    def test_boxes_limit_the_ink(self):
        (part,), _ = panels.separated(self.data, [CREAM], (1, [(0, 0, 18, 40)]))
        self.assertGreater(part[:, :18].sum(), 60)
        self.assertEqual(part[:, 18:].sum(), 0)

    def test_enlarged_ground_keeps_a_ramp(self):
        art = panels.enlarged(self.ground).reshape(40, 4, 60, 4, 4).mean((1, 3))
        self.assertLess(np.abs(art - self.ground).max(), 4)

    def test_an_empty_picture_stays_empty(self):
        _, part = panels.single(np.zeros((8, 8, 4)))
        self.assertEqual(part.sum(), 0)


class Cells(unittest.TestCase):
    def test_a_line_stays_in_its_cell(self):
        disc = np.zeros((20, 30, 4), "uint8")
        disc[10:12] = 250, 210, 50, 255
        disc = Image.fromarray(disc)
        art = panels.enlarged(panels.premultiplied(disc))
        self.assertGreater(art[36:40, :, 3].max(), 1)
        panels.separate(art, disc, [(0, 0, 30, 10), (0, 10, 30, 10)])
        self.assertLess(art[:40].max(), 1e-6)
        self.assertGreater(art[42:46, :, 3].min(), 200)


class Letters(unittest.TestCase):
    def test_a_word_in_a_solid_tab_is_a_hole(self):
        cover = covered((40, 80), (2, 2, 70, 30)) - covered((40, 80), (20, 8, 40, 22))
        tab, hole = panels.pieces(cover)
        self.assertEqual((tab[2], hole[2]), (False, True))
        self.assertAlmostEqual(hole[0].sum(), 280)
        self.assertAlmostEqual(tab[0].sum(), 68 * 28)

    def test_a_frame_is_drawn_before_the_word_in_it(self):
        frame = covered((60, 90), (2, 2, 80, 50)) - covered((60, 90), (5, 5, 77, 47))
        word = covered((60, 90), (20, 15, 30, 30))
        found = [(spot, hole) for _, spot, hole in panels.pieces(frame + word)]
        self.assertEqual(found, [((-1, -1), False), ((2, 2), True), ((17, 12), False)])

    def test_contour_keeps_a_thin_stroke_and_a_narrow_gap(self):
        thin = panels.contoured(covered((20, 20), (9.75, 3, 10.25, 17)))[..., 0]
        self.assertGreater(thin[40, 38:42].max(), 0.3)  # It covers a quarter of two pixels.
        gap = covered((20, 20), (4, 3, 16, 17)) - covered((20, 20), (9.8, 5, 10.2, 15))
        art = panels.contoured(gap)[..., 0]
        self.assertLess(art[40, 38:43].min(), 0.7)  # Its two pixels are covered by 0.8.
        self.assertGreater(art[40, 26], 0.98)
        self.assertLess(panels.contoured(gap)[:8].max(), 0.02)


class English(unittest.TestCase):
    PATCH = {"rect": [4, 3, 70, 18], "text": "ARMOR", "fill": "#000000", "color": "#f9d22f", "size": 12, "pad": 0}

    def test_larger_words_shrink_to_the_translation(self):
        small, size = panels.words(self.PATCH, 1)
        large, (w, h) = panels.words(self.PATCH, 4)
        self.assertEqual((w, h), (size[0] * 4, size[1] * 4))
        small = panels.premultiplied(Image.frombytes("RGBA", size, small))
        large = panels.premultiplied(Image.frombytes("RGBA", (w, h), large))
        large = large.reshape(size[1], 4, size[0], 4, 4).mean((1, 3))
        self.assertGreater(small.max(), 200)
        self.assertLess(np.abs(small - large).mean(), 4)

    def test_only_the_rectangle_changes(self):
        disc = Image.new("RGBA", (90, 30), (10, 20, 30, 255))
        plain, set_ = (np.asarray(panels.english(disc, [self.PATCH], scale)) for scale in (None, 1))
        self.assertTrue((plain[3:21, 4:74] == (0, 0, 0, 255)).all())
        self.assertGreater(set_[3:21, 4:74, 0].max(), 200)
        for art in (plain, set_):
            self.assertTrue((art[:3] == (10, 20, 30, 255)).all())
            self.assertTrue((art[:, 74:] == (10, 20, 30, 255)).all())


if __name__ == "__main__":
    unittest.main()
