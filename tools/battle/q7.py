S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
exec(open('/tmp/claude-1000/s/614999242243/scratchpad/q6.py').read().split("copies={")[0])
body=base[len(old):]
i=body.index("                    if (func_00159650(mem->kind) > 0) {"); j=body.index("                    func_0014C6B0(win, f, mem->type")
hs={"ret":"static inline char *format_copy(char *buf, const char *text)\n{\n    func_001BE248(buf, text);\n    return buf;\n}\n\n",
"to":"static inline char *format_copy(char *buf, const char *text)\n{\n    char *to = buf;\n    func_001BE248(to, text);\n    return to;\n}\n\n",
"to2":"static inline char *format_copy(char *buf, const char *text)\n{\n    char *to = buf;\n    func_001BE248(buf, text);\n    return to;\n}\n\n",
"cret":"static inline const char *format_copy(char *buf, const char *text)\n{\n    func_001BE248(buf, text);\n    return buf;\n}\n\n",
"arr":"static inline char *format_copy(char buf[256], const char *text)\n{\n    func_001BE248(buf, text);\n    return buf;\n}\n\n",
"rev":"static inline char *format_copy(const char *text, char *buf)\n{\n    func_001BE248(buf, text);\n    return buf;\n}\n\n"}
places={"func":("    int *age;\n","    int *age;\n    char *buf = format;\n"),
"outer":("        int count, win, i, top, choice;\n","        int count, win, i, top, choice;\n        char *buf = format;\n"),
"page":("            int first, second, buttons;\n","            int first, second, buttons;\n            char *buf = format;\n"),
"entry":("                Mem *mem;\n","                Mem *mem;\n                char *buf = format;\n"),
"inner":("                    char *f;\n","                    char *f;\n                    char *buf = format;\n"),
"late":("                    if (func_00159650(mem->kind) > 0) {","                    buf = format;\n                    if (func_00159650(mem->kind) > 0) {"),
"branch":None,"array":None}
V={}
for hn,h in hs.items():
  for pn,p in places.items():
    for style in ("if","cond"):
      c=lambda x,b: f"format_copy({x}, {b})" if hn=="rev" else f"format_copy({b}, {x})"
      b="format" if pn=="array" else "buf"
      if pn=="branch":
        if style=="cond": continue
        s="".join(f"                    {k} {{\n                        char *buf = format;\n                        f = {c(x,b)};\n                    }}" for k,x in zip(("if (func_00159650(mem->kind) > 0)"," else if (func_00159650(mem->kind) < 0)"," else"),T)).replace("}                     ","} ")+"\n"
      elif style=="if": s=f"                    if (func_00159650(mem->kind) > 0) {{\n                        f = {c(T[0],b)};\n                    }} else if (func_00159650(mem->kind) < 0) {{\n                        f = {c(T[1],b)};\n                    }} else {{\n                        f = {c(T[2],b)};\n                    }}\n"
      else: s=f"                    f = func_00159650(mem->kind) > 0 ? {c(T[0],b)} : func_00159650(mem->kind) < 0 ? {c(T[1],b)} : {c(T[2],b)};\n                    if (func_00159650(mem->kind) > 0) {{".split("\n")[0]+"\n"
      x=body[:i]+s+body[j:]
      if p:
        if pn=="late":
          x=x.replace("                    char *f;\n","                    char *f, *buf;\n"); k=x.index(s); x=x[:k]+"                    buf = format;\n"+x[k:]
        else:
          assert x.count(p[0])==1,pn; x=x.replace(p[0],p[1])
      V[f"{hn}/{pn}/{style}"]=h+x
open(S+'q7','w').write(repr([(base,list(V.values()))])); open(S+'q7n','w').write(repr(list(V))); print(len(V))
