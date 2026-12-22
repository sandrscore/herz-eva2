import pickle,re
S='/tmp/claude-1000/s/614999242243/scratchpad/'
r=pickle.load(open(S+'au/res.pkl','rb'))
def split(s):
    d=0;o=[];c=''
    for ch in s:
        if ch in '([{': d+=1
        if ch in ')]}': d-=1
        if ch==',' and d==0: o.append(c); c=''
        else: c+=ch
    if c.strip(): o.append(c)
    return [x.strip() for x in o]
P={m[1]:(m[0],split(m[2])) for m in re.finditer(r'extern [^\n;]*?\b(func_battle_\w+)\(([^\n]*)\);',open(S+'bprotos.h').read())}
D={};calls={}
for a,(x,t) in r.items():
    if x[0][:5]!='MATCH' or not t: continue
    n=f'func_battle_{a:08X}'
    m=re.search(rf'^([^\n{{;=]*?\b{n}\(([^{{;]*?)\))\n?\{{',t,re.M)
    if m: D[n]=(m[1].replace('\n',' '),split(m[2]))
    for q in re.finditer(r'\b(func_battle_\w+)\(',t):
        if m and q.start()<m.end() and q.start()>=m.start(): continue
        i=q.end();d=1;j=i
        s=re.sub(r'"(?:[^"\\]|\\.)*"',lambda z:'"'+'x'*(len(z[0])-2)+'"',t)
        while d and j<len(s): d+=(s[j] in '(')-(s[j] in ')'); j+=1
        calls.setdefault(q[1],[]).append((len(split(s[i:j-1])),a))
f=lambda l:0 if l==['void'] else len(l)
out=[]
for n,(h,l) in D.items():
    if n not in P: continue
    k,p=f(l),f(P[n][1])
    if '...' in P[n][1] or p<=k: continue
    c=[x for x in calls.get(n,[]) if x[0]>k]
    if not c: out.append('extern '+h+';')
    else: print(n,k,p,'callers',[(x,f'{y:x}') for x,y in c])
open(S+'ovr.h','a').write('\n'.join(out)+'\n'); print(len(out),'fixed')
