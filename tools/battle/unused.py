# unused.py: remove each unused local on a scratch copy and see whether the code changes
import os,re,subprocess,sys,glob
from concurrent.futures import ThreadPoolExecutor
S='/tmp/claude-1000/s/614999242243/scratchpad/';R='/home/deck/eva2-decomp'
D=R+'/tools/compilers/ee-gcc2.96'; env=dict(os.environ,COMPILER_PATH=D+'/ee/bin')
src=R+'/build/esc/src/prog/battle/'; W=S+'wu/src/'; os.makedirs(W,exist_ok=True)
for h in glob.glob(src+'*.h'): open(W+os.path.basename(h),'wb').write(open(h,'rb').read())
def comp(name,text):
    p=W+name; open(p,'wb').write(text)
    r=subprocess.run([D+'/bin/ee-gcc','-S','-O2','-G0',f'-I{R}/build/esc/include',f'-I{R}/build/esc/src',f'-I{src}',name,'-o','-'],cwd=W,env=env,capture_output=True)
    return None if r.returncode else re.sub(rb'\.file.*',b'',r.stdout)
def drop(line,v):
    v=v.encode(); 
    m=re.match(rb'^(\s*(?:\{\s*)?(?:(?:struct|union|unsigned|signed|const|static|register|volatile|long|short)\s+)*[A-Za-z_]\w*\s+)(.*);(.*)$',line,re.S)
    if not m: return None
    parts=[];d=0;c=b''
    for ch in m.group(2):
        ch=bytes([ch])
        if ch in b'([{': d+=1
        if ch in b')]}': d-=1
        if ch==b',' and d==0: parts.append(c);c=b''
        else: c+=ch
    parts.append(c)
    k=[p for p in parts if not re.match(rb'^\s*\**\s*\(?\**\s*'+re.escape(v)+rb'\b',p)]
    if len(k)==len(parts): return None
    lead=re.match(rb'^\s*(?:\{\s*)?',line).group(0)
    return (m.group(1)+b','.join(k).strip()+b';'+m.group(3)) if k else lead.rstrip(b' ')+m.group(3)
def job(f):
    out=[]
    t=open(src+f,'rb').read(); L=t.split(b'\n')
    warn=re.findall(r':(\d+): warning: unused variable `(\w+)\'',open(S+f'wu/{f}.txt').read())
    warn=[(int(a),b) for a,b in warn if b!='no_sibcall_']
    if not warn: return out
    base=comp(f,t); clean=list(L); harmless=[]
    for n,v in sorted(set(warn)):
        # gcc reports the line of the declaration
        r=None
        for q in (n-1,n-2,n):
            if 0<=q<len(L):
                r=drop(clean[q],v)
                if r is not None: break
        if r is None: out.append((f,n,v,'PARSE',L[n-1][:90]));continue
        t2=list(clean); t2[q]=r
        s=comp(f,b'\n'.join(t2))
        if s==base: clean=t2; out.append((f,n,v,'same',b''))
        else: out.append((f,n,v,'CERR' if s is None else 'CHANGES',L[q][:90]))
    return out
fs=sorted(os.path.basename(x) for x in glob.glob(src+'*.c'))
from collections import Counter
C=Counter()
with ThreadPoolExecutor(10) as ex:
    for o in ex.map(job,fs):
        for r in o:
            C[r[3]]+=1
            if r[3]!='same': print(*r)
print(C)
