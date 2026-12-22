S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
H="            for (i = 0; i < 16; i++) {\n                Mem *mem;\n                if (top + i >= count)\n                    break;\n"
E="                } else {\n                    func_0014C6B0(win, \"\\n\");\n                }\n            }\n"
E0="                } else {\n                    func_0014C6B0(win, \"\\n\");\n                }\n"
def loops(x):
    if x.count(H)!=1 or x.count(E)!=1: return {}
    r={}
    r["goto1"]=x.replace(H,"            i = 0;\n            if (top + i < count) {\n                Mem *mem;\n            row:\n").replace(E,E0+"                i++;\n                if (i < 16 && top + i < count)\n                    goto row;\n            }\n")
    r["do"]=x.replace(H,"            i = 0;\n            if (top + i < count) {\n                do {\n                Mem *mem;\n").replace(E,E0+"                i++;\n                } while (i < 16 && top + i < count);\n            }\n")
    r["goto2"]=x.replace(H,"            i = 0;\n        row:\n            if (i < 16 && top + i < count) {\n                Mem *mem;\n").replace(E,E0+"                i++;\n                goto row;\n            }\n")
    r["for2"]=x.replace(H,"            for (i = 0; i < 16 && top + i < count; i++) {\n                Mem *mem;\n")
    return r
V={}
for g in ("q6","q9","q14","q11"):
    G=eval(open(S+g).read()); base=G[0][0]; n=eval(open(S+g+"n").read())
    for nm,x in [("base",base)]+list(zip(n,G[0][1])):
        if g=="q11" and "/n" in nm: continue
        for k,y in loops(x).items(): V[f"{g}:{nm}:{k}"]=y
print(len(V)); open(S+'q15','w').write(repr([(base,list(V.values()))])); open(S+'q15n','w').write(repr(list(V)))
