# perm.py FILE [MAX]: block "// addr" whose body holds <<<stmt;;stmt;;...>>>; tries all orders (or MAX random ones) and hill-climbs from the best; stmt may hold {{A||B}} alternatives handled by an outer cd
import sys; S='/tmp/claude-1000/s/614999242243/scratchpad/'; sys.path.insert(0,S); A=sys.argv[1:]; sys.argv=['x']
import mv,re,random,itertools,math
from cd import score
from multiprocessing import Pool
if __name__=='__main__':
    t=re.sub(r'@([0-9A-F]{5})\b',r'func_battle_01F\1',open(A[0]).read()); MAX=int(A[1]) if len(A)>1 else 3000
    random.seed(5)
    with Pool(12) as pool:
        for a,s in re.findall(r'// (1f\w{5})\n(.*?)(?=// 1f|\Z)',t,re.S):
            for vi,(lab,s1) in enumerate(mv.exp(s)):
                m=re.search(r'<<<(.*?)>>>',s1,re.S); st=[x.strip()+'\n' for x in m[1].split(';;')]; n=len(st)
                mk=lambda p:s1[:m.start()]+''.join(st[i] for i in p)+s1[m.end():]
                memo={}
                def ev(ps):
                    ps=[p for p in dict.fromkeys(ps) if p not in memo]
                    for _,k,_,r in pool.imap_unordered(mv.f,[(a,i,mk(p)) for i,p in enumerate(ps)],8): memo[ps[k]]=score(r)
                if math.factorial(n)<=MAX: ev(list(itertools.permutations(range(n))))
                else: ev([tuple(range(n))]+[tuple(random.sample(range(n),n)) for _ in range(MAX//3 if n<8 else 30)])
                cur=min(memo,key=memo.get)
                while memo[cur]>0 and len(memo)<MAX:
                    N=[]
                    for i in range(n):
                        for j in range(n):
                            if i!=j: q=list(cur); x=q.pop(i); q.insert(j,x); N.append(tuple(q))
                    ev(N); b=min(N,key=memo.get)
                    if memo[b]>=memo[cur]:
                        ev([tuple(random.sample(range(n),n)) for _ in range(300)]); b=min(memo,key=memo.get)
                        if memo[b]>=memo[cur]: 
                            if len(memo)>=MAX: break
                            continue
                    cur=b
                print(a,lab,len(memo),memo[cur],cur,'*** MATCH' if memo[cur]<0 else '',flush=True)
                open(S+f'perm_{a}_{vi}.t','w').write('// '+a+'\n'+mk(cur))
                if memo[cur]<0: break
