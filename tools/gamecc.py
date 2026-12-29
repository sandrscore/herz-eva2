#!/usr/bin/env python3
"""Compile a game file with 4-byte pointers into an ordinary 64-bit object.

The compiler's x32 mode gives 64-bit code with 4-byte pointers. Its assembly is
then assembled as normal x86-64 code, so the object links with SDL and libc.
See "Pointer size" in notes/NATIVE_PORT.md.
"""
import argparse
import base64
from fractions import Fraction
from pathlib import Path
import re
import subprocess
import sys

# The game counts down in pointers, overflows and reads past declared array ends. With the usual
# assumptions gcc turned a battle loop into an endless one.
FLAGS = """-std=gnu11 -O2 -g -ffreestanding -fno-builtin -fno-pic -fno-strict-aliasing -fno-stack-protector
-fno-strict-overflow -fno-delete-null-pointer-checks -mno-red-zone -DM2CTX -DEVA2_DESKTOP -Iinclude -Inative/desktop
-D__builtin_stdarg_start=__builtin_va_start""".split()
TOKEN = re.compile(r'"(?:[^"\\\n]|\\.)*"|\'(?:[^\'\\\n]|\\.)*\'|\blong\s+double\b|\blong\b(?:\s+long\b)?'
                   r"|\b(?:0[xX][\da-fA-F]+|\d+)(?:[uU]?[lL]|[lL][uU])\b")
# Library names the compiler or game source refers to. The PC's versions expect
# 8-byte pointers (and another calling convention on Windows), so the game side
# has its own in native/desktop/gamelib.c.
LIBRARY = re.compile(r"(?<![\w.$])(mem(?:cpy|set|move|cmp|chr)|str(?:len|n?cmp|n?cpy|n?cat|r?chr|str|to[ld])|v?s?n?printf|puts"
                     r"|malloc|calloc|realloc|free|abort|exit|(?:sqrt|sin|cos|tan|asin|acos|atan2?|pow|fmod|floor|ceil|fabs)f?)(?![\w$])")


STRING = r'"(?:[^"\\\n]|\\.)*"|\'(?:[^\'\\\n]|\\.)*\''
DECIMAL = re.compile(STRING + r"|(?<![\w.])(?:\d+\.\d*|\.\d+|\d+(?=[eE]))(?:[eE][+-]?\d+)?[fF]\b")


def truncate_float(m):
    """ee-gcc truncates decimal constants: 0.1f is 0x3dcccccc."""
    if m[0][0] in "\"'" or not (value := Fraction(m[0][:-1])):
        return m[0]
    exponent = 0
    while value >= 2 ** 24:
        value, exponent = value / 2, exponent + 1
    while value < 2 ** 23:
        value, exponent = value * 2, exponent - 1
    return "0x%xp%df" % (int(value), exponent)


def shift_jis(m):
    """The game's text is Shift-JIS. Octal escapes survive any compiler."""
    return re.sub(r"[^\0-\x7f]", lambda c: "".join("\\%03o" % b for b in
                  (b"\x81\x7c" if c[0] in "\u2212\uff0d" else c[0].encode("cp932"))), m[0])


def drop_mips(text):
    """Remove MIPS assembly: alignment of constants, interrupt enables and the
    return address a few debug records keep. Any other statement is an error."""
    out, at = [], 0
    for m in re.finditer(r"\b(?:__asm__|asm)\b\s*(?:volatile|__volatile__)?\s*\(", text):
        if m.start() < at or re.search(r"\)\s*$", text[max(0, m.start() - 8):m.start()]):
            continue                                    # a symbol name for a declaration
        depth, end = 1, m.end()
        while depth:
            s = re.compile(STRING).match(text, end)
            depth += {"(": 1, ")": -1}.get(text[end], 0) if not s else 0
            end = s.end() if s else end + 1
        body = text[m.end():end - 1]
        if re.search(r'move %0, ?\$31', body):
            new = re.search(r'\((\w+)\)', body)[1] + " = 0"
        elif re.search(r"\.section|\.align|sync\.l|\.include|\.set noat", body):
            new = ""
        else:
            continue
        out += [text[at:m.start()], new, "\n" * text.count("\n", m.start(), end)]
        at = end
    return "".join(out) + text[at:]


def widen_long(text):
    """long has 8 bytes on the EE and 4 in x32 mode."""
    def token(m):
        t = m[0]
        if t[0] in "\"'" or t.endswith("double"):
            return t
        return "long long" if t.startswith("long") else re.sub("[lL]", "LL", t)
    return "".join(line if line.startswith("#") else TOKEN.sub(token, line)
                   for line in text.splitlines(keepends=True))


def rename_library(asm):
    return "".join(line if re.match(r'\s*\.(ascii|asciz|string|file|ident)\b', line) else
                   LIBRARY.sub(r"game_\1", line) for line in asm.splitlines(keepends=True))


