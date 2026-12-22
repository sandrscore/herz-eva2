import itertools
S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
t=open("/home/deck/eva2-decomp/src/prog/free/dbgmenu.c",encoding='utf-8').read()
a=t.index("void func_free_01F270E0(void)"); b=t.index("#else",a); base=t[a:b]
C="            func_0015DDE8(cid, (Mem *)&chara->mem[index], 0, text, sizeof(text));\n"; SH="            shown = index;\n"; W="            func_0014C760(win);\n"
P=", chara->mem[index].rank, text);"
assert base.count(SH+C+W)==1 and base.count(P)==1
M={"arr":"(Mem *)&chara->mem[index]","add":"(Mem *)(chara->mem + index)","ptr":"m"}
wr={
"none":("","func_0015DDE8(cid, @, 0, B, 128);"),
"w1":("static inline void mem_text(int cid, void *mem, char *buf, int size)\n{\n    func_0015DDE8(cid, mem, 0, buf, size);\n}\n\n","mem_text(cid, @, B, 128);"),
"w2":("static inline char *mem_text(int cid, void *mem, char *buf, int size)\n{\n    func_0015DDE8(cid, mem, 0, buf, size);\n    return buf;\n}\n\n","s = mem_text(cid, @, B, 128);"),
"w3":("static inline char *mem_text(int cid, void *mem, char *buf)\n{\n    char *to = buf;\n    func_0015DDE8(cid, mem, 0, to, 128);\n    return to;\n}\n\n","s = mem_text(cid, @, B);"),
"w4":("static inline void mem_text(char *buf, int cid, void *mem, int cond)\n{\n    func_0015DDE8(cid, mem, cond, buf, 128);\n}\n\n","mem_text(B, cid, @, 0);"),
"w5":("static inline void mem_text(char *buf, int size, int cid, int cond, void *mem)\n{\n    func_0015DDE8(cid, mem, cond, buf, size);\n}\n\n","mem_text(B, 128, cid, 0, @);"),
"cond":("","func_0015DDE8(cid, @, cond, B, 128);"),
"cond2":("","{ int c2 = 0; func_0015DDE8(cid, @, c2, B, 128); }"),
"size":("","{ int n2 = 128; func_0015DDE8(cid, @, 0, B, n2); }"),
"null":("","func_0015DDE8(cid, @, (int)(void *)0, B, 128);"),
}
pd={"-":"text","func":"p","loop":"p","if":"p","amp":"&text[0]","s0":"p"}
V={}
for (wn,(h,c)),(mn,m),(pn,p),use,shp,dec in itertools.product(wr.items(),M.items(),pd.items(),("text","B","s"),(0,1,2),(0,1)):
    if use=="s" and not c.startswith("s ="): continue
    if use=="B" and pn in "-": continue
    if use!="s" and c.startswith("s =") : c2=c[4:]
    else: c2=c
    call="            "+c2.replace("@",m).replace("B",p)+"\n"
    if mn=="ptr": call="            m = (Mem *)&chara->mem[index];\n"+call
    if pn=="if": call="            p = text;\n"+call
    if pn=="s0": call="            p = text;\n"+call
    if pn=="s0" and shp!=0: continue
    blk={0:SH+call+W,1:call+SH+W,2:call+W+SH}[shp]
    if pn=="s0": blk="            p = text;\n"+SH+call.replace("            p = text;\n","")+W
    x=base.replace(SH+C+W,blk).replace(P,", chara->mem[index].rank, "+{"text":"text","B":p,"s":"s"}[use]+");")
    x=x.replace("    int count, index, win, shown;\n","    int count, index, win, shown;\n"+("    char *p = text;\n" if pn=="func" else "")+("    int cond = 0;\n" if wn=="cond" else ""))
    x=x.replace("        int buttons, i, next;\n","        int buttons, i, next;\n        char *s;\n        Mem *m;\n"+("        char *p = text;\n" if pn=="loop" else "        char *p;\n" if pn in("if","s0") else ""))
    if dec: x=x.replace("    char text[128];\n    Chara *chara;\n    int count, index, win, shown;\n    int cid = func_free_01F20C48(100, 100);\n","    int cid = func_free_01F20C48(100, 100);\n    Chara *chara;\n    int count, index, win, shown;\n    char text[128];\n") if "char *p = text;\n    " not in x[:400] else x
    V[f"{wn}/{mn}/{pn}/{use}/{shp}/{dec}"]=h+x
print(len(V)); open(S+'r5','w').write(repr([(base,list(V.values()))])); open(S+'r5n','w').write(repr(list(V)))
