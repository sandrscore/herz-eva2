#!/usr/bin/env python3
"""nosib.py NAME UNIT FUNC...: end functions with GM_NO_SIBCALL (the original's last call is not a tail call)."""
import os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
name, unit, funcs = sys.argv[1], sys.argv[2], sys.argv[3:]
path = f"{ROOT}/src/prog/{name}/{unit}.c"
s = open(path, encoding="utf-8").read()
for f in funcs:
    f = re.sub(r"^([0-9A-F]{5})$", rf"func_{name}_01F\1", f)
    m = re.search(rf"^\w[^\n;]*\b{f}\(([^)]*)\)\n\{{.*?\n\}}", s, re.M | re.S)
    arg = re.search(r"(\w+)\s*(?:,|$)", m[1])[1]
    s = s[:m.end() - 1] + f"    GM_NO_SIBCALL({arg});\n}}" + s[m.end():]
open(path, "w", encoding="utf-8").write(s)
