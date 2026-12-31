#!/usr/bin/env python3
"""Build and inspect EVA2 mods.

A mod is a folder under mods/ with a mod.json. Building the enabled mods writes
the disc files they change into one folder under build/mods/. tools/english.py
puts the translation's folder where the desktop game finds it. The game files
in disc/ are never changed.

    eva2_mod.py list                          mods found and whether they check out
    eva2_mod.py members SYS/SYSTEM.HAR        an archive's members (index, name, size)
    eva2_mod.py export GAME/SCREEN.HAR -o DIR textures as PNGs, for editing
    eva2_mod.py build button-prompts [...]    build an overlay; prints its folder
        --set button-prompts.style=switch     choose a mod option (default: the mod's own default)
"""

import argparse
from concurrent.futures import ProcessPoolExecutor
import hashlib
import json
import re
import shutil
import struct
import sys
import tempfile
import threading
import zlib
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parent.parent
sys.path.insert(0, str(HERE))
from eva2_assets import Archive, Texture, composite, open_archive, read_png, write_png  # noqa: E402
import eva2_text  # noqa: E402
import eva2_font  # noqa: E402
import eva2_ui  # noqa: E402

MODS_DIR = REPO / "mods"
DISC_ROOT = REPO / "disc"
BUILD_ROOT = REPO / "build" / "mods"
FORMAT = 1
KEEP_BUILDS = 4
PASTE_MODES = ("over", "replace", "opaque", "patch", "sprite")

# Features of the desktop game a mod can ask for:
#   word-wrap  break text lines between words (hhtext.c); the English text needs it
#              because the names the game fills in have unknown lengths.
#   ascii-numbers  numbers and areas the game fills into text ($d, $f-$k) in ASCII instead of
#              full-width digits (evseq.c): "Angel No. 7," not "Angel No. ７ ,".
RUNTIME_FEATURES = ("word-wrap", "ascii-numbers")


class ModError(Exception):
    pass


