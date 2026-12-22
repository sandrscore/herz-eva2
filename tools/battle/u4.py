import itertools,random
random.seed(5)
S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
t=open("/home/deck/eva2-decomp/src/prog/free/fm3dctrl.c",encoding='utf-8').read()
a=t.index("/* Slide a step along the nearest edge"); b=t.index("#else",a); base=t[a:b]
i=base.index("            from.x = points->x"); j=base.index("            length = edge.x")
k=base.index("            float dot,")
V={}
R={"fx":"from.x = points->x / 100.0f;","fz":"from.z = points->z / 100.0f;","tx":"to.x = prev->x / 100.0f;","tz":"to.z = prev->z / 100.0f;"}
al="vec_sub(&along, goal, &from);"; ed="vec_sub(&edge, &to, &from);"; dt="dot = along.x * edge.x + along.z * edge.z;"
def ok(seq):
    p={s:n for n,s in enumerate(seq)}
    return p["P"]<p["Q"] and max(p["tx"],p["tz"])<p["P"] and max(p["fx"],p["fz"])<p["Q"] and max(p["fx"],p["fz"])<p["A"] and max(p["fx"],p["fz"],p["tx"],p["tz"])<p["E"]
txt=dict(R,A=al,E=ed,P="prev = points;",Q="points++;")
seqs=[s for s in itertools.permutations(["fx","fz","tx","tz","P","Q","A","E"]) if ok(s)]
print(len(seqs))
def emit(n,lines,decl="",pre=""): V[n]=pre+base[:i]+"".join("            "+l+"\n" for l in lines)+base[j:]
for s in seqs: emit("S/"+"".join(s),[txt[x] for x in s]+[dt])
# read the four coordinates first / helpers
H={
"set":("static inline void set_xz(Vec4 *v, float x, float z)\n{\n    v->x = x;\n    v->z = z;\n}\n",["set_xz(&from, points->x / 100.0f, points->z / 100.0f);","set_xz(&to, prev->x / 100.0f, prev->z / 100.0f);"]),
"pt":("static inline void set_pt(Vec4 *v, MapPoint *p)\n{\n    v->x = p->x / 100.0f;\n    v->z = p->z / 100.0f;\n}\n",["set_pt(&from, points);","set_pt(&to, prev);"]),
"ptz":("static inline void set_pt(Vec4 *v, MapPoint *p)\n{\n    v->z = p->z / 100.0f;\n    v->x = p->x / 100.0f;\n}\n",["set_pt(&from, points);","set_pt(&to, prev);"]),
"int":("static inline void set_i(Vec4 *v, int x, int z)\n{\n    v->x = x / 100.0f;\n    v->z = z / 100.0f;\n}\n",["set_i(&from, points->x, points->z);","set_i(&to, prev->x, prev->z);"]),
"mul":("static inline void set_f(Vec4 *v, float x, float z)\n{\n    v->x = x / 100.0f;\n    v->z = z / 100.0f;\n}\n",["set_f(&from, points->x, points->z);","set_f(&to, prev->x, prev->z);"]),
"ret":("static inline float unit(int v)\n{\n    return v / 100.0f;\n}\n",["from.x = unit(points->x);","from.z = unit(points->z);","to.x = unit(prev->x);","to.z = unit(prev->z);"]),
"retf":("static inline float unit(float v)\n{\n    return v / 100.0f;\n}\n",["from.x = unit(points->x);","from.z = unit(points->z);","to.x = unit(prev->x);","to.z = unit(prev->z);"]),
}
for n,(h,L) in H.items():
  for o in itertools.permutations(L):
    for q in (["P;Q","A","E"],["A","P;Q","E"],["A","E","P;Q"],["P","A","Q","E"],["P","A","E","Q"],["E","A","P;Q"],["P;Q","E","A"],["E","P;Q","A"]):
      emit(f"H/{n}/{L.index(o[0])}{L.index(o[1])}/{q}/{o[-1][:6]}",list(o)+[txt[y] for x in q for y in x.split(";")]+[dt],pre=h)
# index forms
for nm,sub in {"idx":[("points->","points[j]."),("prev->","points[prev]."),("prev = points++;","prev = j;")],}.items():
    B=base
    for x,y in sub: B=B.replace(x,y)
    V["I/"+nm]=B.replace("MapPoint *prev;","int prev;").replace("prev = points + area->sizes[i] - 1;","prev = area->sizes[i] - 1;")
print(len(V)); open(S+'u4','w').write(repr([(base,list(V.values()))])); open(S+'u4n','w').write(repr(list(V)))
