import sys,re,subprocess; lo,hi,nd=int(sys.argv[1]),int(sys.argv[2]),int(sys.argv[3]); sys.argv=['x']
sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad'); import auto,pickle,os
from multiprocessing.dummy import Pool
r=pickle.load(open(auto.S+'au/res.pkl','rb')); sk=set(open(auto.S+'skip.txt').read().split()) if os.path.exists(auto.S+'skip.txt') else set()
sz=lambda a:len(re.findall(r'^\s*/\* \w+ [0-9A-F]{8} [0-9A-F]{8} \*/',auto.F[a][1],re.M))
z=sorted((sz(a),a) for a,(x,o) in r.items() if x[0][:5]!='MATCH' and x[0]!='UNSET' and f'{a:x}' not in sk); z=[t for t in z if lo<=t[0]][:hi]
def f(a): return subprocess.run([sys.executable,auto.S+'dv.py',f'{a:x}'],capture_output=True,text=True).stdout
with Pool(8) as p: D=p.map(f,[a for _,a in z])
P={m[2]:m[1]+m[2]+m[3] for m in re.finditer(r'^extern (.*?)(\w+)(\(.*\));',open(auto.S+'au/btall.h').read(),re.M)}
for (n,a),d in zip(z,D):
    o=open(f'{auto.OUT}/{a:x}.c').read(); o=o.replace('func_battle_01F','@')
    o='\n'.join(re.sub('    ',' ',l) for l in o.split('\n') if l.strip() and not re.match(r'^    (?!return)[\w ]+?[ *]+(temp|var)_\w+;$',l))
    x=r[a][0]; print(f'// {a:x} n{n} {x[0]} {x[1] if x[0]!="CERR" else x[1][0].split(":",1)[1][:150]}'); print(o.rstrip()); L=[re.sub('\s+',' ',l[3+8:]) for l in d.split('\n') if l.startswith('!!')]; print('\n'.join(L[:nd]) if x[0]!='CERR' else '')