class Mod:
    def __init__(self, folder):
        self.folder = Path(folder)
        try:
            self.manifest = json.loads((self.folder / "mod.json").read_text())
        except (OSError, ValueError) as error:
            raise ModError(f"{self.folder.name}/mod.json: {error}")
        m = self.manifest
        if m.get("format", FORMAT) != FORMAT:
            raise ModError(f"{self.folder.name}: mod.json format {m.get('format')} is not supported")
        self.id = m.get("id") or self.folder.name
        self.name = m.get("name", self.id)
        self.version = str(m.get("version", ""))
        self.author = m.get("author", "")
        self.description = m.get("description", "")
        self.textures = m.get("textures", [])
        self.fonts = m.get("fonts", [])        # [{"file": "SYS/MINCHO.HFT", "glyphs": "fonts/....json"}]
        # Runtime features the mod needs, written to "eva2.runtime" (see RUNTIME_FEATURES).
        self.runtime = m.get("runtime", [])
        unknown = sorted(set(self.runtime) - set(RUNTIME_FEATURES))
        if unknown:
            raise ModError(f"{self.id}: unknown runtime feature {', '.join(unknown)} "
                           f"(known: {', '.join(RUNTIME_FEATURES)})")
        self.options = m.get("options", [])
        for option in self.options:
            values = [c.get("value") for c in option.get("choices", [])]
            if not option.get("id") or not values or option.get("default", values[0]) not in values:
                raise ModError(f"{self.id}: option {option.get('id')!r} needs an id, choices and a default "
                               "that is one of them")

    def settings(self, chosen=None):
        """{option id: value} with every option set; missing or unknown values take the default."""
        chosen = chosen or {}
        result = {}
        for option in self.options:
            values = [c["value"] for c in option["choices"]]
            value = chosen.get(option["id"])
            result[option["id"]] = value if value in values else option.get("default", values[0])
        return result

    def edits(self, settings):
        """The texture edits with "{option}" in image paths replaced by the chosen value."""
        def fill(text):
            def value(match):
                if match.group(1) not in settings:
                    raise ModError(f"{self.id}: {text!r} names no option {match.group(1)!r}")
                return str(settings[match.group(1)])
            return re.sub(r"\{([A-Za-z0-9_-]+)\}", value, text)
        return [{**edit, "image": fill(edit["image"])} if "image" in edit else edit for edit in self.textures]

    def disc_files(self):
        """Whole-file replacements: mods/<id>/disc/<DIR>/<FILE> -> "<DIR>/<FILE>"."""
        root = self.folder / "disc"
        if not root.is_dir():
            return {}
        return {p.relative_to(root).as_posix().upper(): p for p in sorted(root.rglob("*")) if p.is_file()}

    def text_files(self):
        """Translation files (tools/eva2_text format) under mods/<id>/text/."""
        root = self.folder / "text"
        return sorted(root.rglob("*.json")) if root.is_dir() else []

    def footprint(self, settings=None):
        """What this mod changes, for conflict checks: {(kind, disc path, item): label}.
        kind is "file" (whole-file replacement; item ""), "texture" (item: member), "font" (item: letter
        code) or "text" (item: entry id; disc path: the file the text lives in)."""
        settings = self.settings(settings)
        cache_key = json.dumps(settings, sort_keys=True)
        if getattr(self, "_footprint", (None,))[0] == cache_key:
            return self._footprint[1]
        touched = {}
        for path in self.disc_files():
            touched[("file", disc_path(path), "")] = f"replaces {disc_path(path)}"
        for edit in self.edits(settings):
            archive = disc_path(edit["archive"])
            touched[("texture", archive, edit["member"])] = f"texture {edit['member']} in {archive}"
        for font in self.fonts:
            try:
                glyphs = json.loads((self.folder / font["glyphs"]).read_text()).get("glyphs", {})
            except (OSError, ValueError):
                glyphs = {}
            path = disc_path(font["file"])
            for code in glyphs:
                touched[("font", path, code.upper())] = f"letter {chr(int(code, 16))!r} in {path}"
        for text_file in self.text_files():
            try:
                data = json.loads(text_file.read_text())
            except (OSError, ValueError):
                continue
            source = disc_path(data.get("source", ""))
            for entry in data.get("entries", []):
                if entry.get("en", "").strip():
                    touched[("text", source, entry["id"])] = f"text {entry['id']} in {source}"
        self._footprint = (cache_key, touched)
        return touched

    def inputs(self, settings):
        """Every file the build reads from this mod, for the build hash."""
        files = [self.folder / "mod.json", *self.disc_files().values(), *self.text_files()]
        files += [self.folder / t["image"] for t in self.edits(settings) if t.get("image")]
        files += [self.folder / f["glyphs"] for f in self.fonts]
        return sorted(set(files))


def conflicts(mods, options=None):
    """Overlaps between mods applied in this order: [{"first", "second", "count", "examples", "replaced"}].
    The later mod wins: its version of a shared item is the one used. "replaced" means the later mod replaces
    a whole file the earlier one edits (or the other way round), so the earlier changes to it are lost."""
    prints = [(mod, mod.footprint((options or {}).get(mod.id))) for mod in mods]
    found = []
    for i, (first, a) in enumerate(prints):
        a_files = {k[1] for k in a if k[0] == "file"}
        a_paths = {k[1] for k in a}
        for second, b in prints[i + 1:]:
            b_files = {k[1] for k in b if k[0] == "file"}
            b_paths = {k[1] for k in b}
            shared = sorted(set(a) & set(b))
            # A whole-file replacement collides with anything the other mod does to that file.
            whole = sorted((b_files & a_paths) | (a_files & b_paths))
            if not shared and not whole:
                continue
            examples = [a.get(k) or b.get(k) for k in shared[:3]] + [f"whole file {p}" for p in whole[:2]]
            found.append({"first": first.id, "second": second.id, "count": len(shared) + len(whole),
                          "examples": examples, "replaced": bool(b_files & a_paths)})
    return found


def describe_conflict(conflict, names):
    """One sentence for a conflict, naming the mods by their display names."""
    first, second = names.get(conflict["first"], conflict["first"]), names.get(conflict["second"], conflict["second"])
    items = "; ".join(conflict["examples"])
    more = conflict["count"] - len(conflict["examples"])
    if more > 0:
        items += f"; and {more} more"
    if conflict["replaced"]:
        return f"{second} replaces a file that {first} changes, so {first}'s changes to it are lost ({items})."
    return f"{first} and {second} both change {conflict['count']} item(s); {second} is applied later and wins ({items})."


