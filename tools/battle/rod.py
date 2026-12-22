"""rod.py UNIT: compare the object's .rodata with the original, resyncing at each insertion or deletion"""
import subprocess,sys,re
u=sys.argv[1]; R='/home/deck/eva2-decomp/'; O=R+'tools/bin/mips-ps2-decompals-'
m=re.search(r'^ \.rodata\s+0x0*([0-9a-f]+)\s+0x([0-9a-f]+)\s+\S*/%s\.o'%u,open(R+'build/prog/free.map').read(),re.M)
base,size=int(m[1],16),int(m[2],16)
subprocess.run([O+'objcopy','-O','binary','-j','.rodata',f'{R}build/src/prog/free/{u}.o','/tmp/claude-1000/s/614999242243/scratchpad/rod.bin'],check=True)
b=open('/tmp/claude-1000/s/614999242243/scratchpad/rod.bin','rb').read(); d=open(R+'disc/PROG/FREE.BIN','rb').read()
def items(x,st,n):
    o=[];i=st
    while i<st+n: o.append(x[i:i+8]); i+=8
    return o
import difflib
start=int(sys.argv[2],16) if len(sys.argv)>2 else base
A=items(d,start-0x1f00000,size+0x400); B=items(b,0,len(b))
# ignore relocated words: compare only chunks that hold text in either
i=j=0; shown=0
sm=difflib.SequenceMatcher(None,A,B,autojunk=False)
for t,a1,a2,b1,b2 in sm.get_opcodes():
    if t=='equal' or (t=='replace' and a2-a1==b2-b1 and shown>=0): continue
    print(t,hex(start+a1*8),(b''.join(A[a1:a2])).decode('shift_jis','replace')[:150].replace('\0','|'),' <> ',hex(b1*8),(b''.join(B[b1:b2])).decode('shift_jis','replace')[:150].replace('\0','|')); shown+=1
    if shown>12: break
