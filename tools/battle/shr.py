import sys,re,pickle; S='/tmp/claude-1000/s/614999242243/scratchpad/'; sys.path.insert(0,S); A=sys.argv[1:]; sys.argv=['x']
import rs,auto,collections
if A and A[0]=='-f':
    res=pickle.load(open(S+'au/res.pkl','rb')); C=collections.defaultdict(list)
    for a,(r,_) in res.items():
        if r[0][:5]=='MATCH' or r[0]=='UNSET': continue
        try: rs.render(open(f'{S}au/c/{a:x}.c').read(),{})
        except rs.Fail as e: C[str(e)[:14]].append(a)
        except Exception as e: C[repr(e)[:30]].append(a)
    for k,v in sorted(C.items(),key=lambda x:-len(x[1])): print(len(v),k,' '.join(f'{a:x}' for a in v[:6]))
else:
    for a in A:
        o=open(f'{S}au/c/{a}.c').read()
        print(re.sub(r'(?m)^    [\w ]+?[ *]+(temp|var)_\w+;\n','',o)); s,u=rs.render(o,{}); print(re.sub(r'(?m)^    (?!return)[\w ]+?[ *]+(temp|var)_\w+;\n','',s)); print(str(auto.comp(int(a,16),s,'sh'))[:300],u)
