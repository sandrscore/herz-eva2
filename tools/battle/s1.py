import itertools,re
S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
t=open("/home/deck/eva2-decomp/src/prog/free/im0595.c",encoding='utf-8').read()
a=t.index("void func_free_01F14398(Im *im)"); b=t.index("#else",a); base=t[a:b]
calls=lambda k:f"        func_free_01F03938(im);\n        func_free_01F02C38(im, im->act, {k}, im->act, im->pas);\n        func_free_01F03968(im);\n"
V={}
rt=("int","short","char","long","unsigned char")
def helper(par,first,second,ty,style):
    if style=="set": return f"static inline {ty} askOut2(Im *im{par})\n{{\n    {ty} out;\n    if (func_00180300(im->act, 5) >= 20) {{\n        out = {first};\n{calls(2)}    }} else {{\n        out = {second};\n{calls(3)}    }}\n    return out;\n}}\n\n"
    if style=="ret": return f"static inline {ty} askOut2(Im *im{par})\n{{\n    if (func_00180300(im->act, 5) >= 20) {{\n{calls(2)}        return {first};\n    }}\n{calls(3)}    return {second};\n}}\n\n"
    if style=="rete": return f"static inline {ty} askOut2(Im *im{par})\n{{\n    if (func_00180300(im->act, 5) >= 20) {{\n{calls(2)}        return {first};\n    }} else {{\n{calls(3)}        return {second};\n    }}\n}}\n\n"
    if style=="keep": return f"static inline {ty} askOut2(Im *im{par})\n{{\n    if (func_00180300(im->act, 5) >= 20) {{\n{calls(2)}    }} else {{\n        {first} = {second};\n{calls(3)}    }}\n    return {first};\n}}\n\n"
    if style=="bool": return f"static inline {ty} askOut2(Im *im{par})\n{{\n    {ty} out = func_00180300(im->act, 5) < 20;\n    if (!out) {{\n{calls(2)}    }} else {{\n{calls(3)}    }}\n    return out;\n}}\n\n"
for ty in rt:
  for style in ("set","ret","rete","bool"):
    for par,arg,f,s in (("","","0","1"),(", int n",", n","n","1"),(", int n",", n","n","!n"),(", int stay",", 0","stay","1"),(", int stay, int leave",", 0, 1","stay","leave"),(", int stay, int leave",", n, go","stay","leave"),(", int stay, int leave",", n, 1","stay","leave"),(", int go",", go","!go","go"),(", int go",", go","0","go"),(", int *n",", &n","*n","1")):
      if style=="bool" and par: continue
      for gt in ("int","short","char"):
        for nt in ("int","short","char","unsigned char"):
          for cmp in ("n == 0","!n"):
            x=helper(par,f,s,ty,style)+base.replace("askOut(im)",f"askOut2(im{arg})").replace("    int go = 0;",f"    {gt} go = 0;").replace("    int n = ",f"    {nt} n = ").replace("if (n == 0)",f"if ({cmp})")
            V[f"{ty}/{style}/{par}/{arg}/{f},{s}/{gt}/{nt}/{cmp}"]=x
# written out in place
IN="                go = askOut(im);\n"
for f,s in (("0","1"),("n","1"),("n","go"),("n",None),("0",None),("!go","go")):
  for order in (0,1):
    c=lambda k:calls(k).replace("        func","                    func")
    A=(f"                    go = {f};\n" if not order else "")+c(2)+(f"                    go = {f};\n" if order else "")
    B=((f"                    go = {s};\n" if not order else "")+c(3)+(f"                    go = {s};\n" if order else "")) if s else c(3)
    V[f"in/{f},{s}/{order}"]=base.replace(IN,f"                if (func_00180300(im->act, 5) >= 20) {{\n{A}                }} else {{\n{B}                }}\n")
print(len(V)); open(S+'s1x','w').write(repr([(base,list(V.values()))])); open(S+'s1xn','w').write(repr(list(V)))
