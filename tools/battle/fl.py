# fl.py FILE.c-ish ADDR flags... : compile hand_ADDR.t with extra flags and print the function's asm
import sys,os,subprocess
A=sys.argv[1:]; sys.argv=['x']; sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad')
from auto import S,F,HDR
a=int(A[0],16); p=S+'hand_%s.t'%A[0]
f0=F[a][0]; s=f'#define {f0} {f0}_hdr\n'+HDR+f'#undef {f0}\n'+open(p).read()
d=S+'ld'; os.makedirs(d,exist_ok=True); open(d+'/x.c','w').write(s)
D='/home/deck/eva2-decomp/tools/compilers/ee-gcc2.96'
r=subprocess.run([D+'/bin/ee-gcc','-S','-O2','-G0',*A[1:],'-I'+S+'au','-I/home/deck/eva2-decomp/build/esc/src/prog/battle','-I/home/deck/eva2-decomp/build/esc/include','-I/home/deck/eva2-decomp/build/esc/src','x.c','-o','x.s'],cwd=d,env=dict(os.environ,COMPILER_PATH=D+'/ee/bin'),capture_output=True,text=True)
t=open(d+'/x.s').read(); i=t.index('\n'+f0+':'); print(';'.join(x.strip() for x in t[i:t.index('.end',i)].split('\n') if x.strip() and '.set' not in x))
