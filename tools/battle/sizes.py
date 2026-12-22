import re,glob
seq=[]
for p in glob.glob('build/prog/scan/battle/*.s'):
    for m in re.finditer(r'^(glabel|jlabel) (func_battle_([0-9A-F]{8}))',open(p,encoding='utf-8',errors='replace').read(),re.M): seq.append((int(m[3],16),m[1]))
seq.sort(); out=[]
for i,(a,k) in enumerate(seq):
    if k=='glabel':
        j=i+1
        while j<len(seq) and seq[j][1]=='jlabel': j+=1
        if j>i+1:
            e=seq[j][0] if j<len(seq) else 0x1f5a8a8
            out.append(f'func_battle_{a:08X} = 0x{a:08X}; // type:func size:0x{e-a:X}')
open('config/prog/battle_syms.txt','a').write('\n'.join(out)+'\n'); print(len(out))
