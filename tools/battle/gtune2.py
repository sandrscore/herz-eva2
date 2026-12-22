# gtune2.py [SECONDS]: reorder globals.h until every layout-sensitive function in sens.txt matches; keeps the order in order.txt
import subprocess,random,sys,re,os,glob,time
S=os.path.dirname(os.path.abspath(__file__))+'/'; D='src/prog/battle/'; N=12
T0=time.time(); LIM=int(sys.argv[1]) if len(sys.argv)>1 else 240
G=open(D+'globals.h').read(); BH=open(D+'battle.h').read()
U=[tuple(l.split()) for l in open(S+'sens.txt').read().splitlines() if l.strip()]
hd=G[:G.index('extern ')]; body=G[G.index('extern '):]; k=body.index('\n\n'); L=body[:k].split('\n'); tl=body[k:]
SRC={f:open(D+f).read() for f,_ in U}
def run(jobs):  # jobs: (slot, order, file, addr)
    ps=[]
    for s,o,f,a in jobs:
        open(D+f'zzg{s}.h','w').write(hd.replace('BATTLE_GLOBALS_H','BATTLE_GLOBALS_H')+'\n'.join(o)+tl)
        open(D+f'zzb{s}.h','w').write(BH.replace('"globals.h"',f'"zzg{s}.h"'))
        c=D+f'zzc{s}_{a}.c'; open(c,'w').write(SRC[f].replace('#include "battle.h"',f'#include "zzb{s}.h"'))
        ps.append(subprocess.Popen(['.venv/bin/python','tools/match.py',c,'func_battle_01F'+a],stdout=subprocess.PIPE,stderr=subprocess.DEVNULL,text=True))
    r=[p.communicate()[0].startswith('MATCH') for p in ps]
    for s,o,f,a in jobs: os.path.exists(D+f'zzc{s}_{a}.c') and os.remove(D+f'zzc{s}_{a}.c')
    return r
def full(o): return dict(zip(U,run([(0,o,f,a) for f,a in U])))
random.seed(); cur=L; st=full(cur); print('now',''.join('Y' if st[u] else '-' for u in U),flush=True); n=0
def mut(o):
    o=list(o)
    for _ in range(random.choice((1,1,2,3))):
        x=o.pop(random.randrange(len(o))); o.insert(random.randrange(len(o)+1),x)
    return o
try:
    while not all(st.values()) and time.time()-T0<LIM:
        bad=[u for u in U if not st[u]]; u=random.choice(bad)
        C=[mut(cur) for _ in range(N)]; r=run([(i,c,*u) for i,c in enumerate(C)]); n+=N
        for c,x in zip(C,r):
            if x:
                s2=full(c)
                if sum(s2.values())>sum(st.values()): cur,st=c,s2; print(n,''.join('Y' if st[u] else '-' for u in U),flush=True); break
        else:
            c=C[0]; s2=full(c)
            if sum(s2.values())>=sum(st.values()): cur,st=c,s2
finally:
    for p in glob.glob(D+'zz[gbc]*'): os.remove(p)
nm=lambda l:re.search(r'(D_\w+)',l)[1]
open(D+'globals.h','w').write(hd+'\n'.join(cur)+tl)
old=open(S+'order.txt').read().split() if os.path.exists(S+'order.txt') else []
new=[nm(l) for l in cur]; open(S+'order.txt','w').write('\n'.join(new+[x for x in old if x not in set(new)])+'\n')
print('end',n,''.join('Y' if st[u] else '-' for u in U),int(time.time()-T0),'s')
