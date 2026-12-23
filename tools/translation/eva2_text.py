#!/usr/bin/env python3
"""Extract EVA2's text for translation, and put translations back.

Translation files are JSON, one per source: GAME/IMTEXT.BIN is split by chunk
(IMTEXT/0002.json, free-roam conversations), and each event archive gets one
file (EVENT/F088.json, story events). FREE/F2INFO.BIN, the free-roam Secrets
texts, is one TEXT chunk (FREE/F2INFO.json). Each entry has the Japanese ("ja") and
an "en" to fill in; entries with an empty "en" keep the Japanese. See
mods/translation-en/README.md for the workflow.

    eva2_text.py extract DIR [--only GLOB]   write or refresh translation files
    eva2_text.py status DIR                  progress per file and overall
    eva2_text.py check DIR                   problems that would break the game
    eva2_text.py preview DIR ID              how an entry will look in the game
    eva2_text.py todo DIR [--files GLOB]     the next untranslated lines, one per unique Japanese text
    eva2_text.py put DIR BATCH               store translations written in the todo format

Repeats are translated once: put copies a translation to every entry with the
same Japanese that has none yet, marking it "same_as" (the entry it came from).
Give such an entry its own "en" (and remove "same_as") to make it differ.
A file with a top-level "skip" (a reason) is left out of todo and status: for
developer test scripts the player never sees. An entry with its own "skip" is
left out of todo and of the unique count: for lines held back on purpose.

The batch format (todo prints it; put reads it) is one line per entry under a
"# FILE" header, with ⏎ for a line break and ⏎⏎ for a new page:
    # EVENT/F088.json
    f088.evs:15 | Shinji Ikari | …はい、何とか。⏎
put reads "id | English" (a middle "who" column is ignored if present); the
English itself may not contain "|".

A mod with a "text" folder of these files is applied by tools/translation/eva2_mod.py.
"""

import argparse
import fnmatch
import hashlib
import json
import re
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parent.parent
sys.path.insert(0, str(HERE))
from formats import Bind, Evs, Mw, TextChunk, elf_data_ranges, sjis_strings  # noqa: E402
from textcodec import boxes, check as check_text, encode, has_fill, layout, normalize, percent_signs, width, wrap_line  # noqa: E402
from eva2_assets import Archive  # noqa: E402

DISC_ROOT = REPO / "disc"
IMTEXT = "GAME/IMTEXT.BIN"
# BIND files of TEXT chunks: free-roam conversations, and battle messages (same format).
IMTEXT_SOURCES = [(IMTEXT, "IMTEXT"), ("BTL/BTIMTEXT.BIN", "BTL/BTIMTEXT")]
EVENT_ARCHIVES = ["EVENT/*.HAR", "BTL/BEVENT.HAR"]
# The Secrets texts: one TEXT chunk keyed by topic and level (u8 topic, u8 level 0-3, 0, 0). The
# viewer (FREE 0x1F77868) opens a 21 x 12 window and shows the text a page ($n) at a time; every page
# starts with the same two header lines (topic: level, info code) and a blank line.
INFO = "FREE/F2INFO.BIN"
INFO_HEADER = 2

# Memory talk (GAME/MW*.DAT, one file per speaker). Only the feeling sections reach the player:
# free roam builds sentence type 4 (opener + feeling), and every speaker's type-4 opener is empty.
# The rest (times, places, names, actions, endings) is used by debug viewers only. See MW.md.
MW_SPEAKERS = ["Shinji Ikari", "Asuka Langley Soryu", "Rei Ayanami", "Misato Katsuragi", "Gendo Ikari",
               "Kozo Fuyutsuki", "Ritsuko Akagi", "Maya Ibuki", "Makoto Hyuga", "Shigeru Aoba", "Ryoji Kaji",
               "Hikari Horaki", "Toji Suzuhara", "Kensuke Aida", "Kaworu Nagisa", "Pen Pen"]
MW_FORMS = {11: "polite, strong", 12: "polite", 13: "casual, strong", 14: "casual"}
# The generator drops the feeling when the sentence reaches 97 bytes (FUN_0015dde8).
MW_MAX_BYTES = 96

# Program strings: the main ELF (not on the disc image tree; eva2.elf at the top of
# this repository) and the overlays in PROG/, which load at 0x1F00000. Replacements stay in place.
ELF = "eva2.elf"
OVERLAY_BASE = 0x1F00000
PROGRAMS = [(ELF, "ELF"), ("PROG/TITLE.BIN", "TITLE"), ("PROG/FREE.BIN", "FREE"),
            ("PROG/BATTLE.BIN", "BATTLE"), ("PROG/MINIGAME.BIN", "MINIGAME"), ("PROG/ENDING.BIN", "ENDING")]
