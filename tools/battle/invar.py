# invar.py SRC FUNC FILE : FILE holds blocks separated by lines '===='; each block = OLD<<<>>>NEW pairs separated by '----'; test each in the real unit
import sys,os,subprocess
from multiprocessing import Pool
src,fn,vf=sys.argv[1:4]; t=open(src).read()
def f(a):
    n,b=a; s=t
    for pr in b.split('\n----\n'):
        o,w=pr.split('<<<>>>\n'); 
        if s.count(o)!=1: return n,'COUNT %d'%s.count(o)
        s=s.replace(o,w)
    q='%s/zz_%d.c'%(os.path.dirname(src),n); open(q,'w').write(s)
    r=subprocess.run(['.venv/bin/python','tools/match.py',q,fn],capture_output=True,text=True).stdout; os.remove(q)
    return n,(r.split('\n')[0] or 'compile error')[:110]
if __name__=='__main__':
    B=open(vf).read().split('\n====\n')
    with Pool(8) as po:
        for r in po.imap(f,list(enumerate(B))): print(*r)
