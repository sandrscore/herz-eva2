import pickle,re,collections
S='/tmp/claude-1000/s/614999242243/scratchpad/'
r=pickle.load(open(S+'au/res.pkl','rb')); c=collections.Counter(); ex={}
for a,(x,o) in r.items():
    if x[0]=='CERR':
        for l in x[1][:1]:
            m=re.sub(r'^\S+?:(\d+): ','',l); n=int(re.search(r'\.c:(\d+)',l)[1])-5
            k=re.sub(r"unk\w+|\bfunc_\w+|\bD_\w+",'X',m); c[k]+=1; ex.setdefault(k,[]).append((f'{a:x}',o.split('\n')[n].strip()[:110] if 0<=n<len(o.split('\n')) else '?'))
        if not x[1]: c['none']+=1; ex.setdefault('none',[]).append((f'{a:x}',''))
for k,n in c.most_common(30):
    print(n,k); 
    for e in ex[k][:4]: print('      ',*e)
