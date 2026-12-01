#!/usr/bin/env python3
"""Mirror a UTF-8 C source tree for the 2000-era compiler: every non-ASCII character
becomes Shift-JIS octal escapes (\\ooo), so string literals get the original bytes and
no SJIS trail byte can be misread as a backslash.

usage: sjis_src.py SRC_ROOT... -o OUT_ROOT   (copies .c/.h, only rewriting changed files)
"""
import os, sys

def escape(text):
    out = []
    for ch in text:
        if ord(ch) < 0x80:
            out.append(ch)
        else:
            try:
                out.extend("\\%03o" % b for b in ch.encode("shift_jis"))
            except UnicodeEncodeError:
                out.append("?")   # not representable; only expected in comments
    return "".join(out)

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
                dst = os.path.join(out_root, src)
                data = escape(open(src, encoding="utf-8").read())
                if os.path.exists(dst) and open(dst).read() == data:
                    continue
                os.makedirs(os.path.dirname(dst), exist_ok=True)
                open(dst, "w").write(data)

main()
