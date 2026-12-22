import itertools
S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
exec(open('/tmp/claude-1000/s/614999242243/scratchpad/q6.py').read().split("copies={")[0].replace("t.index(\"static inline char *format_copy(char *buf, const char *text)\")","t.index(\"static inline char *format_copy(char *buf, const char *text)\")"))
body=base[len(old):]
i=body.index("                    if (func_00159650(mem->kind) > 0) {"); j=body.index("                    func_0014C6B0(win, f, mem->type")
C="func_001BE248"
cores={"N":C+"(f = buf = format, %s);","aBE":"buf = format; f = buf; "+C+"(f, %s);","aBD":"buf = format; f = buf; "+C+"(buf, %s);","aDB":"buf = format; "+C+"(buf, %s); f = buf;","JB":C+"(buf = format, %s); f = buf;","chain":"f = buf = format; "+C+"(f, %s);","chainb":"f = buf = format; "+C+"(buf, %s);","chain2":"buf = f = format; "+C+"(f, %s);","chain2b":"buf = f = format; "+C+"(buf, %s);","K":C+"(f = buf, %s);","BD":"f = buf; "+C+"(buf, %s);","DB":C+"(buf, %s); f = buf;","G":C+"(format, %s); f = buf;","Gc":C+"(format, %s); f = buf = format;","M2":C+"(buf = f = format, %s);"}
spots={"init":("    int *age;\n","    int *age;\n    char *buf = format;\n"),"choice":("        top = 0;\n        cid = choice;\n","        top = 0;\n        buf = format;\n        cid = choice;\n"),"page":("            func_0014C760(win);\n            name","            buf = format;\n            func_0014C760(win);\n            name"),"row":("                mem = list[top + i];\n","                buf = format;\n                mem = list[top + i];\n"),"text":("                    func_free_01F3AB68(mem->tag, title);\n","                    buf = format;\n                    func_free_01F3AB68(mem->tag, title);\n"),"sel":("                    if (func_00159650(mem->kind) > 0) {","                    buf = format;\n                    if (func_00159650(mem->kind) > 0) {")}
spots["after"]=("func_0015ABD0() - mem->time);\n","func_0015ABD0() - mem->time);\n                    buf = format;\n"); spots["next"]=("                } else {\n                    func_0014C6B0(win, \"\\n\");\n                }\n","                } else {\n                    func_0014C6B0(win, \"\\n\");\n                }\n                buf = format;\n")
other={"-":None,"title":("title"),}
V={}
for (cn,c),n in itertools.product(cores.items(),range(1,4)):
  for sp in itertools.combinations(spots,n):
    if not ({'after','next'}&set(sp)): continue
    if not sp and not("= format" in c and "buf" in c): continue
    for fd in ("in",):
      for ti in (0,):
        if fd=="func" and ti: continue
        s=f"                    if (func_00159650(mem->kind) > 0) {{\n                        {c%T[0]}\n                    }} else if (func_00159650(mem->kind) < 0) {{\n                        {c%T[1]}\n                    }} else {{\n                        {c%T[2]}\n                    }}\n"
        x=body[:i]+s+body[j:]
        for k in sp:
            o,r=spots[k]; assert x.count(o)==1,k; x=x.replace(o,r)
        if "init" not in sp: x=x.replace("    int *age;\n","    int *age;\n    char *buf;\n")
        if fd=="func": x=x.replace("                    char *f;\n","").replace("    int *age;\n","    int *age;\n    char *f;\n")
        if ti==1: x=x.replace("func_free_01F3AB68(mem->tag, title);\n                    if (func_001BE7EC(title))\n                        title[16] = 0;","buf = title;\n                    func_free_01F3AB68(mem->tag, buf);\n                    if (func_001BE7EC(buf))\n                        buf[16] = 0;").replace("func_001BE248(title, \"IM","func_001BE248(buf, \"IM")
        if ti==2: x=x.replace("                    func_free_01F3AB68(mem->tag, title);","                    buf = title;\n                    func_free_01F3AB68(mem->tag, buf);")
        V[f"{cn}/{'+'.join(sp)}/{fd}/{ti}"]=x
print(len(V)); open(S+'q19','w').write(repr([(base,list(V.values()))])); open(S+'q19n','w').write(repr(list(V)))
