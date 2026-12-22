# realpos.py : try declaration/definition moves of dbgmenu.c under the build's exact compile step
import os,re,sys,shutil,subprocess
from concurrent.futures import ThreadPoolExecutor
from queue import Queue
R='/home/deck/eva2-decomp'; os.chdir(R); sys.path.insert(0,R+'/tools')
exec(open(R+'/tools/sjis_src.py',encoding='utf-8').read().split('def main')[0])
subprocess.run([sys.executable,'tools/sjis_src.py','include','src','-o','build/esc'],check=True)
D=R+'/tools/compilers/ee-gcc2.96'; N=9; q=Queue()
def setup():
    for i in range(N):
        d=f'{R}/build/e{i:02d}'
        if os.path.isdir(d): shutil.rmtree(d)
        os.makedirs(d); 
        shutil.copytree('build/esc/include',d+'/include'); os.makedirs(d+'/src/prog'); shutil.copytree('build/esc/src/prog/free',d+'/src/prog/free')
        for f in os.listdir('build/esc/src'):
            if os.path.isfile('build/esc/src/'+f) and f.endswith('.h'): shutil.copy('build/esc/src/'+f,d+'/src/'+f)
        if os.path.isdir('build/esc/src/hahig'): shutil.copytree('build/esc/src/hahig',d+'/src/hahig',ignore=shutil.ignore_patterns('*.c'))
        q.put(d)
def cleanup():
    for i in range(N): shutil.rmtree(f'{R}/build/e{i:02d}',ignore_errors=True)
def good(text):
    d=q.get()
    try:
        s=d+'/src/prog/free'
        open(s+'/dbgmenu.c','wb').write(escape(text))
        r=subprocess.run([D+'/bin/ee-gcc','-S','-O2','-G0','-I'+d+'/include','-I'+d+'/src','dbgmenu.c','-o',R+'/build/src/prog/free/dbgmenu.o.raw.s'.replace('/build/',f'/build/')+d[-2:]],cwd=s,env={**os.environ,'COMPILER_PATH':D+'/ee/bin'},capture_output=True,text=True,errors='replace')
        o=R+'/build/src/prog/free/dbgmenu.o.raw.s'+d[-2:]
        if r.returncode: return None
        a=open(o,errors='replace').read(); os.remove(o)
        f=a[a.index('\nfunc_free_01F226C0:'):]; f=f[:f.index('.end\tfunc_free_01F226C0')]
        return not re.search(r'lw\s.*effectname',f)
    finally: q.put(d)
