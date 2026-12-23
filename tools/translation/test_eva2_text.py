#!/usr/bin/env python3
"""Offline checks for the EVA2 text tools (needs disc/)."""

import glob
import sys
import unittest
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import eva2_text  # noqa: E402
from eva2_assets import Archive  # noqa: E402
from formats import Bind, Evs, Mw, TextChunk, sjis_strings  # noqa: E402
from textcodec import check, layout, width  # noqa: E402

DISC = eva2_text.DISC_ROOT
HAVE_DISC = (DISC / eva2_text.IMTEXT).is_file()


class CodecTests(unittest.TestCase):
    def test_width_counts_ascii_half_and_icons_full(self):
        self.assertEqual(width("abc"), 3)
        self.assertEqual(width("あい"), 4)
        self.assertEqual(width("Press %1i now$m"), 12)

    def test_filled_codes_reserve_their_longest_text(self):
        # exampleSCs/shinjiHospitalMessage.png: "$l" took no room, so the game wrapped "th|e".
        self.assertEqual(width("$l has"), 13)
        self.assertEqual(layout("$l has been discharged from the hospital.", "▽", 34, 3, False),
                         "$l has been discharged from\nthe hospital.")

    def test_percent_signs_become_full_width_in_game_text(self):
        # exampleSCs/engNoSpaceNumbers.png: "20% of" drew "20of".
        entry = {"id": "1:0", "en": "20% of 50%... %1i"}
        self.assertEqual(eva2_text.game_text("imtext", entry).decode("cp932"), "20％ of 50％... %1i")
        self.assertEqual(eva2_text.game_text("prog", {"en": "%3D%% %s"}), b"%3D%% %s")

    def test_filled_lines_stay_whole_for_the_runtime_word_wrap(self):
        # exampleSCs/showedItemENG.png: breaks for the longest fills split "Hikari showed / Shinji / Necklace."
        self.assertEqual(layout("$a showed $b $o.", "$n", 34, 3, False), "$a showed\n$b\n$o.")
        self.assertEqual(layout("$a showed $b $o.", "$n", 34, 3, False, runtime_wrap=True), "$a showed $b $o.")
        # Not when its longest form would run onto the next page: the pages stay as they were.
        text = "One.\nTwo.\n$a showed $b $o."
        self.assertEqual(layout(text, "$n", 34, 3, False, runtime_wrap=True), layout(text, "$n", 34, 3, False))
        # Lines without fills are wrapped as before.
        plain = "one two three four five six seven eight nine ten"
        self.assertEqual(layout(plain, "$n", 20, 3, False, runtime_wrap=True), layout(plain, "$n", 20, 3, False))

    def test_layout_wraps_and_pages(self):
        text = layout("one two three four five six seven eight nine ten eleven twelve\n\nnext page",
                      "▽", 20, 2, True)
        self.assertEqual(text, "one two three four\nfive six seven eight▽\nnine ten eleven\ntwelve▽\nnext page\n")
        for line in text.split("\n"):
            self.assertLessEqual(width(line.replace("▽", "")), 20)

    def test_secrets_pages_repeat_the_header_and_keep_paragraphs_whole(self):
        # 12-line window: 2 header lines and a blank leave 9 lines of 40 units per page.
        first = "  " + " ".join(["word"] * 50)            # 7 lines
        second = "  " + " ".join(["more"] * 20)           # 3 lines: does not fit after the first
        text = eva2_text.info_layout(f"Topic: Public\nInfo code: AB12\n\n{first}\n{second}\n\nForced page.")
        pages = text.split("$n\n")
        self.assertEqual(len(pages), 3)
        for page in pages:
            lines = page.split("\n")
            self.assertEqual(lines[:3], ["Topic: Public", "Info code: AB12", ""])
            self.assertLessEqual(len(lines), 12)
            self.assertTrue(all(width(line) <= 40 for line in lines))
        self.assertTrue(pages[0].split("\n")[3].startswith("  word"), "paragraph indent kept")
        self.assertTrue(pages[1].split("\n")[3].startswith("  more"), "second paragraph moved whole")
        self.assertEqual(pages[2].split("\n")[3:], ["Forced page."])

    def test_layout_counts_lines_per_box_around_m(self):
        # The narration after $m opens its own box, so three spoken lines plus narration stay one page.
        text = layout("one\ntwo\nthree$m\nnarration", "$n", 20, 3, False)
        self.assertEqual(text, "one\ntwo\nthree$m\nnarration")
        self.assertEqual(layout("a\nb\nc\nd$m\nn", "$n", 20, 3, False), "a\nb\nc$n\nd$m\nn")

    def test_layout_breaks_overlong_words_and_normalizes_quotes(self):
        self.assertEqual(layout("“abcdefghij”", "$n", 6, 3, False), '"abcde\nfghij"')

    def test_check_finds_lost_icons_and_codes(self):
        self.assertEqual(check("%1iボタン$a", "Press %1i$a"), [])
        self.assertTrue(check("%1iボタン", "Press the button"))
        self.assertTrue(check("あ$aい", "no code"))
        self.assertTrue(check("あ", "emoji \U0001F600"))
        self.assertEqual(check("\x16\x01移動\u3000\x16\x02終了", "\x16\x01Move  \x16\x02Exit"), [])
        self.assertTrue(check("\x16\x01移動\u3000\x16\x02終了", "\x16\x01Move  Exit"))

    def test_scan_finds_strings_after_tables_and_raw_icons(self):
        cancel = "キャンセル".encode("cp932")
        # BATTLE.BIN 0x62770: a table of shorts runs straight into the radial menu's キャンセル.
        table = bytes.fromhex("0000feff0200feff") + cancel + bytes(6)
        self.assertEqual(sjis_strings(table), [(8, cancel)])
        # The tail of an unaligned string is not a string of its own.
        unaligned = "アンビリカルケーブル".encode("cp932")
        self.assertEqual(sjis_strings(bytes(3) + unaligned + bytes(5)), [])
        # BATTLE.BIN 0x65018: a help bar with raw button icons.
        bar = "\x16\x01移動終了 \x16\x02キャンセル".encode("cp932")
        self.assertEqual(sjis_strings(bytes(8) + bar + bytes(9)), [(8, bar)])

    def test_names_keep_their_count_and_reserve_room(self):
        self.assertEqual(check("%sを破棄し、\n%sを装備しました。", "Discarded %s and equipped %s."), [])
        self.assertTrue(check("%sを装備しました。", "Equipped."))
        self.assertEqual(width("Equipped %s."), 10 + 16)


