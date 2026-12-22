import re,sys
S='/tmp/claude-1000/s/614999242243/scratchpad/'
t=open(S+'lst').read()
B={m[1]:m[0] for m in re.finditer(r'// (1f\w{5}) .*?(?=\n// 1f|\Z)',t,re.S)}
for a in sys.argv[1:]:
    if a in B: print(re.sub(r'\*\((\w+ ?\**) ?\*\) \(\(char \*\) ',r'@\1(',B[a]))
    else: print(a,'NONE')
