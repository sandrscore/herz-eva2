#!/usr/bin/env python3
"""Offline checks for the EVA2 mod tools (needs disc/)."""

import json
import struct
import sys
import tempfile
import unittest
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import eva2_mod  # noqa: E402
from eva2_assets import Archive, PackedFile, Texture, open_archive, read_png, write_png  # noqa: E402

DISC = eva2_mod.DISC_ROOT


@unittest.skipUnless((DISC / "SYS" / "SYSTEM.HAR").is_file(), "needs the extracted disc in disc/")
class AssetTests(unittest.TestCase):
    def test_archives_rebuild_byte_for_byte(self):
        for path in ("SYS/SYSTEM.HAR", "GAME/SCREEN.HAR", "GAME/TITLE.HAR", "BTL/BTL2D.HAR"):
            data = (DISC / path).read_bytes()
            archive = Archive(data)
            self.assertEqual(archive.to_bytes(), data, path)
            for member in archive.members:
                archive.replace(member, member.data)   # recompressed, same content
            again = Archive(archive.to_bytes())
            self.assertEqual([m.data for m in again.members], [m.data for m in Archive(data).members], path)

    def test_textures_reencode_losslessly(self):
        archive = Archive.load(DISC / "GAME/SCREEN.HAR")
        for member in archive.members:
            if member.data[:4] != b"HGPT":
                continue
            texture = Texture(member.data)
            pixels = texture.rgba()
            texture.set_rgba(pixels)
            self.assertEqual(Texture(texture.to_bytes()).rgba(), pixels, member.name)

    def test_sprite_sheets_round_trip_and_take_new_pixels(self):
        archive = Archive.load(DISC / "FREE/STATUS.HAR")
        member = archive.find("status01.zpt")
        self.assertEqual(member.data[:4], b"HGMT")
        texture = Texture(member.data)
        self.assertEqual((texture.width, texture.height), (340, 90))
        # The status window's HGPT copy holds the same image.
        self.assertEqual(texture.rgba(), Texture(Archive.load(DISC / "GAME/SHOP.HAR").find("status01.zpt").data).rgba())
        pixels = bytearray(texture.rgba())
        pixels[0:4] = bytes((255, 0, 0, 255))
        texture.set_rgba(bytes(pixels))
        again = Texture(texture.to_bytes())
        self.assertEqual(again.rgba(), bytes(pixels))
        self.assertEqual(texture.to_bytes()[:texture.pixel_offset], bytes(member.data[:texture.pixel_offset]),
                         "sprite table untouched")

    def test_24bit_plates_round_trip_and_take_new_pixels(self):
        archive = Archive.load(DISC / "GAME/TITLE.HAR")
        member = archive.find("plate01.zpt")
        texture = Texture(member.data)
        self.assertEqual((texture.width, texture.height, texture.bits), (432, 50, 24))
        texture.set_rgba(texture.rgba())
        self.assertEqual(texture.to_bytes(), bytes(member.data))
        red = bytes((255, 0, 0, 255)) * (432 * 50)
        texture.set_rgba(red)
        self.assertEqual(Texture(texture.to_bytes()).rgba(), red)

    def test_batched_edits_match_one_at_a_time(self):
        import eva2_mod
        with tempfile.TemporaryDirectory() as scratch:
            mod_dir = Path(scratch)
            (mod_dir / "mod.json").write_text('{"id": "t"}')
            write_png(mod_dir / "a.png", 4, 4, bytes((255, 0, 0, 255)) * 16)
            write_png(mod_dir / "b.png", 4, 4, bytes((0, 0, 255, 128)) * 16)
            mod = eva2_mod.Mod(mod_dir)
            edits = [{"member": "button01.zpt", "image": "a.png", "at": [2, 2], "mode": "replace"},
                     {"member": "button01.zpt", "image": "b.png", "at": [4, 4], "mode": "over"}]
            one = Archive.load(DISC / "SYS/SYSTEM.HAR")
            for edit in edits:
                eva2_mod.apply_textures([(one, [edit])], mod)
            batched = Archive.load(DISC / "SYS/SYSTEM.HAR")
            eva2_mod.apply_textures([(batched, edits)], mod)
        self.assertEqual(Texture(one.find("button01.zpt").data).rgba(),
                         Texture(batched.find("button01.zpt").data).rgba())

    def test_font_letters_patch_only_ascii(self):
        import eva2_font
        data = (DISC / "SYS/MINCHO.HFT").read_bytes()
        font = eva2_font.Hft(data)
        self.assertEqual((font.width, font.height, font.start, font.size), (22, 22, 0x9E, 61))
        rows = ["1" * 11] + ["0" * 11] * 21
        patched = eva2_font.Hft(eva2_font.apply(data, {"file": "SYS/MINCHO.HFT", "cell": [22, 22], "half": True,
                                                       "glyphs": {"0x41": rows}}))
        self.assertEqual(patched.glyph(0x41 - 0x20)[0], [1] * 22)
        self.assertEqual(patched.glyph(0x41 - 0x20)[1:], [[0] * 22] * 21)
        for index in (0x40 - 0x20, 0x42 - 0x20, 300, 2000):
            self.assertEqual(patched.glyph(index), font.glyph(index))

    def test_png_round_trip(self):
        pixels = bytes(range(256)) * 4
        with tempfile.TemporaryDirectory() as scratch:
            write_png(Path(scratch) / "t.png", 16, 16, pixels)
            width, height, rows = read_png(Path(scratch) / "t.png")
        self.assertEqual((width, height, b"".join(rows)), (16, 16, pixels))

    def test_unsupported_archive_is_rejected(self):
        with self.assertRaises(ValueError):
            Archive.load(DISC / "MAP/MAPDATA.HAR")

    def test_loose_packed_images_open_as_one_member_archives(self):
        # IM/*.ZPT: u32 unpacked size + raw deflate around one HGPT (the heart-labyrinth cards).
        data = (DISC / "IM/IM003558.ZPT").read_bytes()
        packed = open_archive(data)
        self.assertIsInstance(packed, PackedFile)
        self.assertEqual(packed.to_bytes(), data)
        member = packed.find("#0")
        texture = Texture(member.data)
        self.assertEqual((texture.width, texture.height), (512, 448))
        pixels = bytearray(texture.rgba())
        pixels[0:4] = bytes((255, 255, 255, 255))
        texture.set_rgba(bytes(pixels))
        packed.replace(member, texture.to_bytes())
        again = PackedFile(packed.to_bytes())
        self.assertEqual(Texture(again.members[0].data).rgba(), bytes(pixels))
        self.assertIsInstance(open_archive((DISC / "SYS/SYSTEM.HAR").read_bytes()), Archive)


