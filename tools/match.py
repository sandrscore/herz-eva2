#!/usr/bin/env python3
"""Strict function matcher for the EVA2 decomp spike.

Compiles a C file, takes one function from the object, applies relocations
for symbols whose names encode an address (FUN_/D_/func_/jtbl_ + 8 hex digits,
or names listed in config/symbols.txt), places the function at its original
address, and compares the complete original function with eva2.elf. The
all-assembly scan supplies the original function length.

Relocations against section symbols (.rodata literals, jump tables) or
unknown names cannot be resolved; those fields are masked and reported as
"fuzzy". An unavailable original function length is also reported as fuzzy.

usage: match.py FILE.c FUNC [--cc CC] [--flags "-O2 -G0"] [-v]
FUNC must be named like name_00123456 or be listed in config/symbols.txt.
"""
import glob
import argparse, os, re, struct, subprocess, sys, tempfile
from contextlib import contextmanager, nullcontext
from functools import lru_cache
from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GAME = os.path.join(ROOT, "eva2.elf")
ADDR_RE = re.compile(r"_([0-9A-Fa-f]{8})$")
R_MIPS_32, R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16 = 2, 4, 5, 6


def load_symbols(overlay=None):
    syms = {}
    files = ["symbols.txt"] + ([f"prog/{overlay}_syms.txt"] if overlay else [])
    for p in (os.path.join(ROOT, "config", f) for f in files):
        if not os.path.exists(p):
            continue
        for line in open(p):
            line = re.split("#|//", line)[0].strip()
            m = re.match(r"(\w+)\s*=\s*(0x[0-9A-Fa-f]+)", line)
            if m:
                syms[m.group(1)] = int(m.group(2), 16)
    return syms


def sym_addr(name, table):
    if name in table:
        return table[name]
    m = ADDR_RE.search(name)
    return int(m.group(1), 16) if m else None


def overlay_of(src):
    """The mode overlay a source belongs to (src/prog/NAME/unit.c), else None."""
    m = re.search(r"src/prog/(\w+)/", os.path.abspath(src))
    return m[1] if m else None


@lru_cache(maxsize=8)
def original_sizes(overlay=None):
    # tools/prog_split.py writes the overlays' scans.
    scan = os.path.join("prog", "scan", overlay, "*.s") if overlay else os.path.join("scan_asm", "scan_text.s")
    text = ""
    for path in glob.glob(os.path.join(ROOT, "build", scan)):
        with open(path, encoding="utf-8") as stream:
            text += stream.read()
    # The scan also labels switch destinations with jlabel. Only glabel
    # entries identify complete functions.
    entries = re.finditer(r"^nonmatching [^,\s]+, 0x([0-9A-Fa-f]+)[ \t]*\n"
                          r"\s*glabel [^\n]+\n[ \t]*/\* [0-9A-Fa-f]+ ([0-9A-Fa-f]{8})\b",
                          text, re.M)
    return {int(entry[2], 16): int(entry[1], 16) for entry in entries}


class Game:
    def __init__(self):
        self.f = open(GAME, "rb")
        self.elf = ELFFile(self.f)
        self.segs = [(s["p_vaddr"], s["p_filesz"], s["p_offset"])
                     for s in self.elf.iter_segments() if s["p_type"] == "PT_LOAD"]

    def read(self, addr, n):
        for va, sz, off in self.segs:
            if va <= addr and addr + n <= va + sz:
                self.f.seek(off + addr - va)
                return self.f.read(n)
        raise ValueError(f"address {addr:#x} not in a loaded segment")


class Overlay:
    """Same reads from a mode overlay's file, loaded at 0x01F00000."""
    def __init__(self, name):
        with open(os.path.join(ROOT, "build", "prog", name + ".img"), "rb") as f:
            self.raw = f.read()

    def read(self, addr, n):
        return self.raw[addr - 0x1F00000:addr - 0x1F00000 + n]


def words(b):
    return list(struct.unpack(f"<{len(b)//4}I", b))


@lru_cache(maxsize=4096)
def disasm(word, addr):
    with tempfile.NamedTemporaryFile(suffix=".bin") as t:
        t.write(struct.pack("<I", word)); t.flush()
        out = subprocess.run([os.path.join(ROOT, "tools/bin/mips-ps2-decompals-objdump"),
                              "-D", "-b", "binary", "-m", "mips:5900", "-EL", "-M", "no-aliases",
                              f"--adjust-vma={addr:#x}", t.name],
                             capture_output=True, text=True).stdout
    for line in out.splitlines():
        m = re.match(r"\s*[0-9a-f]+:\s+[0-9a-f]{8}\s+(.*)", line)
        if m:
            return m.group(1).replace("\t", " ")
    return "?"