PRINTF = re.compile(r"%[-+ #0]*\d*(?:\.\d+)?[hlL]*[diouDxXeEfgGcsp%]")
# Text the developers left for themselves: printf logs, asserts, numbered debug menus, labels
# with ASCII identifiers. Extraction marks these "skip"; remove the mark to translate one.
# Plain 警告 ("warn") and ダミープラグ/ダミーシステム (the Dummy Plug) are real game text.
# An entry's "max" may exceed the Japanese when the string is reached only through a data
# table (never by an address in code) and zero padding follows it; see tools/translation/PROG.md.
DEBUG_TEXT = re.compile(r"%[-+ #0]*\d*[dDxXfu].*\n$|[A-Za-z]{2,}.*\n$|\[警告\]|警告処理|エラー|[Ee]rror|ERR|\bNULL\b|"
                        r"[A-Za-z_]{3,}\s*[(=:]|_|^\s*[0-9０-９]+\s*[:：]|[0-9]$|渡されました|見つからない|"
                        r"見つかりません|できません。\(|\(%|cid=|<%|予定地|予備[（(0-9０-９]|ダミー(?!プラグ|システム)|テスト|デバッグ")
DEBUG_SKIP = "looks like debug text (automatic); delete this mark to translate it"


def default_elf():
    return str(REPO / "eva2.elf")

# Box geometry. The game wraps by itself, mid-word, after 34 half-width units
# (seen in game, eva2_export/evidence/translation-01/f088), and 99% of Japanese
# lines fit 34 units; event pages hold 3 lines. Free-roam boxes are assumed the
# same until measured (some Japanese lines there reach 42 units).
LAYOUT = {
    "evs": {"page": "▽", "width": 34, "lines": 3},
    "imtext": {"page": "$n", "width": 34, "lines": 3},
    "mw": {"page": "", "width": 34, "lines": 3},
    "info": {"page": "$n", "width": 40, "lines": 12},
}


ORDER = ("id", "file", "who", "speaker", "voice", "message", "kind", "form", "max", "width", "lines", "moved_to",
         "pointers", "ja", "jh", "nl", "en", "note", "skip", "same_as")


def decode(raw):
    return raw.decode("cp932")


# ---------------------------------------------------------------- extract ----


def imtext_files(disc_root):
    for source, folder in IMTEXT_SOURCES:
        bind = Bind((Path(disc_root) / source).read_bytes())
        for index, entry in enumerate(bind.entries):
            if entry[:4] != b"TEXT":
                continue
            chunk = TextChunk(entry)
            if not chunk.records:
                continue
            entries = [{"id": f"{index}:{n}", "message": r["id"], "ja": decode(r["text"]), "en": ""}
                       for n, r in enumerate(chunk.records)]
            yield f"{folder}/{index:04d}.json", {"source": source, "format": "imtext", "chunk": index,
                                                  "entries": entries}


def mw_files(disc_root):
    for number, who in enumerate(MW_SPEAKERS, 1):
        source = f"GAME/MW{number:03d}.DAT"
        path = Path(disc_root) / source
        if not path.is_file():
            continue
        mw = Mw(path.read_bytes())
        entries = []
        for section, form in MW_FORMS.items():
            for index in range(len(mw.sections.get(section, []))):
                for n, variant in enumerate(mw.group(section, index)["variants"]):
                    if variant:
                        entries.append({"id": f"mw{number:03d}:{section}:{index}:{n}", "who": who, "form": form,
                                        "ja": decode(variant), "en": ""})
        if entries:
            yield f"MW/MW{number:03d}.json", {"source": source, "format": "mw", "entries": entries}


def program_files(disc_root, elf_path):
    for source, name in PROGRAMS:
        path = Path(elf_path) if source == ELF else Path(disc_root) / source
        if not path.is_file():
            continue
        data = path.read_bytes()
        if source == ELF:
            spans = [(offset, end, vaddr - offset) for offset, end, vaddr in elf_data_ranges(data)]
        else:
            # Data follows the code; the last "jr $ra" and its delay slot end the code.
            code_end = data.rfind(b"\x08\x00\xe0\x03")
            code_end = 0 if code_end < 0 else code_end + 8
            spans = [(code_end, len(data), OVERLAY_BASE)]
        entries = []
        for start, end, delta in spans:
            for offset, raw in sjis_strings(data, start, end):
                text = decode(raw)
                entry = {"id": f"{name.lower()}:{offset + delta:x}", "max": len(raw), "ja": text, "en": ""}
                if DEBUG_TEXT.search(text):
                    entry["skip"] = DEBUG_SKIP
                entries.append(entry)
        if entries:
            yield f"PROG/{name}.json", {"source": source, "format": "prog", "entries": entries}


