#!/usr/bin/env python3
"""Split the mode overlays (PROG/*.BIN on the disc) with splat, as eva2.yaml does for the main ELF.

usage: prog_split.py [NAME ...]        split overlays (default: every config/prog/*.txt)
       prog_split.py --units NAME      suggest units from the header string blocks

Each overlay is linked at 0x01F00000 and loaded over the last one, so the splits are separate
programs. config/prog/NAME.txt holds the layout:

    file    TITLE.BIN  SHA1
    reginfo 1f03920         # linker output between .text and .data
    data    1f03980 opening # .data from here on comes from this C unit
    data    1f03990         # assembly again
    rodata  1f04280
    bss     1f05588 1f06000
    unit    title  1f00000  1f04280  [c]     name, .text, .rodata (- for none), C source

A unit is src/prog/NAME/<unit>.c when marked c, otherwise asm. Symbols carry the overlay's name
(func_title_01F00000) because all five programs use the same addresses. Symbols of the main ELF keep
theirs and resolve against build/eva2.elf. The files come from disc/PROG (a link to the extracted disc).
"""
import glob, hashlib, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = 0x1F00000
NM = "tools/bin/mips-ps2-decompals-nm"
MARKER = "[警告] イベント処理コールバックを上書きします。".encode("shift_jis")


class Layout:
    def __init__(self, name):
        self.name, self.units, self.reginfo, self.datas = name, [], None, []
        self.path = f"{ROOT}/config/prog/{name}.txt"
        for line in open(self.path, encoding="utf-8"):
            p = line.split("#")[0].split()
            if not p:
                continue
            if p[0] == "file":
                self.file, self.sha1 = p[1:]
            elif p[0] == "bss":
                self.bss, self.end = int(p[1], 16), int(p[2], 16)
            elif p[0] == "data":
                self.datas.append((int(p[1], 16), p[2] if len(p) > 2 else None))
            elif p[0] == "unit":
                self.units.append((p[1], int(p[2], 16), None if p[3] == "-" else int(p[3], 16), p[4:] == ["c"]))
            else:
                setattr(self, p[0], int(p[1], 16))
        self.data = self.datas[0][0]
        raw = open(f"{ROOT}/disc/PROG/{self.file}", "rb").read()
        if hashlib.sha1(raw).hexdigest() != self.sha1:
            sys.exit(f"disc/PROG/{self.file} is not the original file")
        self.raw = raw

    def yaml(self, scan=False):
        """The splat configuration; scan splits every unit as assembly, for tools/match.py and pasm.py."""
        n, off = self.name, lambda a: f"0x{a - BASE:06X}"
        # Units without strings have no .rodata of their own.
        units = sorted(self.units, key=lambda u: u[1])
        datas, asm, out = self.datas, f"asm/prog/{n}", "build/prog"
        if scan:
            units, datas = [(u, t, r, False) for u, t, r, _ in units], [(a, None) for a, _ in datas]
            asm = out = f"build/prog/scan/{n}"
        sub = [f"      - [{off(t)}, {'c' if c else 'asm'}, {u}]" for u, t, _, c in units]
        sub += [f"      - [{off(self.reginfo)}, data, reginfo]"] if self.reginfo else []
        sub += [f"      - [{off(a)}, {'.data' if u else 'data'}, {u or f'data_{a:X}'}]" for a, u in datas]
        sub += [f"      - [{off(r)}, {'.rodata' if c else 'rodata'}, {u}]"
                for u, _, r, c in sorted(units, key=lambda u: u[2] or 0) if r]
        sub += [f"      - {{ type: bss, vram: 0x{self.bss:08X}, name: bss }}"]
        return f"""name: {self.file}
options:
  basename: {n}
  target_path: build/prog/{n}.img
  elf_path: build/prog/{n}.elf
  base_path: {ROOT}
  platform: ps2
  compiler: EEGCC
  asm_path: {asm}
  src_path: src/prog/{n}
  build_path: build
  ld_script_path: {out}/{n}.ld
  ld_dependencies: False
  ld_bss_contains_common: True
  create_asm_dependencies: False
  find_file_boundaries: False
  generate_asm_macros_files: False
  o_as_suffix: True
  symbol_name_format: {n}_$VRAM
  symbol_name_format_no_rom: {n}_$VRAM
  symbol_addrs_path:
    - build/prog/main_syms.txt
    - config/prog/{n}_syms.txt
  undefined_funcs_auto_path: {out}/{n}_undefined_funcs.txt
  undefined_syms_auto_path: {out}/{n}_undefined_syms.txt
  string_encoding: SHIFT-JIS
  data_string_encoding: SHIFT-JIS
  rodata_string_guesser_level: 2
  data_string_guesser_level: 2
  named_regs_for_c_funcs: False
  section_order: [.text, .data, .rodata, .bss]
  auto_link_sections: [.data, .rodata, .bss]
segments:
  - name: {n}
    type: code
    start: 0x0
    vram: 0x{BASE:08X}
    bss_size: 0x{self.end - BASE - ((len(self.raw) + 3) & ~3):X}
    subalign: null
    subsegments:
{chr(10).join(sub)}
  - [0x{(len(self.raw) + 3) & ~3:X}]
"""


