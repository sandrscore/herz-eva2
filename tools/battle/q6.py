S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
t=open("/home/deck/eva2-decomp/src/prog/free/dbgmenu.c",encoding='utf-8').read()
a=t.index("static inline char *format_copy(char *buf, const char *text)"); b=t.index("#else",a); base=t[a:b]
i=base.index("                    if (func_00159650(mem->kind) > 0) {"); j=base.index("                    func_0014C6B0(win, f, mem->type")
sel=base[i:j]
T=['"%%d:%%-16s(%%3d)[%%2p%%2d%%1p,%%5d]%%8d\\n"','"%%d:%%-16s(%%3d)[%%4p%%2d%%1p,%%5d]%%8d\\n"','"%%d:%%-16s(%%3d)[%%2d,%%5d]%%8d\\n"']
for x in T: assert x in sel
old=base[:base.index("void func_free_01F2B0E0")]
copies={"fc":"static inline char *%s(char *buf, const char *text)\n{\n    func_001BE248(buf, text);\n    return buf;\n}\n\n",
"fc2":"static inline char *%s(char *buf, const char *text)\n{\n    char *to = buf;\n    func_001BE248(to, text);\n    return to;\n}\n\n",
"fv":"static inline char *%s(char *buf, const char *text, ...)\n{\n    func_001BE248(buf, text);\n    return buf;\n}\n\n"}
def pick(style,arg,kind):
    k="func_00159650(%s)"%kind
    c=["format_copy(buf, %s)"%x for x in T]
    if style=="ret": return f"    if ({k} > 0)\n        return {c[0]};\n    if ({k} < 0)\n        return {c[1]};\n    return {c[2]};\n"
    if style=="else": return f"    if ({k} > 0)\n        return {c[0]};\n    else if ({k} < 0)\n        return {c[1]};\n    else\n        return {c[2]};\n"
    if style=="var": return f"    char *f;\n    if ({k} > 0)\n        f = {c[0]};\n    else if ({k} < 0)\n        f = {c[1]};\n    else\n        f = {c[2]};\n    return f;\n"
    if style=="plain": return "    if (%s > 0) {\n        func_001BE248(buf, %s);\n        return buf;\n    }\n    if (%s < 0) {\n        func_001BE248(buf, %s);\n        return buf;\n    }\n    func_001BE248(buf, %s);\n    return buf;\n"%(k,T[0],k,T[1],T[2])
    if style=="after": return "    if (%s > 0)\n        func_001BE248(buf, %s);\n    else if (%s < 0)\n        func_001BE248(buf, %s);\n    else\n        func_001BE248(buf, %s);\n    return buf;\n"%(k,T[0],k,T[1],T[2])
V={}
for cn,ch in copies.items():
  for st in ("ret","else","var","plain","after"):
    if cn!="fc" and st in("plain","after"): continue
    for pn,(par,arg,kind) in {"mem":("Mem *mem","mem","mem->kind"),"kind":("int kind","mem->kind","kind")}.items():
      for order in (0,1):
        P=f"char *buf, {par}" if not order else f"{par}, char *buf"; A=f"format, {arg}" if not order else f"{arg}, format"
        h=ch%"format_copy"+f"static inline char *kind_format({P})\n{{\n"+pick(st,arg,kind)+"}\n\n"
        body=base[len(old):]
        x=body.replace(sel,f"                    f = kind_format({A});\n")
        V[f"{cn}/{st}/{pn}/{order}/f"]=h+x
        y=body.replace(sel,"").replace("func_0014C6B0(win, f, mem->type",f"func_0014C6B0(win, kind_format({A}), mem->type").replace("                    char *f;\n","")
        V[f"{cn}/{st}/{pn}/{order}/direct"]=h+y
open(S+'q6','w').write(repr([(base,list(V.values()))])); open(S+'q6n','w').write(repr(list(V))); print(len(V))
