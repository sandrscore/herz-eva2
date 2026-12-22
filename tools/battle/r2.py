import itertools
S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
t=open("/home/deck/eva2-decomp/src/prog/free/fvchrlgt.c",encoding='utf-8').read()
a=t.index("static inline void move_point_light"); b=t.index("#else",a); base=t[a:b]
h0=base[:base.index("void func_free_01F64CD8")]; body=base[len(h0):]
i=body.index("        do {\n        position"); j=body.index("    }\n    for (i = 0; i < env->model_count")
L="env->point_lights[index]"
# setter bodies: o is the parameter
sets={
"plain":("HHObject *o","    o->flags |= 0x440000;\n    __builtin_memcpy(o->pos, pos, 16);\n"),
"local":("HHObject *o","    HHObject *n = o;\n    n->flags |= 0x440000;\n    __builtin_memcpy(n->pos, pos, 16);\n"),
"local2":("HHObject *o","    HHObject *n = o;\n    n->flags |= 0x440000;\n    __builtin_memcpy(o->pos, pos, 16);\n"),
"local3":("HHObject *o","    HHObject *n = o;\n    o->flags |= 0x440000;\n    __builtin_memcpy(n->pos, pos, 16);\n"),
"light":("HHLight *o","    ((HHObject *)o)->flags |= 0x440000;\n    __builtin_memcpy(((HHObject *)o)->pos, pos, 16);\n"),
"void":("void *o","    HHObject *n = o;\n    n->flags |= 0x440000;\n    __builtin_memcpy(n->pos, pos, 16);\n"),
"dst":("HHObject *o","    void *d = o->pos;\n    o->flags |= 0x440000;\n    __builtin_memcpy(d, pos, 16);\n"),
"dst2":("HHObject *o","    int *f = &o->flags;\n    *f |= 0x440000;\n    __builtin_memcpy(o->pos, pos, 16);\n"),
"src":("HHObject *o","    void *s = pos;\n    o->flags |= 0x440000;\n    __builtin_memcpy(o->pos, s, 16);\n"),
"mod":("HHObject *o","    o->flags |= 0x440000;\n    o = (HHObject *)((char *)o + 128);\n    __builtin_memcpy(o, pos, 16);\n"),
"ret":("HHObject *o","    o->flags |= 0x440000;\n    __builtin_memcpy(o->pos, pos, 16);\n    return o;\n"),
"ret0":("HHObject *o","    o->flags |= 0x440000;\n    __builtin_memcpy(o->pos, pos, 16);\n    return 0;\n"),
"retf":("HHObject *o","    __builtin_memcpy(o->pos, pos, 16);\n    return o->flags |= 0x440000;\n"),
"if":("HHObject *o","    if (o) {\n    o->flags |= 0x440000;\n    __builtin_memcpy(o->pos, pos, 16);\n    }\n"),
"nest":("HHObject *o","    dirty(o);\n    __builtin_memcpy(o->pos, pos, 16);\n"),
"nest2":("HHObject *o","    dirty(o);\n    copy4(o->pos, pos);\n"),
"nest3":("HHObject *o","    int f = 0x440000;\n    dirtyf(o, f);\n    copy4(o->pos, pos);\n"),
"for":("HHObject *o","    int k;\n    o->flags |= 0x440000;\n    for (k = 0; k < 1; k++)\n        __builtin_memcpy(o->pos, pos, 16);\n"),
}
src={"addr":"&position","var":"p","cast":"(void *)&position"}
nodes={"dir":"@M(L, S);","var":"node = (HHObject *)L; @M(node, S);","lv":"light = L; @M(light, S);","lvn":"light = L; node = (HHObject *)light; @M(node, S);","twice":"node = (HHObject *)L; node->flags |= 0; @M(node, S);","pp":"pl = &L; @M(*pl, S);","macro":"((HHObject *)L)->flags |= 0x440000; __builtin_memcpy(((HHObject *)L)->pos, S, 16);","macro2":"node = (HHObject *)L; node->flags |= 0x440000; __builtin_memcpy(((HHObject *)L)->pos, S, 16);","macro3":"node = (HHObject *)L; ((HHObject *)L)->flags |= 0x440000; __builtin_memcpy(node->pos, S, 16);"}
gets={"as":"position = *(Vec4 *)object->pos;","mc8":"__builtin_memcpy(&position, object->pos, 16);","ptr":"q = (Vec4 *)object->pos; position = *q;","inl":"get4(object, &position);","inlv":"get4v(object, &position);"}
H="static inline void dirty(HHObject *o)\n{\n    o->flags |= 0x440000;\n}\nstatic inline void dirtyf(HHObject *o, int f)\n{\n    o->flags |= f;\n}\nstatic inline void copy4(void *d, void *s)\n{\n    __builtin_memcpy(d, s, 16);\n}\nstatic inline void get4(HHObject *o, Vec4 *p)\n{\n    *p = *(Vec4 *)o->pos;\n}\nstatic inline void get4v(void *v, Vec4 *p)\n{\n    HHObject *o = v;\n    *p = *(Vec4 *)o->pos;\n}\n"
V={}
for (sn,(par,sb)),(sr,s),(nn,n),(gn,g),pt,wr,late in itertools.product(sets.items(),src.items(),nodes.items(),gets.items(),("GimmickPos *","void *"),("","all","move"),(0,1)):
    if nn.startswith("macro") and sn!="plain": continue
    if late and nn in("dir","macro"): continue
    rt="HHObject *" if sn=="ret" else "int " if sn in("ret0","retf") else "void "
    h=H+f"static inline {rt}move({par}, {pt}pos)\n{{\n{sb}}}\n\n"
    cast="" if par[0]=="v" else "(HHLight *)" if "Light" in par else "(HHObject *)"
    m=n.replace("@M(","move("+cast).replace(", S)",", "+s+")").replace(", S,",", "+s+",").replace("L",L)
    m=m.replace("(HHenv->point_lights[index]ight","(HHLight")
    pre="p = (void *)&position; " if sr=="var" else ""
    if late:   # the light is read before the position
        k=m.index(";")+1; q=m[:k]+" "+g+" "+pre+m[k:]
    else: q=g+" "+pre+(("do { "+m+" } while (0);") if wr=="move" else m)
    if wr=="move" and late: continue
    if wr=="all": q="do { "+q+" } while (0);"
    x=(body[:i]+"        "+q+"\n"+body[j:]).replace("        HHObject *node;\n","        HHObject *node;\n        HHLight *light, **pl;\n        void *p;\n        Vec4 *q;\n")
    V[f"{sn}/{sr}/{nn}/{gn}/{pt}/{wr}/{late}"]=h+x
print(len(V)); open(S+'r2','w').write(repr([(base,list(V.values()))])); open(S+'r2n','w').write(repr(list(V)))
