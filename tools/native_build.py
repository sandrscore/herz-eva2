#!/usr/bin/env python3
"""Build the matching game C as a host module that works directly on guest memory.

Run inside the ps2dev container (needs an x86-64 GCC, no extra libraries):
    python3 tools/native_build.py [--units cpmoney,cpget] [-v]

Every unit is compiled with -mx32: 64-bit instructions with 32-bit pointers, so
structures keep their EE layout. The guest's 4 GB address space occupies an
aligned window in the host process, and %gs holds its base: memory operands are
rewritten to add it, which leaves every pointer value a plain guest address.
References to game symbols resolve to guest addresses. Definitions are renamed to
native.NAME, which leaves one jump per function at its guest address
(native/runtime) to choose native or recompiled code. See notes/NATIVE_MODULE.md.

Outputs in build/native/: game.elf (linked at MODULE_BASE), game.tsv (guest
address, native address or 0, signature, name) and report.txt.

The mode overlays share guest address 0x1F00000. Each one in OVERLAYS becomes its own
module at its own base (title.elf, title.tsv, title.txt), so all can stay loaded. Calls
between its functions go through a stub per function, which the runtime points at the
native or the recompiled version. The table also has the stub's address and, in its first
line, the overlay's first 64 bytes, by which the runtime tells which overlay is in RAM.
"""
import argparse
import base64
import bisect
import collections
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import re
from fractions import Fraction
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "build/native"
IMAGE_BASE, LIB_START, TEXT_END = 0x100000, 0x189998, 0x1C4AC0
RODATA_START, RODATA_END = 0x1F5000, 0x2157A0
MODULE_BASE = 0x40000000
OVERLAY_BASE, OVERLAY_END = 0x1F00000, 0x1FC0000
OVERLAYS = {"title": ("TITLE.BIN", 0x41000000)}
INTERFACE = 2       # what the module expects of native/runtime; also in bridge.cpp

CFLAGS = """-mx32 -maddress-mode=long -mstringop-strategy=libcall -fno-jump-tables
-std=gnu89 -O2 -g0 -w -fpermissive -ffreestanding -fno-pie -fno-pic
-fno-strict-aliasing -fwrapv -fno-delete-null-pointer-checks -ffp-contract=off -fsigned-char
-mno-red-zone -fno-stack-protector -fcf-protection=none -fno-asynchronous-unwind-tables
-fno-inline-small-functions -fno-inline-functions -fno-inline-functions-called-once
-fno-partial-inlining -fno-ipa-cp -fno-ipa-sra -fno-ipa-icf -fno-ipa-ra -fno-ipa-pure-const
-fno-if-conversion -fno-if-conversion2 -fno-ssa-phiopt -fno-tree-vectorize
-fno-reorder-blocks-and-partition -fno-common -fno-toplevel-reorder
-ffixed-r11 -ffixed-xmm15""".split()
# Guest time, in units of 8 cycles as PS2Recomp charges it: 1 per call and 4 per loop pass. Native
# code counts down the budget at BUDGET (bridge.cpp) and lets the scheduler in when it runs out, so a
# loop that waits for an interrupt ends. The spellings keep an else with its if and while (0) free.
BUDGET = 0x3FFE0000
SPEND = "(*(volatile int *)%#x -= 4) < 0 ? eva2_checkpoint() : (void)0" % BUDGET
DEFINES = ["-DM2CTX", "-D__builtin_stdarg_start=__builtin_va_start",
           f"-Dfor(...)=for (__VA_ARGS__) if (({SPEND}, 0)) {{}} else",
           f"-Dwhile(...)=while ((__VA_ARGS__) && ({SPEND}, 1))",
           f"-Dgoto=if (({SPEND}, 0)) {{}} else goto"]

# Not game logic: startup assembly.
SKIP_UNITS = {"crt0"}
# These reach DMA registers through a pointer from sceDmaGetChan. Native code has only RAM and scratchpad.
HARDWARE_POINTERS = {"func_00109370", "func_001093E0", "func_00109E58", "func_00109EA0", "func_00133B80"}
# HiG archive IDs share their high byte with MMIO. Restrict these exceptions
# to the reviewed immediate operands of file lookup and enumeration calls.
ARCHIVE_IDS = {
    "func_00130A98": (0x10000000,),
    "hhObjectGetByID": (0x11000000,),
    "hhObjectLoadByID": (0x11000000,),
    "func_00127490": (0x12000000,),
    "hhObjectMotionLoadByIDWithIP": (0x12000000,),
    "func_0016C8D0": (0x10000000, 0x11000000),
}
# These packet writers put DMA tags and VIF commands in RAM. Some overlap
# the MMIO range numerically. HahiGModelDraw stays recompiled because its
# rand return address is used by the renderer and replay instrumentation.
PACKET_WORDS = {
    "func_001099D8": (0x11000000,),
    "hh_model_mesh_block_packet_create": (0x10000000, 0x10000001, 0x10000004, 0x10000005),
    "hh_model_mesh_packet_create": (0x10000000, 0x10000020),
    "func_00139280": (0x10000000, 0x10000013, 0x100000D1),
    "hh_particle_line_packet_create": (0x10000000, 0x10000013),
    "hh_particle_mesh_packet_create": (0x10000000, 0x10000001, 0x10000012),
}
# GCC 2.96 accepted calls before a conflicting declaration. For the host, declare these first:
# a full prototype goes at the top, a bare name is redeclared from its definition before its first user.
PROTOTYPES = {
    "hahig/hhfont": ["extern void *func_00130A98(int id, int a);"],
    "hahig/hhobjmot": ["extern void *memcpy(void *, const void *, unsigned int);", "hhObjectMotionMarkerIDGet"],
    "hahig/hhtask": ["hhTaskMake"],
}


