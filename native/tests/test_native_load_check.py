"""Synthetic on-card state and a sparse RAM dump."""
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from tools.native_load_check import SIZE, STATE, check


class LoadCheck(unittest.TestCase):
    def setUp(self):
        folder = TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        root = Path(folder.name)
        self.source, self.run = root / "source", root / "run"
        self.slot = Path("mc0/save")
        save = (0x20030729).to_bytes(4, "little") + bytes(SIZE - 5) + b"X"
        for base in (self.source, self.run):
            (base / "mc0").mkdir(parents=True)
            (base / self.slot).write_bytes(save)
            (base / "mc1").mkdir()
            (base / "mc1/icon").write_bytes(b"icon")
        self.ram = root / "ram"
        with self.ram.open("wb") as stream:
            stream.truncate(32 << 20)
            stream.seek(STATE)
            stream.write(save)

    def test_full_state(self):
        self.assertEqual(check(self.source, self.run, self.ram, self.slot), 2)
        with self.ram.open("r+b") as stream:
            stream.seek(STATE + SIZE - 1)
            stream.write(b"Y")
        with self.assertRaisesRegex(ValueError, "1 state byte"):
            check(self.source, self.run, self.ram, self.slot)

    def test_other_card_changes(self):
        (self.run / "mc1/icon").write_bytes(b"edit")
        with self.assertRaisesRegex(ValueError, "changed"):
            check(self.source, self.run, self.ram, self.slot)
        (self.run / "mc1/new").touch()
        with self.assertRaisesRegex(ValueError, "added or removed"):
            check(self.source, self.run, self.ram, self.slot)
