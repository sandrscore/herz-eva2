#!/usr/bin/env python3
"""Find callees whose guessed return type is wrong: flip each between void and int in protos.h and
see whether a near miss matches.

usage: pflip.py NAME UNIT FUNC... [-w]
-w records a flip that matches in config/prog/NAME_types.txt (pgen.py reads it) and keeps it.
Functions already in C are reported only; change their definition by hand.
"""
import itertools, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
args = [a for a in sys.argv[1:] if a != "-w"]
name, unit, funcs = args[0], args[1], args[2:]
path, src = f"{ROOT}/src/prog/{name}/protos.h", f"src/prog/{name}/{unit}.c"
long = lambda s: re.sub(r"^([0-9A-F]{5})$", rf"func_{name}_01F\1", s)


def score(func):
    r = subprocess.run([sys.executable, "tools/match.py", src, func], capture_output=True, text=True, cwd=ROOT)
    m = re.search(r"^(MATCH|SHAPE|DIFF).*?diff=(\d+)", r.stdout, re.M)
    return int(m[2]) if m else 9999


def flip(line):
    if re.match(r"extern void \w", line):
        return line.replace("extern void ", "extern int ", 1)
    return re.sub(r"^extern [\w ]+?( ?)(?=\w+\()", "extern void ", line)


for func in map(long, funcs):
    text = open(path, encoding="utf-8").read()
    body = open(f"{ROOT}/{src}", encoding="utf-8").read()
    m = re.search(rf"^[^\n;]*\b{func}\([^;]*?\)\n\{{.*?^\}}", body, re.M | re.S)
    callees = [c for c in dict.fromkeys(re.findall(r"\b(\w+)\(", m[0])) if c != func]
    lines = {c: l for c in callees for l in re.findall(rf"^extern .*?\b{c}\(.*\);$", text, re.M)}
    base, found = score(func), None
    best = (base, ())
    for n in (1, 2):
        for combo in itertools.combinations(lines, n):
            t = text
            for c in combo:
                t = t.replace(lines[c], flip(lines[c]))
            open(path, "w", encoding="utf-8").write(t)
            s = score(func)
            if s < best[0]:
                best = (s, combo)
            if s == 0:
                break
        if best[0] == 0 or len(lines) > 12:
            break
    open(path, "w", encoding="utf-8").write(text)
    print(func, base, "->", best[0], " ".join(flip(lines[c])[7:] for c in best[1]))
    if "-w" in sys.argv and best[0] == 0:
        with open(f"{ROOT}/config/prog/{name}_types.txt", "a") as f:
            for c in best[1]:
                if "();" in lines[c] or f"func_{name}" in c:
                    f.write(f"{c} {'int' if ' void ' in lines[c][:13] else 'void'}\n")
