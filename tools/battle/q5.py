S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
g=eval(open(S+'q4').read()); base,v=g[0]; m=v[39]
C="        vecCopy(&pot->pos[cid], p);\n"; assert m.count(C)==1
K="        pot->known[cid] = 1;\n"
V={}
def add(n,x,h=""): V[n]=h+x
R=lambda s: m.replace(C,s)
exprs={"a":"&pot->pos[cid]","b":"pot->pos + cid","c":"&cid[pot->pos]","d":"cid + pot->pos","e":"&(*pot).pos[cid]","f":"&pot->pos[cid].x","g":"(int)pot + cid * 16","h":"(char *)pot + (cid << 4)","i":"(void *)((int)pot->pos + cid * 16)","j":"(void *)((int)pot + cid * sizeof(Vec4))","k":"(float *)pot + cid * 4","l":"(cid * 16) + (char *)pot"}
hs={"void":"","vec":"static inline void vecCopy2(Vec4 *d, Vec4 *a)\n{\n    __builtin_memcpy(d, a, 16);\n}\n\n","asg":"static inline void vecCopy2(Vec4 *d, Vec4 *a)\n{\n    *d = *a;\n}\n\n","ret":"static inline Vec4 *vecCopy2(Vec4 *d, Vec4 *a)\n{\n    __builtin_memcpy(d, a, 16);\n    return d;\n}\n\n","rev":"static inline void vecCopy2(Vec4 *a, Vec4 *d)\n{\n    __builtin_memcpy(d, a, 16);\n}\n\n"}
for h,ht in hs.items():
  for k,e in exprs.items():
    if h=="rev": s=f"        vecCopy2(p, {e});\n"
    else: s=f"        {'vecCopy' if h=='void' else 'vecCopy2'}({e}, p);\n"
    add(h+k,R(s),ht)
for k,e in exprs.items(): add("mem"+k,R(f"        __builtin_memcpy({e}, p, 16);\n"))
add("set1",m.replace(C+K,"        setPos(pot, cid, p);\n"),"static inline void setPos(Potential *pot, int cid, Vec4 *pos)\n{\n    __builtin_memcpy(&pot->pos[cid], pos, 16);\n    pot->known[cid] = 1;\n}\n\n")
add("set2",m.replace(C+K,"        setPos(pot, cid, p);\n"),"static inline void setPos(Potential *pot, int cid, Vec4 *pos)\n{\n    pot->pos[cid] = *pos;\n    pot->known[cid] = 1;\n}\n\n")
add("asgn",R("        pot->pos[cid] = *p;\n"))
add("q",R("        q = &pot->pos[cid];\n        vecCopy(q, p);\n").replace("    Vec4 *p;\n","    Vec4 *p, *q;\n"))
for n,x in list(V.items()):
    if n in("voida","asgn","set1","set2","veca"): add(n+"/kfirst",x.replace("        if (pot->known[cid]) {\n            if (vecDist(&pot->pos[cid], &pos) > 0.01f)\n                pot->dir[cid] = 0;\n        }\n","        if (pot->known[cid] && vecDist(&pot->pos[cid], &pos) > 0.01f)\n            pot->dir[cid] = 0;\n"))
names=list(V); open(S+'q5','w').write(repr([(base,list(V.values()))])); open(S+'q5n','w').write(repr(names)); print(len(names))
