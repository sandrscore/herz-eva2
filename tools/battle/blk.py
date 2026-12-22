import re,sys
f,fn=sys.argv[1:3]; t=open(f).read()
i=t.index(";; Function "+fn); j=t.find(";; Function ",i+10); t=t[i:j if j>0 else None]
# list insns: uid, compact pattern
for m in re.finditer(r'^\((insn|jump_insn|code_label|note|call_insn)(?:/\S+)* (\d+) \d+ \d+ (.*?)(?=^\(|\Z)',t,flags=re.M|re.S):
    s=re.sub(r'\s+',' ',m[3]); s=re.sub(r'\{[^}]*\}.*','',s)
    if m[1]=='note' and 'NOTE_INSN' not in s: continue
    print(m[1][:5],m[2],s[:150])