def info_files(disc_root):
    path = Path(disc_root) / INFO
    if not path.is_file():
        return
    chunk = TextChunk(path.read_bytes())
    levels = ("Public", "General", "Classified", "Deepest Level")
    entries = [{"id": f"f2info:{n}", "who": f"topic {int(chunk.keys(r)[-1][:2], 16)}, {levels[int(chunk.keys(r)[-1][2:4], 16)]}",
                "ja": decode(r["text"]), "en": ""} for n, r in enumerate(chunk.records)]
    yield "FREE/F2INFO.json", {"source": INFO, "format": "info", "entries": entries}


def evs_files(disc_root):
    paths = sorted({p for pattern in EVENT_ARCHIVES for p in Path(disc_root).glob(pattern)})
    for path in paths:
        try:
            archive = Archive.load(path)
        except ValueError:
            continue
        entries = []
        for member in archive.members:
            if not member.name.endswith(".evs"):
                continue
            script = Evs(member.data)
            for n, record in enumerate(script.records):
                found = script.text(record)
                if not found:
                    continue
                prefix, text = found
                entry = {"id": f"{member.name}:{n}"}
                if record["type"] == Evs.DIALOGUE:
                    entry.update(speaker=int.from_bytes(prefix[0:2], "little"),
                                 voice=int.from_bytes(prefix[8:12], "little"))
                else:
                    entry["kind"] = "choices"
                entry.update(ja=decode(text), en="")
                entries.append(entry)
        if entries:
            rel = path.relative_to(disc_root).as_posix()
            yield rel[:-4] + ".json", {"source": rel, "format": "evs", "entries": entries}


def extract(out_dir, disc_root=DISC_ROOT, only=None, elf_path=None):
    """Write translation files to out_dir, keeping translations already there.

    A speakers.json next to out_dir ({"speakers": {"4": "Misato Katsuragi"}})
    adds each event line's speaker name as "who"."""
    out_dir = Path(out_dir)
    names_file = out_dir.parent / "speakers.json"
    names = json.loads(names_file.read_text()).get("speakers", {}) if names_file.is_file() else {}
    written = kept = 0
    sources = list(imtext_files(disc_root)) + list(evs_files(disc_root)) + list(mw_files(disc_root))
    sources += list(info_files(disc_root))
    sources += list(program_files(disc_root, elf_path or default_elf()))
    for name, data in sources:
        if only and not fnmatch.fnmatch(name, only):
            continue
        for entry in data["entries"]:
            who = names.get(str(entry.get("speaker")))
            if who:
                entry["who"] = who
        target = out_dir / name
        if target.is_file():
            previous_file = json.loads(target.read_text())
            if previous_file.get("skip"):
                data["skip"] = previous_file["skip"]
            old = {e["id"]: e for e in previous_file["entries"]}
            for entry in data["entries"]:
                previous = old.get(entry["id"])
                if previous:
                    for key in ("en", "note", "skip", "width", "lines", "moved_to", "pointers", "file"):
                        if previous.get(key):
                            entry[key] = previous[key]
                            kept += key == "en"
                    if previous.get("max", 0) > entry.get("max", 0):
                        entry["max"] = previous["max"]      # room granted by hand (see PROG.md)
        data["entries"] = [{k: e[k] for k in ORDER if k in e} for e in data["entries"]]
        target.parent.mkdir(parents=True, exist_ok=True)
        save(target, data)
        written += 1
    return written, kept


# ---------------------------------------------------------------- apply ------


def load(paths, hydrate=False, disc_root=DISC_ROOT, elf=None):
    """[(path, data)] for translation files. The files in the mod carry no Japanese ("ja" is the game's
    script, read from your disc); hydrate=True fills it back in for the tools that compare or show it."""
    files = [(Path(p), json.loads(Path(p).read_text())) for p in sorted(paths)]
    if hydrate and any("ja" not in e for _p, d in files for e in d["entries"]):
        japanese = japanese_by_file(disc_root, elf)
        for path, data in files:
            known = japanese.get(_relative(path), {})
            for entry in data["entries"]:
                if "ja" not in entry and entry["id"] in known:
                    entry["ja"] = known[entry["id"]]
    return files