@unittest.skipUnless(HAVE_DISC, "needs the extracted disc in disc/")
class FormatTests(unittest.TestCase):
    def test_containers_rebuild_byte_for_byte(self):
        data = (DISC / eva2_text.IMTEXT).read_bytes()
        bind = Bind(data)
        self.assertEqual(bind.to_bytes(), data)
        for entry in bind.entries:
            if entry[:4] == b"TEXT":
                self.assertEqual(TextChunk(entry).to_bytes(), entry)
        battle = (DISC / "BTL/BTIMTEXT.BIN").read_bytes()
        self.assertEqual(Bind(battle).to_bytes(), battle)
        scripts = 0
        for path in glob.glob(str(DISC / "EVENT/*.HAR")) + [str(DISC / "BTL/BEVENT.HAR")]:
            for member in Archive.load(path).members:
                if member.name.endswith(".evs"):
                    self.assertEqual(Evs(member.data).to_bytes(), member.data, member.name)
                    scripts += 1
        self.assertGreater(scripts, 400)

    def test_imtext_translation_moves_records_and_keeps_keys(self):
        files = list(eva2_text.imtext_files(DISC))
        _name, data = next(f for f in files if f[1]["chunk"] == 2)
        long_english = "A much longer English line than the Japanese one, to move every later record."
        for entry in data["entries"][:3]:
            entry["en"] = long_english
        out = eva2_text.apply(lambda p: (DISC / p).read_bytes(), [(Path("x"), data)])
        original = Bind((DISC / eva2_text.IMTEXT).read_bytes())
        rebuilt = Bind(out[eva2_text.IMTEXT])
        self.assertEqual(len(rebuilt.entries), len(original.entries))
        for i, (a, b) in enumerate(zip(original.entries, rebuilt.entries)):
            if i != 2:
                self.assertEqual(a, b, f"chunk {i} unchanged")
        before, after = TextChunk(original.entries[2]), TextChunk(rebuilt.entries[2])
        self.assertEqual(len(before.records), len(after.records))
        for old, new in zip(before.records, after.records):
            self.assertEqual(before.keys(old), after.keys(new), "every key still points at its record")
            self.assertEqual(old["id"], new["id"])
        self.assertTrue(after.records[0]["text"].startswith(b"A much longer"))
        self.assertEqual(after.records[5]["text"], before.records[5]["text"])

    def test_event_translation_keeps_record_order(self):
        _name, data = next(f for f in eva2_text.evs_files(DISC) if f[1]["source"] == "EVENT/F088.HAR")
        for entry in data["entries"]:
            entry["en"] = "Translated line that is longer than most of the Japanese ones."
        out = eva2_text.apply(lambda p: (DISC / p).read_bytes(), [(Path("x"), data)])
        before = Evs(Archive.load(DISC / "EVENT/F088.HAR").members[0].data)
        after = Evs(Archive(out["EVENT/F088.HAR"]).members[0].data)
        self.assertEqual([r["type"] for r in before.records], [r["type"] for r in after.records])
        for old, new in zip(before.records, after.records):
            if before.text(old):
                self.assertEqual(before.text(old)[0], after.text(new)[0], "speaker/voice prefix kept")
            else:
                self.assertEqual(old["payload"], new["payload"], "non-text records untouched")

    def test_secrets_file_rebuilds_and_keeps_its_topic_keys(self):
        original = (DISC / eva2_text.INFO).read_bytes()
        self.assertEqual(TextChunk(original).to_bytes(), original)
        _name, data = next(eva2_text.info_files(DISC))
        self.assertEqual(len(data["entries"]), 96)
        for entry in data["entries"]:
            entry["en"] = "Topic: Level\nInfo code: X\n\n  " + "A longer English body than the Japanese. " * 12
        rebuilt = TextChunk(eva2_text.apply(lambda p: (DISC / p).read_bytes(), [(Path("x"), data)])[eva2_text.INFO])
        before = TextChunk(original)
        self.assertEqual([before.keys(r) for r in before.records], [rebuilt.keys(r) for r in rebuilt.records])
        self.assertEqual([r["id"] for r in before.records], [r["id"] for r in rebuilt.records])
        self.assertTrue(all(r["text"].startswith(b"Topic: Level\nInfo code: X\n\n") for r in rebuilt.records))

    def test_memory_talk_rebuilds_and_moves_groups(self):
        for number in range(1, 17):
            data = (DISC / f"GAME/MW{number:03d}.DAT").read_bytes()
            self.assertEqual(Mw(data).to_bytes(), data)
        source = "GAME/MW001.DAT"
        original = Mw((DISC / source).read_bytes())
        files = [(Path("MW001.json"), {"source": source, "format": "mw", "entries": [
            {"id": "mw001:11:4:0", "ja": "僕、とても嬉しかったです。", "en": "I was really, really happy about that, honestly."}]})]
        rebuilt = Mw(eva2_text.apply(lambda path: (DISC / path).read_bytes(), files)[source])
        self.assertEqual(rebuilt.group(11, 4)["variants"], [b"I was really, really happy about\nthat, honestly."])
        for section, groups in original.sections.items():
            for index in range(len(groups)):
                if (section, index) != (11, 4):
                    self.assertEqual(rebuilt.group(section, index), original.group(section, index))

    def test_program_strings_are_replaced_in_place(self):
        source = "PROG/TITLE.BIN"
        original = (DISC / source).read_bytes()
        entry = {"id": "title:1f045d0", "max": 24, "ja": "「%s」をプレイしますか？", "en": "Play \"%s\"?"}
        rebuilt = eva2_text.apply(lambda path: (DISC / path).read_bytes(),
                                  [(Path("TITLE.json"), {"source": source, "format": "prog", "entries": [entry]})])[source]
        self.assertEqual(len(rebuilt), len(original))
        offset = 0x1f045d0 - eva2_text.OVERLAY_BASE
        self.assertEqual(rebuilt[offset:offset + 25], b'Play "%s"?' + b"\0" * 15)
        self.assertEqual(rebuilt[:offset] + rebuilt[offset + 25:], original[:offset] + original[offset + 25:])
        self.assertEqual(eva2_text.program_issues(entry), [])
        self.assertTrue(eva2_text.program_issues({**entry, "en": "Do you want to play \"%s\" now?"}))
        self.assertTrue(eva2_text.program_issues({**entry, "en": "Play it?"}), "a lost %s is caught")

    def test_program_windows_wrap_and_padding_room_is_used(self):
        entry = {"id": "elf:20b178", "max": 7, "width": 20, "lines": 1, "ja": "目薬", "en": "Drops"}
        self.assertEqual(eva2_text.program_issues(entry), [])
        self.assertTrue(eva2_text.program_issues({**entry, "en": "Eyedrops"}), "8 bytes, room for 7")
        desc = {"id": "elf:20acf8", "max": 86, "width": 30, "lines": 3, "ja": "プレイヤ",
                "en": "Held by another character, it makes them likelier to avoid people they dislike."}
        self.assertEqual(eva2_text.game_text("prog", desc).decode(),
                         "Held by another character, it\nmakes them likelier to avoid\npeople they dislike.")
        self.assertTrue(eva2_text.program_issues({**desc, "en": desc["en"] + " Always, every time, forever."}))
        elf = Path(eva2_text.default_elf())
        if elf.is_file():
            out = eva2_text.apply(lambda path: elf.read_bytes(),
                                  [(Path("ELF.json"), {"source": eva2_text.ELF, "format": "prog", "entries": [entry]})])
            data = out[eva2_text.ELF]
            offset = next(o + 0x20b178 - v for o, e, v in eva2_text.elf_data_ranges(data)
                          if v <= 0x20b178 < v + e - o)
            self.assertEqual(data[offset:offset + 8], b"Drops\0\0\0")

    def test_moved_string_is_written_elsewhere_and_its_pointers_follow(self):
        import struct
        elf = Path(eva2_text.default_elf())
        if not elf.is_file():
            self.skipTest("needs the game ELF")
        entry = {"id": "elf:20cbc0", "max": 20, "moved_to": "20b928", "pointers": ["1dd728", "1dda48"],
                 "ja": "冬月", "en": "Fuyutsuki"}
        data = eva2_text.apply(lambda path: elf.read_bytes(),
                               [(Path("ELF.json"), {"source": eva2_text.ELF, "format": "prog", "entries": [entry]})])
        data = data[eva2_text.ELF]
        def at(address):
            return next(o + address - v for o, e, v in eva2_text.elf_data_ranges(data) if v <= address < v + e - o)
        self.assertEqual(data[at(0x20b928):at(0x20b928) + 10], b"Fuyutsuki\0")
        for slot in (0x1dd728, 0x1dda48):
            self.assertEqual(struct.unpack_from("<I", data, at(slot))[0], 0x20b928)
        self.assertEqual(data[at(0x20cbc0):at(0x20cbc0) + 4], "冬月".encode("cp932"), "the original stays")
        bad = {**entry, "pointers": ["1dd72c"]}
        with self.assertRaises(ValueError):
            eva2_text.apply(lambda path: elf.read_bytes(),
                            [(Path("ELF.json"), {"source": eva2_text.ELF, "format": "prog", "entries": [bad]})])

    def test_program_scan_skips_code_and_marks_debug_text(self):
        files = dict(eva2_text.program_files(DISC, eva2_text.default_elf()))
        title = {e["id"]: e for e in files["PROG/TITLE.json"]["entries"]}
        self.assertIn("title:1f045d0", title)
        self.assertNotIn("skip", title["title:1f045d0"])
        self.assertIn("skip", title["title:1f04280"], "[警告] log line")
        free = {e["id"]: e for e in files["PROG/FREE.json"]["entries"]}
        self.assertNotIn("skip", free["free:1fa9030"], "警告する is a conversation choice")
        self.assertNotIn("skip", free["free:1fadfd8"], "Dummy Plug announcement")
        self.assertIn("skip", free["free:1f9c118"], "ダミーテキスト")
        self.assertTrue(all(int(i.split(":")[1], 16) >= 0x1f03918 for i in title), "nothing from the code")

    def test_untranslated_files_are_not_rebuilt(self):
        _name, data = next(f for f in eva2_text.evs_files(DISC) if f[1]["source"] == "EVENT/F088.HAR")
        self.assertEqual(eva2_text.apply(lambda p: (DISC / p).read_bytes(), [(Path("x"), data)]), {})