def run(cmd, **kw):
    r = subprocess.run(cmd, capture_output=True, **kw)
    if r.returncode:
        raise RuntimeError(" ".join(map(str, cmd[:1] + cmd[-3:])) + "\n" +
                           r.stderr.decode("shift_jis", "replace")[:3000])
    return r.stdout


def symbols(elf):
    found = collections.defaultdict(set)
    for line in run(["nm", ROOT / elf]).decode().splitlines():
        addr, kind, name = line.split()
        if not name.endswith(".NON_MATCHING") and not name.startswith("."):
            found[name].add((int(addr, 16), kind))
    return found


class Guest:
    """Symbols and image of the matching build."""
    base, module_base, name = IMAGE_BASE, MODULE_BASE, "game"
    constants = RODATA_START, RODATA_END

    def __init__(self):
        dup = {n: {addr for addr, _ in s} for n, s in symbols("build/eva2.elf").items()}
        self.dup = {n: a for n, a in dup.items() if len(a) > 1}
        self.syms = {n: next(iter(a)) for n, a in dup.items() if len(a) == 1}
        self.image = (ROOT / "build/eva2.rom").read_bytes()
        self.read_map("build/eva2.map", LIB_START)
        self.text = IMAGE_BASE, TEXT_END
        scan = (ROOT / "build/scan_asm/scan_text.s").read_text()
        self.functions = {int(a, 16): n for n, a in re.findall(
            r"^glabel (\w+)\n\s*/\* \w+ (\w+)", scan, re.M)}

    def read_map(self, path, end):
        self.units, self.rodata = {}, {}
        for sec, addr, size, name in re.findall(
                r"^ \.(text|rodata)\s+0x(\w+)\s+0x(\w+) build/src/(\S+)\.o$", (ROOT / path).read_text(), re.M):
            addr, size = int(addr, 16), int(size, 16)
            if sec == "text" and size and addr < end:
                self.units[name] = (addr, addr + size)
            elif sec == "rodata" and size:
                self.rodata[name] = (addr, addr + size)

    def owns(self, addr):
        """Is this the address of a function that this module can define?"""
        return addr is not None and self.text[0] <= addr < self.text[1]

    def find(self, data, unit, align, after=0):
        """Guest address of identical read-only bytes, the unit's own copy first."""
        ranges = [self.rodata[unit]] if unit in self.rodata else []
        if after and ranges:
            ranges.insert(0, (after, ranges[0][1]))
        for lo, hi in ranges + [self.constants]:
            at = self.image.find(data, lo - self.base, hi - self.base)
            while at >= 0:
                if not (at + self.base) % align:
                    return at + self.base
                at = self.image.find(data, at + 1, hi - self.base)
        return None


class Overlay(Guest):
    """One mode overlay, linked against the game."""
    base = OVERLAY_BASE

    def __init__(self, game, name):
        self.name = name
        image, self.module_base = OVERLAYS[name]
        self.image = (ROOT / "disc/PROG" / image).read_bytes()
        self.read_map(f"build/prog/{name}.map", OVERLAY_END)
        self.text = OVERLAY_BASE, max(hi for _, hi in self.units.values())
        self.constants = min(lo for lo, _ in self.rodata.values()), max(hi for _, hi in self.rodata.values())
        own = {n: {(a, k) for a, k in s if OVERLAY_BASE <= a < OVERLAY_END and k != "A"}
               for n, s in symbols(f"build/prog/{name}.elf").items()}
        own = {n: s for n, s in own.items() if s}
        self.dup = {**{n: a for n, a in game.dup.items() if n not in own},
                    **{n: {a for a, _ in s} for n, s in own.items() if len(s) > 1}}
        self.syms = {**{n: a for n, a in game.syms.items() if n not in own},
                     **{n: next(iter(s))[0] for n, s in own.items() if len(s) == 1}}
        self.functions = {a: n for n, a in self.syms.items()
                          if n in own and self.owns(a) and re.fullmatch(r"[A-Za-z_]\w*", n) and n != "__gnu_compiled_c"}


STRING = rb'"(?:[^"\\]|\\.)*"|\'(?:[^\'\\]|\\.)*\''
DECIMAL = re.compile(STRING + rb'|(?<![\w.])(?:\d+\.\d*|\.\d+|\d+(?=[eE]))(?:[eE][+-]?\d+)?[fF]?\b', re.S)


def truncate_floats(text):
    """ee-gcc truncates decimal constants to single precision, as the EE's FPU does: 0.1f is 0x3dcccccc."""
    def convert(m):
        if m[0][-1:] not in b"fF" or m[0][:1] in b"\"'":
            return m[0]
        value = Fraction(m[0][:-1].decode())
        if not value:
            return m[0]
        exponent = 0
        while value >= 2 ** 24:
            value, exponent = value / 2, exponent + 1
        while value < 2 ** 23:
            value, exponent = value * 2, exponent - 1
        return b"0x%xp%df" % (int(value), exponent)
    return DECIMAL.sub(convert, text)


