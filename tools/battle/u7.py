import itertools
S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
t=open("/home/deck/eva2-decomp/src/prog/free/fm3dctrl.c",encoding='utf-8').read()
a=t.index("/* Slide a step along the nearest edge"); b=t.index("#else",a); base=t[a:b]
i=base.index("            from.x = points->x"); j=base.index("            length = edge.x")
sig="static inline void vv(Vec4 *out, Vec4 *a, Vec4 *b)\n{\n"
st={c:f"    out->{c} = a->{c} - b->{c};\n" for c in "xyzw"}
W="    float w = a->w;\n"; ws="    out->w = w - b->w;\n"
def D(s): return "    do {\n"+s+"    } while (0);\n"
hs={"plain":None,"w":sig+W+st["x"]+st["y"]+st["z"]+ws+"}\n",
"wy":sig+"    float w = a->w, y = a->y;\n"+st["x"]+"    out->y = y - b->y;\n"+st["z"]+ws+"}\n",
"xzwy":sig+"    float x = a->x, z = a->z, w = a->w, y = a->y;\n    out->x = x - b->x;\n    out->y = y - b->y;\n    out->z = z - b->z;\n"+ws+"}\n",
"wD1":sig+D(W+st["x"])+"" if 0 else None}
hs={k:v for k,v in hs.items() if v or k=="plain"}
for n,(p,q) in {"Dxy":(0,2),"Dyz":(1,3),"Dzw":(2,4),"Dy":(1,2),"Dw":(3,4),"Dall":(0,4),"Dxyz":(0,3),"Dyzw":(1,4)}.items():
    L=[st["x"],st["y"],st["z"],ws]; hs["w"+n]=sig+W+"".join(L[:p])+D("".join(L[p:q]))+"".join(L[q:])+"}\n"
    L=[st[c] for c in "xyzw"]; hs["p"+n]=sig+"".join(L[:p])+D("".join(L[p:q]))+"".join(L[q:])+"}\n"
V={}
seqs={"PQAE":["prev = points;","points++;","A","E"],"p++AE":["prev = points++;","A","E"],"A p++ E":["A","prev = points++;","E"],"AE p++":["A","E","prev = points++;"],"PAQE":["prev = points;","A","points++;","E"],"PAEQ":["prev = points;","A","E","points++;"]}
co=["from.x = points->x / 100.0f;","from.z = points->z / 100.0f;","to.x = prev->x / 100.0f;","to.z = prev->z / 100.0f;"]
for sn,s in seqs.items():
  L=co+[x.replace("A","vec_sub(&along, goal, &from);") if x=="A" else "vec_sub(&edge, &to, &from);" if x=="E" else x for x in s]+["dot = along.x * edge.x + along.z * edge.z;"]
  rs=[None]+[(p,q) for p in range(len(L)) for q in range(p+1,len(L)+1)]
  for hn,h in hs.items():
    for r in (rs if hn in("plain","w","wy","xzwy") else [None]):
      M=list(L)
      if h: M=[x.replace("vec_sub(&along","vv(&along") for x in M]
      if r: M=M[:r[0]]+["do {"]+M[r[0]:r[1]]+["} while (0);"]+M[r[1]:]
      V[f"{sn}/{hn}/{r}"]=(h or "")+base[:i]+"".join("            "+x+"\n" for x in M)+base[j:]
print(len(V)); open(S+'u7','w').write(repr([(base,list(V.values()))])); open(S+'u7n','w').write(repr(list(V)))
