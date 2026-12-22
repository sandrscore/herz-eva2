"""alig.py UNIT BASE ADDR [N]: insert .align 3 before each of the N functions up to ADDR (asm level); print words whose opcode is wrong"""
import sys,re,subprocess
from concurrent.futures import ThreadPoolExecutor
u,base,ad=sys.argv[1],int(sys.argv[2],16),int(sys.argv[3],16); N=int(sys.argv[4]) if len(sys.argv)>4 else 24
R='/home/deck/eva2-decomp/'; S='/tmp/claude-1000/s/614999242243/scratchpad/'
G=R+'tools/compilers/ee-gcc2.96/'
t=open(f'{R}build/lab/{u}.o.fix.s',encoding='latin-1').read()
d=open(R+'disc/PROG/FREE.BIN','rb').read()
P=[None]+[m for m in re.finditer(r'^\s*\.globl\s+func_free_(01F[0-9A-F]{5})\s*$',t,re.M) if int(m[1],16)<=ad][-N:]
import os
env=dict(os.environ,COMPILER_PATH=G+'ee/bin')
def job(m):
    k=m[1] if m else 'none'
    s=t if not m else t[:m.start()]+'\t.align 3\n'+t[m.start():]
    f=f'{S}zz_{k}.s'; open(f,'w',encoding='latin-1').write(s)
    r=subprocess.run([G+'bin/ee-gcc','-c','-O2','-G0',f'-Wa,-I{R}build/esc','-x','assembler',f,'-o',f+'.o'],cwd=R+'build/esc/src/prog/free',env=env,capture_output=True,text=True)
    if r.returncode: return k,r.stderr[:200]
    b=subprocess.run([R+'tools/bin/mips-ps2-decompals-objdump','-d','-j','.text',f+'.o'],capture_output=True,text=True).stdout
    bad=[]
    for x in re.finditer(r'^\s*([0-9a-f]+):\t([0-9a-f]{8})',b,re.M):
        a=int(x[1],16)+base; w=int(x[2],16); q=int.from_bytes(d[a-0x1f00000:a-0x1f00000+4],'little')
        if (w>>26)!=(q>>26): bad.append(hex(a))
    return k,len(bad),bad[:4]
with ThreadPoolExecutor(8) as ex:
    for r in ex.map(job,P): print(*r)
