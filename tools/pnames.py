#!/usr/bin/env python3
"""pnames.py NAME: functions of an overlay that pass their own name to a helper ("fcAIStateAbort").

A function gets a name when it uses exactly one identifier-like string and no other function
uses that string. Prints "address name" lines."""
import collections, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + "/tools")
os.chdir(ROOT)
import pasm
from prog_split import BASE, Layout
name = sys.argv[1]
lay = Layout(name)
IDENT = re.compile(r'"(_?f[a-z0-9]*(?:[A-Z_0-9][A-Za-z0-9]*)+)"$')
uses, owners = collections.defaultdict(list), collections.defaultdict(set)
func = None
for line in (l for _, (sym, text) in pasm.functions(name).items() for l in [f"glabel {sym}"] + text.splitlines()):
    m = re.match(r"glabel (\w+)", line)
    if m:
        func = m[1]
        continue
    m = re.search(rf"%lo\(D_{name}_([0-9A-F]+)\)", line)
    if m and func:
        a = int(m[1], 16)
        if not lay.rodata <= a < lay.bss:
            continue
        s = IDENT.match(pasm.literal(lay.raw, a) or "")
        if s and not s[1].endswith("_c"):
            if s[1] not in uses[func]:
                uses[func].append(s[1])
            owners[s[1]].add(func)
for f, names in uses.items():
    if f == names[0]:
        continue
    if len(names) == 1 and len(owners[names[0]]) == 1:
        print(f, names[0])
    else:
        print("#", f, *names)
