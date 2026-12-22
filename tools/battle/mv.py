# mv.py FILE: blocks "// addr" with {{A||B}} alternatives; {{1:A||B}} groups with the same number vary together
import sys,pickle,re,itertools,random; A=sys.argv[1:]; sys.argv=['x']; sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad')
import vary,auto,os
from multiprocessing import Pool
def f(x):
    a,k,s=x
    try: return a,k,s,vary.comp(int(a,16),s,'v%d'%k)
    except Exception as e: return a,k,s,('EXC',repr(e)[:80])
def exp(t):
    toks=re.split(r'(\{\{.*?\}\})',t,flags=re.S); ax={}; p=[]
    for i,x in enumerate(toks):
        if x.startswith('{{'):
            m=re.match(r'(\d+):',x[2:]); g=m[1] if m else 'u%d'%i; alt=x[2+(m.end() if m else 0):-2].split('||'); alt=[y.replace(' OR ',' || ') for y in alt]
            ax.setdefault(g,len(alt)); assert ax[g]==len(alt),(g,alt); p.append((g,alt))
        else: p.append(x)
    ks=list(ax); C=list(itertools.product(*[range(ax[k]) for k in ks])); random.seed(1)
    if len(C)>600: C=random.sample(C,600)
    for c in C:
        d=dict(zip(ks,c)); yield c,''.join(x if isinstance(x,str) else x[1][d[x[0]]] for x in p)
def key(r):
    return {'MATCH':0,'MATCH(fuzzy)':0,'SHAPE':1,'DIFF':2}.get(r[0],9),(r[-1] if r[0]=='DIFF' else r[1]) if len(r)>1 and isinstance(r[1],int) else 0
if __name__=='__main__':
    t=re.sub(r'@([0-9A-F]{5})\b',r'func_battle_01F\1',open(A[0]).read())
    B=re.findall(r'// (1f\w{5})\n(.*?)(?=// 1f|\Z)',t,re.S)
    res=pickle.load(open(auto.S+'au/res.pkl','rb')); J=[]; lab={}
    for a,s in B:
        for k,(c,x) in enumerate(exp(s)): J.append((a,k,x)); lab[a,k]=c
    best={}
    with Pool(12) as p:
        for a,k,s,r in p.imap_unordered(f,J,4): best.setdefault(a,[]).append((key(r),k,r,s))
    for a,L in best.items():
        L.sort(key=lambda x:(x[0],x[1])); K,k,r,s=L[0]
        print(a,len(L),lab[a,k],str(r)[:200],' | ',' '.join(f'{lab[a,x[1]]}:{str(x[2][:2])}' for x in L[1:4])[:200])
        if r[0][:5]=='MATCH':
            p=f'{auto.S}hand_{a}.t'
            if os.path.exists(p): os.remove(p)
            res[int(a,16)]=(r,s); open(f'{auto.S}hand/{a}.c','w').write(s); open(f'{auto.OUT}/{a}.c','w').write(s)
        else: open(f'{auto.S}hand_{a}.t','w').write(s)
    pickle.dump(res,open(auto.S+'au/res.pkl','wb')); print('total',sum(r[0][:5]=='MATCH' for r,_ in res.values()))
