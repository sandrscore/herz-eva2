# climb.py FILE [ROUNDS]: blocks holding one [[ ... ]] list of statements (one per line); hill-climbs their order with mv.py
import re,sys,subprocess,itertools,random
S='/tmp/claude-1000/s/614999242243/scratchpad/'
t=open(sys.argv[1]).read(); R=int(sys.argv[2]) if len(sys.argv)>2 else 6
random.seed(1)
B={m[1]:m[0] for m in re.finditer(r'// (1f\w{5})\n.*?(?=// 1f\w{5}\n|\Z)',t,re.S)}
cur={}
for a,b in B.items():
    m=re.search(r'\[\[\n(.*?)\n\]\]',b,re.S); st=m[1].split('\n'); cur[a]=(None,st,b[:m.start()],b[m.end():].lstrip('\n'))
live=set(B)
def key(s):
    k={'MATCH':0,'SHAPE':1,'DIFF':2}; m=re.search(r"\('([A-Z]+)[^']*', (\d+)",s); return (k.get(m[1],9),int(m[2])) if m and m[1] in k else (9,999)
for r in range(R):
    f=''; P={}
    for a in live:
        sc,st,h,tl=cur[a]; ps=[tuple(st)]
        n=len(st)
        for i in range(n):
            for j in range(n):
                l=list(st); x=l.pop(i); l.insert(j,x); ps.append(tuple(l))
        for i,j in itertools.combinations(range(n),2):
            l=list(st); l[i],l[j]=l[j],l[i]; ps.append(tuple(l))
        for _ in range(60): ps.append(tuple(random.sample(st,n)))
        ps=list(dict.fromkeys(ps)); P[a]=ps
        f+=h+'{{'+'||'.join('\n'.join(p)+'\n' for p in ps)+'}}'+tl
    if not f: break
    open(S+'climb.c','w').write(f)
    out=subprocess.run(['.venv/bin/python',S+'mv.py',S+'climb.c'],capture_output=True,text=True).stdout
    for a in list(live):
        m=re.search(rf'^{a} \d+ \((\d+),\) (\([^)]*\))',out,re.M)
        if not m: print(a,'?',out[:200]); live.discard(a); continue
        k=key(m[2]); 
        if cur[a][0] is None or k<cur[a][0]: cur[a]=(k,list(P[a][int(m[1])]))+cur[a][2:]
        elif r>1: live.discard(a)
        if k[0]==0: live.discard(a)
for a in cur: print(a,cur[a][0])
