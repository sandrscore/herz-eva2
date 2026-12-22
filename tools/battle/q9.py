S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
exec(open('/tmp/claude-1000/s/614999242243/scratchpad/q6.py').read().split("copies={")[0])
body=base[len(old):]
i=body.index("                    if (func_00159650(mem->kind) > 0) {"); j=body.index("                    func_0014C6B0(win, f, mem->type")
V={}
P="func_001BE248(%s, %s);"
def sel(st,k,b):
    K=f"func_00159650({k})"
    if st=="after": return f"    if ({K} > 0)\n        func_001BE248({b}, {T[0]});\n    else if ({K} < 0)\n        func_001BE248({b}, {T[1]});\n    else\n        func_001BE248({b}, {T[2]});\n    return {b};\n"
    if st=="rets": return f"    if ({K} > 0) {{\n        func_001BE248({b}, {T[0]});\n        return {b};\n    }}\n    if ({K} < 0) {{\n        func_001BE248({b}, {T[1]});\n        return {b};\n    }}\n    func_001BE248({b}, {T[2]});\n    return {b};\n"
    if st=="retse": return f"    if ({K} > 0) {{\n        func_001BE248({b}, {T[0]});\n        return {b};\n    }} else if ({K} < 0) {{\n        func_001BE248({b}, {T[1]});\n        return {b};\n    }} else {{\n        func_001BE248({b}, {T[2]});\n        return {b};\n    }}\n"
    if st=="var": return "    char *f;\n"+f"    if ({K} > 0) {{\n        f = {b};\n        func_001BE248(f, {T[0]});\n    }} else if ({K} < 0) {{\n        f = {b};\n        func_001BE248(f, {T[1]});\n    }} else {{\n        f = {b};\n        func_001BE248(f, {T[2]});\n    }}\n    return f;\n"
    if st=="var2": return "    char *f;\n"+f"    if ({K} > 0) {{\n        func_001BE248({b}, {T[0]});\n        f = {b};\n    }} else if ({K} < 0) {{\n        func_001BE248({b}, {T[1]});\n        f = {b};\n    }} else {{\n        func_001BE248({b}, {T[2]});\n        f = {b};\n    }}\n    return f;\n"
    if st.startswith("n"):
        c=[f"copyText({b}, {x})" for x in T]
        return {"nrets":f"    if ({K} > 0)\n        return {c[0]};\n    if ({K} < 0)\n        return {c[1]};\n    return {c[2]};\n","nretse":f"    if ({K} > 0)\n        return {c[0]};\n    else if ({K} < 0)\n        return {c[1]};\n    else\n        return {c[2]};\n","ncond":f"    return {K} > 0 ? {c[0]} : {K} < 0 ? {c[1]} : {c[2]};\n","nvar":f"    char *f;\n    if ({K} > 0)\n        f = {c[0]};\n    else if ({K} < 0)\n        f = {c[1]};\n    else\n        f = {c[2]};\n    return f;\n"}[st]
cps={"":"","ret":"static inline char *copyText(char *to, const char *text)\n{\n    func_001BE248(to, text);\n    return to;\n}\n\n","loc":"static inline char *copyText(char *buf, const char *text)\n{\n    char *to = buf;\n    func_001BE248(to, text);\n    return to;\n}\n\n"}
for st in ("after","rets","retse","var","var2","nrets","nretse","ncond","nvar"):
  for cp in (("ret","loc") if st[0]=="n" else ("",)):
    for par,arg,k in (("Mem *mem","mem","mem->kind"),("int kind","mem->kind","kind")):
      for call in ("f","direct"):
        # buffer inside the helper
        h=cps[cp]+f"static inline char *kind_format({par})\n{{\n    char buf[256];\n"+sel(st,k,"buf")+"}\n\n"
        x=body.replace("title[48], format[256]","title[48]")
        ii=x.index("                    if (func_00159650(mem->kind) > 0) {"); jj=x.index("                    func_0014C6B0(win, f, mem->type")
        if call=="f": y=x[:ii]+f"                    f = kind_format({arg});\n"+x[jj:]
        else: y=(x[:ii]+x[jj:]).replace("func_0014C6B0(win, f, mem->type",f"func_0014C6B0(win, kind_format({arg}), mem->type").replace("                    char *f;\n","")
        V[f"local/{st}/{cp}/{arg}/{call}"]=h+y
        # whole print in the helper, with the buffer inside
        ps=sel(st,k,"buf").replace("return f;","").replace("    return buf;\n","    f = buf;\n")
# the whole entry line printed by a helper
def line(sel_code,buf,extra=""): 
    return "static inline void print_entry(int win, Mem *mem)\n{\n    char title[48], format[256];\n    char *f;\n    func_free_01F3AB68(mem->tag, title);\n    if (func_001BE7EC(title))\n        title[16] = 0;\n    else\n        func_001BE248(title, \"IM-%d\", mem->tag);\n"+sel_code+"    func_0014C6B0(win, f, mem->type, title, mem->sub, mem->kind, mem->power, func_0015ABD0() - mem->time);\n}\n\n"
a0=body.index("                    char *f;\n"); a1=body.index("                } else {\n                    func_0014C6B0(win, \"\\n\");")
K="func_00159650(mem->kind)"
def three(fmt): return f"    if ({K} > 0) {{\n        {fmt%T[0]}\n    }} else if ({K} < 0) {{\n        {fmt%T[1]}\n    }} else {{\n        {fmt%T[2]}\n    }}\n"
forms={"FE":"f = format; func_001BE248(f, %s);","GF":"func_001BE248(format, %s); f = format;","L":"func_001BE248(f = format, %s);","fc":"f = copyText(format, %s);","comma":"f = (func_001BE248(format, %s), format);","se":"f = ({ char *s = format; func_001BE248(s, %s); s; });"}
for fn,fm in forms.items():
  for cp in (("ret","loc") if fn=="fc" else ("",)):
    y=body.replace("    char title[48], format[256];\n","")
    b0=y.index("                    char *f;\n"); b1=y.index("                } else {\n                    func_0014C6B0(win, \"\\n\");")
    V[f"line/{fn}/{cp}"]=cps[cp]+line(three(fm),0)+y[:b0]+"                    print_entry(win, mem);\n"+y[b1:]
    # format declared in the innermost block
    y=body.replace("title[48], format[256]","title[48]").replace("                    char *f;\n","                    char *f, format[256];\n")
    b0=y.index("                    if (func_00159650(mem->kind) > 0) {"); b1=y.index("                    func_0014C6B0(win, f, mem->type")
    V[f"inner/{fn}/{cp}"]=cps[cp]+y[:b0]+three(fm)+y[b1:]
    V[f"stmt/{fn}/{cp}"]=cps[cp]+body[:i]+three(fm)+body[j:]
SE="({ char *s = format; func_001BE248(s, %s); s; })"
for nm,e in {"se":SE,"comma":"(func_001BE248(format, %s), format)","fas":"(func_001BE248(f = format, %s), f)"}.items():
    c=f"{K} > 0 ? {e%T[0]} : {K} < 0 ? {e%T[1]} : {e%T[2]}"
    V["cond/"+nm]=body[:i]+"                    f = "+c+";\n"+body[j:]
    if nm!="fas": V["condarg/"+nm]=(body[:i]+body[j:]).replace("func_0014C6B0(win, f, mem->type","func_0014C6B0(win, "+c+", mem->type").replace("                    char *f;\n","")
print(len(V)); open(S+'q9','w').write(repr([(base,list(V.values()))])); open(S+'q9n','w').write(repr(list(V)))
