import sys,re
sys.path.insert(0,'tools'); import pasm,glob
F=pasm.functions('battle'); A=sorted(F)
T=set()
for p in glob.glob('build/prog/scan/battle/data/*.rodata.s'):
    for m in re.finditer(r'\.word (?:func_battle_|\.L\w*?)([0-9A-F]{8})',open(p,encoding='utf-8',errors='replace').read()): T.add(int(m[1],16))
called=set(); addr=set()
for a in A:
    t=F[a][1]
    for m in re.findall(r'(?:jal|j)\s+func_battle_([0-9A-F]{8})',t): called.add(int(m,16))
    for m in re.findall(r'%(?:lo|hi)\(func_battle_([0-9A-F]{8})',t): addr.add(int(m,16))
D=set()
for p in glob.glob('build/prog/scan/battle/data/*.s'):
    if 'rodata' in p: continue
    for m in re.finditer(r'\.word func_battle_([0-9A-F]{8})',open(p,encoding='utf-8',errors='replace').read()): D.add(int(m[1],16))
# branch into other functions
tails=set()
def first(a): return [x.split('*/')[1].strip() for x in F[a][1].splitlines() if re.match(r'\s*/\* \w+ \w+ \w+ \*/',x)]
for i,a in enumerate(A):
    ins=first(a); n=len(ins)
    fr=any(re.match(r'addiu\s+\$sp, \$sp, -',x) for x in ins)
    usesp=any(re.match(r'(ld|lq|lwc1)\s+\$\w+, 0x\w+\(\$sp\)|addiu\s+\$sp, \$sp, 0x',x) for x in ins)
    if not fr and usesp or (a in T and a not in called and a not in addr): tails.add(a)
    m=[x for x in ins if re.match(r'b\w*\s+.*func_battle',x) or re.search(r'\.L',x) and 0]
print(len(tails)); amb=[a for a in tails if a in called or a in addr or a in D]; print('amb',[hex(a) for a in amb])
nocall=[a for a in A if a not in called|addr|D and a not in tails]; print('uncalled others',len(nocall))
import collections
print(collections.Counter(len(first(a)) for a in tails))
out=[]
for i,a in enumerate(A):
    if a in tails: continue
    j=i+1
    if j<len(A) and A[j] in tails:
        while j<len(A) and A[j] in tails: j+=1
        e=A[j] if j<len(A) else 0x1f5a8a8
        out.append(f'func_battle_{a:08X} = 0x{a:08X}; // type:func size:0x{e-a:X}')
print(len(out)); 
if '-w' in sys.argv: open('config/prog/battle_syms.txt','a').write('\n'.join(out)+'\n')
for a in list(tails)[:0]: print(hex(a),first(a))
print([ (hex(a),first(a)) for a in tails if len(first(a))>8][:6])