def keep_only(ir, names):
    """Make other functions internal. lld resolves a unit's references before it
    drops unused code, so unused hardware code must go first."""
    missing = set(names)
    lines = ir.splitlines(keepends=True)
    for i, line in enumerate(lines):
        if line.startswith("define "):
            name = re.search(r'@"?([\w.$]+)"?\(', line)[1]
            if name in missing:
                missing.remove(name)
            else:
                lines[i] = re.sub(r"^define (dso_local )?(internal )?", "define internal ", line)
    if missing:
        raise SystemExit(f"no such function: {sorted(missing)}")
    return "".join(lines)


def cap_alignment(ir):
    """clang expects tables of other files on 16-byte boundaries. The PS2 layout has
    them on 4 or 8. Only variables this file makes itself keep their alignment."""
    def cap(m):
        return m[0] if m[1] else "align 1"
    return "".join(line if " = alloca " in line or line.startswith("@") and " external " not in line else
                   re.sub(r"(byval\([^)]*\) )?\balign (?:16|32|64)\b", cap, line)
                   for line in ir.splitlines(keepends=True))


ESCAPES = {b"n": 10, b"t": 9, b"r": 13, b"f": 12, b"b": 8, b'"': 34, b"\\": 92}
SECTION = re.compile(r'\s*\.section\s+"?([^",\s]+)')
KINDS = (".rodata", '.rdata,"dr"'), (".text", '.text,"xr"'), (".bss", '.bss,"bw"')


def to_coff(asm):
    """Rewrite Linux assembler directives for Windows objects."""
    def section(line):
        m = SECTION.match(line) or re.match(r"\s*(\.(?:text|data|bss))\b", line)
        return m and m[1]
    lines, home, cur = asm.splitlines(), {}, ".text"
    for line in lines:
        cur = section(line) or cur
        if m := re.match(r"([.\w$]+):", line):
            home[m[1]] = cur
    out, cur = ["\t.cfi_sections .debug_frame"], ".text"
    for line in lines:
        name = section(line)
        if name:
            cur = name
            if name.startswith(".note"):
                continue
            if SECTION.match(line):
                kind = name + ',"dr"' if name.startswith(".debug") else name + ',"bw"' if name.endswith("_b$m") else next(
                    (k for prefix, k in KINDS if name.startswith(prefix)), (name if name.endswith("_d$m") else ".data") + ',"dw"')
                line = "\t.section\t" + kind
        elif cur.startswith(".note") or re.match(r"\s*\.(type|size|ident|addrsig|addrsig_sym|hidden|local|cfi_sections)\b", line):
            continue
        elif cur.startswith(".debug"):
            # Offsets into debug sections, then code addresses in 8 bytes.
            if m := re.match(r"\s*\.long\s+([.\w$]+)\s*(#.*)?$", line):
                if not re.match(r"\d", m[1]):
                    inside = m[1].startswith(".debug") or home.get(m[1], "").startswith(".debug")
                    line = ("\t.secrel32\t" if inside else "\t.quad\t") + m[1]
            elif re.match(r"\s*\.byte\s+4\s+# (Address [Ss]ize|Size of address)", line):
                line = "\t.byte\t8"
        out.append(line)
    return re.sub(r"(\.file\s.*?) md5 0x[\da-f]+", r"\1", "\n".join(out)) + "\n"


def overlay_sections(asm, name, windows=False):
    """Collect the variables of an overlay, so each load can give them their first values, or
    of the rest of the game ("main"), so it can start over."""
    def section(m):
        if windows:         # "$m" goes between the "$a" and "$z" of image.s
            return f'\t.section\t{name}_{"b$m" if "bss" in m[0] else "d$m"}'
        return f'\t.section\t{name}_{"bss" if "bss" in m[0] else "data"},"aw",@{"nobits" if "bss" in m[0] else "progbits"}'
    if re.search(r"^\s*\.(comm|lcomm)\b", asm, re.M):
        raise SystemExit(f"{name}: common variable")
    return re.sub(r"^\s*\.(?:section\s+\.(?:data|bss)[^\n]*|data|bss)$", section, asm, flags=re.M)