def find_mods(mods_dir=MODS_DIR):
    """{id: Mod} for every mods/*/mod.json, plus {folder name: error} for broken ones."""
    mods, errors = {}, {}
    for manifest in sorted(Path(mods_dir).glob("*/mod.json")):
        try:
            mod = Mod(manifest.parent)
            mods[mod.id] = mod
        except ModError as error:
            errors[manifest.parent.name] = str(error)
    return mods, errors


def disc_path(name):
    """A disc path as the game's file search normalizes it: "GAME/SCREEN.HAR"."""
    parts = [p for p in str(name).replace("\\", "/").split("/") if p]
    if not parts or any(p in (".", "..") for p in parts):
        raise ModError(f"bad disc path {name!r}")
    return "/".join(parts).upper()


def build_hash(mods, options=None):
    # The builder's own code is part of the hash, so a changed tool never reuses an old build.
    digest = hashlib.sha256(b"".join(p.read_bytes() for p in sorted(HERE.glob("*.py"))))
    for mod in mods:
        settings = mod.settings((options or {}).get(mod.id))
        digest.update(f"mod {mod.id} {json.dumps(settings, sort_keys=True)}\n".encode())
        for path in mod.inputs(settings):
            digest.update(f"{path.relative_to(mod.folder).as_posix()}\n".encode())
            digest.update(path.read_bytes() if path.is_file() else b"<missing>")
    return digest.hexdigest()[:16]


def overlay_dir(mods, build_root=BUILD_ROOT, options=None):
    return Path(build_root) / build_hash(mods, options)


def paint(base, texture, edit, mod, original=None):
    """Apply one edit's image to the RGBA bytearray `base` of `texture` (not yet encoded)."""
    if edit.get("mode") == "sprite":
        # Not pixels: the rectangle the game cuts out as piece number "sprite".
        texture.set_sprite(edit["sprite"], [*edit["at"], *edit["size"]])
        return
    if edit.get("mode") == "patch":
        # Painted-out rectangle: the fill comes from the texture itself, the mod only has the text layer.
        layer = None
        if edit.get("image"):
            image_path = mod.folder / edit["image"]
            if not image_path.is_file():
                raise ModError(f"{mod.id}: image {edit['image']} not found")
            _w, _h, rows = read_png(image_path)
            layer = b"".join(rows)
        x0, y0 = edit["at"]
        w, h = edit["size"]
        if x0 < 0 or y0 < 0 or x0 + w > texture.width or y0 + h > texture.height:
            raise ModError(f"{mod.id}: patch at {x0},{y0} does not fit in {edit['member']}")
        eva2_ui.apply_patch(base, original, texture.width, texture.height, edit, layer)
        return
    image_path = mod.folder / edit["image"]
    if not image_path.is_file():
        raise ModError(f"{mod.id}: image {edit['image']} not found")
    width, height, rows = read_png(image_path)
    image = b"".join(rows)
    at = edit.get("at")
    if at is None:
        if (width, height) != (texture.width, texture.height):
            raise ModError(f"{mod.id}: {edit['image']} is {width}x{height}, but {edit['member']} is "
                           f"{texture.width}x{texture.height} (give \"at\" to paste a smaller image)")
        base[:] = image
        return
    x0, y0 = int(at[0]), int(at[1])
    if x0 < 0 or y0 < 0 or x0 + width > texture.width or y0 + height > texture.height:
        raise ModError(f"{mod.id}: {edit['image']} at {x0},{y0} does not fit in {edit['member']} "
                       f"({texture.width}x{texture.height})")
    mode = edit.get("mode", "over")
    if mode not in PASTE_MODES:
        raise ModError(f"{mod.id}: mode must be one of {', '.join(PASTE_MODES)}")
    if mode == "over":
        base[:] = composite(base, texture.width, image, width, height, x0, y0)
        return
    for y in range(height):
        for x in range(width):
            src = image[(y * width + x) * 4:(y * width + x) * 4 + 4]
            if mode == "opaque" and src[3] != 255:
                continue
            dst = ((y0 + y) * texture.width + x0 + x) * 4
            base[dst:dst + 4] = src


def edited_texture(data, edits, mod):
    """A texture's file with edits painted on."""
    texture = Texture(data)
    original = texture.rgba()
    base = bytearray(original)
    for edit in edits:
        paint(base, texture, edit, mod, original)
    texture.set_rgba(bytes(base))
    return texture.to_bytes()


