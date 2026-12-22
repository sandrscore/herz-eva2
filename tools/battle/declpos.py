"""declpos.py UNIT FUNC DECL SYMBOL [N]: move an extern declaration to N places before FUNC, score each"""
import sys,re
sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad'); import lab
from concurrent.futures import ProcessPoolExecutor
u,f,dold,dnew=sys.argv[1:5]; N=int(sys.argv[5]) if len(sys.argv)>5 else 40
f=lab.long(f); dold=dold.replace('\\n','\n'); dnew=dnew.replace('\\n','\n')
t=open(f'{lab.ROOT}/src/prog/free/{u}.c',encoding='utf-8').read()
assert dold in t; t0=t.replace(dold,'',1) if dold else t
end=re.search(r'^[^\n;]*\b'+f+r'\([^\n;]*\)\n\{',t0,re.M).start()
P=[m.start() for m in re.finditer(r'(?<=\n)(?=(?:extern|static|void|int|typedef|struct|/\*|#ifdef)\b)',t0[:end])]
# only at top level: previous line blank
P=[p for p in P if t0[p-2:p]=='\n\n']
P=P[::max(1,len(P)//N)]+[P[-1]]
def job(p):
    n,l=lab.score(u,f,t0[:p]+dnew+t0[p:]); return n,p,t0[:p].count('\n')+1,l[:90]
if __name__=='__main__':
    lab.mirror()
    with ProcessPoolExecutor(8) as ex: R=sorted(ex.map(job,P))
    from collections import Counter
    print(Counter(r[0] for r in R)); [print(r) for r in R[:4]]