TOKEN = re.compile(rb'"(?:[^"\\]|\\.)*"|\'(?:[^\'\\]|\\.)*\'|\blong\b(?:\s+long\b)?|\b(?:0[xX][\da-fA-F]+|\d+)(?:[uU]?[lL]|[lL][uU])\b', re.S)


def widen_long(text):
    """EE long is 64-bit, x32 long is 32-bit."""
    return TOKEN.sub(lambda m: b"long long" if m[0].startswith(b"long") else
                     m[0] + b"L" * (m[0][-1:] in b"lL") if m[0][:1].isdigit() and m[0][-1:] in b"lL" else
                     re.sub(rb"[lL]", b"LL", m[0]) if m[0][:1].isdigit() else m[0], text)


STRINGS = re.compile(rb'//[^\n]*|/\*.*?\*/|"(?:[^"\\]|\\.)*"|\'(?:[^\'\\\n]|\\.)*\'', re.S)


def join_strings(text):
    """GCC 2.96 allowed a raw newline in a string literal."""
    return STRINGS.sub(lambda m: m[0].replace(b"\\\n", b"").replace(b"\n", b"\\n")
                       if m[0].startswith(b'"') else m[0], text)


SCALARS = {"int": "i", "unsigned int": "i", "unsigned": "i", "signed int": "i", "short int": "h", "short": "h",
           "short unsigned int": "H", "unsigned short": "H", "char": "b", "signed char": "b",
           "unsigned char": "B", "long long int": "l", "long long": "l", "long long unsigned int": "l",
           "unsigned long long": "l", "float": "f", "double": "d", "void": "v"}


def split_args(text):
    depth, start, out = 0, 0, []
    for i, c in enumerate(text):
        depth += (c in "([") - (c in ")]")
        if c == "," and not depth:
            out.append(text[start:i])
            start = i + 1
    return out + [text[start:]]


class Signatures:
    """One letter per value: i int, p pointer, b/B/h/H narrow, l 64-bit, f float, d double,
    v none, '.' variadic, '?' a class the bridge does not pass (structures by value, va_list)."""

    def __init__(self, preprocessed):
        self.enums = set(re.findall(r"typedef\s+enum\b[^;{]*(?:\{[^}]*\})?\s*(\w+)\s*;", preprocessed))
        self.alias = dict((n, t) for t, n in re.findall(
            r"typedef\s+((?:(?:unsigned|signed|long|short|int|char|float|double)\s+)+)(\w+)\s*;", preprocessed))

    def type_of(self, text, named):
        if "__va_list_tag" in text:     # the host's layout differs from the EE's
            return "?"
        if re.search(r"[*\[(]", text):
            return "p"
        words = [w for w in text.split() if w not in ("const", "volatile", "register", "extern", "static", "inline")]
        if "enum" in words or (words and words[0] in self.enums):
            return "i"
        for cut in ([words, words[:-1]] if named else [words]):
            name = " ".join(cut)
            if name in SCALARS:
                return SCALARS[name]
            if len(cut) == 1 and cut[0] in self.alias:
                return self.type_of(self.alias[cut[0]], False)
        return "?"

    def parse(self, aux):
        out = {}
        for kind, decl in re.findall(r"^/\* \S+:\d+:(\w\w) \*/ (.*?);", aux, re.M):
            m = re.match(r"(.*?)(\w+) \((.*)\)$", decl)
            if not m:       # returns a function pointer: TYPE (*name (ARGS)) (ARGS)
                m = re.match(r"(.*?\(\*)(\w+) \((.*)\)\) \(.*\)$", decl)
                if not m:
                    continue
            ret, name, args = m.groups()
            if "???" in args or kind[0] == "I":
                sig = None
            else:
                params = [] if args == "void" else split_args(args)
                sig = self.type_of(ret, False) + ":" + "".join(
                    "." if p.strip() == "..." else self.type_of(p, kind[1] == "F") for p in params)
            rank = 2 if kind[1] == "F" else 1 if sig else 0
            if rank >= out.get(name, (0,))[0]:
                out[name] = (rank, sig)
        return out


ESC = re.compile(rb'\\([0-7]{1,3}|.)', re.S)
ESC_CHARS = {b"n": 10, b"t": 9, b"r": 13, b"f": 12, b"b": 8, b'"': 34, b"\\": 92}


def asm_string(text):
    body = text[text.index(b'"') + 1:text.rindex(b'"')]
    return ESC.sub(lambda m: bytes([int(m[1], 8) & 255 if m[1].isdigit() else ESC_CHARS[m[1]]]), body)


def split_operands(text):
    depth, start, out = 0, 0, []
    for i, c in enumerate(text):
        depth += (c == 40) - (c == 41)
        if c == 44 and not depth:
            out.append(text[start:i].strip())
            start = i + 1
    return out + [text[start:].strip()]


NARROW = {b"%r" + n: b"%e" + n for n in (b"ax", b"bx", b"cx", b"dx", b"si", b"di", b"bp", b"sp")}
NARROW.update({b"%%r%d" % n: b"%%r%dd" % n for n in range(8, 16)})
WINDOW_BASE = b"%gs:0x3FFF0F00"     # holds the window's host address (bridge.cpp)


