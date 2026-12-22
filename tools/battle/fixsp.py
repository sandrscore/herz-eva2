import re,glob,pickle
S='/tmp/claude-1000/s/614999242243/scratchpad/'
A=set()
for f in glob.glob('asm/prog/battle/data/*.rodata.s'):
    A|=set(re.findall(r'\.asciz "((?:[^"\\]|\\.)*)"',open(f,encoding='utf-8',errors='replace').read()))
M={}
for x in A:
    if '  ' in x: M.setdefault(re.sub('  +',' ',x),set()).add(x)
res=pickle.load(open(S+'au/res.pkl','rb')); n=0
for a,(r,t) in list(res.items()):
    if not r or r[0][:5]!='MATCH' or not t: continue
    def f(m):
        s=m[1]
        if s in A: return m[0]
        k=re.sub('  +',' ',s)
        return '"'+min(M[k])+'"' if len(M.get(k,()))==1 else m[0]
    t2=re.sub(r'"((?:[^"\\\n]|\\.)*)"',f,t)
    if t2!=t:
        n+=1; print(f'{a:x}'); res[a]=(r,t2)
        for p in (f'hand/{a:x}.c',f'au/c/{a:x}.c'): open(S+p,'w').write(t2)
if n: pickle.dump(res,open(S+'au/res.pkl','wb'))
