import itertools
S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
t=open("/home/deck/eva2-decomp/src/prog/free/fvchrlgt.c",encoding='utf-8').read()
a=t.index("static inline void move_point_light"); b=t.index("#else",a); base=t[a:b]
h0=base[:base.index("void func_free_01F64CD8")]; body=base[len(h0):]
i=body.index("        do {\n        position"); j=body.index("    }\n    for (i = 0; i < env->model_count")
flags={"or":"    node->flags |= 0x440000;\n","or2":"    node->flags = node->flags | 0x440000;\n","or3":"    node->flags = 0x440000 | node->flags;\n","u":"    unsigned int flags = 0x440000;\n    node->flags |= flags;\n","i":"    int flags = 0x440000;\n    node->flags |= flags;\n","get":"    int flags = node->flags;\n    node->flags = flags | 0x440000;\n","get2":"    int flags = node->flags;\n    flags |= 0x440000;\n    node->flags = flags;\n","inl":"    flag_set(node, 0x440000);\n","two":"    node->flags |= 0x40000 | 0x400000;\n","ptr":"    int *flags = &node->flags;\n    *flags |= 0x440000;\n","ul":"    *(unsigned int *)&node->flags |= 0x440000;\n","param":"    node->flags |= flags;\n"}
copies={"mc":"    __builtin_memcpy(node->pos, pos, 16);\n","mc2":"    __builtin_memcpy(&node->pos, pos, sizeof(GimmickPos));\n","as":"    *(GimmickPos *)node->pos = *pos;\n","inl":"    pos_copy(node->pos, pos);\n"}
gets={"as":"position = *(Vec4 *)object->pos;","mc":"__builtin_memcpy(&position, object->pos, 16);","inl":"pos_get(object, &position);","inl2":"pos_get2(object, &position);","val":"position = pos_val(object);"}
nodes={"var":"node = (HHObject *)env->point_lights[index]; move(node, @);","dir":"move((HHObject *)env->point_lights[index], @);","first":None}
H="static inline void flag_set(HHObject *o, int f)\n{\n    o->flags |= f;\n}\nstatic inline void pos_copy(void *d, void *s)\n{\n    __builtin_memcpy(d, s, 16);\n}\nstatic inline void pos_get(HHObject *o, Vec4 *p)\n{\n    *p = *(Vec4 *)o->pos;\n}\nstatic inline void pos_get2(HHObject *o, void *p)\n{\n    __builtin_memcpy(p, o->pos, 16);\n}\nstatic inline Vec4 pos_val(HHObject *o)\n{\n    return *(Vec4 *)o->pos;\n}\n"
V={}
for (fn,f),(cn,c),(gn,g),nn,wr,ordr in itertools.product(flags.items(),copies.items(),gets.items(),nodes,("","all","get","move","body"),(0,1)):
    if ordr and fn in("u","i","get","get2","ptr"): 
        continue
    par="HHObject *node, GimmickPos *pos"+(", int flags" if fn=="param" else "")
    mb=(c+f) if ordr else (f+c)
    if wr=="body": mb="    do {\n"+mb+"    } while (0);\n"
    h=H+f"static inline void move({par})\n{{\n{mb}}}\n\n"
    A="(GimmickPos *)&position"+(", 0x440000" if fn=="param" else "")
    mv={"var":nodes["var"],"dir":nodes["dir"],"first":"move(node, @);"}[nn].replace("@",A)
    if nn=="first": g2="node = (HHObject *)env->point_lights[index]; "+g
    else: g2=g
    if wr=="get": g2="do { "+g2+" } while (0);"
    if wr=="move": mv="do { "+mv+" } while (0);"
    s=g2+" "+mv
    if wr=="all": s="do { "+s+" } while (0);"
    V[f"{fn}/{cn}/{gn}/{nn}/{wr}/{ordr}"]=h+body[:i]+"        "+s+"\n"+body[j:]
print(len(V)); open(S+'r1','w').write(repr([(base,list(V.values()))])); open(S+'r1n','w').write(repr(list(V)))
