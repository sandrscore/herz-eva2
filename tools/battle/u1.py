import itertools
S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
t=open("/home/deck/eva2-decomp/src/prog/free/fm3dctrl.c",encoding='utf-8').read()
a=t.index("/* Slide a step along the nearest edge"); b=t.index("#else",a); base=t[a:b]
def h(name,o,op,form):
    L=[]
    if form=="ptr": L=[f"    out->{c} = a->{c} {op} b->{c};\n" for c in o]; return f"static inline void {name}(Vec4 *out, Vec4 *a, Vec4 *b)\n{{\n{''.join(L)}}}\n"
    if form=="tmp": return f"static inline void {name}(Vec4 *out, Vec4 *a, Vec4 *b)\n{{\n    Vec4 r;\n"+"".join(f"    r.{c} = a->{c} {op} b->{c};\n" for c in o)+"    *out = r;\n}\n"
    if form=="val": return f"static inline Vec4 {name}_(Vec4 *a, Vec4 *b)\n{{\n    Vec4 r;\n"+"".join(f"    r.{c} = a->{c} {op} b->{c};\n" for c in o)+f"    return r;\n}}\n#define {name}(o, a, b) (*(o) = {name}_(a, b))\n"
    if form=="bv": return f"static inline void {name}(Vec4 *out, Vec4 *a, Vec4 b)\n{{\n"+"".join(f"    out->{c} = a->{c} {op} b.{c};\n" for c in o)+"}\n"
    if form=="args": return f"static inline void {name}_(Vec4 *out, float x, float y, float z, float w)\n{{\n"+"".join(f"    out->{c} = {c};\n" for c in o)+f"}}\n#define {name}(o, a, b) {name}_(o, (a)->x {op} (b)->x, (a)->y {op} (b)->y, (a)->z {op} (b)->z, (a)->w {op} (b)->w)\n"
    if form=="fl": return f"static inline void {name}(float *out, float *a, float *b)\n{{\n"+"".join(f"    out[{'xyzw'.index(c)}] = a[{'xyzw'.index(c)}] {op} b[{'xyzw'.index(c)}];\n" for c in o)+"}\n"
P=["".join(p) for p in itertools.permutations("xyzw")]
calls=["vec_sub(&along, goal, &from)","vec_sub(&edge, &to, &from)","vec_add(&point, &from, &side)","vec_sub(&delta, &point, start)"]
V={}
def mk(sel,o,form):
    H="";B=base
    for k in sel:
        n=f"vv{k}"; op="+" if "add" in calls[k] else "-"
        H+=h(n,o,op,form)
        c=calls[k].replace(calls[k][:7],n)
        if form=="bv": c=c.replace(", &from)",", from)").replace(", &side)",", side)").replace(", start)",", *start)")
        if form=="fl": c=c.replace("(&","((float *)&").replace(", &",", (float *)&").replace(", goal",", (float *)goal").replace(", start",", (float *)start")
        B=B.replace(calls[k],c)
    return H+B
for r in (1,2,3,4):
  for sel in itertools.combinations(range(4),r):
    for o in P:
      for f in ("ptr","tmp","val","bv","args","fl"):
        V[f"{sel}/{o}/{f}"]=mk(sel,o,f)
print(len(V)); open(S+'u1','w').write(repr([(base,list(V.values()))])); open(S+'u1n','w').write(repr(list(V)))
