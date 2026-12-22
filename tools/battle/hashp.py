# perturb identifier string placement at the top of the file, report which guarded functions react
import sys,re
from concurrent.futures import ProcessPoolExecutor
S='/tmp/claude-1000/s/614999242243/scratchpad/'; sys.path.insert(0,S)
import lab
T=[('dbgmenu','func_free_01F270E0'),('dbgmenu','func_free_01F2B0E0'),('dbgmenu','func_free_01F22118'),('fvchrlgt','func_free_01F64CD8'),('im0595','func_free_01F14398'),('im_effect','func_free_01F04840'),('fm3dctrl','func_free_01F53648'),('fm3dpath','fm_auto_trace_phase_move'),('fmpotent','func_free_01F42178')]
def one(a):
    (u,f),k=a
    src=open(f'{lab.ROOT}/src/prog/free/{u}.c',encoding='utf-8').read()
    # names mentioned by the function, declared first in reversed / rotated order through harmless struct tags
    m=re.search(r'^[^\n;#]*\b'+f+r'\([^;{]*\)\s*\{.*?^\}',src,re.M|re.S)
    names=sorted(set(re.findall(r'\b(D_(?:free_)?[0-9A-F]{8}|func_(?:free_)?[0-9A-F]{8}|hh\w+|fm\w+|fc\w+)\b',m.group(0)))) if m else []
    if k==0: pre=''
    elif k==1: pre=''.join(f'struct {n};\n' for n in names)
    elif k==2: pre=''.join(f'struct {n};\n' for n in names[::-1])
    else: pre=''.join(f'struct pad_{"x"*(7*k%40)}_{i};\n' for i in range(k*3))
    return u,f,k,lab.score(u,f,pre+src)
if __name__=='__main__':
    lab.mirror(); r={}
    with ProcessPoolExecutor(6) as p:
        for u,f,k,s in p.map(one,[(t,k) for t in T for k in range(9)]): r.setdefault((u,f),[]).append(s[0])
    for k,v in r.items(): print(*k,v)
