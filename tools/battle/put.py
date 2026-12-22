"""put.py UNIT FUNC [-n] < code : replace the INCLUDE_ASM / guard block / between-markers text of FUNC with code"""
import sys,re
u,f=sys.argv[1:3]; f=f'func_free_01F{f}' if re.fullmatch('[0-9A-F]{5}',f) else f
p=f'/home/deck/eva2-decomp/src/prog/free/{u}.c'; t=open(p,encoding='utf-8').read()
code=sys.stdin.read().strip('\n')
code=re.sub(r'\b(func|D)_([0-9A-F]{5})\b',r'\1_free_01F\2',code)
beg,end=f'/*<{f}*/',f'/*{f}>*/'
if beg in t: a=t.index(beg); b=t.index(end)+len(end)
else:
    inc=f'INCLUDE_ASM("asm/prog/free/nonmatchings/{u}", {f});'
    i=t.index(inc); a,b=i,i+len(inc)
    k=t.rfind('#ifdef NON_MATCHING',0,i)
    if k>=0 and t.rfind('#endif',0,i)<k: a=k; b=t.index('#endif',i)+6
t=t[:a]+beg+'\n'+code+'\n'+end+t[b:]
open(p,'w',encoding='utf-8').write(t)
