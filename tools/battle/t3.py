import itertools
S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
t=open("/home/deck/eva2-decomp/src/prog/free/dbgmenu.c",encoding='utf-8').read()
a=t.index("void func_free_01F270E0(void)"); b=t.index("#else",a); base=t[a:b]
i=base.index("            func_0015DDE8(cid, "); j=base.index("        }\n        buttons = func_0012A358(0);")
FM='"[%4d/%4d] type %d\\n%4d <%3d %4d> %6d\\n[%08x %08x] %3d\\n%s\\n"'
assert FM in base
V={}
# what the helper receives
recv={"chara":("Chara *chara, ","chara, ","chara->mem[index]","(Mem *)&chara->mem[index]"),"cid":("","","chara->mem[index]","(Mem *)&chara->mem[index]")}
order=[("win","int win"),("cid","int cid"),("chara","Chara *chara"),("index","int index"),("count","int count")]
def body(cond,size,first,txt,extra):
    M="chara->mem[index]"
    g=f"    func_0015DDE8(cid, (Mem *)&{M}, {cond}, {txt}, {size});\n"; c="    func_0014C760(win);\n"
    p=f"    func_0014C6B0(win, {FM},\n                  index, count, {M}.id, {M}.event, {M}.kind, {M}.value, {M}.time,\n                  {M}.first, {M}.second, {M}.rank, {txt});\n"
    return (g+c if first else c+g)+p
import random
perms=[(0,1,2,3,4),(1,2,3,4,0),(0,2,3,4,1),(2,3,4,0,1),(0,1,2,4,3)]
for pi,pm in enumerate(perms):
  for size in ("sizeof(text)","128"):
    for shown in (0,1,2):
      for nest in ("one","text","ret","ptr","static"):
        for ty in ("char text[128];","struct { char s[128]; } text;","union { char s[128]; long l; } text;"):
          tx="text" if ty.startswith("char") else "text.s"
          par=", ".join(order[k][1] for k in pm); arg=", ".join(order[k][0] for k in pm)
          sz=size if tx=="text" else size.replace("text","text.s")
          if nest=="one": h=f"static inline void show_entry({par})\n{{\n    {ty}\n{body('0',sz,1,tx,'')}}}\n\n"; call=f"show_entry({arg});"; decl=""
          elif nest=="text":   # only the text call and its buffer
              h=f"static inline void entry_text(int cid, Mem *mem, char *buf, int size)\n{{\n    func_0015DDE8(cid, mem, 0, buf, size);\n}}\n\nstatic inline void show_entry({par})\n{{\n    {ty}\n{body('0',sz,1,tx,'').replace(f'func_0015DDE8(cid, (Mem *)&chara->mem[index], 0, {tx}, {sz})',f'entry_text(cid, (Mem *)&chara->mem[index], {tx}, {sz})')}}}\n\n"; call=f"show_entry({arg});"; decl=""
          elif nest=="ptr":
              h=f"static inline void show_entry({par})\n{{\n    {ty}\n    char *p = {tx};\n{body('0',sz,1,'p','')}}}\n\n"; call=f"show_entry({arg});"; decl=""
          elif nest=="ret":
              if ty!="char text[128];": continue
              h=f"static inline char *entry_text(int cid, Mem *mem)\n{{\n    char text[128];\n    func_0015DDE8(cid, mem, 0, text, {size});\n    return text;\n}}\n\nstatic inline void show_entry({par})\n{{\n    char *s = entry_text(cid, (Mem *)&chara->mem[index]);\n    func_0014C760(win);\n    func_0014C6B0(win, {FM},\n index, count, chara->mem[index].id, chara->mem[index].event, chara->mem[index].kind, chara->mem[index].value, chara->mem[index].time, chara->mem[index].first, chara->mem[index].second, chara->mem[index].rank, s);\n}}\n\n"; call=f"show_entry({arg});"; decl=""
          else:   # block-local buffer
              h=""; call="{\n"+ty+"\n"+body('0',sz,1,tx,'')+"}"; decl=""
              if pi: continue
          x=base[:i]+"            "+call+"\n"+base[j:]
          x=x.replace("    char text[128];\n    Chara *chara;","    Chara *chara;")
          if shown: x=x.replace("            shown = index;\n",""); x=x.replace("            "+call+"\n","            "+call+"\n            shown = index;\n") if shown==1 else x.replace("if (shown != index) {","if (shown != index) {\n            shown = index;")
          V[f"{pi}/{size}/{shown}/{nest}/{ty[:6]}"]=h+x
print(len(V)); open(S+'t3','w').write(repr([(base,list(V.values()))])); open(S+'t3n','w').write(repr(list(V)))
