# guard.py FILE TU FUNC "reason" -- wrap a C function definition in NON_MATCHING with INCLUDE_ASM fallback
import sys, re
p, tu, func, why = sys.argv[1:5]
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
s = s[:start] + '#ifdef NON_MATCHING /* %s */\n' % why + block + '\n#else\nINCLUDE_ASM("asm/nonmatchings/%s", %s);\n#endif' % (tu, func) + s[end:]
open(p, 'w').write(s)
