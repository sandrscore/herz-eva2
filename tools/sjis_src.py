#!/usr/bin/env python3
"""Mirror a UTF-8 C source tree for the 2000-era compiler: every non-ASCII character
becomes Shift-JIS octal escapes (\\ooo), so string literals get the original bytes and
no SJIS trail byte can be misread as a backslash.

usage: sjis_src.py SRC_ROOT... -o OUT_ROOT   (copies .c/.h, only rewriting changed files)
"""
import os
import re
import sys


def old_asm_gp_relative(text):
    """Use the original displacement in the fixed ROM layout for unsupported %gp_rel."""
    def encode(match):
        opcode = int.from_bytes(bytes.fromhex(match["bytes"]), "little")
        return f'{match["prefix"]} .word 0x{opcode:08X} # {match["instruction"]}'

    return re.sub(
        r"^(?P<prefix>[ \t]*/\* [0-9A-F]+ [0-9A-F]{8} (?P<bytes>[0-9A-F]{8}) \*/)"
        r"[ \t]*(?P<instruction>[a-z][^\n]*%gp_rel\([^\n]*)$",
        encode, text, flags=re.MULTILINE,
    )


def escape(text):
    """Raw Shift-JIS bytes, as in the original sources (stringification with #e copies them
    verbatim). Characters whose trail byte is 0x5C ('\\') would be misread as escapes by the
    old compiler, so only those become octal escapes."""
    out = bytearray()
    for ch in text:
        if ord(ch) < 0x80:
            out += ch.encode()
            continue
        try:
            b = ch.encode("shift_jis")
        except UnicodeEncodeError:
            out += b"?"   # not representable; only expected in comments
            continue
        out += "".join("\\%03o" % x for x in b).encode() if b"\\" in b else b
    return bytes(out)

def main():
    args = sys.argv[1:]
    out_root = args[args.index("-o") + 1]
    roots = [a for a in args[:args.index("-o")]]
    for root in roots:
        for d, _, files in os.walk(root):
            for f in files:
                if not f.endswith((".c", ".h", ".inc", ".s")):
                    continue
                src = os.path.join(d, f)
                # relpath: an absolute root would make os.path.join drop out_root and overwrite src
                dst = os.path.join(out_root, os.path.relpath(src))
                if os.path.abspath(dst) == os.path.abspath(src):
                    sys.exit(f"sjis_src.py: refusing to overwrite {src}")
                text = open(src, encoding="utf-8").read()
                if f.endswith(".s"):
                    text = old_asm_gp_relative(text)
                data = escape(text)
                if os.path.exists(dst) and open(dst, "rb").read() == data:
                    continue
                os.makedirs(os.path.dirname(dst), exist_ok=True)
                open(dst, "wb").write(data)

main()
