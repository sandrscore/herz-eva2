"""fin.py UNIT FUNC [note]: drop markers; with note, wrap in NON_MATCHING guard"""
import sys,re
u,f=sys.argv[1:3]; note=sys.argv[3] if len(sys.argv)>3 else None
f=f'func_free_01F{f}' if re.fullmatch('[0-9A-F]{5}',f) else f
p=f'/home/deck/eva2-decomp/src/prog/free/{u}.c'; t=open(p,encoding='utf-8').read()
beg,end=f'/*<{f}*/\n',f'\n/*{f}>*/'
a=t.index(beg); b=t.index(end.strip('\n')); m=t[a+len(beg):b].rstrip('\n')
if note: m=f'#ifdef NON_MATCHING /* {note} */\n{m}\n#else\nINCLUDE_ASM("asm/prog/free/nonmatchings/{u}", {f});\n#endif'
t=t[:a]+m+t[b+len(end)-1:]
open(p,'w',encoding='utf-8').write(t)
