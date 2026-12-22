"""compare every battle unit object with the original; print first text/rodata mismatch per unit"""
import sys,os,re,io,struct
sys.path.insert(0,'tools'); sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad')
import match,pasm
from prog_split import Layout
from contextlib import redirect_stdout
from multiprocessing import Pool
from elftools.elf.elffile import ELFFile
match.disasm=lambda w,a:'%x'%w
lay=Layout('battle'); F=pasm.functions('battle')
LU=[u for u in lay.units]
ros=sorted([u[2] for u in LU if u[2]])+[0x1f78f00]
def chk(u):
    n,t,ro,_=u; o=f'build/src/prog/battle/{n}.o'; src=f'src/prog/battle/{n}.c'; bad=[]
    txt=open(src,encoding='utf-8').read()
    cf=[m for m in re.findall(r'^\w[^\n;]*?\b(\w+)\([^;\n]*\)\n\{',txt,re.M) if m.startswith('func_battle')]
    for f in cf:
        b=io.StringIO()
        try:
            with redirect_stdout(b): st=match.match(src,f,'ee-gcc2.96','-O2 -G0',False,obj=o,summary=True)
        except SystemExit as e: st='ERR '+str(e)
        if not str(st).startswith('MATCH'): bad.append(('T',f[-7:].lower(),b.getvalue().strip()[-60:]))
    e=ELFFile(open(o,'rb')); s=e.get_section_by_name('.rodata')
    if s and ro:
        d=s.data(); d+=bytes(-len(d)%4); rl=set(); r=e.get_section_by_name('.rel.rodata')
        if r: rl={x['r_offset'] for x in r.iter_relocations()}
        orig=lay.raw[ro-0x1f00000:ros[ros.index(ro)+1]-0x1f00000]
        for i in range(0,min(len(d),len(orig)),4):
            if i not in rl and d[i:i+4]!=orig[i:i+4]: bad.append(('R',f'{ro+i:x}',d[max(0,i-8):i+24],orig[max(0,i-8):i+24])); break
        else:
            if len(d)>len(orig) or any(orig[len(d):]): bad.append(('RS',hex(ro),len(d),len(orig)))
    return n,bad
if __name__=='__main__':
    us=[u for u in LU if len(sys.argv)<2 or u[0] in sys.argv[1:]]
    with Pool(12) as p:
        for n,b in p.imap(chk,us):
            for x in b: print(n,*x)