def _relative(path):
    parts = Path(path).resolve().parts
    return "/".join(parts[parts.index("text") + 1:]) if "text" in parts else Path(path).name


def japanese_by_file(disc_root=DISC_ROOT, elf=None):
    """{translation file (relative to text/): {id: Japanese}}, read from the disc and the ELF (under a second)."""
    sources = list(imtext_files(disc_root)) + list(evs_files(disc_root)) + list(mw_files(disc_root))
    sources += list(info_files(disc_root))
    sources += list(program_files(disc_root, elf or default_elf()))
    return {name: {e["id"]: e["ja"] for e in data["entries"]} for name, data in sources}


def ja_hash(text):
    return hashlib.sha1(text.encode("utf-8")).hexdigest()[:10]


def key(entry):
    """What identifies an entry's Japanese, with or without the text itself (for repeats)."""
    return entry.get("jh") or ja_hash(entry.get("ja", ""))


def dehydrate(data):
    """A copy of a translation file without the game's Japanese: "jh" (a short hash, to notice changes) and
    "nl" (the line ends with a newline, which the game text keeps) stand in for it."""
    out = dict(data)
    entries = []
    for entry in data["entries"]:
        entry = dict(entry)
        ja = entry.pop("ja", None)
        if ja is not None:
            entry["jh"] = ja_hash(ja)
            if ja.endswith("\n"):
                entry["nl"] = True
        entries.append({k: entry[k] for k in ORDER if k in entry} | {k: v for k, v in entry.items() if k not in ORDER})
    out["entries"] = entries
    return out


def save(path, data):
    Path(path).write_text(json.dumps(dehydrate(data), ensure_ascii=False, indent=1) + "\n")


def ends_with_newline(entry):
    return entry["ja"].endswith("\n") if "ja" in entry else bool(entry.get("nl"))


def info_layout(english):
    """A Secrets text: the header lines, a blank line, then the body wrapped and split into pages,
    each page starting with the header again. A paragraph that would run over a page break starts the
    next page instead, when it fits on one; a blank line in the body forces a new page."""
    rules = LAYOUT["info"]
    lines = normalize(english.replace("\r\n", "\n")).strip("\n").split("\n")
    header, body = lines[:INFO_HEADER], "\n".join(lines[INFO_HEADER:]).strip("\n")
    room = rules["lines"] - INFO_HEADER - 1
    pages = []
    for block in re.split(r"\n\s*\n", body):
        page = []
        for paragraph in block.split("\n"):
            wrapped = wrap_line(paragraph.rstrip(), rules["width"])
            if page and len(page) + len(wrapped) > room and len(wrapped) <= room:
                pages.append(page)
                page = []
            for line in wrapped:
                if len(page) == room:
                    pages.append(page)
                    page = []
                page.append(line)
        pages.append(page)
    return (rules["page"] + "\n").join("\n".join(header + [""] + page) for page in pages)


def game_text(fmt, entry, runtime_wrap=True):
    """The bytes the game will get for a translated entry. `runtime_wrap`: the mod has the runtime's
    word wrap, so lines with filled-in text are not broken for the longest fill (textcodec.layout)."""
    english = entry["en"] if fmt == "prog" else percent_signs(entry["en"])
    if fmt == "info":
        return encode(info_layout(english))
    if fmt == "prog":
        if "width" in entry:        # a window that wraps by itself: wrap at word boundaries first
            return encode(layout(english, "", entry["width"], entry["lines"], ends_with_newline(entry)))
        return encode(normalize(english))
    if entry.get("kind") == "choices":
        return encode("／".join(option.strip() for option in english.replace("/", "／").split("／")))
    rules = LAYOUT[fmt]
    return encode(layout(english, rules["page"], entry.get("width", rules["width"]),
                         entry.get("lines", rules["lines"]), ends_with_newline(entry), runtime_wrap))


def program_strings(read, files):
    """{(where, original bytes): new bytes} for the program's texts, which the desktop game also has in its
    own compiled C. `where` is the program ("elf", "free"...) or, for an entry with "file", one source file:
    the same Japanese may be translated in two ways in different places. Without a "file" such a text is left
    out, which is right for those the game reads from its data tables."""
    out, doubtful = {}, set()
    for _path, data in files:
        if data["format"] != "prog":
            continue
        program = read(data["source"])
        ranges = elf_data_ranges(program) if data["source"] == ELF else [(0, len(program), OVERLAY_BASE)]
        for entry in data["entries"]:
            if not entry.get("en", "").strip():
                continue
            name, address = entry["id"].replace("minigame:", "mini:").split(":")
            address = int(address, 16)
            offset = next(o + address - v for o, e, v in ranges if v <= address < v + e - o)
            key_ = entry.get("file", name), bytes(program[offset:program.index(b"\0", offset)])
            new = game_text("prog", entry)
            if out.setdefault(key_, new) != new:
                doubtful.add(key_)
    return {k: v for k, v in out.items() if k not in doubtful}


