S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
exec(open('/tmp/claude-1000/s/614999242243/scratchpad/q6.py').read().split("copies={")[0])
body=base[len(old):]
K="func_00159650(mem->kind)"
i=body.index("                    if (func_00159650(mem->kind) > 0) {"); j=body.index("                    func_0014C6B0(win, f, mem->type")
def three(fm): return f"                    if ({K} > 0) {{\n                        {fm%T[0]}\n                    }} else if ({K} < 0) {{\n                        {fm%T[1]}\n                    }} else {{\n                        {fm%T[2]}\n                    }}\n"
forms={"FE":"f = @; func_001BE248(f, %s);","L":"func_001BE248(f = @, %s);","GF":"func_001BE248(@, %s); f = @;","FG":"f = @; func_001BE248(@, %s);","fc":"f = copyText(@, %s);"}
cp="static inline char *copyText(char *to, const char *text)\n{\n    func_001BE248(to, text);\n    return to;\n}\n\n"
adr={"add":"format + n","idx":"&format[n]","2d":"format[n]","2dp":"&format[n][0]"}
decl={"func":("    int *age;\n","    int *age;\n    int n = 0;\n"),"outer":("        int count, win, i, top, choice;\n","        int count, win, i, top, choice;\n        int n = 0;\n"),
"page":("            int first, second, buttons;\n","            int first, second, buttons;\n            int n = 0;\n"),"entry":("                Mem *mem;\n","                Mem *mem;\n                int n = 0;\n"),
"late":None,"inner":("                    char *f;\n","                    char *f;\n                    int n = 0;\n"),"branch":None}
V={}
for fn,fm in forms.items():
  for an,ad in adr.items():
    for dn,d in decl.items():
      for ty in (("int","char","short","unsigned","long") if an!="2d" else ("int",)):
        f2=fm.replace("@",ad)
        if dn=="branch": f2="int n = 0; "+f2
        x=body[:i]+("                    n = 0;\n" if dn=="late" else "")+three(f2)+body[j:]
        if dn=="late": x=x.replace("                    char *f;\n","                    char *f;\n                    int n;\n")
        if d: assert x.count(d[0])==1,dn; x=x.replace(*d)
        if an.startswith("2d"): x=x.replace("format[256]","format[4][64]")
        x=x.replace("int n",ty+" n")
        V[f"{fn}/{an}/{dn}/{ty}"]=(cp if fn=="fc" else "")+x
print(len(V)); open(S+'q10','w').write(repr([(base,list(V.values()))])); open(S+'q10n','w').write(repr(list(V)))
