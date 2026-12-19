"""Small synthetic fixtures for the live trace reader."""
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from tools.native_replay import bursts, call_site, face_presses, post_battle_ticks, read_trace, sample_pad


class Replay(unittest.TestCase):
    def setUp(self):
        folder = TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.path = Path(folder.name) / "trace"
        self.path.write_text(
            "# window 1.33333\n"
            "1 1069d4 0000000 0 0 00000001 1 100\n"
            "2 10cc14 1f31770 0 0 00000002 2 200\n"
            "19 1069d4 0000000 16 0 00000003 3 300\n"
            "36 1069d4 0000000 32 0 00000004 4 400\n"
            "37 1069d4 0000000 32 0 00000005 5 500\n"
            "54 1069d4 0000000 48 0 00000006 6 600\n"
            "55 1069d4 0000000 48 0 00000007 7 6")
        self.draws = read_trace(self.path)

    def test_burst_indices_exclude_truncated_final_record(self):
        self.assertEqual(len(self.draws), 6)
        self.assertEqual(list(bursts(self.draws, 0)), [2, 5])
        self.assertEqual(list(bursts(self.draws, 3)), [5])

    def test_pad_samples_only_main_loop_and_uses_last_read(self):
        self.path.write_text(
            "# pad-record-v1\n"
            "2 ff ff 80 80 80 80\n"
            "3 ff bf 80 80 80 80\n"
            "3 ff df 80 80 80 80\n")
        samples = sample_pad(self.path, self.draws)
        self.assertEqual([t for t, _ in samples], [1, 3, 4, 5, 6])
        self.assertIsNone(samples[0][1])
        self.assertEqual(samples[1][1], bytes.fromhex("ff df 80 80 80 80"))
        self.assertEqual(samples[-1][1], samples[1][1])

    def test_native_resume_address(self):
        native = self.draws[0]._replace(ra=0x1657EC)
        self.assertEqual(call_site(native), call_site(self.draws[0]))
        wrapper = self.draws[1]._replace(caller=0x1657EC)
        self.assertEqual(call_site(wrapper), (0x10CC14, 0x1657EC))
        self.path.write_text("1 ff df 80 80 80 80\n")
        self.assertEqual(len(sample_pad(self.path, [native, wrapper])), 1)

    def test_face_presses_ignore_analog_changes_and_releases(self):
        self.path.write_text(
            "1 ff ff 80 80 80 80\n"
            "2 ff bf 80 80 80 80\n"
            "3 ff bf 81 80 80 80\n"
            "4 ff ff 81 80 80 80\n"
            "5 ff df 81 80 80 80\n")
        self.assertEqual(list(face_presses(self.path)), [(2, 0x40), (5, 0x20)])

    def test_post_battle_requires_ordered_wrapper_calls(self):
        battle = self.draws[1]._replace(caller=0x1F31770)
        free = battle._replace(caller=0x1F760E0, tick=4)
        self.assertEqual(post_battle_ticks([battle, self.draws[2], free]), (2, 4))
        self.assertIsNone(post_battle_ticks([free, battle]))
        self.assertIsNone(post_battle_ticks([battle, free._replace(ra=0x1657EC)]))

    def test_incomplete_interior_record_is_an_error(self):
        self.path.write_text("1 1069d4 0000000\n")
        with self.assertRaises(ValueError):
            read_trace(self.path)


if __name__ == "__main__":
    unittest.main()
