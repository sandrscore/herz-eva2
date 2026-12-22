"""tm.py: stdin has functions; each block starts with '// ADDR [name]'. several blocks for one address are alternatives. prints score; saves match to hand/"""
import sys,re; V='-v' in sys.argv; sys.argv=['x']; sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad')
import auto,pickle,subprocess
from multiprocessing import Pool
def f(j):
    a,k,o=j
    try: return a,k,o,auto.comp(a,o,f'm{k}')
    except Exception as e: return a,k,o,('ERR',repr(e))
if __name__=='__main__':
    B=re.split(r'^// (1f\w{5}).*\n',sys.stdin.read(),flags=re.M); J=[]
    pre=B[0]
    for k in range(1,len(B),2): J.append((int(B[k],16),k//2,pre+B[k+1].strip('\n')+'\n'))
    best={}
    with Pool(12) as p:
        for a,k,o,r in p.imap(f,J):
            print(f'{a:x}',k,str(r)[:300]); s=0 if r[0][:5]=='MATCH' else r[1] if r[0] in('DIFF','SHAPE') else 9999
            if a not in best or s<best[a][0]: best[a]=(s,o,r)
    res=pickle.load(open(auto.S+'au/res.pkl','rb'))
    for a,(s,o,r) in best.items():
        if s==0: open(f'{auto.S}hand/{a:x}.c','w').write(o); open(f'{auto.OUT}/{a:x}.c','w').write(o); res[a]=(r,o)
        elif s<9999: open(f'{auto.S}hand_{a:x}.t','w').write(o)
    pickle.dump(res,open(auto.S+'au/res.pkl','wb')); print('total',sum(r[0][:5]=='MATCH' for r,_ in res.values()))
    if V:
        for a,(s,o,r) in best.items():
            if 0<s<9999: print(re.sub(' {4,}','   ',subprocess.run([sys.executable,auto.S+'dv.py',f'{a:x}',f'{auto.S}hand_{a:x}.t'],capture_output=True,text=True).stdout)[:1800])