def apply(read, files, runtime_wrap=True):
    """{disc path: new bytes} for translation `files` [(path, data)], reading originals with read(path).
    `runtime_wrap` as in game_text."""
    by_source = {}
    for _path, data in files:
        by_source.setdefault(data["source"], []).append(data)
    out = {}
    for source, groups in by_source.items():
        fmt = groups[0]["format"]
        translated = {e["id"]: e for g in groups for e in g["entries"] if e.get("en", "").strip()}
        if not translated:
            continue
        if fmt == "imtext":
            bind = Bind(read(source))
            for group in groups:
                chunk = TextChunk(bind.entries[group["chunk"]])
                for n, record in enumerate(chunk.records):
                    entry = translated.get(f"{group['chunk']}:{n}")
                    if entry:
                        record["text"] = game_text(fmt, entry, runtime_wrap)
                bind.entries[group["chunk"]] = chunk.to_bytes()
            out[source] = bind.to_bytes()
        elif fmt == "evs":
            archive = Archive(read(source))
            for member in archive.members:
                if not member.name.endswith(".evs"):
                    continue
                script = Evs(member.data)
                changed = False
                for n, record in enumerate(script.records):
                    entry = translated.get(f"{member.name}:{n}")
                    if entry and script.text(record):
                        script.set_text(record, game_text(fmt, entry, runtime_wrap))
                        changed = True
                if changed:
                    archive.replace(member, script.to_bytes())
            out[source] = archive.to_bytes()
        elif fmt == "prog":
            data = bytearray(read(source))
            ranges = elf_data_ranges(data) if source == ELF else None

            def offset_of(address):
                if ranges is None:
                    return address - OVERLAY_BASE
                return next(o + address - v for o, e, v in ranges if v <= address < v + e - o)

            for entry in translated.values():
                address = int(entry["id"].split(":")[1], 16)
                new = game_text(fmt, entry)
                if len(new) > entry["max"]:
                    raise ValueError(f"{source} {entry['id']}: {len(new)} bytes, room for {entry['max']}")
                if entry.get("moved_to"):
                    # Too long for its place: written into an unreferenced string's bytes instead,
                    # and the data-table pointers that named the original now name that place.
                    target = int(entry["moved_to"], 16)
                    offset = offset_of(target)
                    end = data.index(b"\0", offset)
                    if end - offset < entry["max"] or not data[offset:end]:
                        raise ValueError(f"{source} {entry['id']}: {entry['moved_to']} has no room for {entry['max']}")
                    data[offset:end + 1] = new + b"\0" * (end + 1 - offset - len(new))
                    for slot in entry.get("pointers", []):
                        at = offset_of(int(slot, 16))
                        if struct.unpack_from("<I", data, at)[0] != address:
                            raise ValueError(f"{source} {entry['id']}: pointer {slot} does not hold {address:#x}")
                        struct.pack_into("<I", data, at, target)
                    continue
                offset = offset_of(address)
                if "ja" in entry:
                    ja = encode(entry["ja"])
                    same = bytes(data[offset:offset + len(ja)]) == ja
                else:                   # a file without the Japanese: compare the program's string with its hash
                    ja = bytes(data[offset:data.index(b"\0", offset)])
                    same = ja_hash(decode(ja)) == entry.get("jh")
                room = data[offset + len(ja):offset + entry["max"] + 1]
                if not same or room.strip(b"\0"):
                    raise ValueError(f"{source} {entry['id']}: the program's bytes are not the extracted Japanese")
                data[offset:offset + entry["max"] + 1] = new + b"\0" * (entry["max"] + 1 - len(new))
            out[source] = bytes(data)
        elif fmt == "info":
            chunk = TextChunk(read(source))
            for n, record in enumerate(chunk.records):
                entry = translated.get(f"f2info:{n}")
                if entry:
                    record["text"] = game_text(fmt, entry)
            out[source] = chunk.to_bytes()
        elif fmt == "mw":
            mw = Mw(read(source))
            for entry in translated.values():
                _name, section, index, n = entry["id"].split(":")
                mw.group(int(section), int(index))["variants"][int(n)] = game_text(fmt, entry, runtime_wrap)
            out[source] = mw.to_bytes()
        else:
            raise ValueError(f"{source}: unknown text format {fmt!r}")
    return out


