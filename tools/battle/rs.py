# rs.py FILE [K]: climb.py from K random starting orders at once per block (blocks need one [[ ]] list)
import re,sys,subprocess,itertools,random
S='/tmp/claude-1000/s/614999242243/scratchpad/'
t=open(sys.argv[1]).read(); K=int(sys.argv[2]) if len(sys.argv)>2 else 6
random.seed(7)
def key(s):
    k={'MATCH':0,'SHAPE':1,'DIFF':2}; m=re.search(r"\('([A-Z]+)[^']*', (\d+)",s); return (k.get(m[1],9),int(m[2])) if m and m[1] in k else (9,999)
for m0 in re.finditer(r'// (1f\w{5})\n.*?(?=// 1f\w{5}\n|\Z)',t,re.S):
    a,b=m0[1],m0[0]; m=re.search(r'\[\[\n(.*?)\n\]\]',b,re.S); st=m[1].split('\n'); h,tl=b[:m.start()],b[m.end():].lstrip('\n'); n=len(st)
    best=(9,999)
    for k in range(K):
        cur=(9,999); l0=random.sample(st,n)
        for r in range(8):
            ps=[tuple(l0)]
            for i in range(n):
                for j in range(n):
                    l=list(l0); x=l.pop(i); l.insert(j,x); ps.append(tuple(l))
            for i,j in itertools.combinations(range(n),2):
                l=list(l0); l[i],l[j]=l[j],l[i]; ps.append(tuple(l))
            ps=list(dict.fromkeys(ps))
            open(S+'climb.c','w').write(h+'{{'+'||'.join('\n'.join(p)+'\n' for p in ps)+'}}'+tl)
            out=subprocess.run(['.venv/bin/python',S+'mv.py',S+'climb.c'],capture_output=True,text=True).stdout
            m=re.search(rf'^{a} \d+ \((\d+),\) (\([^)]*\))',out,re.M)
            if not m: break
            q=key(m[2])
            if q<cur: cur=q; l0=list(ps[int(m[1])])
            else: break
            if q[0]==0: break
        best=min(best,cur)
        if best[0]==0: break
    print(a,best,flush=True)
