import sys,re,subprocess; lo,hi=int(sys.argv[1]),int(sys.argv[2]); sys.argv=['x']
sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad'); import auto,pickle
from multiprocessing.dummy import Pool
r=pickle.load(open(auto.S+'au/res.pkl','rb'))
sz=lambda a:len(re.findall(r'^\s*/\* \w+ [0-9A-F]{8} [0-9A-F]{8} \*/',auto.F[a][1],re.M))
z=sorted((sz(a),a) for a,(x,o) in r.items() if x[0][:5]!='MATCH' and x[0]!='UNSET')[lo:hi]
def f(a): return subprocess.run([sys.executable,auto.S+'dv.py',f'{a:x}'],capture_output=True,text=True).stdout
with Pool(8) as p: D=p.map(f,[a for _,a in z])
for (n,a),d in zip(z,D):
    o=open(f'{auto.OUT}/{a:x}.c').read()
    o='\n'.join(l for l in o.split('\n') if l.strip() and not re.match(r'^    [\w ]+?[ *]+(temp|var)_\w+;$',l))
    print(f'// {a:x} size {n} {r[a][0]}'[:260]); print(o); L=[re.sub(' {3,}','  ',l) for l in d.split('\n') if l.startswith('!!')]; print('\n'.join(L[:14]))