def apply_textures(archives, mod):
    """Apply edits to the members of archives: [(archive, edits)]. Each member is decoded and re-encoded once,
    and the same art with the same edits in several archives is only done once."""
    todo, places = {}, []
    for archive, edits in archives:
        by_member = {}
        for edit in edits:
            by_member.setdefault(edit["member"], []).append(edit)
        for name, member_edits in by_member.items():
            member = archive.find(name)
            key = bytes(member.data), json.dumps([{k: e.get(k) for k in ("image", "at", "mode", "size", "fill", "poly", "sprite")}
                                                  for e in member_edits])
            todo[key] = member_edits
            places.append((archive, member, key))
    order = sorted(todo, key=lambda key: -len(key[0]))      # large ones first, so none is left alone at the end
    with ProcessPoolExecutor() as pool:
        done = dict(zip(order, pool.map(edited_texture, [k[0] for k in order], [todo[k] for k in order], [mod] * len(order))))
    for archive, member, key in places:
        archive.replace(member, done[key])


def elf_patch(original, patched):
    """The E2PATCH2 file (read by native/desktop/patches.c) that turns the
    loaded `original` ELF's data into `patched`'s: changed byte runs, with their PS2
    addresses and the CRC32 of the original bytes, which the game checks before writing."""
    from formats import elf_data_ranges
    records = []
    for start, end, vaddr in elf_data_ranges(original):
        pos = start
        while pos < end:
            if original[pos] == patched[pos]:
                pos += 1
                continue
            run_end = pos
            while run_end < end and (original[run_end] != patched[run_end] or
                                     original[run_end:run_end + 8] != patched[run_end:run_end + 8]):
                run_end += 1
            records.append((vaddr + pos - start, original[pos:run_end], patched[pos:run_end]))
            pos = run_end
    out = bytearray(b"E2PATCH2" + struct.pack("<I", len(records)))
    for address, old, new in records:
        out += struct.pack("<III", address, len(new), zlib.crc32(old)) + new
    return bytes(out), len(records)


def mark(text):
    """FNV-1a with 64 bits"""
    value = 0xCBF29CE484222325
    for byte in text:
        value = (value ^ byte) * 0x100000001B3 & 0xFFFFFFFFFFFFFFFF
    return value


def strings_file(strings):
    """The E2TEXT2 file (read by native/desktop/patches.c): where a text is ("free", or "free/im0238" for one
    source file), the mark of the original and its replacement."""
    out = bytearray(b"E2TEXT2\0" + struct.pack("<I", len(strings)))
    for (where, old), new in sorted(strings.items()):
        out += struct.pack("<HHH", len(where), 8, len(new)) + where.encode() + struct.pack("<Q", mark(old)) + new
    return bytes(out)


