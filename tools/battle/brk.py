import sys,pickle; sys.argv=['x']; sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad'); import auto
from multiprocessing import Pool
def f(j): return j[0],auto.comp(*j)
if __name__=='__main__':
    res=pickle.load(open(auto.S+'au/res.pkl','rb')); B=[]
    with Pool(12) as p:
        for a,r in p.imap_unordered(f,[(a,o) for a,(r,o) in res.items() if r[0][:5]=='MATCH'],4):
            if r[0][:5]!='MATCH': B.append((a,r))
    print(len(B)); [print(f'{a:x}',str(r)[:400]) for a,r in sorted(B)]
