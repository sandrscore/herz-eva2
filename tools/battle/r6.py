import itertools
S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
t=open("/home/deck/eva2-decomp/src/prog/free/dbgmenu.c",encoding='utf-8').read()
a=t.index("static inline int gridColor(int at)"); b=t.index("#else",a); base=t[a:b]
body=base[base.index("void func_free_01F22118"):]
L1="            int color = gridColor(x);\n"; L2="            int color = gridColor(y);\n"; assert L1 in body and L2 in body
SG="0x40FF0000"; WK="0x20FF0000"
tests={"rem":("@ % 100","!(@ % 100)"),"ne":("@ % 100 != 0","@ % 100 == 0")}
# selection statement: (decls/pre, statements)   s = strong variable, w = weak variable
sel={
"ifelse":"if (N) color = W; else color = S;","ifelse2":"if (Z) color = S; else color = W;","tern":"color = N ? W : S;","tern2":"color = Z ? S : W;",
"over":"color = S; if (N) color = W;","over2":"color = W; if (Z) color = S;","goto":"if (Z) { color = S; goto done; } color = W; done:;","sw":"switch (@ % 100) { case 0: color = S; break; default: color = W; break; }",
"sw2":"switch (@ % 100) { default: color = W; break; case 0: color = S; break; }","or":"color = 0xFF0000; if (N) color |= 0x20000000; else color |= 0x40000000;","bool":"bold = Z; color = bold ? S : W;","bool2":"thin = N; color = thin ? W : S;","bool3":"bold = Z; if (bold) color = S; else color = W;","r":"r = @ % 100; if (r) color = W; else color = S;","r2":"r = @ % 100; if (r == 0) color = S; else color = W;","tab":"color = r ? W : S;"}
pre={"cc":("",SG,WK),"vc":("strong = 0x40FF0000; ","strong",WK),"cv":("weak = 0x20FF0000; ",SG,"weak"),"vv":("strong = 0x40FF0000; weak = 0x20FF0000; ","strong","weak"),"vv2":("weak = 0x20FF0000; strong = 0x40FF0000; ","strong","weak")}
V={}
def mk(fm,pn,tn,at):
    p,s,w=pre[pn]; n,z=tests[tn]
    x=fm.replace("N",n).replace("Z",z)
    import re
    x=re.sub(r"\bS\b",s,x); x=re.sub(r"\bW\b",w,x)
    return p,x.replace("@",at)
for (sn,fm),pn,tn in itertools.product(sel.items(),pre,tests):
    if sn=="tab": continue
    if sn=="or" and pn!="cc": continue
    ex=" int r, bold, thin;"
    for ty in ("int","unsigned int","long"):
      for form in ("in","out","func","fin","fret","fpar","fpar2"):
        if form in("out","func") and pn=="cc": continue
        dc=f"{ty} color, strong, weak;"+ex
        def lines(at):
            p,x=mk(fm,pn,tn,at); return p,x
        if form in("in","out","func"):
            y=body
            for at,l in (("x",L1),("y",L2)):
                p,x=lines(at)
                if sn=="goto": x=x.replace("done",f"done_{at}")
                if form=="in": y=y.replace(l,f"            {dc}\n            {p}{x}\n")
                else:
                    y=y.replace(l,f"            {x}\n")
                    if form=="out": y=y.replace(f"        for ({at} = 0;",f"        {p}\n        for ({at} = 0;")
            if form=="out": y=y.replace("        int x, y;\n",f"        int x, y;\n        {dc}\n")
            if form=="func": y=y.replace("        int x, y;\n",f"        int x, y;\n        {dc}\n").replace("        for (x = 0;",f"        {lines('x')[0]}\n        for (x = 0;",1)
            V[f"{sn}/{pn}/{tn}/{ty}/{form}"]=y
        else:
            if sn=="goto" and form=="fret": continue
            p,x=lines("at")
            if form=="fin": h=f"static inline {ty} gridColor(int at)\n{{\n    {dc}\n    {p}{x}\n    return color;\n}}\n"; y=body
            if form=="fret":
                if "color = " not in x: continue
                import re
                x2=re.sub(r"color = ([^;]+);",r"return \1;",x) if sn in("ifelse","ifelse2","tern","tern2","bool","bool2","bool3","r","r2") else None
                if not x2: continue
                h=f"static inline {ty} gridColor(int at)\n{{\n    {ty} strong, weak;{ex}\n    {p}{x2}\n}}\n"; y=body
            if form in("fpar","fpar2"):
                if pn=="cc": continue
                par=", ".join(f"{ty} {v}" for v in ("strong","weak") if v in p); arg=", ".join(c for v,c in (("strong",SG),("weak",WK)) if v in p)
                d2=" ".join(["{} color;".format(ty)]+[ex])
                h=f"static inline {ty} gridColor(int at, {par})\n{{\n    {d2}\n    {x}\n    return color;\n}}\n"
                y=body.replace("gridColor(x)",f"gridColor(x, {arg})").replace("gridColor(y)",f"gridColor(y, {arg})")
                if form=="fpar2": y=y.replace("            int color = gridColor(x, "+arg+");\n","").replace("            int color = gridColor(y, "+arg+");\n","").replace("x, 0, x, 448, color",f"x, 0, x, 448, gridColor(x, {arg})").replace("0, y, 512, y, color",f"0, y, 512, y, gridColor(y, {arg})")
            V[f"{sn}/{pn}/{tn}/{ty}/{form}"]=h+y
print(len(V)); open(S+'r6','w').write(repr([(base,list(V.values()))])); open(S+'r6n','w').write(repr(list(V)))
