#!/usr/bin/env python3
"""Wrap C functions in `#ifdef NON_MATCHING ... #else INCLUDE_ASM ... #endif`.
usage: guard_nm.py src/FILE.c "reason" FUNC [FUNC ...]
The function definition must start at a line beginning with its return type and end at "\\n}\\n"."""
import re, sys
path, reason, funcs = sys.argv[1], sys.argv[2], sys.argv[3:]
s = open(path).read()
asmdir = 'asm/nonmatchings/' + path[len('src/'):-2]
for f in funcs:
    m = re.search(r'^[^\n#/][^\n]*\b' + re.escape(f) + r'\([^\n]*\)\n\{', s, re.M)
    if not m: sys.exit(f'{f}: definition not found')
    start = m.start()
    # include a directly preceding comment block
    prev = s.rfind('\n\n', 0, start)
    block = s[prev + 2:start]
    if block.startswith('/*'): start = prev + 2
    end = s.index('\n}\n', m.end()) + 3
    s = (s[:start] + f'#ifdef NON_MATCHING /* {reason} */\n' + s[start:end] +
         f'#else\nINCLUDE_ASM("{asmdir}", {f});\n#endif\n' + s[end:])
open(path, 'w').write(s)
