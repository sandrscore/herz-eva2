S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
exec(open('/tmp/claude-1000/s/614999242243/scratchpad/q6.py').read().split("copies={")[0])
body=base[len(old):]
K="func_00159650(mem->kind)"
i=body.index("                    if (func_00159650(mem->kind) > 0) {"); j=body.index("                    func_0014C6B0(win, f, mem->type")
def three(fm): return f"                    if ({K} > 0) {{\n                        {fm%T[0]}\n                    }} else if ({K} < 0) {{\n                        {fm%T[1]}\n                    }} else {{\n                        {fm%T[2]}\n                    }}\n"
V={}
forms={"FE":"f = @; func_001BE248(f, %s);","L":"func_001BE248(f = @, %s);","GF":"func_001BE248(@, %s); f = @;","FG":"f = @; func_001BE248(@, %s);","GfF":"func_001BE248(format, %s); f = @;","FfG":"f = @; func_001BE248(format, %s);"}
adr={}
for ty in ("long","unsigned long","long long","short","unsigned","float *","volatile char *"):
    adr[ty]=f"(char *)({ty})format"
adr.update({"or0":"(char *)((int)format | 0)","long+n":"(char *)((long)format + n)","int+n":"(char *)((int)format + n)","int|n":"(char *)((int)format | n)","-n":"format - n","4n":"(char *)((int *)format + n)","16n":"(char *)((Vec4 *)format + n)","n?":"(n ? title : format)","!n":"(!n ? format : title)","and":"(char *)((int)format & ~n)","xor":"(char *)((int)format ^ n)","neg":"(char *)-(-(int)format)","not":"(char *)~~(int)format"})
decl={"func":("    int *age;\n","    int *age;\n    int n = 0;\n"),"outer":("        int count, win, i, top, choice;\n","        int count, win, i, top, choice;\n        int n = 0;\n"),"page":("            int first, second, buttons;\n","            int first, second, buttons;\n            int n = 0;\n"),"inner":("                    char *f;\n","                    char *f;\n                    int n = 0;\n")}
for fn,fm in forms.items():
  for an,ad in adr.items():
    usesn="n" in __import__('re').sub(r"[a-z]{2,}","",ad)
    for dn,d in (decl.items() if usesn else [("-",None)]):
      for ty in (("int","long","unsigned long") if usesn else ("int",)):
        x=body[:i]+three(fm.replace("@",ad))+body[j:]
        if d: x=x.replace(*d).replace("int n = 0",ty+" n = 0")
        V[f"{fn}/{an}/{dn}/{ty}"]=x
# helpers taking 64-bit or typed arguments, and typed f variables
for pt in ("char *","long","unsigned long","int","unsigned int","void *","const char *","unsigned char *"):
  for rt in ("char *","long","int","void *","unsigned char *"):
    h=f"static inline {rt} copyText({pt} to, const char *text)\n{{\n    func_001BE248((char *)to, text);\n    return ({rt})to;\n}}\n\n"
    V[f"help/{pt}/{rt}"]=h+body[:i]+three(f"f = (char *)copyText(({pt})format, %s);")+body[j:]
for vt in ("long","unsigned long","int","unsigned int"):
  for fn,fm in forms.items():
    V[f"var/{vt}/{fn}"]=(body[:i]+three(fm.replace("@",f"({vt})format").replace("(f, ","((char *)f, ").replace("(f = ","((char *)(f = ").replace("format, %s","format), %s" if fn=="L" else "format, %s").replace(f"001BE248(({vt})format",f"001BE248((char *)format"))+body[j:]).replace("                    char *f;\n",f"                    {vt} f;\n").replace("win, f, mem","win, (char *)f, mem")
print(len(V)); open(S+'q11','w').write(repr([(base,list(V.values()))])); open(S+'q11n','w').write(repr(list(V)))