# ---------------------------------------------------------------- CLI --------


def translation_files(folder):
    return sorted(Path(folder).rglob("*.json"))


def cmd_extract(args):
    written, kept = extract(args.dir, args.disc_root, args.only, args.elf)
    print(f"{written} files written to {args.dir} ({kept} existing translations kept)")


def cmd_status(args):
    total = done = 0
    rows = []
    for path, data in load(translation_files(args.dir), hydrate=True, disc_root=args.disc_root):
        entries = data["entries"]
        n = sum(1 for e in entries if e.get("en", "").strip())
        total += len(entries)
        done += n
        if n or args.all:
            rows.append(f"{path.relative_to(args.dir)}: {n}/{len(entries)}")
    unique = {}
    for _path, data in load(translation_files(args.dir), hydrate=True, disc_root=args.disc_root):
        if data.get("skip"):
            continue
        for e in data["entries"]:
            if e.get("skip"):
                continue
            unique[key(e)] = unique.get(key(e), False) or bool(e.get("en", "").strip())
    left = sum(len(ja) for ja, ok in unique.items() if not ok)
    print("\n".join(rows))
    print(f"total: {done}/{total} strings translated ({100 * done / max(total, 1):.1f}%); "
          f"unique Japanese: {sum(unique.values())}/{len(unique)}, {left} characters left")


def program_issues(entry):
    """Problems with an in-place program string: size, printf codes, lines."""
    issues = check_text(entry["ja"], entry["en"])
    if PRINTF.findall(entry["ja"]) != PRINTF.findall(normalize(entry["en"])):
        issues.append(f"printf codes differ: {PRINTF.findall(entry['ja'])} vs {PRINTF.findall(entry['en'])}")
    try:
        size = len(game_text("prog", entry))
    except (ValueError, UnicodeError) as error:
        return issues + [str(error)]
    if size > entry["max"]:
        issues.append(f"{size} bytes; room for {entry['max']}")
    if "width" in entry:
        lines = game_text("prog", entry).decode("cp932").split("\n")
        if len(lines) > entry["lines"]:
            issues.append(f"{len(lines)} lines; the window holds {entry['lines']}")
        return issues
    # "$n" starts a new page in the middle of a line (battle and free-roam talk); count it as a break.
    ja_lines, en_lines = re.split(r"\n|\$n", entry["ja"]), re.split(r"\n|\$n", normalize(entry["en"]))
    if len(en_lines) > len(ja_lines):
        issues.append(f"{len(en_lines)} lines; the Japanese has {len(ja_lines)}")
    room = max(width(line) for line in ja_lines)
    wide = [line for line in en_lines if width(line) > room]
    if wide:
        issues.append(f"line wider than the Japanese ({room} units): {wide[0]!r}")
    return issues


