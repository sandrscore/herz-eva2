import re,pickle
S='/tmp/claude-1000/s/614999242243/scratchpad/'
res=pickle.load(open(S+'au/res.pkl','rb')); n=0
for a,(r,t) in list(res.items()):
    if not r or r[0][:5]!='MATCH' or not t: continue
    t2=re.sub(r'^(static inline [^\n{]*\)) \{ ([^\n]*?;) \}$',r'\1\n{\n    \2\n}',t,flags=re.M)
    if t2!=t:
        n+=1; res[a]=(r,t2)
        for p in (f'hand/{a:x}.c',f'au/c/{a:x}.c'): open(S+p,'w').write(t2)
pickle.dump(res,open(S+'au/res.pkl','wb')); print('norm',n)
