"""Checks for the battle display and its lettering."""

import unittest
from types import SimpleNamespace

import battle_hud
import numpy as np
from fitting import bounds, depths, moved
from hud_letters import fit, nimbus, squared, word
from hud_picture import BOLD, NARROW, NARROW_BOLD, REGULAR, ROMAN, box, inset, path


def spelled(text, face, size=None):
    return word(None, text, face, size)


def covered(letters, size, heavy=0.0):
    return np.max([(depths(shape, size) + heavy + 0.5).clip(0, 1) for shape in letters], 0)


class Shapes(unittest.TestCase):
    def test_inset_moves_every_side(self):
        steps = [(0, 0), (20, 0), (20, 20), (10, 20), (10, 10), (0, 10)]
        want = [(2, 2), (18, 2), (18, 18), (12, 18), (12, 8), (2, 8)]
        self.assertTrue(np.allclose(inset(steps, 2), want))

    def test_round_corners_stay_inside(self):
        data = path(box(0, 0, 10, 6), 3)
        self.assertEqual(data.count("C"), 4)
        self.assertTrue(data.endswith("Z"))

    def test_digits_have_their_segments(self):
        for digit, count in enumerate((6, 2, 5, 5, 4, 5, 6, 3, 7, 6)):
            shapes = []
            page = SimpleNamespace(shape=lambda points, color, to=shapes: to.append(points))
            battle_hud.seven(page, digit, 20, 1, 12, 20, 2, "#fff")
            self.assertEqual(len(shapes), count)
            corners = np.concatenate(shapes)
            self.assertGreaterEqual(corners[:, 0].min(), 8)
            self.assertLessEqual(corners[:, 0].max(), 20)

    def test_digits_have_one_height(self):
        for digit in range(10):
            shapes = []
            page = SimpleNamespace(shape=lambda points, color, to=shapes: to.append(points))
            battle_hud.seven(page, digit, 20, 1, 12, 20, 2, "#fff")
            corners = np.concatenate(shapes)
            self.assertAlmostEqual(corners[:, 1].min(), 1, delta=0.45)
            self.assertAlmostEqual(corners[:, 1].max(), 21, delta=0.45)

    def test_a_flat_shape_keeps_its_middle_and_its_surroundings(self):
        share = np.zeros((20, 20))
        share[6:14, 6:14] = 1
        art = battle_hud.smooth(share)
        self.assertGreater(art[28:52, 28:52].min(), 0.999)
        self.assertLess(art[:18].max(), 1e-6)
        self.assertAlmostEqual(art.mean(), share.mean(), delta=0.01)


class Letters(unittest.TestCase):
    def laid(self, letters, sx, sy, x, y):
        return [moved(shape, sx, sy, x, y) for shape in letters]

    def test_a_word_is_found_where_it_is(self):
        letters = spelled("REI", "SansNarrow-Regular")
        there = self.laid(letters, 11, 13, 4, 16)
        found, heavy, off = fit(letters, covered(there, (40, 20), 0.2))
        self.assertLess(off, 0.06)
        self.assertAlmostEqual(heavy, 0.2, delta=0.1)
        for a, b in zip(found, there, strict=True):
            self.assertLess(np.abs(np.subtract(bounds(a), bounds(b))).max(), 0.35)

    def test_the_width_of_a_space_is_free(self):
        letters = spelled("AB CD", "Sans-Bold")
        there = self.laid(letters, 9, 10, 3, 14)
        there[2:] = self.laid(there[2:], 1, 1, 4, 0)
        found, _, off = fit(letters, covered(there, (56, 18)), breaks=[2])
        self.assertLess(off, 0.06)
        self.assertAlmostEqual(bounds(found[2])[0], bounds(there[2])[0], delta=0.4)

    def test_letters_keep_apart(self):
        # The disc's word has lost its I, as in a smear of a few pixels.
        letters = spelled("TIO", "Sans-Bold")
        there = self.laid([letters[0], letters[2]], 9, 10, 3, 14)
        found, *_ = fit(letters, covered(there, (36, 18)))
        for a, b in zip(found, found[1:], strict=False):
            self.assertGreater(bounds(b)[0] - bounds(a)[2], -0.8)

    def test_a_slant_keeps_the_baseline(self):
        (plain,), (leaning,) = spelled("I", "Roman-Bold"), word(None, "I", "Roman-Bold", slant=0.2)
        self.assertAlmostEqual(bounds(plain)[0], bounds(leaning)[0], delta=0.01)
        self.assertAlmostEqual(bounds(leaning)[2] - bounds(plain)[2], 0.2, delta=0.01)

    def test_faces_have_every_letter_of_the_display(self):
        for char in "EVAPRODUCTIONMLSYG0123456789HNGTRJ.":
            shape, advance = squared(char, 5.6, 13, 1.9)
            self.assertTrue(shape)
            self.assertGreater(advance, 1)
        for style in (NARROW, BOLD, NARROW_BOLD, REGULAR, ROMAN):
            self.assertAlmostEqual(-bounds(nimbus("H", style)[0])[1], 1, delta=0.02)


if __name__ == "__main__":
    unittest.main()
