import pickle,re,os
S='/tmp/claude-1000/s/614999242243/scratchpad/'
res=pickle.load(open(S+'au/res.pkl','rb')); n=0
for k,(r,s) in list(res.items()):
    if r!='MATCH' and not (isinstance(r,tuple) and r[0]=='MATCH'): pass
    a='%07x'%k
    f=lambda s: re.sub(r'(?m)^((?:func_battle_|@)0?%s\()'%a[2:].upper(),r'int \1',re.sub(r'(?m)^(func_battle_0%s\()'%a.upper(),r'int \1',s))
    t=f(s)
    if t!=s:
        n+=1; print(a,end=' '); res[k]=(r,t); open(S+f'au/c/{a}.c','w').write(t)
        h=S+f'hand/{a}.c'
        if os.path.exists(h): u=open(h).read(); open(h,'w').write(f(u))
print(n); pickle.dump(res,open(S+'au/res.pkl','wb'))