def cmd_check(args):
    problems = 0
    for path, data in load(translation_files(args.dir), hydrate=True, disc_root=args.disc_root):
        for entry in data["entries"]:
            if not entry.get("en", "").strip():
                continue
            if data["format"] == "prog":
                for issue in program_issues(entry):
                    problems += 1
                    print(f"{path.relative_to(args.dir)} {entry['id']}: {issue}")
                continue
            issues = check_text(entry["ja"], entry["en"])
            if not issues:
                try:
                    text = game_text(data["format"], entry).decode("cp932")
                    rules = LAYOUT[data["format"]]
                    # Lines with filled-in text are written whole; the game's word wrap breaks them.
                    too_wide = [line for line in text.split("\n")
                                if width(line.replace(rules["page"], "")) > entry.get("width", rules["width"])
                                and not has_fill(line)]
                    if too_wide and entry.get("kind") != "choices":
                        issues.append(f"line too wide: {too_wide[0]!r}")
                    # A written page longer than the box gets split wherever the line count runs out.
                    limit = entry.get("lines", rules["lines"])
                    if data["format"] == "info":
                        if len(entry["en"].split("\n")) <= INFO_HEADER or entry["en"].split("\n")[INFO_HEADER].strip():
                            issues.append(f"needs {INFO_HEADER} header lines and a blank line before the text")
                        ja_pages, en_pages = entry["ja"].count("$n") + 1, text.count("$n") + 1
                        if en_pages > ja_pages + 1:
                            issues.append(f"{en_pages} pages; the Japanese has {ja_pages}")
                    for page in ([] if data["format"] == "info" else normalize(entry["en"]).strip("\n").split("\n\n")):
                        wrapped = [piece for raw in page.split("\n")
                                   for piece in wrap_line(raw.strip(), entry.get("width", rules["width"]))]
                        lines = max(len(box) for box in boxes(wrapped))
                        if lines > limit and entry.get("kind") != "choices":
                            issues.append(f"page over {limit} lines (splits mid-sentence): {page[:40]!r}")
                            break
                    # A voiced event line plays clip voice+N on page N, so extra pages play the
                    # next lines' voices (exampleSCs/shinjiNoNoMisatoSpeakShugoki.png).
                    if data["format"] == "evs" and entry.get("voice"):
                        ja_pages, en_pages = entry["ja"].count("▽") + 1, text.count("▽") + 1
                        if ja_pages != en_pages:
                            issues.append(f"{en_pages} pages; the voice clips follow the Japanese {ja_pages}")
                    # Free-roam talk does the same with clip message+N (exampleSCs/misatoGendoVoice.png);
                    # message 0 (the tutorial screens) has no voice.
                    if data["format"] == "imtext" and entry.get("message"):
                        ja_pages, en_pages = entry["ja"].count("$n") + 1, text.count("$n") + 1
                        if ja_pages != en_pages:
                            issues.append(f"{en_pages} pages; the voice clips follow the Japanese {ja_pages}")
                    if data["format"] == "mw":
                        size = len(game_text("mw", entry))
                        if size > MW_MAX_BYTES:
                            issues.append(f"{size} bytes; the game drops a feeling over {MW_MAX_BYTES}")
                        if "\n\n" in normalize(entry["en"]).strip("\n"):
                            issues.append("memory talk is one box; no page breaks")
                except ValueError as error:
                    issues.append(str(error))
            for issue in issues:
                problems += 1
                print(f"{path.relative_to(args.dir)} {entry['id']}: {issue}")
    print(f"{problems} problem{'s' if problems != 1 else ''}")
    return 1 if problems else 0


NEWLINE = "⏎"


def ordered_files(folder, pattern=None):
    """Translation files in working order: story events, battle events, then free-roam text."""
    rank = {"EVENT/F": 0, "EVENT/A": 1, "EVENT/E": 2, "EVENT/S": 3, "EVENT/N": 4, "EVENT/B": 5, "EVENT/D": 6,
            "BTL/": 7, "IMTEXT/": 8, "MW/": 9, "FREE/": 10, "PROG/": 11}
    files = []
    for path in translation_files(folder):
        rel = path.relative_to(folder).as_posix()
        if pattern and not fnmatch.fnmatch(rel, pattern):
            continue
        group = next((r for prefix, r in rank.items() if rel.startswith(prefix)), 12)
        files.append((group, rel, path))
    return [(rel, path) for _g, rel, path in sorted(files)]


def cmd_todo(args):
    folder = Path(args.dir)
    loaded = {p: d for p, d in load(translation_files(folder), hydrate=True, disc_root=args.disc_root)}
    done = set()
    for _rel, path in ordered_files(folder):
        for entry in loaded[path]["entries"]:
            if entry.get("en", "").strip():
                done.add(key(entry))
    printed = chars = 0
    current = None
    for rel, path in ordered_files(folder, args.files):
        data = loaded[path]
        if data.get("skip"):
            continue
        for entry in data["entries"]:
            if key(entry) in done or not entry.get("ja", "?").strip() or entry.get("skip"):
                continue
            done.add(key(entry))
            if chars >= args.chars:
                return
            if rel != current:
                print(f"# {rel}")
                current = rel
            who = entry.get("who") or (f"speaker {entry['speaker']}" if "speaker" in entry else "")
            if entry.get("form"):
                who += f" ({entry['form']})"
            if entry.get("kind") == "choices":
                who = "choices"
            ja = entry.get("ja", "(Japanese not found on the disc)")
            print(f"{entry['id']} | {who} | {ja.replace(chr(10), NEWLINE)}")
            printed += 1
            chars += len(ja)


