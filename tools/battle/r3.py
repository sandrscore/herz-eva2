import itertools
S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
def run(u,start,out,al,extra=None):
    t=open(f"/home/deck/eva2-decomp/src/prog/free/{u}.c",encoding='utf-8').read()
    a=t.index(start); b=t.index("#else",a); base=t[a:b]; V={}
    ks=list(al)
    for ch in itertools.product(*[range(len(al[k])+1) for k in ks]):
        if not any(ch): continue
        h="";x=base
        for k,c in zip(ks,ch):
            if c:
                h+=al[k][c-1].replace("@",f"alt_{k}")+f' __asm__("{k}");\n'; x=x.replace(k+"(",f"alt_{k}(")
        V[str([(k[-5:],c) for k,c in zip(ks,ch) if c])]=h+x
    open(S+out,'w').write(repr([(base,list(V.values()))])); open(S+out+'n','w').write(repr(list(V))); print(out,len(V))
run("fvchrlgt","static inline void move_point_light","r3",{
 "func_00117DB0":["extern int @(HHObject *, float)","extern void @(HHObject *, float)","extern float @(HHObject *, float)","extern int @()","extern HHObject *@(HHObject *, float)"],
 "hhLightColorRGBSet":["extern int @(HHObject *, float, float, float)","extern void @(HHObject *, float, float, float)"],
 "func_free_01F5CF98":["extern int @(int, int)","extern short @(int, int)"],
 "func_free_01F62A88":["extern struct CharaEnv *@(int)"],
 "func_0011E7C0":["extern int @(void *, int, float)","extern void @(void *, int, float)"],
 "func_0011E710":["extern int @(void *, int, void *, int)","extern void @(void *, int, void *, int)"]})
run("dbgmenu","void func_free_01F270E0(void)","r4",{
 "func_0015DDE8":["extern int @(int, Mem *, int, char *, int)","extern void @(int, Mem *, int, char *, int)","extern int @()","extern char *@(int, Mem *, char *, char *, unsigned int)","extern void @(int, void *, void *, void *, int)","extern void @(int, Mem *, int, char *, long)","extern void @(int, Mem *, long, char *, int)","extern void @(int, Mem *, short, char *, int)","extern void @(int, Mem *, unsigned char, char *, int)"],
 "func_0014C760":["extern int @(int)","extern void @(int)"],
 "func_0014C5D0":["extern int @()","extern int @(int, int, int, int, int)"],
 "func_0012A358":["extern int @(int)","extern unsigned short @(int)"]})