def patch_ld(lay):
    """Pin the sections to the original addresses; splat aligns each to 16 bytes instead."""
    path = f"build/prog/{lay.name}.ld"
    head, bss = open(path).read().split(f"    {lay.name}_bss_VRAM", 1)
    head = head.replace("        . = ALIGN(., 16);\n", "")
    pin = lambda a: f"        . = 0x{a - BASE:X};\n"
    if lay.reginfo:
        head = re.sub(r"( +build/\S+reginfo\.data\.o)", lambda m: pin(lay.reginfo) + m[1], head)
    # splat lists every unit's .data at its first text mention; place them by address instead.
    head = re.sub(rf" +build/src/\S+\(\.data\);\n| +build/asm/\S+/data/data_\w+\.data\.o\(\.data\);\n", "", head)
    place = "".join(pin(a) + (f"        build/src/prog/{lay.name}/{u}.o(.data);\n" if u else
                              f"        build/asm/prog/{lay.name}/data/data_{a:X}.data.o(.data);\n") for a, u in lay.datas)
    head = head.replace(f"        {lay.name}_DATA_END = .;", place + f"        {lay.name}_DATA_END = .;")
    head = head.replace(f"        {lay.name}_RODATA_START", pin(lay.rodata) + f"        {lay.name}_RODATA_START")
    bss = bss.replace(f".{lay.name}_bss (NOLOAD)", f".{lay.name}_bss 0x{lay.bss:08X} (NOLOAD)")
    open(path, "w").write(head + f"    {lay.name}_bss_VRAM" + bss)


def main_symbols():
    """The main ELF's symbols in splat's format, so overlay code names them as the main code does."""
    out = subprocess.run([NM, "build/eva2.elf"], capture_output=True, text=True, check=True).stdout
    lines, seen, names = [], set(), set()
    for line in out.splitlines():
        addr, kind, name = line.split()
        addr = int(addr, 16) & 0xFFFFFFFF
        if not re.fullmatch(r"\w+", name) or kind in "aA" and not name.startswith("D_") or addr in seen:
            continue
        if name.startswith((".L", "jtbl_", "cod_", "__gnu")) or not 0x100000 <= addr < 0x400000 or name in names:
            continue
        seen.add(addr)
        names.add(name)
        lines.append(f"{name} = 0x{addr:08X};" + (" // type:func" if kind in "tT" else ""))
    open("build/prog/main_syms.txt", "w").write("\n".join(lines) + "\n")


def align_data(text):
    """Alignment splat leaves out: 16 bytes for jump tables and tables of words, 8 for strings."""
    def one(m):
        addr, data = int(m[2][-8:], 16), text[m.end():].split("nonmatching")[0].count(".word")
        if m[2].startswith("jtbl") or addr % 16 == 0 and data > 2:
            need = ".align 4\n"
        else:
            need = ".align 3\n" if addr % 8 == 0 else m[1] or ""
        return need + m[3]
    return re.sub(r"^(\.align \d\n)?(?=nonmatching ((?:jtbl|D)_\w+))(nonmatching )", one, text, flags=re.M)


