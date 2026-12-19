#!/usr/bin/env python3
"""Try combinations of small source edits on one function and keep the first full match.

usage: combo.py SRC FUNC [-k] < GROUPS
GROUPS is a Python list of (old, [new, ...]) pairs. Each group is tried unchanged and with every
replacement, in all combinations. -k keeps the closest variant when none matches.
"""
import sys,subprocess,itertools,re
src,func=sys.argv[1:3]
orig=open(src,encoding="utf-8").read()
groups=eval(sys.stdin.read())   # list of groups; each group: (old, [alt,...])
best=None
for combo in itertools.product(*[range(len(a)+1) for _,a in groups]):
    t=orig
    for (old,alts),c in zip(groups,combo):
        assert old in t,old
        if c: t=t.replace(old,alts[c-1],1)
    open(src,"w",encoding="utf-8").write(t)
    r=subprocess.run([sys.executable,"tools/match.py",src,func],capture_output=True,text=True)
    v=next((l for l in r.stdout.splitlines() if l.startswith(("MATCH","DIFF","SHAPE"))),(r.stderr or "err")[-200:])
    d=int((re.search(r"diff=(\d+)",v) or [0,9999])[1]) 
    print(combo,v[:40],d)
    if best is None or d<best[0]: best=(d,combo,t)
    if v.startswith("MATCH"): break
open(src,"w",encoding="utf-8").write(best[2] if best[0]==0 or "-k" in sys.argv else orig)
