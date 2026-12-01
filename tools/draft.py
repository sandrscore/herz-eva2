#!/usr/bin/env python3
"""m2c first drafts for the functions of a TU that are still assembly.

usage: draft.py TU [FUNC ...]     e.g. draft.py hahig/hhmodel
Reads asm/nonmatchings/TU/*.s (TU must be listed in config/c_files.txt so splat writes them),
writes build/drafts/TU/FUNC.c. Drafts are references, not compilable source.
"""
import glob, os, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
tu, only = sys.argv[1], set(sys.argv[2:])
out = f"{ROOT}/build/drafts/{tu}"
os.makedirs(out, exist_ok=True)
ctx = f"{ROOT}/include/m2c_ctx.h"
for s in sorted(glob.glob(f"{ROOT}/asm/nonmatchings/{tu}/*.s")):
    fn = os.path.basename(s)[:-2]
    if fn.startswith("D_") or (only and fn not in only):
        continue
    cmd = [sys.executable, f"{ROOT}/tools/m2c/m2c.py", "-t", "mipsee-gcc-c"]
    if os.path.exists(ctx):
        cmd += ["--context", ctx]
    r = subprocess.run(cmd + [s], capture_output=True, text=True)
    open(f"{out}/{fn}.c", "w").write(r.stdout + (("\n/* m2c stderr:\n" + r.stderr + "*/\n") if r.stderr else ""))
    lines = r.stdout.count("\n")
    flag = "ERR" if r.returncode else ("goto" if "goto " in r.stdout else "ok")
    print(f"{flag:5} {fn:28} {lines:4} lines")
