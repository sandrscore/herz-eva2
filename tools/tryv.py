#!/usr/bin/env python3
"""Try source variants of one function and keep the first that matches.

usage: tryv.py SRC.c FUNC OLD.txt VARIANTS.txt
  OLD.txt       exact text currently in SRC.c to replace
  VARIANTS.txt  replacement candidates separated by a line containing only ====
Prints match.py's verdict per variant; applies the first MATCH, else restores SRC.c.
"""
import subprocess, sys

src, func, oldf, varf = sys.argv[1:5]
s = open(src, encoding="utf-8").read()
old = open(oldf, encoding="utf-8").read().rstrip("\n")
assert old in s, "OLD text not found in " + src
variants = open(varf, encoding="utf-8").read().split("\n====\n")
for i, v in enumerate(variants):
    t = s.replace(old, v.rstrip("\n"))
    open(src, "w", encoding="utf-8").write(t)
    r = subprocess.run([sys.executable, "tools/match.py", src, func], capture_output=True, text=True).stdout
    line = next((l for l in r.splitlines() if l.startswith(("MATCH", "DIFF", "SHAPE"))), r.strip()[-80:])
    print(i, line[:90])
    if line.startswith("MATCH"):
        print("applied", i)
        sys.exit(0)
open(src, "w", encoding="utf-8").write(s)
