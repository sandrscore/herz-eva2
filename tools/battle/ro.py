import sys,re
sys.path.insert(0,'tools')
from prog_split import Layout
from elftools.elf.elffile import ELFFile
lay=Layout('battle'); ros=sorted([u[2] for u in lay.units if u[2]])+[0x1f78f00]
for n in sys.argv[1:]:
    u=[u for u in lay.units if u[0]==n][0]; ro=u[2]
    d=ELFFile(open(f'build/src/prog/battle/{n}.o','rb')).get_section_by_name('.rodata').data()
    o=lay.raw[ro-0x1f00000:ros[ros.index(ro)+1]-0x1f00000]
    print('==',n,hex(ro))
    def items(b):
        out=[];i=0xc8 if b[:4]!=b'' else 0
        while i<len(b):
            w=b[i:i+4]
            out.append((i,w)); i+=4
        return out
    def fmt(b):
        r=[]
        for i,w in items(b):
            t='J' if w[2:]in(b'\xf0\x01',b'\xf1\x01',b'\xf2\x01',b'\xf3\x01',b'\xf4\x01',b'\xf5\x01') or (w[2:]==b'\0\0' and w!=b'\0\0\0\0' and w[1]<0x40 and 0) else '0' if w==b'\0'*4 else 's'
            if r and r[-1][1]==t: r[-1][2]+=1
            else: r.append([i,t,1])
        return ' '.join(f'{i:x}{t}{k}' for i,t,k in r)
    print('orig',fmt(o)[:300])