def build(mods, disc_root=DISC_ROOT, build_root=BUILD_ROOT, log=None, options=None, elf=None):
    """Build (or reuse) the overlay for `mods`, applied in order; returns its folder.

    `options` is {mod id: {option id: value}}; options left out take their defaults.
    What the game needs besides disc files: "eva2.elf.patch" changes the program's data, "eva2.strings"
    the text in the C source, and "eva2.runtime" lists the features to turn on.
    """
    log = log or (lambda _message: None)
    options = options or {}
    target = overlay_dir(mods, build_root, options)
    if (target / "overlay.json").is_file():
        return target
    staging = target.with_name(target.name + ".tmp")
    shutil.rmtree(staging, ignore_errors=True)
    staging.mkdir(parents=True)
    files = {}      # disc path -> bytes
    sources = {}    # disc path -> [mod ids]
    strings = {}    # (source file or module, original) -> replacement

    def current(path):
        if path not in files:
            original = Path(disc_root) / path
            if path == eva2_text.ELF:
                original = Path(elf or eva2_text.default_elf())
            if not original.is_file():
                raise ModError(f"{path} is not on the disc (looked in {disc_root})")
            files[path] = original.read_bytes()
        return files[path]

    for mod in mods:
        for path, source in mod.disc_files().items():
            files[disc_path(path)] = source.read_bytes()
            sources.setdefault(disc_path(path), []).append(mod.id)
        by_archive = {}
        for edit in mod.edits(mod.settings(options.get(mod.id))):
            by_archive.setdefault(disc_path(edit["archive"]), []).append(edit)
        archives = {}
        try:
            for path in by_archive:
                archives[path] = open_archive(current(path))
            apply_textures([(archives[path], edits) for path, edits in by_archive.items()], mod)
        except (KeyError, ValueError) as error:
            raise ModError(f"{mod.id}: {error}")
        files.update((path, archive.to_bytes()) for path, archive in archives.items())
        for path, edits in by_archive.items():
            sources.setdefault(path, []).append(mod.id)
            log(f"{mod.id}: {path} ({len(edits)} texture{'s' if len(edits) != 1 else ''})")

        for font in mod.fonts:
            path = disc_path(font["file"])
            try:
                files[path] = eva2_font.apply(current(path), mod.folder / font["glyphs"])
            except (OSError, KeyError, ValueError) as error:
                raise ModError(f"{mod.id}: {path}: {error}")
            sources.setdefault(path, []).append(mod.id)
            log(f"{mod.id}: {path} (letters from {font['glyphs']})")

        if mod.text_files():
            try:
                texts = eva2_text.load(mod.text_files())
                strings.update(eva2_text.program_strings(current, texts))
                translated = eva2_text.apply(current, texts, runtime_wrap="word-wrap" in mod.runtime)
            except (KeyError, ValueError, UnicodeError) as error:
                raise ModError(f"{mod.id}: text: {error}")
            for path, data in translated.items():
                files[path] = data
                sources.setdefault(path, []).append(mod.id)
            log(f"{mod.id}: text in {len(translated)} file{'s' if len(translated) != 1 else ''}")

    runtime = sorted({feature for mod in mods for feature in mod.runtime})
    if runtime:
        (staging / "eva2.runtime").write_text("".join(f"{feature}\n" for feature in runtime))
        log(f"runtime: {', '.join(runtime)}")
    if eva2_text.ELF in files:
        original = Path(elf or eva2_text.default_elf()).read_bytes()
        patch, count = elf_patch(original, files.pop(eva2_text.ELF))
        (staging / "eva2.elf.patch").write_bytes(patch)
        log(f"eva2.elf: {count} patched byte runs")
    if strings:
        (staging / "eva2.strings").write_bytes(strings_file(strings))
        log(f"eva2.strings: {len(strings)} texts")
    for path, data in files.items():
        out = staging / path
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_bytes(data)
    def original_size(path):
        original = Path(disc_root) / path
        return original.stat().st_size if original.is_file() else None

    summary = {"mods": [{"id": m.id, "version": m.version, "options": m.settings(options.get(m.id))}
                        for m in mods],
               "files": {p: {"size": len(files[p]), "original_size": original_size(p),
                             "mods": sources.get(p, [])} for p in sorted(files)}}
    (staging / "overlay.json").write_text(json.dumps(summary, indent=2) + "\n")
    shutil.rmtree(target, ignore_errors=True)
    staging.rename(target)
    prune(build_root, keep=target)
    return target


def prune(build_root, keep):
    builds = sorted((p for p in Path(build_root).iterdir() if p.is_dir() and p != keep),
                    key=lambda p: p.stat().st_mtime, reverse=True)
    for old in builds[KEEP_BUILDS - 1:]:
        shutil.rmtree(old, ignore_errors=True)


_CHECK_LOCK = threading.Lock()


def png_size(path):
    """(width, height) from a PNG's header, without decoding it."""
    with open(path, "rb") as f:
        head = f.read(24)
    if head[:8] != b"\x89PNG\r\n\x1a\n":
        raise ModError(f"{path}: not a PNG file")
    return struct.unpack(">II", head[16:24])


