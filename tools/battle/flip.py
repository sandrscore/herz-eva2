# flip.py ADDR...: flip the return type (void/int) of each callee of a draft (best miss), alone and in pairs
import sys; S='/tmp/claude-1000/s/614999242243/scratchpad/'; sys.path.insert(0,S); A=sys.argv[1:]; sys.argv=['x']
import mv,re,os,itertools,random
from cd import score
from multiprocessing import Pool
H=open(S+'au/btall.h').read()
if __name__=='__main__':
    with Pool(12) as pool:
        for a in A:
            for pth in ('hand_%s.t','bak2/hand_%s.t','cd_%s.t'):
                p=S+pth%a
                if not os.path.exists(p): continue
                t=open(p).read(); t=re.sub(r'^// 1f\w+\n','',t)
                if '{{' in t: continue
                C=sorted({c for c in re.findall(r'\b(\w+)\(',t) if re.search(r'^extern (?:[\w\*]+ )+\*?%s\('%c,H,re.M) or re.match(r'func_00\w{6}$',c)})
                opts=[]
                for c in C:
                    d=re.search(r'^extern ((?:[\w\*]+ )+\*?)%s\((.*?)\);'%c,H,re.M); r=d[1].strip() if d else 'int'
                    if d and ('float' in d[2] or '...' in d[2]): prm='('+d[2]+')'
                    else: prm='()'
                    for n in ('void','int','long','float','short','char *'):
                        if n!=r: opts.append(f'#define {c} (({n} (*){prm}) {c})\n')
                P=['']+opts+[x+y for x,y in itertools.combinations(opts,2) if x.split()[1]!=y.split()[1] and ('void' in x+y or 'int' in x+y)]
                if len(P)>900: P=P[:len(opts)+1]+random.sample(P[len(opts)+1:],900-len(opts))
                R=[(score(r),k) for _,k,_,r in pool.imap_unordered(mv.f,[(a,i,x+t) for i,x in enumerate(P)],8)]
                R.sort(); base=[s for s,k in R if k==0][0]
                print(a,pth[:4],len(P),'base',base,[(s,P[k].replace('#define ','').replace('\n',' ')[:110]) for s,k in R[:3] if s<base],flush=True)
