"""ung.py UNIT FUNC...: drop the NON_MATCHING guard around matched drafts"""
import sys,re
u=sys.argv[1]; p=f'/home/deck/eva2-decomp/src/prog/free/{u}.c'; t=open(p,encoding='utf-8').read()
for f in sys.argv[2:]:
    n=0
    for m in re.finditer(r'#ifdef NON_MATCHING[^\n]*\n(.*?)#else\nINCLUDE_ASM\("[^"]*", (?:func_free_01F)?([\w]+)\);\n#endif\n',t,re.S):
        if m[2]==f: t=t[:m.start()]+m[1]+t[m.end():]; n=1; break
    print(u,f,'ok' if n else 'NOT FOUND')
open(p,'w',encoding='utf-8').write(t)
