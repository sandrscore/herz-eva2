"""Synthetic review tests. Run with test_hd.py via unittest discovery."""

import io
import struct
import subprocess
import unittest
import zlib
from pathlib import Path
from tempfile import TemporaryDirectory
from xml.etree import ElementTree as ET

import signs
import status_art
from audit_pack import audit, differences
from hud import story_references
from PIL import Image
from validate import describe


class ReviewTests(unittest.TestCase):
    def test_shared_background(self):
        rows = [
            {"archive": "MAP/MAP08.HAR", "rgba": "shared", "size": [512, 448]},
            {"archive": "EVENT/A.HAR", "rgba": "shared", "size": [512, 448]},
            {"archive": "IM/B.HAR", "rgba": "scene", "size": [512, 256]},
            {"archive": "EVENT/A.HAR", "rgba": "card", "size": [80, 100]},
            {"archive": "MAP/MAP09.HAR", "rgba": "map", "size": [512, 448]},
            {"archive": "IM/C.HAR", "error": "no image"},
        ]
        self.assertEqual(story_references(rows), {"shared", "scene"})

    def test_transparency(self):
        hidden = bytes([255, 0, 0, 0])
        clear = bytes(4)
        opaque = bytes([12, 34, 56, 128])
        self.assertEqual(differences(hidden, clear * 4, 1, 1, 2)["rgb"], 0)
        self.assertEqual(differences(opaque, clear * 4, 1, 1, 2)["lost"], 1)
        self.assertEqual(differences(clear, opaque * 4, 1, 1, 2)["gained"], 1)

    def test_checksums(self):
        with TemporaryDirectory() as tmp:
            f = Path(tmp) / "preview.hd"
            a = bytes([1, 2, 3, 128])
            b = a * 4
            header = struct.pack(
                "<8s6I", b"EVA2HD01", 1, 1, 1, 2, zlib.crc32(a), zlib.crc32(b)
            )
            f.write_bytes(header + a + b)
            report = {"example": {"scale": 2}}
            (record,) = audit(f, report, {})
            self.assertEqual(record["rgb"], 0)
            for bad in (
                header + a + bytes(16),
                header + a + b[:-1],
                header + a + b + b"x",
            ):
                f.write_bytes(bad)
                with self.assertRaises(ValueError):
                    list(audit(f, report, {}))

    def test_mouth(self):
        image = Image.new("RGBA", (6, 6))
        image.putpixel((3, 3), (255, 255, 255, 255))
        cells = [[-1, "f", 0, 0, 0, 6, 6]]
        cells.extend([[-1, "f", i, 0, 0, 3, 3] for i in range(1, 7)])
        cells.append([-1, "f", 7, 150, 146, 137, 89])
        row = {
            "size": [6, 6],
            "archive": "FACE/F01_01_2.HAR",
            "member": "f01_01_2.zpt",
            "cells": cells,
        }
        checked = describe(
            row, image, image.resize((12, 12), Image.Resampling.NEAREST)
        )["cells"]
        self.assertEqual(len(checked), 7)
        self.assertEqual(checked[1]["native"], [3, 3, 4, 4])
        self.assertEqual(row["cells"][1][-1], 3)

    def test_shop_boundary(self):
        window = Image.new("RGBA", (128, 128), (90, 166, 217, 255))
        other = Image.new("RGBA", (512, 512), (218, 111, 47, 255))
        other.putpixel((333, 314), (12, 34, 56, 255))
        svg = signs.shop(window, other)
        png = subprocess.check_output(["rsvg-convert"], input=ET.tostring(svg))
        result = Image.open(io.BytesIO(png)).convert("RGBA")
        box = (248, 148, 512, 408)
        self.assertEqual(result.crop(box).tobytes(), other.crop(box).tobytes())
        self.assertEqual(result.getpixel((0, 0))[3], 0)
        with self.assertRaises(ValueError):
            signs.shop(window, window)

    def test_programmatic_masters(self):
        original = Image.new("RGBA", (180, 340), (6, 9, 10, 255))
        empty = Image.new("RGBA", (720, 1360))
        self.assertIs(status_art.complete("stface01", original, empty), empty)
        pen = status_art.complete("stface16", original, empty)
        for x in (32, 90, 155):
            self.assertEqual(pen.getpixel((4 * x, 1359))[3], 255)
        self.assertEqual(pen.getpixel((0, 1359))[3], 0)
        jacket = status_art.complete("stface13", original, empty)
        self.assertEqual(jacket.getpixel((4 * 48, 4 * 290)), (6, 9, 10, 255))
        svg = signs.shop(Image.new("RGBA", (128, 128)))
        self.assertEqual(svg.get("width"), "512")
        self.assertIn("年中無休", [node.text for node in svg.iter("title")])


if __name__ == "__main__":
    unittest.main()
