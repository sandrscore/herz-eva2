#!/usr/bin/env python3
"""Find where a declaration must sit for a function to match.

A few results of ee-gcc 2.96 depend on where its symbol names and trees lie in
memory, that is, on everything the file declared before.  Such a function can
stop matching after an unrelated header or source change.  This moves one
declaration line of the file to every position before the function, compiles
each variant exactly as tools/cc.sh does and lists the positions that match.

    tools/declpos.py src/prog/free/dbgmenu.c func_free_01F226C0 \\
        'extern HHObject *D_free_01FB6274;' [--write]
"""
import contextlib
import io
import os
import re
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from queue import Queue

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from sjis_src import escape  # noqa: E402

GCC = ROOT + '/tools/compilers/ee-gcc2.96'
ENV = {**os.environ, 'COMPILER_PATH': GCC + '/ee/bin'}
DEF = re.compile(r'^(?:static |void |int |const |unsigned |float |char )[^\n;=]*\)\n\{\n', re.M)


def headers_only(d, names):
    return [n for n in names if os.path.isfile(os.path.join(d, n)) and not n.endswith('.h')]


def compile_one(mirror, rel, text, obj):
    d = f'{mirror}/src/{os.path.dirname(rel)}'
    with open(f'{mirror}/src/{rel}', 'wb') as f:
        f.write(escape(text))
    # the mirror's path is as long as build/esc: path lengths move gcc's memory too
    subprocess.run([GCC + '/bin/ee-gcc', '-S', '-O2', '-G0', f'-I{mirror}/include', f'-I{mirror}/src',
                    os.path.basename(rel), '-o', obj + '.raw.s'], cwd=d, env=ENV, check=True, capture_output=True)
    subprocess.run([sys.executable, ROOT + '/tools/fix_sections.py', obj + '.raw.s', obj + '.fix.s'], check=True)
    subprocess.run([GCC + '/bin/ee-gcc', '-c', '-O2', '-G0', f'-Wa,-I{ROOT}/build/esc', '-x', 'assembler',
                    obj + '.fix.s', '-o', obj], cwd=d, env=ENV, check=True, capture_output=True)


def main():
    args = [a for a in sys.argv[1:] if a != '--write']
    src, func, line = args
    os.chdir(ROOT)
    import match
    rel = os.path.relpath(src, 'src')
    text = open(src, encoding='utf-8').read()
    if text.count(line + '\n') != 1:
        sys.exit('the declaration must occur once, on its own line')
    bare = text.replace(line + '\n', '')
    end = re.search(r'^[^\n;#]*\b' + func + r'\([^;{]*\)\s*\{', bare, re.M).start()
    pos = [m.start() for m in DEF.finditer(bare) if m.start() <= end][::-1]
    pos = pos[::max(1, len(pos) // 240)]
    texts = [text] + [bare[:p] + line + '\n' + bare[p:] for p in pos]
    subprocess.run([sys.executable, 'tools/sjis_src.py', 'include', 'src', '-o', 'build/esc'], check=True)
    jobs = max(1, min(9, (os.cpu_count() or 2) - 2))
    mirrors, free = [f'{ROOT}/build/e{i:02d}' for i in range(jobs)], Queue()
    with tempfile.TemporaryDirectory() as tmp:
        try:
            for m in mirrors:
                shutil.rmtree(m, ignore_errors=True)
                shutil.copytree('build/esc/include', m + '/include')
                shutil.copytree('build/esc/src', m + '/src', symlinks=True, ignore=headers_only)
                os.makedirs(os.path.dirname(f'{m}/src/{rel}'), exist_ok=True)
                free.put(m)

            def work(k):
                m = free.get()
                try:
                    compile_one(m, rel, texts[k], f'{tmp}/{k}.o')
                except subprocess.CalledProcessError:
                    return False    # the line is needed before this position
                finally:
                    free.put(m)
                return True

            with ThreadPoolExecutor(jobs) as pool:
                built = list(pool.map(work, range(len(texts))))
            good = []
            for k, ok in enumerate(built):
                if not ok:
                    continue
                out = io.StringIO()
                with contextlib.redirect_stdout(out):
                    match.match(src, func, '', '', False, obj=f'{tmp}/{k}.o', summary=True)
                if out.getvalue().startswith('MATCH'):
                    good.append(k)
        finally:
            for m in mirrors:
                shutil.rmtree(m, ignore_errors=True)
    print(f'{sum(built)} positions compiled, {len(good)} match')
    if 0 in good:
        print('the file matches as it is')
        return
    for k in good[:8]:
        print('before', bare[pos[k - 1]:].split('\n')[0])
    if good and '--write' in sys.argv:
        open(src, 'w', encoding='utf-8').write(texts[good[0]])
        print('wrote the first position to', src)


main()
