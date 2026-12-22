#!/usr/bin/env python3
"""Find where a declaration must sit for a function to match.

ee-gcc 2.96 hashes a symbol by the address of its name string, so the place
where a file first names a symbol can decide how its address is loaded.  After
a header change such a function can stop matching although nothing about it
changed.  This tries the declaration line before every function definition and
prints the positions that match (nearest to the function first).

    tools/declpos.py src/prog/free/dbgmenu.c func_free_01F226C0 \\
        'extern const char *D_free_01F80000[];' [--write]
"""
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ProcessPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DEF = re.compile(r'^(?:static |void |int |const |unsigned |float |char )[^\n;=]*\)\n\{\n', re.M)


def score(job):
    src, func, text = job
    # match.py names the unit after its file, so keep the name and the directory's includes
    d = os.path.join(ROOT, os.path.dirname(src))
    with tempfile.NamedTemporaryFile('w', suffix='.c', prefix='declpos_', dir=d, encoding='utf-8') as f:
        f.write(text)
        f.flush()
        r = subprocess.run([sys.executable, 'tools/match.py', os.path.relpath(f.name, ROOT), func],
                           cwd=ROOT, capture_output=True, text=True)
    return r.stdout.strip().split('\n')[0]


if __name__ == '__main__':
    args = [a for a in sys.argv[1:] if a != '--write']
    src, func, line = args
    text = open(os.path.join(ROOT, src), encoding='utf-8').read()
    assert text.count(line + '\n') == 1, 'the declaration must occur once, on its own line'
    bare = text.replace(line + '\n', '')
    end = re.search(r'^[^\n;#]*\b' + func + r'\([^;{]*\)\s*\{', bare, re.M).start()
    pos = [m.start() for m in DEF.finditer(bare) if m.start() <= end][::-1]
    step = max(1, len(pos) // 240)
    pos = pos[::step]
    texts = [bare[:p] + line + '\n' + bare[p:] for p in pos]
    with ProcessPoolExecutor(max(1, (os.cpu_count() or 2) - 2)) as pool:
        out = list(pool.map(score, [(src, func, t) for t in texts]))
    good = [k for k, o in enumerate(out) if o.startswith('MATCH')]
    if not good:
        sys.exit('no position matches; first result: ' + out[0])
    for k in good[:8]:
        print('before', bare[pos[k]:].split('\n')[0])
    if '--write' in sys.argv:
        open(os.path.join(ROOT, src), 'w', encoding='utf-8').write(texts[good[0]])
        print('wrote the first position to', src)
