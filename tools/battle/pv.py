# pv.py FILE IDX...: write variants IDX of a one-group block to hand_ADDR.t files named ADDR (one at a time) and show the diff
import re,sys,subprocess
S='/tmp/claude-1000/s/614999242243/scratchpad/'
t=open(sys.argv[1]).read(); t=re.sub(r'@([0-9A-F]{5})\b',r'func_battle_01F\1',t)
a=re.search(r'// (1f\w{5})\n',t)[1]; b=t[t.index('\n')+1:]
i=b.index('{{'); j=b.index('}}',i) ; al=b[i+2:j].split('||')
for k in sys.argv[2:]:
    open(S+f'hand_{a}.t','w').write(b[:i]+al[int(k)].replace(' OR ',' || ')+b[j+2:])
    print('#',k,subprocess.run(['bash',S+'dd.sh',a],capture_output=True,text=True).stdout[:1500])
