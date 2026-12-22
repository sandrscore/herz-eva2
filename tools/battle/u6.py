S='/tmp/claude-1000/s/614999242243/scratchpad/gg/'
g4=eval(open(S+'u4').read())[0]; n4=eval(open(S+'u4n').read()); g5=eval(open(S+'u5').read())[0]; n5=eval(open(S+'u5n').read()); g3=eval(open(S+'u3').read())[0]; n3=eval(open(S+'u3n').read())
base=g4[0]
helpers={}
for n,v in zip(n3,g3[1]):
    if n in ("(0,)/A/w/xyzw","(0,)/A/wy/xyzw","(0,)/A/xzwy/xyzw","(0,)/D/w","(0,)/D/wy","(0,)/A/xw/xyzw","(0,)/A/zw/xyzw","(0,)/A/xwy/xyzw"): helpers[n]=v[:v.index("/* Slide")]
print(list(helpers))
V={}; seen=set()
for nn,gv in ((n4,g4[1]),(n5,g5[1])):
    for n,v in zip(nn,gv):
        for hn,h in helpers.items():
            x=h+v.replace("vec_sub(&along, goal, &from)","vv(&along, goal, &from)")
            if x not in seen: seen.add(x); V[n+" @ "+hn]=x
K=list(V); 
import sys
m=len(K)//3+1
for p in range(3):
    ks=K[p*m:(p+1)*m]; open(S+f'u6{p}','w').write(repr([(base,[V[k] for k in ks])])); open(S+f'u6{p}n','w').write(repr(ks))
print(len(K))