class BatchTests(unittest.TestCase):
    def test_check_flags_pages_the_builder_would_split(self):
        import json
        import subprocess
        import tempfile
        with tempfile.TemporaryDirectory() as scratch:
            folder = Path(scratch) / "text"
            (folder / "EVENT").mkdir(parents=True)
            long_page = ("This sentence is long enough that it wraps onto four lines of the event box,"
                         " so the builder would split it.")
            entries = [{"id": "a.evs:1", "ja": "あ\n", "en": long_page},
                       {"id": "a.evs:2", "ja": "い\n", "en": "Short page.\n\n" + long_page.replace(", so", ".\n\nSo")}]
            (folder / "EVENT" / "A.json").write_text(json.dumps({"source": "EVENT/X.HAR", "format": "evs",
                                                                "entries": entries}, ensure_ascii=False))
            result = subprocess.run([sys.executable, str(HERE / "eva2_text.py"), "check", str(folder)],
                                    capture_output=True, text=True)
            self.assertIn("a.evs:1: page over 3 lines", result.stdout)
            self.assertNotIn("a.evs:2", result.stdout)
            self.assertIn("1 problem", result.stdout)

    def test_shrink_fill_scales_the_art_up_top_and_keeps_colour_under_alpha(self):
        import eva2_ui
        # 4x2 clear-white tile with an opaque 2x2 block at the left: halved, it is one pixel
        # wide and half covered, centred at the top.
        white, clear = bytes((255, 255, 255, 255)), bytes((255, 255, 255, 0))
        tile = (white * 2 + clear * 2) * 2
        out = eva2_ui.fill_rect(tile, 4, 2, [0, 0, 4, 2], "shrink:0.5")
        px = [tuple(out[i:i + 4]) for i in range(0, len(out), 4)]
        self.assertEqual(px[1], (255, 255, 255, 255))
        self.assertEqual(px[2], (255, 255, 255, 0))
        self.assertTrue(all(p[:3] == (255, 255, 255) for p in px), "colour kept under alpha 0")
        self.assertTrue(all(p[3] == 0 for p in px[4:]), "bottom row left free for English")

    def test_check_keeps_voiced_pages_with_their_clips(self):
        # BS003: an extra English page played the next line's clip (Misato over Shinji).
        import json
        import subprocess
        import tempfile
        with tempfile.TemporaryDirectory() as scratch:
            folder = Path(scratch) / "text"
            (folder / "EVENT").mkdir(parents=True)
            entries = [{"id": "a.evs:1", "voice": 28082, "ja": "あ▽\nい\n", "en": "One.\n\nTwo.\n\nThree."},
                       {"id": "a.evs:2", "voice": 28084, "ja": "う▽\nえ\n", "en": "One.\n\nTwo."},
                       {"id": "a.evs:3", "ja": "お\n", "en": "Unvoiced.\n\nTwo pages are fine."}]
            (folder / "EVENT" / "A.json").write_text(json.dumps({"source": "EVENT/X.HAR", "format": "evs",
                                                                "entries": entries}, ensure_ascii=False))
            result = subprocess.run([sys.executable, str(HERE / "eva2_text.py"), "check", str(folder)],
                                    capture_output=True, text=True)
            self.assertIn("a.evs:1: 3 pages; the voice clips follow the Japanese 2", result.stdout)
            self.assertIn("1 problem", result.stdout)

    def test_action_choice_halves_fit_the_bubble(self):
        # The bubble wraps after 16 half-width units ("Open the curtain|s", exampleSCs/curtainsTextOption.png).
        import json
        import struct
        from textcodec import normalize, width
        for name, table in (("FREE", 0x1F82D10), ("BATTLE", 0x1F5B278)):
            data = (DISC / "PROG" / f"{name}.BIN").read_bytes()
            halves = {f"{name.lower()}:{p:x}" for p in struct.unpack_from("<1912I", data, table - 0x1F00000)}
            path = HERE.parents[1] / "mods" / "translation-en" / "text" / "PROG" / f"{name}.json"
            for entry in json.loads(path.read_text())["entries"]:
                if entry["id"] in halves:
                    self.assertLessEqual(entry.get("width", 16), 16, entry["id"])
                    for line in normalize(entry.get("en", "")).split("\n"):
                        self.assertLessEqual(width(line), 16, (entry["id"], line))

    def test_check_keeps_free_roam_pages_with_their_clips(self):
        # IMTEXT 1012:7: a second English page played clip 21317 (Gendo under Misato).
        import json
        import subprocess
        import tempfile
        with tempfile.TemporaryDirectory() as scratch:
            folder = Path(scratch) / "text"
            (folder / "IMTEXT").mkdir(parents=True)
            entries = [{"id": "1:0", "message": 21316, "ja": "あ", "en": "One.\n\nTwo."},
                       {"id": "1:1", "message": 21317, "ja": "い$n\nう", "en": "One.\n\nTwo."},
                       {"id": "1:2", "message": 0, "ja": "え", "en": "Tutorial.\n\nTwo pages are fine."}]
            (folder / "IMTEXT" / "0001.json").write_text(json.dumps({"source": "GAME/IMTEXT.BIN",
                                                                    "format": "imtext", "chunk": 1,
                                                                    "entries": entries}, ensure_ascii=False))
            result = subprocess.run([sys.executable, str(HERE / "eva2_text.py"), "check", str(folder)],
                                    capture_output=True, text=True)
            self.assertIn("1:0: 2 pages; the voice clips follow the Japanese 1", result.stdout)
            self.assertIn("1 problem", result.stdout)

    def test_check_flags_memory_talk_over_the_byte_limit(self):
        import json
        import subprocess
        import tempfile
        with tempfile.TemporaryDirectory() as scratch:
            folder = Path(scratch) / "text"
            (folder / "MW").mkdir(parents=True)
            (folder / "MW/MW001.json").write_text(json.dumps({"source": "GAME/MW001.DAT", "format": "mw", "entries": [
                {"id": "mw001:11:0:0", "ja": "あ", "en": "I was grateful."},
                {"id": "mw001:11:1:0", "ja": "い", "en": "word " * 20},
                {"id": "mw001:11:2:0", "ja": "う", "en": "One.\n\nTwo."}]}, ensure_ascii=False))
            result = subprocess.run([sys.executable, str(HERE / "eva2_text.py"), "check", str(folder)],
                                    capture_output=True, text=True)
            self.assertNotIn("mw001:11:0:0", result.stdout)
            self.assertIn("mw001:11:1:0: 99 bytes", result.stdout)
            self.assertIn("mw001:11:2:0: memory talk is one box", result.stdout)

    def test_put_fills_repeats_once_and_keeps_overrides(self):
        import json
        import subprocess
        import tempfile
        with tempfile.TemporaryDirectory() as scratch:
            folder = Path(scratch) / "text"
            (folder / "EVENT").mkdir(parents=True)
            def write(name, entries):
                (folder / "EVENT" / name).write_text(json.dumps({"source": "EVENT/X.HAR", "format": "evs",
                                                                 "entries": entries}, ensure_ascii=False))
            write("A.json", [{"id": "a.evs:1", "ja": "はい。\n", "en": ""}, {"id": "a.evs:2", "ja": "いいえ\n", "en": ""}])
            write("B.json", [{"id": "a.evs:1", "ja": "はい。\n", "en": ""},
                             {"id": "b.evs:2", "ja": "はい。\n", "en": "Yeah.", "note": "own wording"}])
            tool = [sys.executable, str(HERE / "eva2_text.py")]
            todo = subprocess.run(tool + ["todo", str(folder)], capture_output=True, text=True, check=True).stdout
            self.assertEqual(todo.count("はい。"), 0, "a repeat with a translation elsewhere is not asked for again")
            self.assertIn("いいえ", todo)
            batch = Path(scratch) / "batch.txt"
            batch.write_text("# EVENT/A.json\na.evs:1 | | Yes.⏎Of course.\n")
            subprocess.run(tool + ["put", str(folder), str(batch)], capture_output=True, check=True)
            a = json.loads((folder / "EVENT/A.json").read_text())["entries"]
            b = json.loads((folder / "EVENT/B.json").read_text())["entries"]
            self.assertEqual(a[0]["en"], "Yes.\nOf course.")
            self.assertEqual(b[0]["en"], "Yes.\nOf course.")
            self.assertEqual(b[0]["same_as"], "EVENT/A.json#a.evs:1")
            self.assertEqual(b[1]["en"], "Yeah.", "an entry's own translation is never replaced")
            # A newly extracted entry picks up an existing translation of the same Japanese,
            # and existing same_as links are left alone.
            write("C.json", [{"id": "c.evs:1", "ja": "はい。\n", "en": ""}])
            batch.write_text("")
            subprocess.run(tool + ["put", str(folder), str(batch)], capture_output=True, check=True)
            c = json.loads((folder / "EVENT/C.json").read_text())["entries"]
            self.assertEqual(c[0]["en"], "Yes.\nOf course.")
            b = json.loads((folder / "EVENT/B.json").read_text())["entries"]
            self.assertEqual(b[0]["same_as"], "EVENT/A.json#a.evs:1")

    def test_skipped_entries_leave_todo_and_status(self):
        import json
        import subprocess
        import tempfile
        with tempfile.TemporaryDirectory() as scratch:
            folder = Path(scratch) / "text"
            (folder / "EVENT").mkdir(parents=True)
            (folder / "EVENT/A.json").write_text(json.dumps({"source": "EVENT/X.HAR", "format": "evs", "entries": [
                {"id": "a.evs:1", "ja": "はい。\n", "en": "", "skip": "held back"},
                {"id": "a.evs:2", "ja": "いいえ\n", "en": ""}]}, ensure_ascii=False))
            tool = [sys.executable, str(HERE / "eva2_text.py")]
            todo = subprocess.run(tool + ["todo", str(folder)], capture_output=True, text=True, check=True).stdout
            self.assertNotIn("はい。", todo)
            self.assertIn("いいえ", todo)
            status = subprocess.run(tool + ["status", str(folder)], capture_output=True, text=True, check=True).stdout
            self.assertIn("unique Japanese: 0/1,", status)
            batch = Path(scratch) / "batch.txt"
            (folder / "EVENT/B.json").write_text(json.dumps({"source": "EVENT/Y.HAR", "format": "evs", "entries": [
                {"id": "b.evs:1", "ja": "はい。\n", "en": ""}]}, ensure_ascii=False))
            batch.write_text("# EVENT/B.json\nb.evs:1 | | Yes.\n")
            subprocess.run(tool + ["put", str(folder), str(batch)], capture_output=True, check=True)
            a = json.loads((folder / "EVENT/A.json").read_text())["entries"]
            self.assertEqual(a[0]["en"], "", "put does not fill a skipped entry as a repeat")


