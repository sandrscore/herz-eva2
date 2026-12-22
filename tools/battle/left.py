import re,glob,sys
sys.path.insert(0,'tools')
R='.'
sizes={}
for s in glob.glob('build/prog/scan/free/*.s'):
    sizes.update((n,int(z,16)) for n,z in re.findall(r"^nonmatching (\S+), 0x([0-9A-F]+)\n\n+glabel",open(s,encoding='utf-8').read(),re.M))
rows=[]
for f in sorted(glob.glob('src/prog/free/*.c')):
    t=open(f,encoding='utf-8').read()
    for m in re.finditer(r'INCLUDE_ASM\("[^"]+", (\w+)\);',t):
        g = t.rfind('#ifdef NON_MATCHING',0,m.start())>t.rfind('#endif',0,m.start())
        note=''
        if g:
            i=t.rfind('#ifdef NON_MATCHING',0,m.start()); note=t[i+20:t.index('\n',i)]
        rows.append((sizes.get(m[1],-1),f.split('/')[-1],m[1],'G' if g else '-',note))
rows.sort()
for r in rows: print(*r)
print(len(rows))