def validate(mod, settings=None, disc_root=DISC_ROOT, elf=None):
    """Check that `mod` applies, quickly: every file, archive, member, image and rectangle it names exists and
    fits, and its fonts and text apply. Textures are not re-encoded (that is the slow part of a build)."""
    settings = mod.settings(settings)
    cache = {}

    def current(path):
        if path not in cache:
            original = Path(disc_root) / path
            if path == eva2_text.ELF:
                original = Path(elf or eva2_text.default_elf())
            if not original.is_file():
                raise ModError(f"{path} is not on the disc (looked in {disc_root})")
            cache[path] = original.read_bytes()
        return cache[path]

    for path, source in mod.disc_files().items():
        if not source.is_file():
            raise ModError(f"{mod.id}: {source} is missing")
    archives = {}
    for edit in mod.edits(settings):
        path = disc_path(edit["archive"])
        try:
            if path not in archives:
                archives[path] = open_archive(current(path))
            texture = Texture(archives[path].find(edit["member"]).data)
        except (KeyError, ValueError) as error:
            raise ModError(f"{mod.id}: {path} {edit.get('member')}: {error}")
        mode = edit.get("mode", "over" if edit.get("at") is not None else "replace")
        if mode not in PASTE_MODES:
            raise ModError(f"{mod.id}: mode must be one of {', '.join(PASTE_MODES)}")
        size = None
        if edit.get("image"):
            image = mod.folder / edit["image"]
            if not image.is_file():
                raise ModError(f"{mod.id}: image {edit['image']} not found")
            size = png_size(image)
        if mode in ("patch", "sprite"):
            size = tuple(edit["size"])
        if mode == "sprite":
            try:
                texture.sprite(edit["sprite"])
            except ValueError as error:
                raise ModError(f"{mod.id}: {path} {edit['member']}: {error}")
        at = edit.get("at")
        if at is None:
            if size != (texture.width, texture.height):
                raise ModError(f"{mod.id}: {edit['image']} is {size[0]}x{size[1]}, but {edit['member']} is "
                               f"{texture.width}x{texture.height} (give \"at\" to paste a smaller image)")
        elif at[0] < 0 or at[1] < 0 or at[0] + size[0] > texture.width or at[1] + size[1] > texture.height:
            raise ModError(f"{mod.id}: {edit.get('image', 'patch')} at {at[0]},{at[1]} does not fit in "
                           f"{edit['member']} ({texture.width}x{texture.height})")
    for font in mod.fonts:
        path = disc_path(font["file"])
        try:
            eva2_font.apply(current(path), mod.folder / font["glyphs"])
        except (OSError, KeyError, ValueError) as error:
            raise ModError(f"{mod.id}: {path}: {error}")
    if mod.text_files():
        try:
            eva2_text.apply(current, eva2_text.load(mod.text_files()))
        except (KeyError, ValueError, UnicodeError) as error:
            raise ModError(f"{mod.id}: text: {error}")


def check(mod, disc_root=DISC_ROOT, build_root=BUILD_ROOT):
    """Validate `mod` with each choice of each option; raises ModError if one does not apply. A variant
    whose exact inputs passed before (same build hash) is not checked again: the passes are remembered
    in <build_root>/checked.json."""
    variants = [{}] + [{option["id"]: choice["value"]} for option in mod.options for choice in option["choices"]]
    record = Path(build_root) / "checked.json"
    try:
        passed = set(json.loads(record.read_text()))
    except (OSError, ValueError):
        passed = set()
    todo = [(v, build_hash([mod], {mod.id: v})) for v in variants]
    todo = [(v, h) for v, h in todo if h not in passed]
    if not todo:
        return
    for variant, digest in todo:
        validate(mod, variant, disc_root)
        passed.add(digest)
    with _CHECK_LOCK:           # several mods can be checked at once : merge, don't overwrite
        try:
            passed |= set(json.loads(record.read_text()))
        except (OSError, ValueError):
            pass
        try:
            record.parent.mkdir(parents=True, exist_ok=True)
            record.write_text(json.dumps(sorted(passed)) + "\n")
        except OSError:
            pass


# ---------------------------------------------------------------- CLI --------


def cmd_check(args):
    mods, errors = find_mods(args.mods_dir)
    for mod_id in args.mod:
        if mod_id not in mods:
            raise ModError(errors.get(mod_id) or f"no mod {mod_id!r} in {args.mods_dir}")
        check(mods[mod_id], args.disc_root, Path(args.build_root))
        print(f"{mod_id}: applies")


def cmd_conflicts(args):
    mods, errors = find_mods()
    order = args.order or sorted(mods)
    missing = [i for i in order if i not in mods]
    if missing:
        raise SystemExit(f"no mod with id {', '.join(missing)} (have: {', '.join(sorted(mods))})")
    names = {i: m.name for i, m in mods.items()}
    found = conflicts([mods[i] for i in order])
    for conflict in found:
        print(describe_conflict(conflict, names))
    print(f"{len(found)} conflict{'s' if len(found) != 1 else ''} in load order {' > '.join(order)}")


