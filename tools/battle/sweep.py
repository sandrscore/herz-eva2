"""sweep.py UNIT FUNC [-k] < GROUPS : parallel combos; GROUPS=[(old,[new..]),..]; -k writes best if better than now"""
import sys,itertools,re
sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad')
import lab
from concurrent.futures import ProcessPoolExecutor
u,f=sys.argv[1:3]; keep='-k' in sys.argv; topn=8
p=f'{lab.ROOT}/src/prog/free/{u}.c'; base=open(p,encoding='utf-8').read()
L=lambda s:re.sub(r'\b(func|D)_([0-9A-F]{5})\b',r'\1_free_01F\2',s)
G=[(L(o),[L(x) for x in a]) for o,a in eval(sys.stdin.read())]
beg,end=f'/*<{lab.long(f)}*/',f'/*{lab.long(f)}>*/'
def build(c):
    t=base; lo=t.index(beg) if beg in t else 0; hi=t.index(end) if beg in t else len(t)
    h,m,q=t[:lo],t[lo:hi],t[hi:]
    for (o,a),k in zip(G,c):
        if k:
            if o in m: m=m.replace(o,a[k-1])
            elif o in h: h=h.replace(o,a[k-1],1)
            else: return None
    return h+m+q
def job(c):
    t=build(c)
    if t is None: return 99999,c,'inapplicable'
    if end in t: t=t[:t.index(end)+len(end)]+'\n'   # later functions cannot affect this one
    n,l=lab.score(u,f,t); return n,c,l
if __name__=='__main__':
    lab.mirror()
    for o,a in G:
        if o not in base: sys.exit('missing: '+o)
    C=list(itertools.product(*[range(len(a)+1) for _,a in G]))
    C.sort(key=lambda c:sum(map(bool,c)))
    import time; from concurrent.futures import as_completed
    T0=time.time(); LIM=float(next((x[2:] for x in sys.argv if x.startswith('-t')),50)); R=[]
    with ProcessPoolExecutor(10) as ex:
        F=[ex.submit(job,c) for c in C]
        for x in as_completed(F):
            R.append(x.result())
            if R[-1][0]==0 or time.time()-T0>LIM: ex.shutdown(wait=False,cancel_futures=True); break
    R.sort(key=lambda r:r[0])
    if len(R)<len(C): print('stopped after',len(R),'of',len(C),'%.0fs'%(time.time()-T0))
    print(len(C),'variants; base',next((r[0] for r in R if not any(r[1])),99999))
    for n,c,l in R[:int(__import__("os").environ.get("TOP","8"))]: print(n,c,l[:110] if n in(0,9999) else re.sub(r'.*size',' size',l)[:50])
    if keep and R[0][0]<next((r[0] for r in R if not any(r[1])),99999) or R[0][0]==0:
        open(p,'w',encoding='utf-8').write(build(R[0][1])); print('written',R[0][1])
