import sys,pickle,os
sys.argv=['x']; sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad')
import vary,auto
from multiprocessing import Pool
def f(j):
    a,o=j; r=auto.comp(a,o)
    if r[0][:5]=='MATCH': return a,r,o,'ok'
    if r[0] in('DIFF','SHAPE'):
        q=vary.search((a,o,8))
        if q[1][0][:5]=='MATCH': return a,q[1],q[2],'vary'
    z=auto.one(a); 
    if z[1][0][:5]=='MATCH': return a,z[1],z[2],'redraft'
    if z[1][0] in('DIFF','SHAPE'):
        q=vary.search((a,z[2],6)); return a,(q[1] if q[1][0][:5]=='MATCH' else r),(q[2] if q[1][0][:5]=='MATCH' else o),'vary2 %x'%a
    # keep the old text when only names moved
    return a,(r if r[0]!='CERR' else z[1]),o,'lost'
if __name__=='__main__':
    res=pickle.load(open(auto.S+'au/res.pkl','rb')); import collections; c=collections.Counter()
    J=[(a,o) for a,(r,o) in res.items() if r[0][:5]=='MATCH']
    auto.draft(J[0][0])
    with Pool(12) as p:
        for a,r,o,w in p.imap_unordered(f,J,2):
            c[w if w=='ok' else w+' '+r[0]]+=1; res[a]=(r,o); open(f'{auto.OUT}/{a:x}.c','w').write(o)
    pickle.dump(res,open(auto.S+'au/res.pkl','wb')); print(c,sum(r[0][:5]=='MATCH' for r,_ in res.values()))
