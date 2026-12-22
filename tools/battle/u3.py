import itertools
S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
t=open("/home/deck/eva2-decomp/src/prog/free/fm3dctrl.c",encoding='utf-8').read()
a=t.index("/* Slide a step along the nearest edge"); b=t.index("#else",a); base=t[a:b]
calls=["vec_sub(&along, goal, &from)","vec_sub(&edge, &to, &from)","vec_add(&point, &from, &side)","vec_sub(&delta, &point, start)"]
sig="static inline void vv(Vec4 *out, Vec4 *a, Vec4 *b)\n{\n"
V={}
def add(n,body,sel=(0,),sg=sig):
    B=base
    for k in sel:
        if "add" in calls[k]: continue
        B=B.replace(calls[k],calls[k].replace("vec_sub","vv"))
    V[f"{sel}/{n}"]=sg+body+"}\n"+B
for sel in ((0,),(0,1),(0,3),(0,1,3)):
  for r in (1,2,3,4):
    for o in itertools.permutations("xyzw",r):
      for so in ("xyzw","xywz","xzyw","ywxz","wxyz"):
        ld="".join(f"    float {c} = a->{c};\n" for c in o)
        add(f"A/{''.join(o)}/{so}",ld+"".join(f"    out->{c} = {c if c in o else f'a->{c}'} - b->{c};\n" for c in so),sel)
        if so=="xyzw":
          df="".join(f"    float {c} = a->{c} - b->{c};\n" for c in o)
          add(f"D/{''.join(o)}",df+"".join(f"    out->{c} = {c if c in o else f'a->{c} - b->{c}'};\n" for c in so),sel)
          for o2 in itertools.permutations(o) if r<4 else ():
            add(f"AB/{''.join(o)}/{''.join(o2)}",ld+"".join(f"    float d{c} = {c} - b->{c};\n" for c in o2)+"".join(f"    out->{c} = {f'd{c}' if c in o else f'a->{c} - b->{c}'};\n" for c in so),sel)
print(len(V)); open(S+'u3','w').write(repr([(base,list(V.values()))])); open(S+'u3n','w').write(repr(list(V)))