def through_window(code):
    """Make memory operands relative to the guest window. Effective addresses wrap at 32 bits, as
    pointers into the stack may carry the base already. %rsp and %rip hold host addresses."""
    out = []
    for line in code.split(b"\n"):
        m = re.match(rb"\t([a-z]\w*)\t(.*)$", line)
        if not m or m[1].startswith((b"lea", b"nop")):
            out.append(line)
            continue
        op, args = m[1], split_operands(m[2])
        if re.match(rb"(rep|movs[bwlq]?$|stos|cmps[bwlq]?$|scas|lods)", op) and len(args) < 2:
            raise ValueError("string instruction: " + line.decode())
        if args[0].startswith(b"*"):
            target = args[0][1:]
            if target in NARROW:
                out.append(b"\tmovl\t" + NARROW[target] + b", %r11d")
            else:
                out += through_window(b"\tmovl\t" + target + b", %r11d").split(b"\n")
            out.append(b"\t" + op + b"\tnative_lib.indirect")
            continue
        if op == b"call" or op.startswith(b"j"):
            out.append(line)
            continue
        for i, a in enumerate(args):
            if a.startswith((b"$", b"%")) or b"(%rip)" in a or b"(%rsp" in a:
                continue
            args[i] = b"%gs:" + re.sub(rb"%r\w+", lambda r: NARROW.get(r[0], r[0]), a)
        out.append(b"\t" + op + b"\t" + b", ".join(args))
    return b"\n".join(out)


NEAREST, TRUNCATE = BUDGET + 0x10, BUDGET + 0x14      # MXCSR values, from bridge.cpp


def flags_live(lines, i):
    """Whether an instruction after line i reads the flags as they are there."""
    for _ in range(200):
        i += 1
        if i >= len(lines):
            return False
        m = re.match(rb"\t([a-z]\w*)(?:\t(.*))?$", lines[i])
        if not m:
            continue
        op, args = m[1], m[2] or b""
        if op == b"jmp":
            if args.startswith(b"*"):
                return False
            if args + b":" not in lines:        # a tail call
                return False
            i = lines.index(args + b":")
        elif op[:1] == b"j" or re.match(rb"set|cmov|adc|sbb|rc[lr]|lahf|pushf", op):
            return True
        elif op in (b"call", b"ret") or re.match(rb"(add|sub|cmp|test|and|or|xor|neg)[bwlq]$|u?comis[sd]$", op):
            return False
    return True


def ee_arithmetic(code, tag):
    """Exponent 255 holds ordinary large numbers on the EE, and the game uses 0x7fffffff as the
    largest float. x86 calls these NaN or infinity. Correct compares with them, and sums and
    products that give one, out of line. The other differences in arithmetic trap
    (arithmetic.cpp). Doubles are software on the EE and truncate. Single precision rounds as
    PS2Recomp does. %r11 and %xmm15 are free: GCC does not use them."""
    out, fixes = [], []
    lines = code.split(b"\n")
    for number, line in enumerate(lines):
        m = re.match(rb"\t([a-z]\w*)\t(.*)$", line)
        if m and re.match(rb"(min|max|cmp\w*)s[sd]$|cmp\w*p[sd]$", m[1]):
            raise ValueError("float compare is not corrected: " + line.decode())
        if m and re.match(rb"(add|sub|mul|div|sqrt)sd$|cvtsd2ss$", m[1]):
            out += [b"\tldmxcsr\t%%gs:%d" % TRUNCATE, line, b"\tldmxcsr\t%%gs:%d" % NEAREST]
            continue
        if m and re.match(rb"v?(add|sub|mul|div|sqrt|cvt)\w*pd|cvtpd2", m[1]):
            raise ValueError("double operation does not truncate: " + line.decode())
        if m and re.match(rb"v?(add|sub|mul|hadd|hsub)\w*ps$|vf\w+ss$|v(add|sub|mul)ss$", m[1]):
            raise ValueError("float operation is not corrected: " + line.decode())
        if m and m[1] in (b"addss", b"subss", b"mulss"):
            b, a = split_operands(m[2])
            fix, back = (b".Lee_%s%d.%d" % (k, len(fixes), tag) for k in (b"fix", b"back"))
            live = flags_live(lines, number)
            out += [b"\tmovaps\t" + a + b", %xmm15", line] + [b"\tpushfq"] * live + [
                b"\tmovd\t" + a + b", %r11d", b"\taddl\t%r11d, %r11d", b"\tcmpl\t$0xFF000000, %r11d",
                b"\tjae\t" + fix] + [b"\tpopfq"] * live + [back + b":"]
            fixes += [[fix + b":"] + [b"\tpopfq"] * live +
                      [b"\tmovss\t" + (b"%xmm15" if b == a else b) + b", " + a,
                       b"\tmovss\t" + a + b", -40(%rsp)", b"\tmovss\t%xmm15, -36(%rsp)",
                       b"\tcall\tnative_lib." + m[1], b"\tmovss\t-40(%rsp), " + a, b"\tjmp\t" + back]]
            continue
        if not m or m[1] not in (b"comiss", b"ucomiss"):
            out.append(line)
            continue
        b, a = split_operands(m[2])
        fix, back = (b".Lee_%s%d.%d" % (k, len(fixes), tag) for k in (b"fix", b"back"))
        out += [b"\tucomiss\t" + m[2], b"\tjp\t" + fix, back + b":"]       # does not trap on a quiet NaN
        load = ([b"\tmovss\t" + b + b", -40(%rsp)"] if b.startswith(b"%") else
                [b"\tmovq\t%rax, -48(%rsp)", b"\tmovl\t" + b + b", %eax",
                 b"\tmovl\t%eax, -40(%rsp)", b"\tmovq\t-48(%rsp), %rax"])
        fixes += [[fix + b":", *load, b"\tmovss\t" + a + b", -36(%rsp)",
                   b"\tcall\tnative_lib.unordered", b"\tjmp\t" + back]]
    return b"\n".join(out + [l for f in fixes for l in f])


