import itertools
S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
t=open("/home/deck/eva2-decomp/src/prog/free/fmpotent.c",encoding='utf-8').read()
a=t.index("int func_free_01F42178(int cid, PotentialMove"); b=t.index("#else",a); base=t[a:b]
C="        vecCopy(&pot->pos[cid], &pos);\n"; D="vecDist(&pot->pos[cid], &pos)"; G="fmCharaPosGet(other, &pos);"
K="        pot->known[cid] = 1;\n"
gh=["","static inline Vec4 *charaPos(int cid, Vec4 *pos)\n{\n    fmCharaPosGet(cid, pos);\n    return pos;\n}\n\n"]
dsts=["&pot->pos[cid]","pot->pos + cid","(Vec4 *)pot + cid","&((Vec4 *)pot)[cid]","(char *)pot + cid * 16"]
asg=["vecCopy(%s, %s)","vecCopyM(%s, %s)","vecCopyV(%s, %s)","__builtin_memcpy(%s, %s, 16)"]
hm=["","#define vecCopyM(d, a) (*(Vec4 *)(d) = *(Vec4 *)(a))\n\n","static inline void vecCopyV(Vec4 *d, Vec4 *a)\n{\n    *d = *a;\n}\n\n",""]
v=[]
for g in range(4):
  for d in range(2):
    for c in range(2):
      for ds in dsts:
        for ai,as_ in enumerate(asg):
          x=base
          if g==1: x=x.replace(G,"p = &pos;\n        fmCharaPosGet(other, p);")
          if g==2: x=x.replace(G,"p = charaPos(other, &pos);")
          if g==3: x=x.replace(G,"fmCharaPosGet(other, &pos);\n        p = &pos;")
          if g==0 and (d or c): continue
          if g: x=x.replace("    PathEnv *env;\n","    PathEnv *env;\n    Vec4 *p;\n",1)
          x=x.replace(D,"vecDist(&pot->pos[cid], %s)"%("p" if d else "&pos"))
          x=x.replace(C,"        "+as_%(ds,"p" if c else "&pos")+";\n")
          v.append((gh[1] if g==2 else "")+hm[ai]+x)
v=[x for x in v if x!=base]
open(S+'q4','w').write(repr([(base,v)])); print(len(v))