class CardTests(unittest.TestCase):
    """Title-card detection and placement (eva2_cards.py), on synthetic textures."""

    @staticmethod
    def card(width, height, background, text_rows):
        rgba = bytearray()
        for y in range(height):
            for x in range(width):
                white = y in text_rows and width // 4 <= x < 3 * width // 4
                rgba += bytes((255, 255, 255, 255)) if white else bytes(background)
        return bytes(rgba)

    def test_classify(self):
        import eva2_cards
        black = self.card(64, 48, (8, 8, 8, 255), range(20, 28))
        clear = self.card(64, 48, (0, 0, 0, 0), range(20, 28))
        photo = bytes((200, 40, 30, 255)) * (64 * 48)
        self.assertEqual(eva2_cards.classify(64, 48, black), "black")
        self.assertEqual(eva2_cards.classify(64, 48, clear), "clear")
        self.assertEqual(eva2_cards.classify(64, 48, photo), "")

    def test_text_box_and_free_space(self):
        import eva2_cards
        rgba = self.card(64, 48, (8, 8, 8, 255), range(20, 28))
        self.assertEqual(eva2_cards.text_box(rgba, 64, 48), (16, 20, 47, 27))
        mask = eva2_cards.ink_mask(rgba, 64, 48, 2)
        self.assertFalse(eva2_cards.free(mask, 0, 18, 63, 19))
        self.assertTrue(eva2_cards.free(mask, 0, 31, 63, 47))

    @unittest.skipUnless(HAVE_DISC, "needs the extracted disc in disc/")
    def test_episode_tile_corners_come_from_the_title_table(self):
        import eva2_cards
        # exampleSCs/saveLoadENG_1.png: 第弐話 down the top-left; saveLoadENG_2.png: across the top-right.
        self.assertEqual(eva2_cards.episode_tile_area("GAME/SUBTITLE.HAR:st_t16.zpt"), (24, 24, 83, 233))
        self.assertEqual(eva2_cards.episode_tile_area("GAME/SUBTITLE.HAR:st_t46.zpt"), (278, 24, 487, 83))
        self.assertIsNone(eva2_cards.episode_tile_area("EVENT/S004.HAR:st_t04.zpt"))

    def test_english_clears_art_drawn_over_the_card(self):
        import eva2_cards
        rgba = self.card(512, 448, (0, 0, 0, 0), range(100, 180))
        card = {"size": [512, 448], "kind": "clear", "en": "Under the text"}
        _part, w, band, x, y = eva2_cards.layout(card, rgba)
        self.assertGreater(y, 180, "goes under the Japanese by default")
        avoid = (0, 180, 511, 300)
        _part, w, band, x, y = eva2_cards.layout(card, rgba, avoid)
        self.assertTrue(y + band - 1 < avoid[1] or y > avoid[3], (x, y, w, band))
        self.assertTrue(eva2_cards.free(eva2_cards.ink_mask(rgba, 512, 448, 0), x, y, x + w - 1, y + band - 1))

    def test_event_cards_keep_english_off_the_letterbox_bars(self):
        import eva2_cards
        import eva2_ui
        # exampleSCs/engCutOffPic.png: events show only rows 34-414 of a 448-row card.
        event = {"size": [512, 448], "kind": "black", "en": "OUTLINE: a long line\nof English", "members": ["EVENT/N008.HAR:x"]}
        title = {**event, "members": ["GAME/SUBTITLE.HAR:x"]}
        self.assertEqual(eva2_cards.visible_area(event), (34, 415))
        self.assertEqual(eva2_cards.visible_area(title), (0, 448))
        roomy = self.card(512, 448, (8, 8, 8, 255), range(150, 330))
        _part, w, band, x, y, shrink = eva2_cards.fit(event, roomy)
        self.assertIsNone(shrink)
        self.assertTrue(34 <= y and y + band <= 415, (y, band))
        # Japanese from row 41 to 406 leaves no room: it is shrunk, keeping its top row, and the English
        # goes under it, still above the bottom bar.
        full = self.card(512, 448, (8, 8, 8, 255), range(41, 407))
        _part, w, band, x, y, shrink = eva2_cards.fit(event, full)
        self.assertIsNotNone(shrink)
        rect, fill = shrink
        self.assertEqual((rect[1], rect[1] + rect[3]), (34, 415))
        self.assertTrue(fill.startswith("shrink:") and fill.endswith(",#080808ff"), fill)
        self.assertTrue(34 <= y and y + band <= 415, (y, band))
        shrunk = bytearray(full)
        eva2_ui.apply_patch(shrunk, full, 512, 448, {"at": rect[:2], "size": rect[2:], "fill": fill})
        self.assertEqual(eva2_cards.text_box(bytes(shrunk), 512, 448)[1], 41)
        self.assertLess(eva2_cards.text_box(bytes(shrunk), 512, 448)[3], y)
        freed = (400 * 512 + 256) * 4                 # under the shrunk Japanese, inside the patch
        self.assertEqual(bytes(shrunk[freed:freed + 4]), bytes((8, 8, 8, 255)), "the freed rows stay opaque")


if __name__ == "__main__":
    unittest.main()