class ElfPatchTests(unittest.TestCase):
    def test_patch_holds_changed_runs_with_addresses_and_originals(self):
        import struct
        header = bytearray(0x200)
        header[0x1C:0x20] = struct.pack("<I", 0x34)
        header[0x2C:0x2E] = struct.pack("<H", 1)
        # one loadable data segment: file 0x100-0x200 at 0x1D2700
        header[0x34:0x54] = struct.pack("<8I", 1, 0x100, 0x1D2700, 0x1D2700, 0x100, 0x100, 6, 0x10)
        original = bytes(header[:0x100]) + "ロード\0".encode("cp932") + bytes(0x100 - 7)
        patched = original[:0x100] + b"Load\0\0\0" + original[0x107:]
        patch, count = eva2_mod.elf_patch(original, patched)
        self.assertEqual(count, 1)
        self.assertEqual(patch[:8], b"E2PATCH1")
        address, length = struct.unpack_from("<II", patch, 12)
        self.assertEqual(address, 0x1D2700)
        self.assertEqual(patch[20:20 + length], original[0x100:0x100 + length])
        self.assertEqual(patch[20 + length:20 + 2 * length], patched[0x100:0x100 + length])
        self.assertEqual(len(patch), 20 + 2 * length)


class ConflictTests(unittest.TestCase):
    def make(self, root, mod_id, manifest, files=None):
        folder = Path(root) / mod_id
        folder.mkdir()
        (folder / "mod.json").write_text(json.dumps({"id": mod_id, "name": mod_id.upper(), **manifest}))
        for name, data in (files or {}).items():
            (folder / name).parent.mkdir(parents=True, exist_ok=True)
            (folder / name).write_bytes(data)
        return eva2_mod.Mod(folder)

    def test_runtime_features_reach_the_overlay(self):
        with tempfile.TemporaryDirectory() as root:
            mod = self.make(root, "m", {"runtime": ["word-wrap"]}, {"disc/SYS/X.BIN": b"x"})
            out = eva2_mod.build([mod], build_root=Path(root) / "out")
            self.assertEqual((out / "eva2.runtime").read_text(), "word-wrap\n")
            plain = self.make(root, "p", {}, {"disc/SYS/X.BIN": b"y"})
            self.assertFalse((eva2_mod.build([plain], build_root=Path(root) / "out") / "eva2.runtime").exists())
            with self.assertRaises(eva2_mod.ModError):
                self.make(root, "bad", {"runtime": ["teleport"]})

    def test_overlaps_are_found_and_the_later_mod_wins(self):
        with tempfile.TemporaryDirectory() as root:
            text = json.dumps({"source": "EVENT/F001.HAR", "format": "evs",
                               "entries": [{"id": "f001.evs:4", "en": "Hello."}, {"id": "f001.evs:6", "en": ""}]})
            a = self.make(root, "a", {"textures": [{"archive": "GAME/SCREEN.HAR", "member": "imwin_00.zpt",
                                                   "image": "x.png"}]},
                          {"text/EVENT/F001.json": text.encode()})
            b = self.make(root, "b", {"textures": [{"archive": "GAME/SCREEN.HAR", "member": "imwin_00.zpt",
                                                   "image": "y.png"},
                                                  {"archive": "GAME/SCREEN.HAR", "member": "imwin_01.zpt",
                                                   "image": "y.png"}]},
                          {"text/EVENT/F001.json": text.encode()})
            c = self.make(root, "c", {}, {"disc/EVENT/F001.HAR": b"whole"})
            d = self.make(root, "d", {"textures": [{"archive": "SYS/SYSTEM.HAR", "member": "button01.zpt",
                                                   "image": "z.png"}]})
            found = eva2_mod.conflicts([a, b, c, d])
            pairs = {(f["first"], f["second"]): f for f in found}
            self.assertEqual(set(pairs), {("a", "b"), ("a", "c"), ("b", "c")})
            self.assertEqual(pairs[("a", "b")]["count"], 2)       # one texture, one translated line
            self.assertFalse(pairs[("a", "b")]["replaced"])
            self.assertTrue(pairs[("a", "c")]["replaced"])         # c replaces the file a edits, later
            names = {"a": "Mod A", "b": "Mod B", "c": "Mod C"}
            self.assertIn("Mod B is applied later and wins", eva2_mod.describe_conflict(pairs[("a", "b")], names))
            self.assertIn("Mod A's changes to it are lost", eva2_mod.describe_conflict(pairs[("a", "c")], names))
            # Order matters: with c first, the others edit on top of c's file instead.
            self.assertFalse({(f["first"], f["second"]): f for f in eva2_mod.conflicts([c, a])}[("c", "a")]["replaced"])


