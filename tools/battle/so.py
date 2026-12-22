# order of strings: symbol address, users in order (C/asm)
import sys,re; sys.path.insert(0,'tools'); sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad')
import pasm,auto
from prog_split import Layout
lay=Layout('battle'); F=pasm.functions('battle'); U=lay.units
for n in sys.argv[1:]:
    i=[k for k,u in enumerate(U) if u[0]==n][0]; a0=U[i][1]; a1=U[i+1][1] if i+1<len(U) else 1<<32
    src=open(f'src/prog/battle/{n}.c',encoding='utf-8').read()
    first={}
    for a,(s,t) in sorted(F.items()):
        if a0<=a<a1:
            for d in re.findall(r'%lo\((D_battle_01F[67]\w{4})',t): first.setdefault(int(d[-8:],16),[]).append(('' if f'nonmatchings/{n}", {s})' in src else 'C:')+s[-5:])
    pr=0
    for d in sorted(first):
        if d<0x1f64700 or d>=0x1f78f00: continue
        f0=int(first[d][0].split(':')[-1],16); print(n,f'{d:x}','*' if f0<pr else ' ',repr(auto.lit(d))[:40],first[d][:6]); pr=max(pr,f0)