LABEL = re.compile(rb"^([\w.$]+):\s*$")
WIDTH = {b".long": 4, b".value": 2, b".byte": 1, b".quad": 8}
# Immediates or displacements that are EE hardware registers (timers, DMAC, GIF, VIF, GS).
HARDWARE = re.compile(rb"(?<![\w.])(0x1[0-2]0[0-9a-f]{5}|2[67]\d{7}|28\d{7}|29\d{7}|30[0-2]\d{6})(?!\w)", re.I)


def data_immediate(name, code, match, value):
    """Recognize reviewed data words without exempting any memory address."""
    if value not in ARCHIVE_IDS.get(name, ()) and value not in PACKET_WORDS.get(name, ()):
        return False
    line = code[code.rfind(b"\n", 0, match.start()) + 1:].split(b"\n", 1)[0].strip()
    parts = re.fullmatch(rb"(\w+)\s+\$" + match[0] + rb",\s*(\S+)", line)
    if not parts:
        return False
    op, dest = parts.groups()
    if name in ARCHIVE_IDS:
        if name == "func_0016C8D0":
            return (op, dest) == (b"movl", b"%edx")
        return (op, dest) == (b"orl", b"%edi")
    if op in (b"movl", b"movq"):
        if re.fullmatch(rb"\d*\(%r(?:ax|bx|cx|8)\)", dest):
            return True
        if name == "hh_model_mesh_packet_create" and re.fullmatch(rb"D_002A92D8(?:\+\d+)?\(%rip\)", dest):
            return True
    # Particle loops build CNT tags in a temporary before storing.
    return (value == 0x10000000 and name in ("func_00139280", "hh_particle_line_packet_create",
                                              "hh_particle_mesh_packet_create")
            and op in (b"movl", b"orl") and dest in (b"%eax", b"%edx"))


