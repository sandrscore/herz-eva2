import itertools
S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
t=open("/home/deck/eva2-decomp/src/prog/free/fm3dctrl.c",encoding='utf-8').read()
a=t.index("/* Slide a step along the nearest edge"); b=t.index("#else",a); base=t[a:b]
P=["".join(p) for p in itertools.permutations("xyzw")]
calls=["vec_sub(&along, goal, &from)","vec_sub(&edge, &to, &from)","vec_add(&point, &from, &side)","vec_sub(&delta, &point, start)"]
def h(n,o,op,form,so="xyzw"):
    st="".join(f"    out->{c} = {c};\n" for c in so)
    sig=f"static inline void {n}(Vec4 *out, Vec4 *a, Vec4 *b)\n{{\n"
    if form=="diff": return sig+"".join(f"    float {c} = a->{c} {op} b->{c};\n" for c in o)+st+"}\n"
    if form=="loadA": return sig+"".join(f"    float {c} = a->{c};\n" for c in o)+"".join(f"    out->{c} = {c} {op} b->{c};\n" for c in so)+"}\n"
    if form=="loadB": return sig+"".join(f"    float {c} = b->{c};\n" for c in o)+"".join(f"    out->{c} = a->{c} {op} {c};\n" for c in so)+"}\n"
    if form=="loadAB": return sig+"".join(f"    float a{c} = a->{c};\n" for c in o)+"".join(f"    float b{c} = b->{c};\n" for c in o)+"".join(f"    out->{c} = a{c} {op} b{c};\n" for c in so)+"}\n"
    if form=="cp": return sig+"    Vec4 t = *a;\n"+"".join(f"    out->{c} = t.{c} {op} b->{c};\n" for c in o)+"}\n"
    if form=="inout": return sig+"    *out = *a;\n"+"".join(f"    out->{c} {op}= b->{c};\n" for c in o)+"}\n"
    if form=="set": return f"static inline void {n}s(Vec4 *out, float x, float y, float z, float w)\n{{\n{st}}}\n"+sig+f"    {n}s(out, a->x {op} b->x, a->y {op} b->y, a->z {op} b->z, a->w {op} b->w);\n}}\n"
    if form=="neg": return sig+"".join(f"    float {c} = -b->{c};\n" for c in o)+"".join(f"    out->{c} = a->{c} {'+' if op=='-' else '-'} {c};\n" for c in so)+"}\n"
    if form=="partial": return sig+f"    float {o[0]} = a->{o[0]} {op} b->{o[0]};\n"+"".join(f"    out->{c} = {c if c==o[0] else f'a->{c} {op} b->{c}'};\n" for c in so)+"}\n"
    if form=="partload": return sig+f"    float {o[0]} = a->{o[0]};\n"+"".join(f"    out->{c} = {c if c==o[0] else f'a->{c}'} {op} b->{c};\n" for c in so)+"}\n"
    if form=="part2": return sig+f"    float {o[0]} = a->{o[0]} {op} b->{o[0]}, {o[1]} = a->{o[1]} {op} b->{o[1]};\n"+"".join(f"    out->{c} = {c if c in o[:2] else f'a->{c} {op} b->{c}'};\n" for c in so)+"}\n"
V={}
for r in (1,2,3,4):
  for sel in itertools.combinations(range(4),r):
    if 0 not in sel: continue
    for o in P:
      for f in ("diff","loadA","loadB","loadAB","cp","inout","set","neg","partial","partload","part2"):
        H="";B=base
        for k in sel:
          n=f"vv{k}"; H+=h(n,o,"+" if "add" in calls[k] else "-",f); B=B.replace(calls[k],calls[k].replace(calls[k][:7],n))
        V[f"{sel}/{o}/{f}"]=H+B
print(len(V)); open(S+'u2','w').write(repr([(base,list(V.values()))])); open(S+'u2n','w').write(repr(list(V)))
