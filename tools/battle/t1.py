import itertools
S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
t=open("/home/deck/eva2-decomp/src/prog/free/fvchrlgt.c",encoding='utf-8').read()
a=t.index("static inline void move_point_light"); b=t.index("#else",a); base=t[a:b]
h0=base[:base.index("void func_free_01F64CD8")]; body=base[len(h0):]
i=body.index("        do {\n        position"); j=body.index("    }\n    for (i = 0; i < env->model_count")
TD="typedef Vec4 Vec4u __attribute__((aligned(4)));\ntypedef struct { float v[4]; } F4;\ntypedef struct { Vec4u v; } W4;\ntypedef struct { float x, y, z, w; } P4;\n"
types=["Vec4","Vec4u","GimmickPos","WorldPos","F4","W4","P4"]
V={}
for loc,gt,st,dt in itertools.product(types,types,types,types):
    if dt!=st and dt!="same": 
        if (st,dt) not in (("Vec4","Vec4u"),("Vec4u","Vec4"),("Vec4","GimmickPos"),("GimmickPos","Vec4")): continue
    for how in ("inl","mac","val"):
      for wr in (0,1):
        G=f"position = *({loc} *)object->pos;" if gt==loc else f"*({gt} *)&position = *({gt} *)object->pos;"
        if how=="inl": h=f"static inline void move(HHObject *node, {st} *pos)\n{{\n    node->flags |= 0x440000;\n    *({st} *)node->pos = *pos;\n}}\n"; m=f"move((HHObject *)env->point_lights[index], ({st} *)&position);"
        elif how=="val": 
            if st!=loc or dt!=st: continue
            h=f"static inline void move(HHObject *node, {st} pos)\n{{\n    node->flags |= 0x440000;\n    *({st} *)node->pos = pos;\n}}\n"; m=f"move((HHObject *)env->point_lights[index], position);"
        else: h=""; m=f"node = (HHObject *)env->point_lights[index]; node->flags |= 0x440000; *({st} *)node->pos = *({st} *)&position;"
        if dt!=st:
            if how=="val": continue
            m=m; h=h.replace(f"*({st} *)node->pos = *pos",f"*({dt} *)node->pos = *({dt} *)pos"); m=m.replace(f"*({st} *)node->pos = *({st} *)",f"*({dt} *)node->pos = *({dt} *)") 
        s=G+" "+m
        if wr: s="do { "+s+" } while (0);"
        V[f"{loc}/{gt}/{st}/{dt}/{how}/{wr}"]=TD+h+(body[:i]+"        "+s+"\n"+body[j:]).replace("    Vec4 position;\n",f"    {loc} position;\n")
print(len(V)); open(S+'t1','w').write(repr([(base,list(V.values()))])); open(S+'t1n','w').write(repr(list(V)))