class ValidateTests(unittest.TestCase):
    def test_sprite_edit_moves_only_the_rectangle(self):
        data = Archive.load(DISC / "BTL/BTL2D.HAR").find("b_f00.hpt").data
        edit = {"member": "b_f00.hpt", "mode": "sprite", "sprite": 52, "at": [298, 280], "size": [62, 20]}
        edited = eva2_mod.edited_texture(data, [edit], None)
        at = Texture(data).sprite(52)
        self.assertEqual(struct.unpack_from("<4H", data, at), (298, 270, 62, 20))
        self.assertEqual(struct.unpack_from("<4H", edited, at), (298, 280, 62, 20))
        pixels = Texture(data).pixel_offset
        self.assertEqual(edited[:at] + edited[at + 8:pixels], bytes(data[:at] + data[at + 8:pixels]))
        self.assertEqual(Texture(edited).rgba(), Texture(data).rgba())
        with self.assertRaises(ValueError):
            Texture(data).sprite(69)

    def test_fast_check_catches_what_a_build_would(self):
        with tempfile.TemporaryDirectory() as root:
            folder = Path(root) / "m"
            folder.mkdir()
            write_png(folder / "icon.png", 4, 4, bytes(64))

            def mod(textures):
                (folder / "mod.json").write_text(json.dumps({"id": "m", "textures": textures}))
                return eva2_mod.Mod(folder)

            good = {"archive": "SYS/SYSTEM.HAR", "member": "button01.zpt", "image": "icon.png", "at": [0, 0]}
            eva2_mod.validate(mod([good]))
            for broken in ({**good, "member": "nope.zpt"}, {**good, "image": "missing.png"},
                           {**good, "at": [1000, 0]}, {**good, "at": None},
                           {**good, "archive": "SYS/NOPE.HAR"}, {**good, "mode": "sideways"}):
                with self.assertRaises(eva2_mod.ModError, msg=str(broken)):
                    eva2_mod.validate(mod([broken]))


if __name__ == "__main__":
    unittest.main()