class Unit:
    def __init__(self, guest, name):
        self.guest, self.name = guest, name
        self.dropped, self.kept, self.bound = {}, [], 0
        self.sigs, self.natives, self.refs = {}, {}, set()

    def symbol(self, name):
        if re.search(r"\.\d+$", name):      # a static local: the two compilers number them differently
            return None
        if name in self.guest.dup:
            lo, hi = self.guest.units[self.name]
            near = [a for a in self.guest.dup[name] if lo <= a < hi]
            return near[0] if len(near) == 1 else None
        return self.guest.syms.get(name)

    def compile(self, esc):
        src = esc / "src"
        arg = f"../{self.name}.c" if self.name.startswith("hahig/") else f"{self.name}.c"
        base = OUT / "obj" / self.name.replace("/", "_")
        include = ["-I../include", "-I."]
        if self.name.startswith("prog/"):       # __FILE__ has no directory
            src, arg = (esc / "src" / arg).parent, Path(arg).name
            include = [f"-I{esc / 'include'}", f"-I{esc / 'src'}"]
        text = run(["gcc", *CFLAGS, *DEFINES, *include, "-E", arg], cwd=src)
        text = b"extern void eva2_checkpoint(void);\n" + text
        for proto in PROTOTYPES.get(self.name, []):
            if proto.endswith(";"):
                text = proto.encode() + b"\n" + text
                continue
            head = re.search(rb"^\w[^;{}()]*\b%s\([^;{]*\)(?=\s*\{)" % proto.encode(), text, re.M)[0]
            at = text.rindex(b"\n}\n", 0, text.index(proto.encode())) + 3
            text = text[:at] + head + b";\n" + text[at:]
        # MIPS register names in clobber lists; the functions using them are dropped below.
        text = re.sub(rb'(?<=[:,])\s*"\$(?:vf)?\d+"', b' "memory"', truncate_floats(widen_long(text)))
        base.with_suffix(".i").write_bytes(text)
        run(["gcc", *CFLAGS, "-fpreprocessed", "-aux-info", f"{base}.X", "-S", f"{base}.i", "-o", f"{base}.raw.s"],
            cwd=src)
        # Nothing useful comes back from a non-void function without a return statement.
        warnings = subprocess.run(["gcc", *(f for f in CFLAGS if f != "-w"), "-fpreprocessed", "-Wreturn-type", "-S", f"{base}.i", "-o", "/dev/null"],
                                  cwd=src, capture_output=True, env={**os.environ, "LC_ALL": "C"}).stderr.decode("latin1")
        source = text.decode("latin1")
        self.no_result = {name for name in re.findall(r"In function .(\w+).:\n[^\n]*(?:control reaches end|with no value)", warnings)
                          if not re.search(rf"^\w[^\n;]*\b{name}\([^;{{]*\{{(?:(?!^\}}).)*?\breturn\s*[^;\s]", source, re.M | re.S)}
        self.sigs = Signatures(text.decode("latin1")).parse(Path(f"{base}.X").read_text("latin1"))
        base.with_suffix(".s").write_bytes(self.rewrite(Path(f"{base}.raw.s").read_bytes()))
        run(["as", "--x32", f"{base}.s", "-o", f"{base}.o"])
        self.obj = Path(f"{base}.o")

    def rewrite(self, text):
        functions, data, other = [], [], []
        lines = text.split(b"\n")
        section, top_asm, i = b".text", False, 0
        sections = []
        while i < len(lines):
            line = lines[i]
            s = line.strip()
            m = re.match(rb"\.type\s+([\w.$]+), @function", s)
            if m:
                body = []
                end = b".size\t" + m[1] + b","
                while not lines[i].strip().startswith(end):
                    body.append(lines[i])
                    i += 1
                functions.append((m[1].decode(), body))
                i += 1
                continue
            if re.match(rb"\.(text|data|bss|section)\b", s):
                section = s
            # File-scope asm only holds unlabelled guest rodata and alignment, which this skips.
            elif LABEL.match(s) and not re.match(rb"(\.section\s+)?\.text", section):
                label, body = LABEL.match(s)[1], []
                i += 1
                while i < len(lines) and not LABEL.match(lines[i].strip()) and not re.match(
                        rb"\s*\.(text|data|bss|section|globl|align|type|set|size|ident)\b|#APP", lines[i].strip()):
                    body.append(lines[i].strip())
                    i += 1
                data.append((label.decode(), section, body))
                continue
            i += 1

        rename, kept = self.bind_data(data, b"\n".join(b"\n".join(body) for _, body in functions))
        # Uninitialized static locals: the compilers number them differently, so go by the name.
        for label in re.findall(rb"^\s*\.local\s+(\w+\.\d+)\s*$", text, re.M):
            stem = label.decode().split(".")[0]
            same = [a for n, a in self.guest.syms.items() if re.fullmatch(re.escape(stem) + r"\.\d+", n)]
            if len(same) != 1:
                raise ValueError(f"static {stem}: {len(same)} guest addresses")
            rename[label] = b"guest.%08X" % same[0]
        sets = []                       # constants that are part of a larger one
        for a, b, off in re.findall(rb"^\s*\.set\s+(\.LC\d+),\s*(\.LC\d+)(?:\+(\d+))?\s*$", text, re.M):
            if b in rename:
                rename[a] = b"guest.%08X" % (int(rename[b][6:], 16) + int(off or 0))
            else:
                sets.append(b"\t.set\t" + a + b"," + b + b"+" + (off or b"0"))
        out = [b"\t.text"]
        for name, body in functions:
            code = b"\n".join(body)
            why = "hardware pointer" if name in HARDWARE_POINTERS else self.reject(name, code)
            addr = self.symbol(name)
            if why and addr is None and not name.startswith("func_"):
                # An out-of-line copy of an inline helper: its users contain the code too.
                self.dropped[name] = why
                continue
            if why:
                self.dropped[name] = why
                continue
            if self.guest.owns(addr):
                self.natives[name] = addr
                new = b"native." + name.encode()
                code = re.sub(rb"^" + re.escape(name.encode()) + rb":", new + b":", code, flags=re.M)
                code = re.sub(rb"^\t\.(globl|type)\t" + re.escape(name.encode()) + rb"\b.*\n", b"", code, flags=re.M)
                out.append(b"\t.p2align 4\n\t.globl\t" + new + b"\n\t.type\t" + new + b", @function")
            code = through_window(ee_arithmetic(code, len(out)))
            label = b"native." + name.encode() if self.guest.owns(addr) else name.encode()
            code, entries = re.subn(rb"^" + re.escape(label) + rb":\n", lambda m: m[0] + b"\tsubl\t$1, %%gs:%d\n" % BUDGET,
                                    code, flags=re.M)
            if entries != 1:
                raise ValueError("no entry label: " + name)
            out.append(b"\n".join(l for l in code.split(b"\n") if l.strip() not in (b"#APP", b"#NO_APP")))
        for label, section, body in kept:
            out += [b"\t.data", b"\t.balign 16", label.encode() + b":"] + [b"\t" + l for l in body]
        code = b"\n".join(out + sets) + b'\n\t.section .note.GNU-stack,"",@progbits\n'
        if rename:
            code = re.sub(rb"(?<![\w.])(?:" + b"|".join(
                re.escape(k) for k in sorted(rename, key=len, reverse=True)) + rb")(?![\w$])",
                lambda m: rename[m[0]], code)
        # Game code has stubs at its guest addresses, and an overlay's module has stubs for its own
        # functions. Other overlay code is guest data, reached like any function pointer.
        def outside(m):
            addr = self.symbol(m[2].decode())
            if self.guest.name != "game" and self.guest.owns(addr):
                return b"\t%s\tstub.%08X" % (m[1], addr)
            if addr is None or addr < TEXT_END:
                return m[0]
            return b"\tmovl\t$" + m[2] + b", %r11d\n\t" + m[1] + b"\tnative_lib.indirect"
        code = re.sub(rb"^\t(call|jmp)\t([A-Za-z_]\w*)$", outside, code, flags=re.M)
        code = re.sub(rb"(?<![\w.])(memcpy|memset|memmove|memcmp|abs)(?![\w$])", rb"native_lib.\1", code)
        return code

    @staticmethod
    def reject(name, code):
        if re.search(rb"\bfunc_0013C0D4\b", code):
            return "setjmp"             # returns twice, the second time to a native frame that is gone
        for block in re.findall(rb"#APP\n(.*?)#NO_APP", code, re.S):
            if re.search(rb"^\s*[a-z][\w.]*(\s|$)", block, re.M):
                return "EE asm"
        code = re.sub(rb"#[^\n]*", b"", code)
        for m in HARDWARE.finditer(code):
            value = int(m[0], 0)
            if data_immediate(name, code, m, value):
                continue
            if 0x10000000 <= value <= 0x12FFFFFF and value != 0x10624DD3:   # that one divides by 1000
                return f"hardware register {value:#x}"
        return None

    def bind_data(self, data, text):
        """Point constants at the identical bytes in guest memory, so recompiled code can read them."""
        rename, pending = {}, []
        for label, section, body in data:
            body = [l for l in body if not l.lstrip().startswith(b"#")]     # #APP and #NO_APP
            addr = self.symbol(label) if not label.startswith(".") else None
            if addr is not None:        # named object that the game image already holds
                continue
            pending.append((label, section, body))
        # Both compilers emit static locals in source order. Equal tables need the right copy, since
        # the game reads one past the end of some.
        static = re.compile(r"[A-Za-z_]\w*\.\d+$")
        first_use = {}
        for m in re.finditer(rb"\b[A-Za-z_]\w*\.\d+\b", text):
            first_use.setdefault(m[0].decode(), m.start())
        pending.sort(key=lambda d: first_use.get(d[0], 0))
        last = 0
        kept = []
        for rounds in range(3):
            rest = []
            for label, section, body in pending:
                raw = self.encode(body, rename)
                addr = None
                if raw is not None and any(raw) | (b".str" in section):
                    addr = self.guest.find(raw, self.name, 1 if b".str" in section else 4,
                                           last if static.match(label) else 0)
                    if addr and static.match(label) and not label.startswith("__FUNCTION__"):
                        last = addr + len(raw)
                if addr is None:
                    rest.append((label, section, body))
                else:
                    self.bound += 1
                    rename[label.encode()] = b"guest.%08X" % addr
                    self.refs.add(addr)
            if len(rest) == len(pending):
                break
            pending = rest
        for label, section, body in pending:
            jumps = all(re.match(rb"\.(long|quad)\s+\.L\w+(-\.L\w+)?$", l) for l in body)
            kept.append((label, section, body))
            if not jumps and not re.match(rb"\.section\s+\.rodata\.cst", section):
                self.kept.append(label)
        return rename, kept

    def encode(self, body, rename):
        out = b""
        for line in body:
            op, _, arg = line.partition(b"\t")
            if op in (b".string", b".asciz"):
                out += asm_string(arg) + b"\0"
            elif op == b".ascii":
                out += asm_string(arg)
            elif op == b".base64":
                out += base64.b64decode(arg.strip(b' "'))
            elif op == b".zero":
                out += bytes(int(arg))
            elif op in WIDTH:
                try:
                    value = int(arg, 0)
                except ValueError:
                    m = re.match(rb"([\w.$]+)([+-]\d+)?$", arg)
                    target = rename.get(m[1]) if m else None
                    addr = int(target[6:], 16) if target else m and self.symbol(m[1].decode())
                    if not addr:
                        return None
                    value = addr + int(m[2] or 0)
                out += (value & ((1 << 8 * WIDTH[op]) - 1)).to_bytes(WIDTH[op], "little")
            else:
                return None
        return out


