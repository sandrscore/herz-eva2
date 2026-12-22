import itertools
S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
exec(open('/tmp/claude-1000/s/614999242243/scratchpad/q6.py').read().split("copies={")[0])
body=base[len(old):]
K="func_00159650(mem->kind)"
i=body.index("                    if (func_00159650(mem->kind) > 0) {"); j=body.index("                    func_0014C6B0(win, f, mem->type")
def three(fm): return f"                    if ({K} > 0) {{\n                        {fm%T[0]}\n                    }} else if ({K} < 0) {{\n                        {fm%T[1]}\n                    }} else {{\n                        {fm%T[2]}\n                    }}\n"
C="func_001BE248"
TY=["char *","int","long","unsigned long","unsigned","short *","Vec4 *","const char *","unsigned char *"]
V={}
seqs=["bcF","bcP","bcG","bFc","bPc","bGc","Pbc","aF","aG","Ga"]
for tf in TY:
  for tp in TY:
    for q in seqs:
      if "b" not in q and tp!="char *": continue
      op={"a":f"f = ({tf})format;","b":f"p = ({tp})format;","c":f"f = ({tf})p;","F":C+"((char *)f, %s);","P":C+"((char *)p, %s);","G":C+"(format, %s);"}
      if q=="Pbc": q="Gbc"
      if q=="bFc": continue
      for dl in ("block","branch"):
        if dl=="branch" and "b" not in q: continue
        s=" ".join(op[o] for o in q)
        if dl=="branch": s=f"{tp} p; ".replace("* p","*p")+s
        x=(body[:i]+three(s)+body[j:]).replace("                    char *f;\n",f"                    {tf} f;\n"+(f"                    {tp} p;\n" if dl=="block" else "")).replace("win, f, mem","win, (char *)f, mem")
        V[f"{tf}/{tp}/{q}/{dl}"]=x
    # helpers with these types, argument and result
    for hb in ("ret","copy"):
      b=f"    {C}((char *)buf, text);\n    return ({tf})buf;\n" if hb=="ret" else f"    {tf} f = ({tf})buf;\n    {C}((char *)f, text);\n    return f;\n"
      h=f"static inline {tf} copyText({tp} buf, const char *text)\n{{\n{b}}}\n\n"
      V[f"help {hb}/{tf}/{tp}"]=h+body[:i]+three(f"f = (char *)copyText(({tp})format, %s);")+body[j:]
# union or struct holding the text
for d,e in (("struct { char s[256]; } format;","format.s"),("union { char s[256]; long align; } format;","format.s"),("struct { int n; char s[252]; } format;","format.s"),("char format[8][32];","format[0]"),("char format[256] __attribute__((aligned(16)));","format"),("long format[32];","(char *)format"),("int format[64];","(char *)format")):
  for fn,fm in {"FE":"f = @; "+C+"(f, %s);","L":C+"(f = @, %s);","GF":C+"(@, %s); f = @;","FG":"f = @; "+C+"(@, %s);"}.items():
    x=body[:i]+three(fm.replace("@",e))+body[j:]
    V[f"decl {d}/{fn}"]=x.replace("title[48], format[256];","title[48];\n    "+d)
print(len(V)); open(S+'q14','w').write(repr([(base,list(V.values()))])); open(S+'q14n','w').write(repr(list(V)))