def cmd_list(args):
    mods, errors = find_mods(args.mods_dir)
    for mod in mods.values():
        try:
            check(mod, args.disc_root)
            status = "ok"
        except ModError as error:
            status = f"error: {error}"
        print(f"{mod.id:20} {mod.version:8} {mod.name}  [{status}]")
        for option in mod.options:
            values = ", ".join(c["value"] for c in option["choices"])
            print(f"{'':30} --set {mod.id}.{option['id']}={{{values}}}  (default {mod.settings()[option['id']]})")
    for folder, error in errors.items():
        print(f"{folder:20} {'':8} [error: {error}]")


def cmd_members(args):
    archive = Archive.load(Path(args.disc_root) / disc_path(args.archive))
    for i, member in enumerate(archive.members):
        kind = ""
        if member.data[:4] in (b"HGPT", b"HGMT"):
            try:
                texture = Texture(member.data)
                kind = f"texture {texture.width}x{texture.height}"
            except ValueError as error:
                kind = f"texture ({error})"
        print(f"#{i:<4} {member.name:20} {len(member.data):8}  {kind}")


def cmd_export(args):
    path = disc_path(args.archive)
    archive = Archive.load(Path(args.disc_root) / path)
    out = Path(args.output)
    out.mkdir(parents=True, exist_ok=True)
    chosen = [archive.find(name) for name in args.member] if args.member else archive.members
    for member in chosen:
        if member.data[:4] not in (b"HGPT", b"HGMT"):
            continue
        try:
            texture = Texture(member.data)
        except ValueError as error:
            print(f"skipped {member.name}: {error}")
            continue
        name = member.name if member.name else f"#{archive.members.index(member)}"
        target = out / (Path(name).stem + ".png")
        write_png(target, texture.width, texture.height, texture.rgba())
        print(f"{target}  ({texture.width}x{texture.height})")


def cmd_build(args):
    mods, errors = find_mods(args.mods_dir)
    chosen = []
    for mod_id in args.mod:
        if mod_id not in mods:
            raise ModError(errors.get(mod_id) or f"no mod {mod_id!r} in {args.mods_dir}")
        chosen.append(mods[mod_id])
    options = {}
    for setting in args.set:
        key, _, value = setting.partition("=")
        mod_id, _, option = key.partition(".")
        mod = mods.get(mod_id)
        if mod is None or not option or option not in mod.settings():
            raise ModError(f"--set {setting}: expected MOD.OPTION=VALUE naming one of a mod's options")
        if mod.settings({option: value})[option] != value:
            raise ModError(f"--set {setting}: {value!r} is not one of the option's choices")
        options.setdefault(mod_id, {})[option] = value
    print(build(chosen, args.disc_root, Path(args.build_root), log=lambda m: print(m, file=sys.stderr),
                options=options))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--mods-dir", default=str(MODS_DIR))
    parser.add_argument("--disc-root", default=str(DISC_ROOT))
    parser.add_argument("--build-root", default=str(BUILD_ROOT))
    sub = parser.add_subparsers(dest="command", required=True)
    sub.add_parser("list").set_defaults(run=cmd_list)
    p = sub.add_parser("check", help="check that mods apply (fast; remembers passes)")
    p.add_argument("mod", nargs="+")
    p.set_defaults(run=cmd_check)
    p = sub.add_parser("conflicts", help="what enabled mods change in common, and which one wins")
    p.add_argument("order", nargs="*", help="mod ids in load order, first applied first (default: all, by id)")
    p.set_defaults(run=cmd_conflicts)
    p = sub.add_parser("members")
    p.add_argument("archive")
    p.set_defaults(run=cmd_members)
    p = sub.add_parser("export")
    p.add_argument("archive")
    p.add_argument("member", nargs="*")
    p.add_argument("-o", "--output", required=True)
    p.set_defaults(run=cmd_export)
    p = sub.add_parser("build")
    p.add_argument("mod", nargs="*")
    p.add_argument("--set", action="append", default=[], metavar="MOD.OPTION=VALUE")
    p.set_defaults(run=cmd_build)
    args = parser.parse_args()
    try:
        args.run(args)
    except ModError as error:
        print(f"error: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
