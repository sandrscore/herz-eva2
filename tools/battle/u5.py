import itertools
S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
t=open("/home/deck/eva2-decomp/src/prog/free/fm3dctrl.c",encoding='utf-8').read()
a=t.index("/* Slide a step along the nearest edge"); b=t.index("#else",a); base=t[a:b]
i=base.index("            from.x = points->x"); j=base.index("            length = edge.x")
V={}
dt="dot = along.x * edge.x + along.z * edge.z;"
al="vec_sub(&along, goal, &from);"; ed="vec_sub(&edge, &to, &from);"
def coords(f,p,o): 
    d={"a":f"from.x = {f}->x / 100.0f;","b":f"from.z = {f}->z / 100.0f;","c":f"to.x = {p}->x / 100.0f;","d":f"to.z = {p}->z / 100.0f;"}
    return [d[c] for c in o]
def emit(n,lines,d1="",d2="",outer=None):
    B=base[:i]+"".join("            "+l+"\n" for l in lines)+base[j:]
    B=B.replace("            float dot, length, t, distance;\n","            float dot, length, t, distance;\n"+d1).replace("        MapPoint *prev;\n","        MapPoint *prev;\n"+d2)
    V[n]=B
orders=["abcd","cdab","acbd","badc","dcba","cadb"]
tail={"PQ":["prev = cur;","points++;"],"QP":["points++;","prev = cur;"]}
for o in orders:
  for f in ("cur","points"):
    for q in ("PQ","QP"):
      T=tail[q]
      for pat in itertools.product(range(4),range(4)):   # where the two tail statements go: 0 start.. relative to coords, along, edge
        x,y=pat
        if y<x: continue
        for ini in ("cur = points;","cur = points++;"):
          if ini.endswith("++;"):
            if q=="QP" : continue
            L=[[],[],[],[]]; L[x].append("prev = cur;")
            if y!=x: continue
          else:
            L=[[],[],[],[]]; L[x].append(T[0]); L[y].append(T[1])
          for dl in (0,1):
            C=coords(f,"prev",o)
            seq=([ini] if 1 else [])+C[:]+L[0]+[al]+L[1]+[ed]+L[2]+[dt]+L[3]
            if ini.endswith("++;") and f=="points": continue
            emit(f"{o}/{f}/{q}/{x}{y}/{ini}/{dl}",seq,"            MapPoint *cur;\n" if dl==0 else "","        MapPoint *cur;\n" if dl else "")
            seq2=C[:]+[ini]+L[0]+[al]+L[1]+[ed]+L[2]+[dt]+L[3]
            if f=="points": emit(f"late/{o}/{q}/{x}{y}/{ini}/{dl}",seq2,"            MapPoint *cur;\n" if dl==0 else "","        MapPoint *cur;\n" if dl else "")
# helper that advances / returns the old pointer
hs={"next":"static inline MapPoint *next_pt(MapPoint **p)\n{\n    return (*p)++;\n}\n","next2":"static inline MapPoint *next_pt(MapPoint **p)\n{\n    MapPoint *r = *p;\n    *p = r + 1;\n    return r;\n}\n","same":"static inline MapPoint *next_pt(MapPoint *p)\n{\n    return p;\n}\n"}
for hn,h in hs.items():
  for o in orders:
    for pos in range(4):
      st=["prev = next_pt(&points);"] if hn!="same" else ["prev = next_pt(points);","points++;"]
      L=[[],[],[],[]]; L[pos]=st; C=coords("points","prev",o)
      emit(f"h/{hn}/{o}/{pos}",C+L[0]+[al]+L[1]+[ed]+L[2]+[dt]+L[3]); V[f"h/{hn}/{o}/{pos}"]=h+V[f"h/{hn}/{o}/{pos}"]
# conversions of the endpoints through a helper taking the point, prev and cur as arguments
for sw in range(2):
  for hb in ("    along_(goal, &from, along);\n",):
    pass
print(len(V)); open(S+'u5','w').write(repr([(base,list(V.values()))])); open(S+'u5n','w').write(repr(list(V)))
