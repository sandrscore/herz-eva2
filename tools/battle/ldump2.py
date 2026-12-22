# ldump.py ADDR PASSLETTER : compile hand_ADDR.t (or hand/ADDR.c) with -dX and print the dump of that function
import sys,os,subprocess,glob
A=sys.argv[1:]; sys.argv=['x']; sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad')
import auto
from auto import S,F,HDR
a=int(A[0],16); p=S+'hand_%s.t'%A[0]
if not os.path.exists(p): p=S+'hand/%s.c'%A[0]
f0=F[a][0]; s=f'#define {f0} {f0}_hdr\n'+HDR+f'#undef {f0}\n'+open(p).read()
d=S+'ld'; os.makedirs(d,exist_ok=True)
for x in glob.glob(d+'/*'): os.remove(x)
open(d+'/x.c','w').write(s)
D='/home/deck/eva2-decomp/tools/compilers/ee-gcc2.96'
r=subprocess.run([D+'/bin/ee-gcc','-S','-O2','-G0',*(["-d"+A[1]]+A[2:]),'-I'+S+'au','-I/home/deck/eva2-decomp/build/esc/src/prog/battle','-I/home/deck/eva2-decomp/build/esc/include','-I/home/deck/eva2-decomp/build/esc/src','x.c','-o','x.s'],cwd=d,env=dict(os.environ,COMPILER_PATH=D+'/ee/bin'),capture_output=True,text=True)
print(r.stderr[-300:]); print(os.listdir(d))
