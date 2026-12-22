src=open('/tmp/claude-1000/s/614999242243/scratchpad/q15.py').read().split("V={}")[0]; exec(src)
PH="        for (;;) {\n            const char *name;\n            int first, second, buttons;\n"; PE="                if (buttons & 0x40)\n                    goto close;\n            }\n        }\n    close:\n"
OH="    for (;;) {\n        Chara *chara;\n        int count, win, i, top, choice;\n"; OE="        func_0014A530(age);\n    }\n}\n"
BH="            for (;;) {\n                hhTaskTrans();\n"; 
def outer(x):
    assert all(x.count(s)==1 for s in (PH,PE,OH,OE,BH)),[x.count(s) for s in (PH,PE,OH,OE,BH)]
    r={"-":x}
    p=x.replace(PH,"        {\n            const char *name;\n            int first, second, buttons;\n        page:\n").replace(PE,PE.replace("            }\n        }\n","            }\n            goto page;\n        }\n"))
    r["page"]=p
    q=lambda y:y.replace(OH,"    {\n        Chara *chara;\n        int count, win, i, top, choice;\n    again:\n").replace("            break;\n        top = 0;","            goto done;\n        top = 0;").replace(OE,"        func_0014A530(age);\n        goto again;\n    }\ndone:;\n}\n")
    r["page+char"]=q(p); r["char"]=q(x)
    w=lambda y:y.replace(BH,"            {\n            wait:\n                hhTaskTrans();\n").replace("                if (buttons & 0x40)\n                    goto close;\n            }\n","                if (buttons & 0x40)\n                    goto close;\n                goto wait;\n            }\n").replace("                    break;\n                }\n                if (buttons & 0x2000)","                    goto page;\n                }\n                if (buttons & 0x2000)").replace("                        top = 0;\n                    break;\n","                        top = 0;\n                    goto page;\n")
    r["page+wait"]=w(p); r["all"]=q(w(p))
    return r
V={}
for g in ("q6","q9","q14"):
    G=eval(open(S+g).read()); base=G[0][0]; n=eval(open(S+g+"n").read())
    for nm,x in [("base",base)]+list(zip(n,G[0][1])):
        if g=="q14" and not nm.startswith(("char */char */","char */const","char */long","const char */char","decl","help ret/char */char","help copy/char */char")): continue
        L={"for":x}; L.update({k:v for k,v in loops(x).items() if k in("goto1","for2")})
        for k,y in L.items():
            for o,z in outer(y).items():
                if o!="-": V[f"{g}:{nm}:{k}:{o}"]=z
print(len(V)); open(S+'q16','w').write(repr([(base,list(V.values()))])); open(S+'q16n','w').write(repr(list(V)))
