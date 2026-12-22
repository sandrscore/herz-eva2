import struct,glob
def isbr(w):
    op=w>>26
    if op in (2,3): return True
    if op in (4,5,6,7): return True
    if op==1: return True
    if op==0 and (w&0x3f) in (8,9): return True
    if op==0x11 and ((w>>21)&31)==8: return True
    return False
def cvt(w):
    return (w>>26)==0x11 and ((w>>21)&31) in (16,20) and (w&0x3f) in (0x20,0x24,0x0d)
for f in ['disc/PROG/FREE.BIN','build/eva2.rom']+[x for x in glob.glob('disc/PROG/*.BIN') if 'FREE' not in x]:
    d=open(f,'rb').read(); n=len(d)//4; W=struct.unpack('<%dI'%n,d[:n*4])
    a=[];b=[]
    for i in range(2,n-2):
        if not isbr(W[i]): continue
        # cvt fd ; swc1 fd ; br ; nop
        if (W[i-1]>>26)==0x39 and cvt(W[i-2]) and ((W[i-1]>>16)&31)==((W[i-2]>>6)&31): a.append((i,W[i+1]==0))
        if (W[i+1]>>26)==0x39 and cvt(W[i-1]) and ((W[i+1]>>16)&31)==((W[i-1]>>6)&31): b.append(i)
    print(f,'store before branch:',len(a),'with nop:',sum(x[1] for x in a),[hex(x[0]*4) for x in a][:6],'store in slot:',len(b),[hex(x*4) for x in b][:12])
import rabbitizer
rabbitizer.config.toolchainTweaks_treatJAsUnconditionalBranch=False
print()
for f,off in (('disc/PROG/FREE.BIN',[i for i in range(0)]),('disc/PROG/BATTLE.BIN',[])):
    d=open(f,'rb').read(); n=len(d)//4; W=struct.unpack('<%dI'%n,d[:n*4])
    for i in range(6,n-2):
        if not isbr(W[i]): continue
        A=(W[i-1]>>26)==0x39 and cvt(W[i-2]) and W[i+1]==0
        B=(W[i+1]>>26)==0x39 and cvt(W[i-1])
        if A or B:
            print(f[-10:],hex(i*4),'NOP' if A else 'SLOT')
            for k in range(i-5,i+2): print('   ',rabbitizer.Instruction(W[k],category=rabbitizer.InstrCategory.R5900).disassemble())
