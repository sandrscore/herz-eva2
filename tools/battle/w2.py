import itertools
S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
t=open("/home/deck/eva2-decomp/src/prog/free/im0595.c",encoding='utf-8').read()
a=t.index("/* Ask the player to leave the bath; 0: stay. */"); b=t.index("#else",a); base=t[a:b]
i=base.index("#ifdef NON_MATCHING"); ask=base[:i]; fn=base[i:]; gl=fn[:fn.index("void func_")]; fn=fn[len(gl):]
ty=["int","long","short","char","unsigned int","unsigned long","unsigned char","unsigned short"]
V={}
tests={}
for T in ty:
    tests["is0_"+T]=(f"static inline int isZero({T} v)\n{{\n    return v == 0;\n}}\n\n","isZero(n)")
    tests["not_"+T]=(f"static inline int isSet({T} v)\n{{\n    return v != 0;\n}}\n\n","!isSet(n)")
    tests["id_"+T]=(f"static inline {T} same({T} v)\n{{\n    return v;\n}}\n\n","same(n) == 0")
    tests["iret_"+T]=(f"static inline int isZero({T} v)\n{{\n    if (v)\n        return 0;\n    return 1;\n}}\n\n","isZero(n)")
    tests["var_"+T]=("","m == 0")
tests["plain"]=("","n == 0")
for (tn,(h,c)),nt,(zn,par,arg),sh in itertools.product(tests.items(),ty,(("n",", int n",", n"),("n",", long n",", n"),("n",", @ n",", n")),("if","pre","two")):
    f=fn.replace("    if (n == 0) {\n        go = 1;",f"    if ({c}) {{\n        go = 1;").replace("    int n = ",f"    {nt} n = ")
    if tn.startswith("var_"): f=f.replace("im->number);\n\n    if (m",f"im->number);\n    {tn[4:]} m = n;\n\n    if (m",1)
    k=ask.replace("askOut(Im *im)",f"askOut(Im *im{par.replace('@',nt)})").replace("out = 0;",f"out = {zn};")
    if sh=="pre": k=k.replace("        out = 0;\n","").replace(f"        out = {zn};\n","").replace("    int out;\n",f"    int out = {zn};\n")
    if sh=="two": 
        f=f.replace("    if (n == 0)\n        fcLocateFree",f"    if ({c})\n        fcLocateFree")
    f=f.replace("askOut(im)",f"askOut(im{arg})")
    V[f"{tn}/{nt}/{par}/{sh}"]=h+k+gl+f
print(len(V)); open(S+'w2','w').write(repr([(base,list(V.values()))])); open(S+'w2n','w').write(repr(list(V)))