def japanese_texts(asm, where, windows):
    """List the texts with Japanese and give them spare room, so a translation can replace
    them at the start (english.c)."""
    out, listed, section, label = [], [], "\t.text", None
    lines = iter(asm.splitlines())
    for line in lines:
        if re.match(r"\s*\.(section|text|data|bss)\b", line):
            section = line
        m = re.match(r"\s*\.(string|asciz|ascii|base64)\s+\"(.*)\"$", line)
        if not m or ".debug" in section:
            if m := re.match(r"([.\w$]+):$", line):
                label = m[1]
            elif not re.match(r"\s*\.(align|p2align|balign)\b", line):
                label = None
            out.append(line)
            continue
        data = base64.b64decode(m[2]) if m[1] == "base64" else re.sub(
            rb"\\([0-7]{1,3}|.)", lambda e: bytes([int(e[1], 8) if e[1].isdigit() else ESCAPES[e[1]]]), m[2].encode("latin-1"))
        if m[1] in ("string", "asciz"):
            data += b"\0"
        if label and max(data) >= 0x80 and data.find(b"\0") == len(data) - 1:
            assert out.pop() == label + ":"
            room = (2 * len(data) + 23) & ~7
            out += ["\t.section\t.data.japanese,\"aw\",@progbits", "\t.balign 8", label + ":", line, f"\t.zero\t{room - len(data)}", section]
            listed.append(f"\t.long\t{label}, {room}, .Lwhere, 0")
        else:
            out.append(line)
        label = None
    if listed:
        out += ["\t.section\t.data.japanese,\"aw\",@progbits", f'.Lwhere:\t.asciz\t"{where}"',
                "\t.section\ttexts_" + ("d$m" if windows else 'data,"aw",@progbits'), "\t.balign 16", *listed]
    return "\n".join(out) + "\n"


def compile_unit(cc, src, obj, flags=(), windows=False, exports=None, overlay=None, checks=(), texts=None, part=None):
    clang = b"clang" in subprocess.run([cc, "--version"], capture_output=True, check=True).stdout
    if windows and not clang:
        raise SystemExit("the Windows build needs clang")
    # GCC writes its own line table, so its address size matches the rest.
    mode = ["--target=x86_64-linux-gnux32"] if clang else ["-mx32", "-gno-as-loc-support"]
    sanitize = [f for f in flags if f.startswith("-fsanitize=")]
    flags = [f for f in flags if "sanitize" not in f]
    if not clang:
        flags.append("-fno-aggressive-loop-optimizations")
    if sanitize:    # the sanitizer's report structures hold 8-byte pointers
        flags += sanitize + ["-fsanitize-trap=all"]
    obj = Path(obj)
    obj.parent.mkdir(parents=True, exist_ok=True)

    def run(*cmd, text=None):
        r = subprocess.run([str(c) for c in cmd], input=text, capture_output=text is not None or "-E" in cmd,
                           text=True, encoding="utf-8", errors="surrogateescape")
        if r.stderr:
            sys.stderr.write(r.stderr)
        if r.returncode:
            raise SystemExit(r.returncode)
        return r.stdout
    source = widen_long(run(cc, *mode, *FLAGS, *flags, "-include", "native/desktop/builtin.h", "-E", src))
    source = DECIMAL.sub(truncate_float, re.sub(STRING, shift_jis, drop_mips(source)))
    if overlay:     # its headers declare some of the file's static functions extern, which ee-gcc allowed
        own = set(re.findall(r"\bfunc_\w+", " ".join(re.findall(r"^static [^;{=]*", source, re.M))))
        source = re.sub(r"^extern [^;(]*?\b(func_\w+)\([^;]*;", lambda m: "" if m[1] in own else m[0], source, flags=re.M)
        source = re.sub(r"\bviewer_(\w+)", rf"{overlay}_viewer_\1", source)     # each overlay has its own copy
    drop = [f for f in FLAGS + flags if f.startswith(("-D", "-I"))]
    rest = [f for f in FLAGS + flags if f not in drop]
    if not windows:     # the link drops unused functions by section
        asm = run(cc, *mode, *rest, "-ffunction-sections", "-fdata-sections", *checks, "-x", "cpp-output", "-S", "-", "-o", "-", text=source)
    else:
        ir = run(cc, *mode, *rest, *(["-Xclang", "-disable-llvm-passes"] if exports is None else []),
                 "-x", "cpp-output", "-S", "-emit-llvm", "-", "-o", "-", text=source)
        if texts:       # or the compiler may use a text's characters as constants
            ir = re.sub(r'^(@.* )constant( \[\d+ x i8\] c".*\\[89A-F])', r"\1global\2", ir, flags=re.M)
        ir = cap_alignment(ir) if exports is None else keep_only(ir, exports)
        # Sections keep static variables out of common storage, which would merge those of the same name.
        asm = run(cc, *mode, "-O2", "-mno-red-zone", "-fno-pic", "-fdata-sections", "-x", "ir", "-S", "-", "-o", "-", text=ir)
    asm = rename_library(asm)
    if part or overlay:
        asm = overlay_sections(asm, part or overlay, windows)
    if texts:
        asm = japanese_texts(asm, texts, windows)
    listing = obj.with_suffix(".s")
    listing.write_text(to_coff(asm) if windows else asm, encoding="utf-8", errors="surrogateescape")
    target = ["--target=x86_64-w64-mingw32"] if windows else ["--target=x86_64-linux-gnu"] if clang else []
    run(cc, *target, "-c", listing, "-o", obj)
    return obj


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source")
    parser.add_argument("-o", dest="obj", required=True)
    parser.add_argument("--cc", default="cc")
    parser.add_argument("--windows", action="store_true")
    args, extra = parser.parse_known_args()
    compile_unit(args.cc, args.source, args.obj, extra, args.windows)
