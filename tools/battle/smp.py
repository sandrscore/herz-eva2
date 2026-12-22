import sys,re,subprocess,random; lo,hi,n,seed=map(int,sys.argv[1:5]); nd=int(sys.argv[5]) if len(sys.argv)>5 else 14; sys.argv=['x']
sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad'); import auto,pickle
from multiprocessing.dummy import Pool
r=pickle.load(open(auto.S+'au/res.pkl','rb')); z=[a for a,(x,o) in r.items() if x[0] in('DIFF','SHAPE') and lo<=x[1]<=hi]; random.seed(seed)
z=random.sample(z,min(n,len(z)))
def f(a): return subprocess.run([sys.executable,auto.S+'dv.py',f'{a:x}'],capture_output=True,text=True).stdout
with Pool(8) as p: D=p.map(f,z)
for a,d in zip(z,D):
    o=open(f'{auto.OUT}/{a:x}.c').read()
    o='\n'.join(re.sub('    ',' ',l) for l in o.split('\n') if l.strip() and not re.match(r'^    (?!return)[\w ]+?[ *]+(temp|var)_\w+;$',l))
    print(f'// {a:x} {r[a][0]}'[:260]); print(o); L=[re.sub('\s+',' ',l[3:]) for l in d.split('\n') if l.startswith('!!')]; print('\n'.join(L[:nd]))