def compile_c(src, cc, flags, obj):
    if os.path.abspath(src).startswith(os.path.join(ROOT, "src") + os.sep):
        # same pipeline as the real build (Shift-JIS escapes, __FILE__ paths, INCLUDE_ASM)
        rel = os.path.relpath(os.path.abspath(src), ROOT)
        r = subprocess.run([os.path.join(ROOT, "tools/cc.sh"), cc, flags + " -DNON_MATCHING", rel,
                            os.path.relpath(obj, ROOT)], cwd=ROOT, capture_output=True, text=True)
        if r.returncode != 0:
            sys.stderr.write(r.stdout + r.stderr)
            sys.exit(2)
        return
    ccdir = os.path.join(ROOT, "tools", "compilers", cc)
    exe = os.path.join(ccdir, "bin", "ee-gcc")
    cmd = [exe, "-c", *flags.split(), "-I", os.path.join(ROOT, "include"), src, "-o", obj]
    if cc == "ee-gcc3.2-030210-beta2":
        cmd = [os.path.join(ROOT, "tools/bin/ee32beta"), *cmd[1:]]
    elif os.path.exists(exe + ".exe"):
        cmd = [os.path.join(ROOT, "tools/bin/wibo"), exe + ".exe"] + cmd[1:]
    if cc.startswith("mwcps2"):
        cmd = [os.path.join(ROOT, "tools/bin/wibo"), os.path.join(ccdir, "mwccps2.exe"), "-c",
               *flags.split(), "-I" + os.path.join(ROOT, "include"), src, "-o", obj]
    r = subprocess.run(cmd, capture_output=True, text=True,
                       env={**os.environ, "COMPILER_PATH": os.path.join(ccdir, "ee", "bin")})
    if r.returncode != 0:
        sys.stderr.write(r.stdout + r.stderr)
        sys.exit(2)
    if r.stderr.strip():
        sys.stderr.write(r.stderr)


@contextmanager
def compiled_object(src, cc, flags):
    os.makedirs(os.path.join(ROOT, "build", "tmp"), exist_ok=True)
    with tempfile.TemporaryDirectory(dir=os.path.join(ROOT, "build", "tmp")) as td:
        obj = os.path.join(td, "o.o")
        compile_c(os.path.abspath(src), cc, flags, obj)
        yield obj


