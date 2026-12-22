# inperm.py SRC FUNC : try all orders of the function's local declaration lines in the real unit; report the matching ones
import sys,re,itertools,os,subprocess
from multiprocessing import Pool
src,fn=sys.argv[1:3]; t=open(src).read()
i=t.index(re.search(r'^[^\n;]*\b%s\([^;\n]*\)\n\{\n'%fn,t,re.M)[0]); i=t.index('{\n',i)+2
L=[]; j=i
while True:
    k=t.index('\n',j)+1; l=t[j:k]
    if not re.match(r'    (struct \w+( \{.*\})?|[A-Za-z_]\w*) \*?\w+(\[\w+\])?(, \*?\w+)*;\n',l): break
    L.append(l); j=k
print(len(L),'lines')
def f(n_p):
    n,p=n_p; q='%s/zz_%d.c'%(os.path.dirname(src),n); open(q,'w').write(t[:i]+''.join(p)+t[j:])
    r=subprocess.run(['.venv/bin/python','tools/match.py',q,fn],capture_output=True,text=True).stdout; os.remove(q)
    return p,r.split('\n')[0]
if __name__=='__main__':
    P=list(enumerate(itertools.permutations(L)))[:720]
    with Pool(8) as po: R=po.map(f,P)
    ok=[p for p,r in R if ' MATCH' in r]
    print(len(R),'tried',len(ok),'match'); print(R[0][1][:200])
    for p in ok[:12]: print(' | '.join(x.strip() for x in p))
