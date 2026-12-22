# setv.py ADDR INVFILE IDX : apply an invar variant to the stored match (hand, au/c, res.pkl)
import sys,pickle
S='/tmp/claude-1000/s/614999242243/scratchpad/'
a,f,k=sys.argv[1:4]; b=open(f).read().split('\n====\n')[int(k)]
P=[x.split('<<<>>>\n') for x in b.split('\n----\n')]
def ap(t):
    for o,n in P: assert t.count(o)==1,(t.count(o),o); t=t.replace(o,n)
    return t
res=pickle.load(open(S+'au/res.pkl','rb')); r,s=res[int(a,16)]; res[int(a,16)]=(r,ap(s)); pickle.dump(res,open(S+'au/res.pkl','wb'))
for p in (S+f'hand/{a}.c',S+f'au/c/{a}.c'):
    t=open(p).read(); open(p,'w').write(ap(t))