def match(src, func, cc, flags, verbose, *, obj=None, summary=False):
    src = os.path.abspath(src)
    table = load_symbols(overlay_of(src))
    addr = sym_addr(func, table)
    if addr is None:
        sys.exit(f"cannot determine address of {func}")
    with (compiled_object(src, cc, flags) if obj is None else nullcontext(obj)) as obj:
        with open(obj, "rb") as fo:
            elf = ELFFile(fo)
            text = elf.get_section_by_name(".text")
            symtab = elf.get_section_by_name(".symtab")
            fsym = next((s for s in symtab.iter_symbols() if s.name == func), None)
            if fsym is None:
                sys.exit(f"{func} not defined in {src}")
            off, size = fsym["st_value"], fsym["st_size"]
            data = bytearray(text.data())
            text_base = addr - off  # where .text section 0 lands
            relocs = []
            for sec in elf.iter_sections():
                if isinstance(sec, RelocationSection) and sec.name in (".rel.text", ".rela.text"):
                    for r in sec.iter_relocations():
                        s = symtab.get_symbol(r["r_info_sym"])
                        relocs.append((r["r_offset"], r["r_info_type"], s))
            relocs.sort(key=lambda x: x[0])
            mine = words(bytes(data[off:off + size]))
            mask = [0xFFFFFFFF] * len(mine)
            notes = {}

            text_syms = {x["st_value"]: x.name for x in symtab.iter_symbols()
                         if x.name and x["st_info"]["type"] == "STT_FUNC"
                         and x["st_shndx"] != "SHN_UNDEF" and elf.get_section(x["st_shndx"]).name == ".text"}

            def resolve(s, word=None):
                if s.name == "" and s["st_info"]["type"] == "STT_SECTION":
                    secname = elf.get_section(s["st_shndx"]).name
                    if secname == ".text" and word is not None:
                        # section-relative reference: map the target offset to its function's real address
                        tgt = (word & 0x3FFFFFF) << 2 if word >= 0 else -word
                        name = text_syms.get(tgt)
                        known = sym_addr(name, table) if name else None
                        if known is not None:
                            return known - tgt, name
                    return (text_base, ".text") if secname == ".text" else (None, secname)
                if s["st_shndx"] != "SHN_UNDEF" and elf.get_section(s["st_shndx"]).name == ".text":
                    known = sym_addr(s.name, table)   # prefer the real address over object layout
                    return (known if known is not None else text_base + s["st_value"]), s.name
                return sym_addr(s.name, table), s.name

            for i, (ro, rt, s) in enumerate(relocs):
                if not (off <= ro < off + size):
                    continue
                k = (ro - off) // 4
                w = mine[k]
                S, label = resolve(s, w if rt == R_MIPS_26 else None)
                if rt == R_MIPS_26:
                    if S is None:
                        mask[k] = 0xFC000000; notes[k] = f"fuzzy {label}"; continue
                    tgt = S + ((w & 0x3FFFFFF) << 2)
                    mine[k] = (w & 0xFC000000) | ((tgt >> 2) & 0x3FFFFFF)
                elif rt == R_MIPS_HI16:
                    lo = next((r for r in relocs[i + 1:] if r[1] == R_MIPS_LO16 and r[2] is s), None)
                    lo_imm = 0
                    if lo is not None:
                        lo_imm = struct.unpack_from("<I", data, lo[0])[0] & 0xFFFF
                        lo_imm = lo_imm - 0x10000 if lo_imm & 0x8000 else lo_imm
                    if label == ".text":   # pointer to a function in this object
                        S, label = resolve(s, -(((w & 0xFFFF) << 16) + lo_imm))
                    if S is None:
                        mask[k] = 0xFFFF0000; notes[k] = f"fuzzy %hi({label})"; continue
                    v = S + ((w & 0xFFFF) << 16) + lo_imm
                    mine[k] = (w & 0xFFFF0000) | (((v + 0x8000) >> 16) & 0xFFFF)
                elif rt == R_MIPS_LO16:
                    if label == ".text":
                        S, label = resolve(s, -((w & 0xFFFF) - 0x10000 if w & 0x8000 else (w & 0xFFFF)))
                    if S is None:
                        mask[k] = 0xFFFF0000; notes[k] = f"fuzzy %lo({label})"; continue
                    v = S + ((w & 0xFFFF) - 0x10000 if w & 0x8000 else (w & 0xFFFF))
                    mine[k] = (w & 0xFFFF0000) | (v & 0xFFFF)
                else:
                    mask[k] = 0; notes[k] = f"fuzzy reloc type {rt} {label}"
    overlay = overlay_of(src)
    expected_size = original_sizes(overlay).get(addr)
    game = Overlay(overlay) if overlay else Game()
    theirs = words(game.read(addr, size if expected_size is None else expected_size))
    overlap = min(len(mine), len(theirs))
    bad = [k for k in range(overlap) if (mine[k] ^ theirs[k]) & mask[k]]
    bad.extend(range(overlap, max(len(mine), len(theirs))))
    fuzzy = sum(m != 0xFFFFFFFF for m in mask[:overlap])
    if bad:
        status = "DIFF"
    elif fuzzy or expected_size is None:
        status = "MATCH(fuzzy)"
    else:
        status = "MATCH"
    if status == "DIFF" and size == expected_size:
        # Shape check: same length and same multiset of mnemonics (ignores
        # register allocation, scheduling and immediates such as line numbers).
        def mn(ws):
            return sorted(disasm(w, 0).split()[0] for w in ws)
        try:
            if mn(theirs) == mn(mine):
                status = "SHAPE"
        except Exception:
            pass
    length = ""
    if expected_size is None:
        length = " expected=unknown"
    elif expected_size != size:
        length = f" expected={expected_size:#x}"
    print(f"{status} {func} @ {addr:#x} size {size:#x} ({len(mine)} insns){length} "
          f"diff={len(bad)} fuzzy={fuzzy} [{cc} {flags}]")
    if not summary and (verbose or bad):
        for k in range(max(len(mine), len(theirs))):
            a = addr + 4 * k
            flag = "  " if k not in bad else "!!"
            n = notes.get(k, "")
            if verbose or k in bad or any(abs(k - b) <= 2 for b in bad):
                original = disasm(theirs[k], a) if k < len(theirs) else "(past end)"
                compiled = disasm(mine[k], a) if k < len(mine) else "(missing)"
                print(f"{flag} {a:08x}  {original:34} | {compiled:34} {n}")
    return status


def unit_cc(src):
    """The compiler config/manual_tus.txt gives a source file, else ee-gcc2.96 (as configure.py)."""
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    rel = os.path.relpath(os.path.abspath(src), root)
    for line in open(os.path.join(root, "config", "manual_tus.txt")):
        p = line.split("#")[0].split()
        if len(p) >= 4 and rel == f"src/{p[0]}.c":
            return p[3]
    return "ee-gcc2.96"


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("src"); ap.add_argument("func")
    ap.add_argument("--cc", default=os.environ.get("EVA_CC"))
    ap.add_argument("--flags", default=os.environ.get("EVA_CFLAGS", "-O2 -G0"))
    ap.add_argument("-v", action="store_true")
    a = ap.parse_args()
    a.cc = a.cc or unit_cc(a.src)
    sys.exit(0 if match(a.src, a.func, a.cc, a.flags, a.v).startswith(("MATCH", "SHAPE")) else 1)
