# reg.py FILE START END: per variant of a one-group block print our code between the regexes START and END (from dv output)
import re,sys,subprocess
S='/tmp/claude-1000/s/614999242243/scratchpad/'
t=open(sys.argv[1]).read(); t=re.sub(r'@([0-9A-F]{5})\b',r'func_battle_01F\1',t)
a=re.search(r'// (1f\w{5})\n',t)[1]; b=t[t.index('\n')+1:]
i=b.index('{{'); j=b.index('}}',i) ; al=b[i+2:j].split('||')
for k in range(len(al)):
    open(S+f'hand_{a}.t','w').write(b[:i]+al[k].replace(' OR ',' || ')+b[j+2:])
    o=subprocess.run(['bash','-c',f'.venv/bin/python {S}dv.py -f {a} {S}hand_{a}.t'],capture_output=True,text=True).stdout
    r=[l.split('|',1)[1].strip() for l in o.splitlines() if '|' in l]
    s=next((x for x,l in enumerate(r) if re.search(sys.argv[2],l)),None)
    if s is None: print('#',k,o[:200]); continue
    e=next((x for x,l in enumerate(r) if x>s and re.search(sys.argv[3],l)),s+20)
    print('#',k,' ; '.join(re.sub(r'\s+',' ',x) for x in r[s:e+1]))
