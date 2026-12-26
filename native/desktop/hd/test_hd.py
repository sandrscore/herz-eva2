"""Synthetic tests. No disc files or prior artwork needed."""

import json
import struct
import unittest
import zlib
from pathlib import Path
from tempfile import TemporaryDirectory

from catalog import cells, digest, members_of, read_image
from pack import compile_pack, pixels
from PIL import Image
from validate import describe


class TestReview(unittest.TestCase):
    def test_records(self):
        header = struct.pack("<4sHHHBx", b"HGPT", 36, 1, 1, 1)
        record = struct.pack("<iHxx8s4h", -1, 1, b"digit", 8, 3, 20, 30)
        self.assertEqual(cells(header + record), [[-1, "digit", 0, 8, 3, 20, 30]])
        with self.assertRaises(ValueError):
            cells(header + record[:-1])

    def test_old_archive(self):
        payload = struct.pack("<4sHHHBx", b"HGPT", 12, 0, 0, 0)
        payload += struct.pack("<2sHHH", b"PP", 20, 2, 1) + b"\x10"
        payload += bytes([255, 0, 0, 128, 0, 255, 0, 64]) + bytes(56)
        archive = struct.pack("<4sHHIII", b"HGAR", 0, 1, 0, 0, len(payload)) + payload
        image, bits, *_ = read_image(members_of(archive)[0].data)
        self.assertEqual(bits, 4)
        self.assertEqual(image.tobytes(), bytes([255, 0, 0, 255, 0, 255, 0, 128]))

    def test_validation(self):
        native = Image.new("RGBA", (10, 10))
        row = {"size": [10, 10], "cells": []}
        with self.assertRaises(ValueError):
            describe(row, native, Image.new("RGBA", (20, 30)))
        art = Image.new("RGBA", (40, 40))
        art.putpixel((7, 36), (255, 255, 255, 255))
        flags = describe(row, native, art)["cells"][0]["flags"]
        self.assertIn("empty cell changed", flags)
        self.assertIn("isolated bottom edge", flags)

    def test_pack(self):
        with TemporaryDirectory() as tmp:
            folder = Path(tmp)
            (folder / "original").mkdir()
            original = Image.new("RGBA", (3, 3), (2, 3, 4, 255))
            key = digest(original.tobytes())
            original.save(folder / "original" / f"{key}-3.png")
            art = Image.new("RGBA", (9, 9), (6, 7, 8, 128))
            file = folder / "art.png"
            art.save(file)
            row = {
                "size": [3, 3],
                "cells": [],
                "rgba": key,
                "refs": {"base": {"reg": "bad", "issue": "mismatch"}},
            }
            (folder / "catalog.js").write_text("const library=" + json.dumps({"rows": [row]}) + ";\n")
            output = folder / "test.hd"
            compile_pack(folder, [], [(key, file)], output)
            data = output.read_bytes()
            self.assertEqual(data[32:68], bytes([2, 3, 4, 128]) * 9)
            self.assertEqual(data[68:], bytes([6, 7, 8, 64]) * 81)
            self.assertEqual(
                struct.unpack("<8s6I", data[:32]),
                (b"EVA2HD01", 1, 3, 3, 3, zlib.crc32(pixels(original)), zlib.crc32(pixels(art))),
            )
            with self.assertRaises(ValueError):
                compile_pack(folder, ["bad"], [], output)
            self.assertEqual(output.read_bytes(), data)


if __name__ == "__main__":
    unittest.main()
