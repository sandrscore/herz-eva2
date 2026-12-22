S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
exec(open('/tmp/claude-1000/s/614999242243/scratchpad/q6.py').read().split("copies={")[0])
body=base[len(old):]
K="func_00159650(mem->kind)"
i=body.index("                    if (func_00159650(mem->kind) > 0) {"); j=body.index("                    func_0014C6B0(win, f, mem->type")
def three(fm): return f"                    if ({K} > 0) {{\n                        {fm%T[0]}\n                    }} else if ({K} < 0) {{\n                        {fm%T[1]}\n                    }} else {{\n                        {fm%T[2]}\n                    }}\n"
V={}
sp="    func_001BE248(%s, text);\n"
bodies={
"to=buf?buf:st":"    char *to = buf ? buf : D_tmp;\n"+sp%"to"+"    return to;\n",
"if!buf":"    if (!buf)\n        buf = D_tmp;\n"+sp%"buf"+"    return buf;\n",
"if!buf2":"    char *to = buf;\n    if (!to)\n        to = D_tmp;\n"+sp%"to"+"    return to;\n",
"to;if":"    char *to;\n    if (buf)\n        to = buf;\n    else\n        to = D_tmp;\n"+sp%"to"+"    return to;\n",
"to=D;if":"    char *to = D_tmp;\n    if (buf)\n        to = buf;\n"+sp%"to"+"    return to;\n",
"ret0":"    if (!buf)\n        return 0;\n"+sp%"buf"+"    return buf;\n",
"ret0b":"    if (buf) {\n    "+sp%"buf"+"        return buf;\n    }\n    return 0;\n",
"if":"    if (buf)\n    "+sp%"buf"+"    return buf;\n",
"text":"    if (!text)\n        return buf;\n"+sp%"buf"+"    return buf;\n",
"text2":"    char *to = buf;\n    if (text)\n    "+sp%"to"+"    return to;\n",
"text3":"    if (text)\n    "+sp%"buf"+"    else\n        buf[0] = 0;\n    return buf;\n",
"n+":"    char *to = buf + n;\n"+sp%"to"+"    return to;\n",
"n+2":"    buf += n;\n"+sp%"buf"+"    return buf;\n",
"n+3":sp%"buf + n"+"    return buf + n;\n",
"n?":"    char *to = n ? D_tmp : buf;\n"+sp%"to"+"    return to;\n",
"n?2":"    if (n)\n        buf = D_tmp;\n"+sp%"buf"+"    return buf;\n",
"n?3":"    char *to = buf;\n    if (n)\n        to += n;\n"+sp%"to"+"    return to;\n",
"n64":"    char *to = buf + n * 64;\n"+sp%"to"+"    return to;\n",
"loop":"    char *to = buf;\n    while (n-- > 0)\n        to++;\n"+sp%"to"+"    return to;\n",
"loop2":"    char *to = buf;\n    int i;\n    for (i = 0; i < n; i++)\n        to++;\n"+sp%"to"+"    return to;\n",
}
for bn,b in bodies.items():
  hasn="n" in bn and bn not in("ret0","ret0b","if") and bn[0] in "nl"
  for bt in ("char *","void *"):
    if bt=="void *" and ("+" in bn or "loop" in bn or "text3" in bn or "n?3"==bn or bn=="n64"): continue
    for rt in ("char *","const char *"):
      for nt in (("int","long","unsigned char") if hasn else ("",)):
        for call in ("f","direct"):
          h=("extern char D_tmp[];\n" if "D_tmp" in b else "")+f"static inline {rt}copyText({bt}buf, const char *text{', '+nt+' n' if hasn else ''})\n{{\n{b}}}\n\n"
          if bt=="void *": h=h.replace("char *to = buf ?","char *to = buf ?")
          a="format, %s"+(", 0" if hasn else "")
          if call=="f": x=body[:i]+three(f"f = (char *)copyText({a});")+body[j:]
          else:
            e=f"{K} > 0 ? copyText({a%T[0]}) : {K} < 0 ? copyText({a%T[1]}) : copyText({a%T[2]})"
            x=(body[:i]+body[j:]).replace("func_0014C6B0(win, f, mem->type",f"func_0014C6B0(win, {e}, mem->type").replace("                    char *f;\n","")
          V[f"{bn}/{bt}/{rt}/{nt}/{call}"]=h+x
print(len(V)); open(S+'q12','w').write(repr([(base,list(V.values()))])); open(S+'q12n','w').write(repr(list(V)))
