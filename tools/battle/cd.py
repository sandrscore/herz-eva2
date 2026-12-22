# cd.py FILE [ROUNDS] [SEEDS]: coordinate descent (pairs too) over the {{A||B}} groups of each block; for more variants than mv.py can sample
import sys; S='/tmp/claude-1000/s/614999242243/scratchpad/'; sys.path.insert(0,S); A=sys.argv[1:]; sys.argv=['x']
import mv,re,random,itertools
from multiprocessing import Pool
def parse(t):
    toks=re.split(r'(\{\{.*?\}\})',t,flags=re.S); ax={}; p=[]
    for i,x in enumerate(toks):
        if x.startswith('{{'):
            m=re.match(r'(\d+):',x[2:]); g=m[1] if m else 'u%d'%i; alt=[y.replace(' OR ',' || ') for y in x[2+(m.end() if m else 0):-2].split('||')]
            ax.setdefault(g,len(alt)); assert ax[g]==len(alt),(g,alt); p.append((g,alt))
        else: p.append(x)
    return p,ax
def score(r):
    if r[0].startswith('MATCH'): return -1
    if r[0] in('SHAPE','DIFF'): return r[3] if len(r)>3 and isinstance(r[3],int) else 999
    return 9999
if __name__=='__main__':
    t=re.sub(r'@([0-9A-F]{5})\b',r'func_battle_01F\1',open(A[0]).read()); rounds=int(A[1]) if len(A)>1 else 4; seeds=int(A[2]) if len(A)>2 else 3
    random.seed(7)
    with Pool(12) as pool:
        for a,s in re.findall(r'// (1f\w{5})\n(.*?)(?=// 1f|\Z)',t,re.S):
            p,ax=parse(s); ks=list(ax); memo={}; best=None
            mk=lambda c:''.join(x if isinstance(x,str) else x[1][c[ks.index(x[0])]] for x in p)
            def ev(cs):
                cs=[c for c in dict.fromkeys(cs) if c not in memo]
                for _,k,_,r in pool.imap_unordered(mv.f,[(a,i,mk(c)) for i,c in enumerate(cs)],4): memo[cs[k]]=(score(r),r)
            for sd in range(seeds):
                cur=tuple(0 if sd==0 else random.randrange(ax[k]) for k in ks); ev([cur])
                for rd in range(rounds):
                    N=[cur[:i]+(v,)+cur[i+1:] for i,k in enumerate(ks) for v in range(ax[k])]
                    ev(N); b=min(N,key=lambda c:memo[c][0])
                    if memo[b][0]<memo[cur][0]: cur=b; continue
                    # pairs, sampled
                    N=[tuple(x if n==i else y if n==j else cur[n] for n in range(len(ks))) for i,j in itertools.combinations(range(len(ks)),2) for x in range(ax[ks[i]]) for y in range(ax[ks[j]])]
                    if len(N)>500: N=random.sample(N,500)
                    ev(N)
                    if not N: break
                    b=min(N,key=lambda c:memo[c][0])
                    if memo[b][0]<memo[cur][0]: cur=b
                    else: break
                    if memo[cur][0]<0: break
                if best is None or memo[cur][0]<memo[best][0]: best=cur
                if memo[best][0]<0: break
            print(a,len(memo),best,str(memo[best][1])[:120],'*** MATCH' if memo[best][0]<0 else memo[best][0],flush=True)
            open(S+f'cd_{a}.t','w').write('// '+a+'\n'+mk(best))
            if memo[best][0]<900: open(S+f'hand_{a}.t','w').write(mk(best))
