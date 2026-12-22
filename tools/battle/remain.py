import re,glob,subprocess,concurrent.futures as cf
S='/tmp/claude-1000/s/614999242243/scratchpad/'
L=[]
for p in sorted(glob.glob('src/prog/free/*.c')):
    t=open(p,encoding='utf-8').read(); u=p.split('/')[-1][:-2]
    for m in re.finditer(r'INCLUDE_ASM\("[^"]+", (\w+)\);',t):
        g=t.rfind('#ifdef NON_MATCHING',0,m.start()); e=t.rfind('#endif',0,m.start())
        why=t[g:t.index('\n',g)][20:] if g>e else 'NO DRAFT'
        L.append((u,m[1],why))
def run(x):
    r=subprocess.run(['.venv/bin/python',S+'lab.py',x[0],x[1]],capture_output=True,text=True).stdout
    l=[a for a in r.splitlines() if 'DIFF' in a or 'MATCH' in a]
    return x,(l[-1] if l else r[-100:])
with cf.ThreadPoolExecutor(6) as ex:
    for x,l in ex.map(run,L): print(x[0],x[1],'|',re.sub(r'^\w+(\(\w+\))? \S+ ','',l)[:75],'|',x[2][:150])
print(len(L))