def cmd_put(args):
    folder = Path(args.dir)
    batch = {}
    current = None
    for line in Path(args.batch).read_text().splitlines():
        if line.startswith("# "):
            current = line[2:].strip()
            continue
        if not line.strip():
            continue
        parts = [p.strip() for p in line.split("|")]   # English may not contain "|"
        if current is None or len(parts) < 2:
            raise SystemExit(f"bad batch line: {line!r}")
        batch.setdefault(current, {})[parts[0]] = parts[-1].replace(NEWLINE, "\n")
    loaded = {p: d for p, d in load(translation_files(folder), hydrate=True, disc_root=args.disc_root)}
    files = {rel: (path, loaded[path]) for rel, path in ordered_files(folder)}
    stored = {}   # ja -> (file, id, en)
    for rel, entries in batch.items():
        if rel not in files:
            raise SystemExit(f"no translation file {rel}")
        by_id = {e["id"]: e for e in files[rel][1]["entries"]}
        for entry_id, english in entries.items():
            if entry_id not in by_id:
                raise SystemExit(f"{rel}: no entry {entry_id}")
            entry = by_id[entry_id]
            entry["en"] = english
            entry.pop("same_as", None)
            stored[key(entry)] = (rel, entry_id, entry["en"])
    # Translations already in other files also cover new entries with the same Japanese
    # (e.g. after a new source is extracted), but only where nothing is written yet; the batch wins.
    from_batch = set(stored)
    for rel, (_path, data) in files.items():
        for entry in data["entries"]:
            if entry.get("en", "").strip() and not entry.get("same_as") and not entry.get("skip"):
                stored.setdefault(key(entry), (rel, entry["id"], entry["en"]))
    copied = 0
    changed = set(batch)
    for rel, (path, data) in files.items():
        for entry in data["entries"]:
            source = stored.get(key(entry))
            if not source or (source[0] == rel and source[1] == entry["id"]) or entry.get("skip"):
                continue
            mine = entry.get("en", "").strip()
            if not mine or (entry.get("same_as") and key(entry) in from_batch):
                link = f"{source[0]}#{source[1]}"
                if data.get("format") == "prog" and program_issues({**entry, "en": source[2]}):
                    continue        # a program string has fixed room; this repeat needs its own wording
                if entry.get("en") != source[2] or entry.get("same_as") != link:
                    entry["en"] = source[2]
                    entry["same_as"] = link
                    copied += 1
                    changed.add(rel)
    for rel in changed:
        path, data = files[rel]
        save(path, data)
    print(f"{sum(len(v) for v in batch.values())} translations stored, {copied} repeats filled")


def cmd_preview(args):
    for path, data in load(translation_files(args.dir), hydrate=True, disc_root=args.disc_root):
        for entry in data["entries"]:
            if entry["id"] == args.id:
                print(f"[{path.relative_to(args.dir)}] {entry['id']}")
                print("ja:\n" + entry["ja"])
                if entry.get("en", "").strip():
                    print("game:\n" + game_text(data["format"], entry).decode("cp932"))
                return 0
    print(f"no entry {args.id}", file=sys.stderr)
    return 1


def cmd_strip(args):
    """Remove the game's Japanese from translation files (extract and put already write them this way)."""
    count = 0
    for path, data in load(translation_files(args.dir)):
        if any("ja" in e for e in data["entries"]):
            save(path, data)
            count += 1
    print(f"{count} files stripped of Japanese")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--disc-root", default=str(DISC_ROOT))
    sub = parser.add_subparsers(dest="command", required=True)
    p = sub.add_parser("extract")
    p.add_argument("dir")
    p.add_argument("--only", help="only files matching this pattern, e.g. 'EVENT/F0*'")
    p.add_argument("--elf", help="the game's ELF (default: eva2.elf)")
    p.set_defaults(run=cmd_extract)
    p = sub.add_parser("status")
    p.add_argument("dir")
    p.add_argument("--all", action="store_true", help="also list untouched files")
    p.set_defaults(run=cmd_status)
    p = sub.add_parser("check")
    p.add_argument("dir")
    p.set_defaults(run=cmd_check)
    p = sub.add_parser("todo")
    p.add_argument("dir")
    p.add_argument("--files", help="only files matching this pattern, e.g. 'EVENT/F0*'")
    p.add_argument("--chars", type=int, default=6000, help="stop after about this many Japanese characters")
    p.set_defaults(run=cmd_todo)
    p = sub.add_parser("put")
    p.add_argument("dir")
    p.add_argument("batch")
    p.set_defaults(run=cmd_put)
    p = sub.add_parser("strip")
    p.add_argument("dir")
    p.set_defaults(run=cmd_strip)
    p = sub.add_parser("preview")
    p.add_argument("dir")
    p.add_argument("id")
    p.set_defaults(run=cmd_preview)
    args = parser.parse_args()
    return args.run(args) or 0


if __name__ == "__main__":
    sys.exit(main())
