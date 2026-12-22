import sys,re; sys.argv=['x']; sys.path.insert(0,'/tmp/claude-1000/s/614999242243/scratchpad')
import auto,pickle
r=pickle.load(open(auto.S+'au/res.pkl','rb')); n=0; ov=[]
for l in open(auto.S+'au/btall.h'):
    m=re.match(r'extern .*?(func_battle_01F(\w{5}))\(.*\b(char|short) arg\d',l)
    if not m: continue
    a=int('1f'+m[2],16)
    if a not in r: continue
    x,o=r[a]; 
    q=re.search(r'^(\w.*\()(.*)\)\n\{\n',o,re.M); ps=q[2].split(', '); nb=''; k=[]
    for p in ps:
        z=re.fullmatch(r'((?:unsigned )?(?:char|short)) (arg\d)',p)
        if z: k.append(f'int {z[2]}'); nb+=f'    {z[1]} v_{z[2]} = {z[2]};\n'
        else: k.append(p)
    best=None
    for b in('',nb):
        body=o[q.end():]
        if b:
            for z in re.findall(r'v_(arg\d) =',b): body=re.sub(rf'\b{z}\b','v_'+z,body)
        t=o[:q.start()]+q[1]+', '.join(k)+')\n{\n'+b+body
        y=auto.comp(a,t,'cp')
        if y[0][:5]=='MATCH' or x[0][:5]!='MATCH': best=(y,t); break
    print(f'{a:x}',x[0],best and best[0][0],bool(best and 'v_arg' in best[1]))
    if best:
        n+=1; ov.append((m[1],[i for i,p in enumerate(ps) if re.match(r'(unsigned )?(char|short) arg',p)]))
        if x[0][:5]=='MATCH': r[a]=best; open(f'{auto.OUT}/{a:x}.c','w').write(best[1]); open(f'{auto.S}hand/{a:x}.c','w').write(best[1])
pickle.dump(r,open(auto.S+'au/res.pkl','wb')); print(ov)
