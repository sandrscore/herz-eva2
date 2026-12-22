import sys,re,pickle,collections
sys.path.insert(0,'tools'); import pasm
S='/tmp/claude-1000/s/614999242243/scratchpad/'
blocks,names,first,last,gaps,A,refs=pickle.load(open(S+'lay.pkl','rb'))
names[41]='btstatus'; names[54]='btulog'; 
F=pasm.functions('battle')
idx={a:i for i,a in enumerate(A)}
calls=collections.defaultdict(set); sym=collections.defaultdict(set); fp=collections.defaultdict(set)
for a in A:
    t=F[a][1]
    for m in re.findall(r'(?:jal|j)\s+func_battle_([0-9A-F]{8})',t): calls[a].add(int(m,16))
    for m in re.findall(r'%lo\(D_battle_([0-9A-F]{8})',t): sym[int(m,16)].add(a)
    for m in re.findall(r'%lo\(func_battle_([0-9A-F]{8})',t): calls[a].add(int(m,16))
ncallers=collections.Counter(c for a in A for c in calls[a])
E=collections.Counter()
for a in A:
    for c in calls[a]:
        if c in idx: E[(min(a,c),max(a,c))]+=3/ncallers[c]
for s,us in sym.items():
    us=sorted(us)
    if len(us)<8:
        for i in range(len(us)-1): E[(us[i],us[i+1])]+=2
# cost of cutting before function k = sum of edges spanning it, limited to edges shorter than 60 functions
cut=[0]*(len(A)+1)
for (x,y),w in E.items():
    i,j=idx[x],idx[y]
    if j-i<=60:
        for k in range(i+1,j+1): cut[k]+=w/(1)
# data order
dm={}
for a in A:
    r=refs.get(a,{})
    dm[a]=r
starts={0:A[0]}
for cur,u,g in gaps:
    c=g+[first[u]]; k=u-cur
    # choose k increasing cut points with least total cut; spread hdr-only
    n=len(c); INF=1e9
    best=[[INF]*(n) for _ in range(k)]; bt=[[None]*n for _ in range(k)]
    for q in range(k):
        for i in range(n):
            v=cut[idx[c[i]]]
            if q==0: best[q][i]=v
            else:
                p=min(range(i),key=lambda z:best[q-1][z],default=None)
                if p is not None and best[q-1][p]<INF: best[q][i]=best[q-1][p]+v; bt[q][i]=p
    i=min(range(n),key=lambda z:best[k-1][z]); path=[i]
    for q in range(k-1,0,-1): i=bt[q][i]; path.append(i)
    path.reverse()
    for q,i in enumerate(path): starts[cur+1+q]=c[i]
L=[]
for i in range(len(blocks)): L.append((names[i],starts[i],blocks[i]))
assert len(set(n for n,_,_ in L))==len(L),[n for n in names.values() if list(names.values()).count(n)>1]
assert all(x[1]<y[1] for x,y in zip(L,L[1:]))
t=open('config/prog/battle.txt').read().split('unit ')[0]
if '-w' in sys.argv: open('config/prog/battle.txt','w').write(t+''.join(f'unit    {n:<10}{a:x}  {b:x}\n' for n,a,b in L))
for i,(n,a,b) in enumerate(L):
    e=L[i+1][1] if i+1<len(L) else 0x1f5a900
    print(i,n,hex(a)[4:],len([x for x in A if a<=x<e]),end='; ')
