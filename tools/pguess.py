#!/usr/bin/env python3
"""Guess the signature of every overlay function with m2c, for tools/pgen.py.

usage: pguess.py NAME     writes build/prog/guess_NAME.txt ("address return-type (params)")
"""
import glob, os, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pasm
from pdraft import context, with_tables
from prog_split import ROOT

name = sys.argv[1]
funcs = pasm.functions(name)
protos = {k: v for k, v in pasm.prototypes().items() if name not in k}
rodata = "".join(open(p, encoding="utf-8").read()
                 for p in sorted(glob.glob(f"{ROOT}/build/prog/scan/{name}/data/*.rodata.s")))


def guess(item):
    addr, (sym, text) = item
    with tempfile.TemporaryDirectory() as d:
        open(f"{d}/f.s", "w", encoding="utf-8").write(with_tables(name, text, rodata))
        open(f"{d}/c.c", "w", encoding="utf-8").write(context(protos, re.findall(r"(?:jal|j)\s+(\w+)", text)))
        r = subprocess.run([sys.executable, f"{ROOT}/tools/m2c/m2c.py", "-t", "mipsee-gcc-c", "--globals", "none",
                            "--no-cache", "--context", f"{d}/c.c", f"{d}/f.s"], capture_output=True, text=True)
    m = re.search(rf"^(\S.*?)\b{sym}\((.*?)\) \{{", r.stdout, re.M)
    return f"{addr:X} {m[1].strip()} ({m[2]})" if m else f"{addr:X} ? (?)"


with ThreadPoolExecutor(os.cpu_count()) as ex:
    out = list(ex.map(guess, funcs.items()))
open(f"{ROOT}/build/prog/guess_{name}.txt", "w").write("\n".join(out) + "\n")
print(sum(" ? " in x for x in out), "unknown of", len(out))
