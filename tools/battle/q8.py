import itertools
S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
exec(open('/tmp/claude-1000/s/614999242243/scratchpad/q6.py').read().split("copies={")[0])
body=base[len(old):]
i=body.index("                    if (func_00159650(mem->kind) > 0) {"); j=body.index("                    func_0014C6B0(win, f, mem->type")
ops={"A":"buf = format;","B":"f = buf;","C":"f = format;","H":"buf = f;","D":"func_001BE248(buf, %s);","E":"func_001BE248(f, %s);","G":"func_001BE248(format, %s);","J":"func_001BE248(buf = format, %s);","K":"func_001BE248(f = buf, %s);","L":"func_001BE248(f = format, %s);","M":"func_001BE248(buf = f, %s);","N":"func_001BE248(f = buf = format, %s);"}
def valid(q,pre):
    F=B=pre=="buf"; B=pre=="buf"; F=pre=="f"
    calls=0
    for o in q:
        if o in "BDK" and not B: return False
        if o in "HEM" and not F: return False
        if o in "DEGJKLMN": calls+=1
        if o in "AJHMN": B=True
        if o in "BCKLN": F=True
    return calls==1 and F
V={}
for pre in ("","buf","f"):
  for n in (1,2,3,4):
    for q in itertools.permutations("ABCHDEGJKLMN",n):
      if not valid(q,pre): continue
      if not any(o in "AHJMNBDK" for o in q) and pre!="f": continue
      for decl in ("block","branch","func"):
        if decl=="branch" and pre=="buf": continue
        uses=any(o in "ABHDJKMN" for o in q)
        if not uses and decl!="block": continue
        for wrap in (0,1):
          if wrap and n>3: continue
          def br(t):
            s=" ".join(ops[o]%t if "%s" in ops[o] else ops[o] for o in q)
            if decl=="branch": s="char *buf; "+s
            return "{ do { "+s+" } while (0); }" if wrap else "{ "+s+" }"
          x=body[:i]+({"":"","buf":"                    buf = format;\n","f":"                    f = format;\n"}[pre])+"                    if (func_00159650(mem->kind) > 0) %s\n                    else if (func_00159650(mem->kind) < 0) %s\n                    else %s\n"%tuple(br(t) for t in T)+body[j:]
          if decl=="block": x=x.replace("                    char *f;\n","                    char *f, *buf;\n")
          if decl=="func": x=x.replace("    int *age;\n","    int *age;\n    char *buf;\n")
          V[f"{pre}/{''.join(q)}/{decl}/{wrap}"]=x
print(len(V)); open(S+'q8','w').write(repr([(base,list(V.values()))])); open(S+'q8n','w').write(repr(list(V)))
