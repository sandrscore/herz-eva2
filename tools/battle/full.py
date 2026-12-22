"""full.py UNIT [VARIANTS on stdin]: compile a unit as the build does (no NON_MATCHING), report functions whose words differ (relocated fields masked)"""
import sys,subprocess,re,os
from concurrent.futures import ThreadPoolExecutor
R='/home/deck/eva2-decomp/'; O=R+'tools/bin/mips-ps2-decompals-objdump'
u=sys.argv[1]; src=open(f'{R}src/prog/free/{u}.c',encoding='utf-8').read()
V=[('','')]+(eval(sys.stdin.read()) if len(sys.argv)>2 else [])
d=open(R+'disc/PROG/FREE.BIN','rb').read()
for k,(a,b) in enumerate(V):
    assert a in src,a
    open(R+f'src/prog/free/zzfull_{u}_{k}.c','w',encoding='utf-8').write(src.replace(a,b,1) if a else src)
def run(k):
    f=f'src/prog/free/zzfull_{u}_{k}.c'; o=f'build/zzfull_{u}_{k}.o'
    if 1:
        r=subprocess.run(['tools/cc.sh','ee-gcc2.96','-O2 -G0',f,o],cwd=R,capture_output=True,text=True)
        if r.returncode: return k,'ERR '+r.stderr[-300:]
        t=subprocess.run([O,'-dr','-j','.text',o],cwd=R,capture_output=True,text=True).stdout
        base=None; cur=None; bad={}; W=[]
        for l in t.split('\n'):
            m=re.match(r'^([0-9a-f]{8}) <(\w+)>:',l)
            if m:
                cur=m[2]; q=re.search(r'01F[0-9A-F]{5}',cur)
                if q and base is None: base=int(q[0],16)-int(m[1],16)
                continue
            m=re.match(r'^\s*([0-9a-f]+):\t([0-9a-f]{8})',l)
            if m: W.append([int(m[1],16),int(m[2],16),0xffffffff,cur]); continue
            m=re.match(r'^\s*[0-9a-f]+: (R_MIPS_\w+)',l)
            if m: W[-1][2]={'R_MIPS_26':0xfc000000,'R_MIPS_32':0}.get(m[1],0xffff0000)
        for ad,w,mk,c in W:
            x=int.from_bytes(d[ad+base-0x1f00000:ad+base-0x1f00000+4],'little')
            if (x^w)&mk: bad.setdefault(c,[]).append((hex(ad+base),hex(x),hex(w)))
        return k,[(c,len(v),v[:3]) for c,v in list(bad.items())[:6]] or 'ok'
try:
  with ThreadPoolExecutor(6) as ex:
    for r in ex.map(run,range(len(V))): print(*r,flush=True)
finally:
  for k in range(len(V)):
    for z in (f'src/prog/free/zzfull_{u}_{k}.c',f'build/zzfull_{u}_{k}.o',f'build/zzfull_{u}_{k}.o.fix.s'):
        if os.path.exists(R+z): os.remove(R+z)
