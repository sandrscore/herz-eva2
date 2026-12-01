#!/usr/bin/env python3
"""Replace INCLUDE_ASM lines with decompiled C (one-off helper for the spike batch).

usage: apply_snippets.py SNIPPETS_FILE
Snippet file format:
    ### src/<file>.c func_XXXXXXXX
    <C code, may include file-scope declarations>
"""
import re, sys

text = open(sys.argv[1], encoding="utf-8").read()
for block in re.split(r"^### ", text, flags=re.M)[1:]:
    header, code = block.split("\n", 1)
    path, func = header.split()
    src = open(path, encoding="utf-8").read()
    pat = re.compile(r'INCLUDE_ASM\("[^"]+", ' + re.escape(func) + r'\);')
    if not pat.search(src):
        print(f"skip {path} {func}: no INCLUDE_ASM (already C?)")
        continue
    src = pat.sub(lambda m: code.strip(), src, count=1)
    open(path, "w", encoding="utf-8").write(src)
    print(f"ok   {path} {func}")
