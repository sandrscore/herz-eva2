import pickle,re,sys
S='/tmp/claude-1000/s/614999242243/scratchpad/'
r=pickle.load(open(S+'au/res.pkl','rb'))
for a in sys.argv[1:]:
    x=r.get(int('1f'+a,16))
    if not x or not x[1]: print(a,'?'); continue
    t=x[1]; m=re.search(r'^[^\n]*func_battle_01F'+a.upper()+r'\([^;]*?\)\n?\{',t,re.M); h=m[0].replace('\n','') if m else '??'
    body=t[m.end():] if m else ''
    un=[p.split()[-1].strip('*') for p in h[h.index('(')+1:h.rindex(')')].split(',') if p.strip() and p.strip()!='void' and not re.search(r'\b'+re.escape(p.split()[-1].strip('*'))+r'\b',body)]
    print(x[0][0],x[0][1] if len(x[0])>1 else '',h,' unused:',un)
