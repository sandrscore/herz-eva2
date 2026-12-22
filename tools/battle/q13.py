S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
exec(open('/tmp/claude-1000/s/614999242243/scratchpad/q6.py').read().split("copies={")[0])
body=base[len(old):]
K="func_00159650(mem->kind)"
i=body.index("                    if (func_00159650(mem->kind) > 0) {"); j=body.index("                    func_0014C6B0(win, f, mem->type")
def three(fm): return f"                    if ({K} > 0) {{\n                        {fm%T[0]}\n                    }} else if ({K} < 0) {{\n                        {fm%T[1]}\n                    }} else {{\n                        {fm%T[2]}\n                    }}\n"
C="func_001BE248"
V={}
ops={"a":"f = format;","b":"p = format;","c":"f = p;","d":"p = f;","1":f"p += {C}(p, %s);","2":f"p = f + {C}(f, %s);","3":f"p = format + {C}(format, %s);","4":f"n = {C}(p, %s);","5":f"n = {C}(f, %s);","6":f"p += {C}(f, %s);","7":f"n += {C}(format + n, %s);","8":f"n += {C}(f + n, %s);","9":f"n += {C}(p + n, %s);","z":"n = 0;","e":"p += n;","g":"p = f + n;","h":"p = format + n;","i":f"n = {C}(format, %s);","q":"*p = 0;","r":"f[n] = 0;","s":"format[n] = 0;"}
use={"f":"cd2568gr","p":"c1469eq"}
import itertools
def ok(q,pre):
    d=set(pre); calls=0
    for o in q:
        need={"c":"p","d":"f","1":"p","2":"f","4":"p","5":"f","6":"pf","7":"n","8":"fn","9":"pn","e":"pn","g":"fn","h":"n","q":"p","r":"fn","s":"n"}.get(o,"")
        if not set(need)<=d: return 0
        d|=set({"a":"f","b":"p","c":"f","d":"p","1":"p","2":"p","3":"p","4":"n","5":"n","6":"p","7":"n","8":"n","9":"n","z":"n","e":"p","g":"p","h":"p","i":"n"}.get(o,""))
        calls+=o in "12345678 9i"
    return calls==1 and "f" in d
for pre,ps in (("",""),("n","n = 0;"),("p","p = format;"),("f","f = format;"),("pf","f = p = format;"),("np","n = 0; p = format;")):
  for L in (1,2,3,4):
    for q in itertools.permutations(ops,L):
      if L==4 and not (set(q)&set("eghqrs")): continue
      if not ok(q,pre) or (pre and not any(o in "12456789cdegh" for o in q)): continue
      if "z" in q and pre and "n" in pre: continue
      for dl in ("block","branch"):
        s=" ".join(ops[o]%t if 0 else ops[o] for o in q)
        if dl=="branch":
          if pre: continue
          s="char *p; int n; "+s
        x=body[:i]+("                    "+ps+"\n" if ps else "")+three(s.replace("%s","\0").replace("%","%%").replace("\0","%s"))+body[j:]
        if dl=="block": x=x.replace("                    char *f;\n","                    char *f, *p;\n                    int n;\n")
        V[f"{pre}/{''.join(q)}/{dl}"]=x
for bn,b in {"p+=":"    char *p = buf;\n    p += func_001BE248(p, text);\n    return buf;\n","buf+=":"    char *f = buf;\n    buf += func_001BE248(buf, text);\n    return f;\n","n":"    int n = 0;\n    n += func_001BE248(buf + n, text);\n    return buf;\n","n2":"    char *f = buf;\n    int n = func_001BE248(f, text);\n    buf += n;\n    return f;\n","n3":"    int n = func_001BE248(buf, text);\n    buf[n] = 0;\n    return buf;\n"}.items():
  V["help/"+bn]="static inline char *copyText(char *buf, const char *text)\n{\n"+b+"}\n\n"+body[:i]+three("f = copyText(format, %s);")+body[j:]
print(len(V)); open(S+'q13','w').write(repr([(base,list(V.values()))])); open(S+'q13n','w').write(repr(list(V)))
