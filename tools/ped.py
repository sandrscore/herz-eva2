#!/usr/bin/env python3
"""Apply exact-text edits to an overlay unit; short names allowed.

usage: ped.py NAME < EDITS     where EDITS is Python: {"unit": [(old, new), ...], ...}
"""
import os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
name = sys.argv[1]
syms = dict((a.upper(), n) for n, a in re.findall(r"^(\w+) = 0x(\w{8});", open(f"{ROOT}/config/prog/{name}_syms.txt").read(), re.M))


def long(s):
    return re.sub(r"\b(func|D)_([0-9A-F]{5})\b", lambda m: syms.get("01F" + m[2], f"{m[1]}_{name}_01F{m[2]}"), s)


for unit, edits in eval(sys.stdin.read()).items():
    path = f"{ROOT}/src/prog/{name}/{unit}" + ("" if "." in unit else ".c")
    s = open(path, encoding="utf-8").read()
    for old, new in edits:
        n = s.count(long(old))
        if n != 1:
            print(f"{unit}: {n} matches for: {old[:70]!r}")
            if n == 0:
                continue
        s = s.replace(long(old), long(new))
    open(path, "w", encoding="utf-8").write(s)
