# guard.py FILE TU FUNC "reason" -- wrap a C function definition in NON_MATCHING with INCLUDE_ASM fallback
import sys, re
# (for a mode overlay, TU is NAME/unit, as in src/prog/NAME/unit.c)
p, tu, func, why = sys.argv[1:5]
asm = f"prog/{tu.split('/')[0]}/nonmatchings/{tu.split('/')[1]}" if "src/prog/" in p else f"nonmatchings/{tu}"
s = open(p).read()
# A definition starts in column 0 (a call such as "    if (f(x)) {" must not match).
m = re.search(r'^(?:/\*(?:(?!\*/).)*\*/\n)?[A-Za-z_][^\n;{}()=]*\b%s\s*\([^;{]*\)\s*(?:\n[^{\n]*;)*\s*\{' % re.escape(func), s, re.M | re.S)
assert m, func
start = m.start()
# find the matching closing brace
i = s.index('{', m.end() - 1); depth = 0
while True:
    if s[i] == '{': depth += 1
    elif s[i] == '}':
        depth -= 1
        if depth == 0: break
    i += 1
end = i + 1
block = s[start:end]
s = s[:start] + '#ifdef NON_MATCHING /* %s */\n' % why + block + '\n#else\nINCLUDE_ASM("asm/%s", %s);\n#endif' % (asm, func) + s[end:]
open(p, 'w').write(s)
if "src/prog/" in p:
    import subprocess, os
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    subprocess.run([sys.executable, f"{root}/tools/prog_split.py", tu.split("/")[0]], stdout=subprocess.DEVNULL, check=True)
