#!/usr/bin/env python3
"""Compile a game file with 4-byte pointers into an ordinary 64-bit object.

The compiler's x32 mode gives 64-bit code with 4-byte pointers. Its assembly is
then assembled as normal x86-64 code, so the object links with SDL and libc.
See "Pointer size" in notes/NATIVE_PORT.md.
"""
import argparse
from pathlib import Path
import re
import subprocess
import sys

FLAGS = """-std=gnu11 -O2 -g -ffreestanding -fno-builtin -fno-pic -fno-strict-aliasing
-mno-red-zone -DM2CTX -DEVA2_DESKTOP -Iinclude -Inative/desktop
-D__builtin_stdarg_start=__builtin_va_start""".split()
TOKEN = re.compile(r'"(?:[^"\\\n]|\\.)*"|\'(?:[^\'\\\n]|\\.)*\'|\blong\s+double\b|\blong\b(?:\s+long\b)?'
                   r"|\b(?:0[xX][\da-fA-F]+|\d+)(?:[uU]?[lL]|[lL][uU])\b")
# Library names the compiler or game source refers to. The PC's versions expect
# 8-byte pointers (and another calling convention on Windows), so the game side
# has its own in native/desktop/gamelib.c.
LIBRARY = re.compile(r"(?<![\w.$])(mem(?:cpy|set|move|cmp|chr)|str(?:len|n?cmp|n?cpy|n?cat|r?chr|str|to[ld])|v?s?n?printf|puts"
                     r"|malloc|calloc|realloc|free|abort|exit|(?:sqrt|sin|cos|tan|asin|acos|atan2?|pow|fmod|floor|ceil|fabs)f?)(?![\w$])")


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
                kind = name + ',"dr"' if name.startswith(".debug") else next(
                    (k for prefix, k in KINDS if name.startswith(prefix)), '.data,"dw"')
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


def compile_unit(cc, src, obj, flags=(), windows=False, exports=None):
    clang = b"clang" in subprocess.run([cc, "--version"], capture_output=True, check=True).stdout
    if windows and not clang:
        raise SystemExit("the Windows build needs clang")
    # GCC writes its own line table, so its address size matches the rest.
    mode = ["--target=x86_64-linux-gnux32"] if clang else ["-mx32", "-gno-as-loc-support"]
    sanitize = [f for f in flags if f.startswith("-fsanitize=")]
    flags = [f for f in flags if "sanitize" not in f]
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
    source = widen_long(run(cc, *mode, *FLAGS, *flags, "-E", src))
    drop = [f for f in FLAGS + flags if f.startswith(("-D", "-I"))]
    rest = [f for f in FLAGS + flags if f not in drop]
    if exports is None:
        # The Linux link drops unused functions by section.
        split = [] if windows else ["-ffunction-sections", "-fdata-sections"]
        asm = run(cc, *mode, *rest, *split, "-x", "cpp-output", "-S", "-", "-o", "-", text=source)
    else:
        ir = run(cc, *mode, *rest, "-x", "cpp-output", "-S", "-emit-llvm", "-", "-o", "-", text=source)
        asm = run(cc, *mode, "-O2", "-mno-red-zone", "-fno-pic", "-x", "ir", "-S", "-", "-o", "-", text=keep_only(ir, exports))
    asm = rename_library(asm)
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
