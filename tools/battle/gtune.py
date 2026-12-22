# gtune.py: find one move of a declaration in globals.h with which every layout-sensitive function matches; writes glmove.txt for gensrc.py
import subprocess,random,sys
S='/tmp/claude-1000/s/614999242243/scratchpad/'
G='src/prog/battle/globals.h'; o=open(G).read()
U=[l.split() for l in open(S+'sens.txt').read().splitlines() if l.strip()]
def test():
    ps=[subprocess.Popen(['.venv/bin/python','tools/match.py','src/prog/battle/'+f,'func_battle_01F'+a],stdout=subprocess.PIPE,stderr=subprocess.DEVNULL,text=True) for f,a in U]
    return ''.join('Y' if p.communicate()[0].startswith('MATCH') else '-' for p in ps)
mv=[]; done=False
def apply(o,m):
    x=o.splitlines()
    for a,b in m: x.remove(a); x.insert(x.index(b),a)
    return chr(10).join(x)+chr(10)
try:
    r=test(); print('now',r)
    if '-' not in r: sys.exit()
    L=[l for l in o.splitlines() if l.startswith('extern ') and '(' not in l]; random.seed(int(sys.argv[1]) if len(sys.argv)>1 else 1)
    cur=r.count('Y')
    for n in range(400):
        a,b=random.sample(L,2); open(G,'w').write(apply(o,mv+[(a,b)])); r=test(); c=r.count('Y')
        if c>=cur:
            if c>cur: print(n,r,flush=True)
            mv.append((a,b)); cur=c
        if '-' not in r: done=True; break
finally: open(G,'w').write(o)
if done: open(S+'glmove.txt','a').write(''.join(a+' | '+b+chr(10) for a,b in mv))
