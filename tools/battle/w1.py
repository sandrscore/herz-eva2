import itertools
S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
t=open("/home/deck/eva2-decomp/src/prog/free/im0595.c",encoding='utf-8').read()
a=t.index("/* Ask the player to leave the bath; 0: stay. */"); b=t.index("#else",a); base=t[a:b]
V={}
GL=base[base.index("#ifdef NON_MATCHING"):base.index("void func_free_01F14398")]
ty=["int","long","short","char","unsigned int","unsigned long","signed char","unsigned char"]
guard="#ifdef NON_MATCHING /* one word"
def out(ot,rt,par,zero,cond,shape):
    A="        func_free_01F03938(im);\n        func_free_01F02C38(im, im->act, 2, im->act, im->pas);\n        func_free_01F03968(im);\n"
    B=A.replace(", 2,",", 3,")
    if shape=="if": body=f"    if ({cond}) {{\n        out = {zero};\n{A}    }} else {{\n        out = 1;\n{B}    }}\n    return out;\n"
    if shape=="ret": body=f"    if ({cond}) {{\n{A}        return {zero};\n    }}\n{B}    return 1;\n"
    if shape=="loop": body=f"    do {{\n    if ({cond}) {{\n        out = {zero};\n{A}    }} else {{\n        out = 1;\n{B}    }}\n    }} while (out < 0);\n    return out;\n"
    if shape=="loop2": body=f"    for (;;) {{\n    if ({cond}) {{\n        out = {zero};\n{A}  break;  }} else {{\n        out = 1;\n{B}   break; }}\n    }}\n    return out;\n"
    if shape=="pre": body=f"    out = {zero};\n    if ({cond}) {{\n{A}    }} else {{\n        out = 1;\n{B}    }}\n    return out;\n"
    if shape=="sw": body=f"    switch ({cond}) {{\n    case 1:\n        out = {zero};\n{A}    break;\n    default:\n        out = 1;\n{B}    }}\n    return out;\n"
    return f"static inline {rt} askOut(Im *im{par})\n{{\n    {ot} out;\n{body}}}\n\n"
C="func_00180300(im->act, 5) >= 20"
fn=base[base.index("void func_free_01F14398"):]
for nt,ot,rt,gt in itertools.product(ty,["int","long","short"],["int","long","short"],["int","long","short"]):
  for z,par,arg in (("0","",""),("n",", @ n",", n"),("n",", int n",", n"),("n",", int n",", (int)n")):
    for sh in ("if","ret","loop","loop2","pre","sw"):
      f=fn.replace("    int n = ",f"    {nt} n = ").replace("    int go = 0;",f"    {gt} go = 0;").replace("askOut(im)",f"askOut(im{arg})")
      V[f"{nt}/{ot}/{rt}/{gt}/{z}{par}{arg}/{sh}"]=out(ot,rt,par.replace("@",nt),z,C,sh)+GL+f
print(len(V)); open(S+'w1','w').write(repr([(base,list(V.values()))])); open(S+'w1n','w').write(repr(list(V)))