def split(name):
    lay = Layout(name)
    syms = f"config/prog/{name}_syms.txt"
    if not os.path.exists(syms):
        open(syms, "w").write(f"// splat symbols of {lay.file}: NAME = ADDRESS; // type:func\n")
    undef = f"config/prog/{name}_undef.txt"
    if not os.path.exists(undef):
        open(undef, "w").write("/* Symbols now emitted by C but still used by INCLUDE_ASM functions, and aliases. */\n")
    # spimdisasm drops a last partial word.
    open(f"build/prog/{name}.img", "wb").write(lay.raw + bytes(-len(lay.raw) % 4))
    os.makedirs(f"src/prog/{name}", exist_ok=True)
    os.makedirs(f"build/prog/scan/{name}", exist_ok=True)
    for path in glob.glob(f"build/prog/scan/{name}/**/*.s", recursive=True):
        os.remove(path)             # units that were renamed or split since
    for path, text in ((f"build/prog/{name}.yaml", lay.yaml()), (f"build/prog/scan/{name}.yaml", lay.yaml(scan=True))):
        open(path, "w").write(text)
        r = subprocess.run([sys.executable, "-m", "splat", "split", path], capture_output=True, text=True)
        if r.returncode:
            sys.exit(r.stdout + r.stderr)
    # Addresses of the main ELF that have no symbol there still get the overlay's format.
    fix = re.compile(rf"\b(func|D)_{name}_(00[0-3][0-9A-F]{{5}})\b")
    for path in glob.glob(f"asm/prog/{name}/**/*.s", recursive=True) + \
            glob.glob(f"build/prog/scan/{name}/**/*.s", recursive=True) + glob.glob(f"build/prog/{name}_undefined_*.txt"):
        s = open(path, encoding="utf-8").read()
        t = fix.sub(r"\1_\2", s)
        if name == "battle" and "/nonmatchings/" in path:     # the other overlays match with splat's own alignment
            t = align_data(t)
        if t != s:
            open(path, "w", encoding="utf-8").write(t)
    header_blocks(lay)
    patch_ld(lay)
    print(f"{name}: {len(lay.units)} units, {sum(u[3] for u in lay.units)} from C")


HHMODEL = ["hhObjectTypeGet( self ) == HHMO_OBJTYPE", "hhModelUseTexWaitSet", "../hahig/hhmodel.h",
           "モデルオブジェクト以外が渡されました"]
TRACE = ["%s(", ")\\n"]             # BATTLE's own header adds the script trace inline (battle.h)


def header_blocks(lay):
    """Take the common header's strings out of fresh C skeletons; include/common.h emits them."""
    for unit, _, ro, is_c in lay.units:
        path = f"src/prog/{lay.name}/{unit}.c"
        if not is_c:
            continue
        text = open(path, encoding="utf-8").read()
        if "EVA2_NO_HEADER_STRINGS" in text or "EVA2_NO_HHMODEL" in text:
            continue
        if ro is None:
            new = text.replace('#include "common.h"', '#define EVA2_NO_HEADER_STRINGS /* no rodata */\n#include "common.h"', 1)
        else:
            m = re.search(rf'INCLUDE_RODATA\("([^"]+)", (D_{lay.name}_{ro:08X})\);\n\n?', text)
            if not m:
                continue
            block = open(f"{m[1]}/{m[2]}.s", encoding="utf-8").read()
            strings = [x for x in re.findall(r'\.asciz "(.*)"', block) if x]
            if strings[-2:] == TRACE:
                strings = strings[:-2]
            if not strings or not strings[0].startswith("[警告]") or strings[1:] != HHMODEL[:len(strings) - 1]:
                print(f"  {path}: {m[2]} mixes the header block with other data; left as is")
                continue
            new = text[:m.start()] + text[m.end():]
            if not strings[1:]:
                new = new.replace('#include "common.h"', '#define EVA2_NO_HHMODEL\n#include "common.h"', 1)
        open(path, "w", encoding="utf-8").write(new)


def suggest(name):
    lay = Layout(name)
    starts, at = [], lay.rodata - BASE
    while (at := lay.raw.find(MARKER, at)) >= 0:
        starts.append(BASE + at)
        at += 1
    print("rodata units:", " ".join(f"{a:x}" for a in starts))


if __name__ == "__main__":
    os.chdir(ROOT)
    os.makedirs("build/prog", exist_ok=True)
    args = sys.argv[1:]
    if args[:1] == ["--units"]:
        suggest(args[1])
        sys.exit()
    main_symbols()
    for n in args or sorted(re.findall(r"(\w+)\.txt", " ".join(p for p in glob.glob("config/prog/*.txt")
                                                                     if not p.endswith(("_syms.txt", "_undef.txt", "_types.txt"))))):
        split(n)
