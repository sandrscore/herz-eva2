S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
import textwrap
def w(n,g): open(S+n,'w').write(repr(g))
g=eval(open(S+'f1').read()); b,v=g[0]
base=v[9]
i=base.index("    for (;;) {\n"); j=base.index("    hhTaskTrans();\n    func_0012A4B8(0, 0x20, old);",i)
H="""        sel = func_0015B4F8(D_free_01F7F7D0, 22, 0x4000, 0x4000, D_free_01F7F880);
        if (sel < 0)
            break;
        D_free_01F7F880 = sel;
        run = D_free_01F7F7D0[sel].run;
"""
W="    while ((sel = func_0015B4F8(D_free_01F7F7D0, 22, 0x4000, 0x4000, D_free_01F7F880)) >= 0) {\n        D_free_01F7F880 = sel;\n        run = D_free_01F7F7D0[sel].run;\n"
N="if (!run) {\n    if (func_free_01F20F40())\n        break;\n"
X="if (run == func_free_01F24180) {\n    old = 1;\n%s    break;\n}\n"
I=lambda s,n:textwrap.indent(s,' '*n)
bodies=[N+"} else {\n    run();\n"+I(X%"    sel = -1;\n",4)+"    sel = -1;\n}\n",
N+"} else {\n    run();\n    sel = -1;\n"+I(X%"",4)+"}\n",
N+"    continue;\n}\nrun();\nsel = -1;\n"+X%"",
N+"    continue;\n}\nrun();\n"+X%"    sel = -1;\n"+"sel = -1;\n",
"if (run) {\n    run();\n    sel = -1;\n"+I(X%"",4)+"    continue;\n}\nif (func_free_01F20F40())\n    break;\n",
"if (run) {\n    run();\n"+I(X%"    sel = -1;\n",4)+"    sel = -1;\n    continue;\n}\nif (func_free_01F20F40())\n    break;\n",
"if (run) {\n    run();\n    do { sel = -1; } while (0);\n"+I(X%"",4)+"    continue;\n}\nif (func_free_01F20F40())\n    break;\n",
"if (run) {\n    run();\n    if (run == func_free_01F24180)\n        old = 1;\n    sel = -1;\n    if (old == 1)\n        break;\n    continue;\n}\nif (func_free_01F20F40())\n    break;\n"]
vv=[]
for q in bodies:
    q=I(q,8)
    vv+=[base[:i]+"    for (;;) {\n"+H+q+"    }\n"+base[j:],base[:i]+W+q+"    }\n"+base[j:],base[:i]+"    do {\n"+H+q+"    } while (1);\n"+base[j:]]
w('f3',[(b,vv)])
g=eval(open(S+'f2').read())
fn="/* Two lines shoot across, then the band opens to height h. */\n"; L="func_free_01F047D8"
def mk(decl,ls): return "static inline void openBand(Letterbox *b, int h)\n{\n"+decl+''.join("    "+l.replace("L(",L+"(")+"\n" for l in ls)+"}\n\n"+fn
def body(bot,k):
    s=["b->band = func_free_01F04710(0x1FF, h);","b->top = L(0, top, 0x1FF, top);","b->bottom = L(0, %s, 0x1FF, %s);"%(bot,bot)]
    e=["b->top2 = L(0, top, 0x1FF, top);","b->bottom2 = L(0, %s, 0x1FF, %s);"%(bot,bot)]
    return {0:["top = 0x1C0 - h;",s[0],"top /= 2;",s[1],"h += 0x1C0;","h /= 2;",s[2],"top++;",e[0],"h--;",e[1]],
       1:["top = 0x1C0 - h;","bottom = 0x1C0 + h;",s[0],"top /= 2;",s[1],"bottom /= 2;",s[2],"top++;",e[0],"bottom--;",e[1]],
       2:[s[0],"top = (0x1C0 - h) / 2;",s[1],"h = (0x1C0 + h) / 2;",s[2],"top++;",e[0],"h--;",e[1]],
       3:["top = (0x1C0 - h) / 2;",s[0],s[1],"h = (h + 0x1C0) / 2;",s[2],"top++;",e[0],"h--;",e[1]],
       4:["top = 0x1C0;","top -= h;",s[0],"top /= 2;",s[1],"h += 0x1C0;","h /= 2;",s[2],"top++;",e[0],"h--;",e[1]],
       5:[s[0],"top = 0x1C0 - h;","top /= 2;",s[1],"h += 0x1C0;","h /= 2;",s[2],"top += 1;",e[0],"h -= 1;",e[1]],
       6:[s[0],"top = 0x1C0 - h;","top = top / 2;",s[1],"h = h + 0x1C0;","h = h / 2;",s[2],"top += 1;",e[0],"h -= 1;",e[1]]}[k]
ds=["    int top;\n","    int top, bottom;\n"]
g[0]=(fn,[mk(ds[k==1],body('bottom' if k==1 else 'h',k)) for k in range(7)])
w('f4',g)