def build(guest, esc, only, verbose, known=None):
    """Compile and link one module. Returns the signature of every function it knows, and success."""
    names = [u for u in guest.units if u not in SKIP_UNITS and (not only or u in only)]
    units, failed = [], {}

    def one(name):
        unit = Unit(guest, name)
        try:
            unit.compile(esc)
            return unit
        except Exception as e:      # keep going: the unit stays recompiled
            failed[name] = f"{type(e).__name__}: {e}"
    with ThreadPoolExecutor(os.cpu_count()) as pool:
        units = [u for u in pool.map(one, names) if u]

    run(["gcc", "-mx32", "-c", "native/runtime/module_lib.S", "-o", str(OUT / "obj/module_lib.o")])
    objs = [str(u.obj) for u in units] + [str(OUT / "obj/module_lib.o")]
    if guest.name != "game":
        stubs = OUT / f"obj/{guest.name}_stubs.s"
        stubs.write_text('\t.section .stubs,"ax",@progbits\n' + "".join(
            f"\t.balign 16\n\t.globl stub.{a:08X}\nstub.{a:08X}:\n\tud2\n" for a in sorted(guest.functions)) +
            '\t.balign 16\n\t.section .note.GNU-stack,"",@progbits\n')
        run(["as", "--x32", str(stubs), "-o", str(stubs.with_suffix(".o"))])
        objs.append(str(stubs.with_suffix(".o")))
    undefined, defined = set(), set()
    for line in run(["nm", *objs]).decode("latin1").splitlines():
        p = line.split()
        if len(p) == 2 and p[0] == "U":
            undefined.add(p[1])
        elif len(p) == 3:
            defined.add(p[2])
    script, missing = [], []
    for name in sorted(undefined - defined):
        addr = int(name[6:], 16) if name.startswith("guest.") else guest.syms.get(name)
        if addr is None:
            missing.append(name)
        else:
            script.append(f'"{name}" = {addr:#x};')
    stub_pages = "" if guest.name == "game" else " . = ALIGN(4096); *(.stubs)"
    script.append(f"SECTIONS {{ . = {guest.module_base:#x}; .text : {{ *(.text*){stub_pages} }} . = ALIGN(4096); "
                  ".data : { *(.rodata* .data* .bss* COMMON) } /DISCARD/ : { *(.comment .note* .eh_frame*) } }")
    (OUT / f"{guest.name}.ld").write_text("\n".join(script) + "\n")
    if missing:
        sys.exit("No guest address for: " + " ".join(missing))
    run(["ld", "-m", "elf32_x86_64", "-nostdlib", "-z", "max-page-size=4096", "--no-warn-rwx-segments",
         "-T", str(OUT / f"{guest.name}.ld"), "-e", "0", *objs, "-o", str(OUT / f"{guest.name}.elf")])

    sigs, conflicts = {}, collections.defaultdict(set)
    for u in units:
        for name, (rank, sig) in u.sigs.items():
            addr = u.symbol(name)
            if known and addr in known and sig:         # a game function: check it against its definition
                conflicts[addr] |= {sig, known[addr]}
            if not guest.owns(addr):
                continue
            if sig:
                conflicts[addr].add(sig)
            if sig and rank == 2 and name in u.no_result:
                rank, sig = 3, "v" + sig[1:]
            if rank > sigs.get(addr, (-1,))[0]:
                sigs[addr] = (rank, sig)
    native, stub = {}, {}
    for line in run(["nm", str(OUT / f"{guest.name}.elf")]).decode("latin1").splitlines():
        addr, _, name = line.split()
        if name.startswith("native."):
            native[name[7:]] = int(addr, 16)
        elif name.startswith("stub."):
            stub[int(name[5:], 16)] = int(addr, 16)
    by_addr = {a: n for u in units for n, a in u.natives.items()}
    with open(OUT / f"{guest.name}.tsv", "w") as f:
        print("# interface", INTERFACE, *([] if guest.name == "game" else [guest.image[:64].hex()]), file=f)
        for addr in sorted(set(guest.functions) | set(sigs) | set(by_addr)):
            name = by_addr.get(addr) or guest.functions.get(addr) or f"func_{addr:08X}"
            print(f"{addr:08X}", f"{native.get(by_addr.get(addr), 0):08X}", sigs.get(addr, (0, None))[1] or "-", name,
                  *([f"{stub[addr]:08X}"] if stub else []), sep="\t", file=f)

    report = []
    total = sum(1 for a in guest.functions if a < LIB_START or guest.name != "game")
    report.append(f"{guest.name}: {len(units)} units, {len(by_addr)} native functions of {total}, "
                  f"{sum(len(u.dropped) for u in units)} left recompiled")
    report.append(f"{sum(u.bound for u in units)} constants bound to guest memory, "
                  f"{sum(len(u.kept) for u in units)} kept in the module")
    for name, why in failed.items():
        report.append(f"FAILED {name}: {why}")
    for u in units:
        for name, why in u.dropped.items():
            report.append(f"recompiled\t{u.name}\t{name}\t{why}")
        if u.kept:
            report.append(f"module data\t{u.name}\t{' '.join(u.kept)}")
    floats = lambda s: re.sub("[ipbBhHv]", "i", s)
    for addr, found in sorted(conflicts.items()):
        if len({floats(s.split(":")[1]) for s in found}) > 1:
            report.append(f"signatures differ\t{addr:08X}\t{' '.join(sorted(found))}")
    unknown = [a for a in by_addr if "?" in (sigs.get(a, (0, None))[1] or "?")]
    report.append(f"{len(unknown)} native functions without a bridgeable signature: " +
                  " ".join(by_addr[a] for a in unknown))
    (OUT / ("report.txt" if guest.name == "game" else f"{guest.name}.txt")).write_text("\n".join(report) + "\n")
    print("\n".join(report if verbose else report[:2] + [r for r in report if r.startswith("FAILED")]))
    return {a: s for a, (_, s) in sigs.items() if s}, not failed


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--units", help="comma separated unit names, default all")
    ap.add_argument("--overlays", default=",".join(OVERLAYS), help="mode overlays to build after the game (default: %(default)s)")
    ap.add_argument("-v", action="store_true", help="print the full report")
    args = ap.parse_args()
    esc = OUT / "esc"
    (OUT / "obj").mkdir(parents=True, exist_ok=True)
    os.chdir(ROOT)
    run([sys.executable, "tools/sjis_src.py", "include", "src", "-o", str(esc)])
    if not (esc / "hahig").is_symlink():
        (esc / "hahig").symlink_to("src/hahig")
    for path in esc.rglob("*.[ch]"):
        text = path.read_bytes()
        fixed = join_strings(text)
        if fixed != text:
            path.write_bytes(fixed)

    game = Guest()
    only = set(args.units.split(",")) if args.units else None
    known, good = build(game, esc, only, args.v)
    for name in args.overlays.split(",") if args.overlays else []:
        good &= build(Overlay(game, name), esc, only, args.v, known)[1]
    return not good


if __name__ == "__main__":
    sys.exit(main())
