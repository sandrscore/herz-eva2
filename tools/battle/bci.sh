#!/bin/bash
cd /home/deck/eva2-decomp; S=/tmp/claude-1000/s/614999242243/scratchpad
tools/ok.sh | tail -1 | grep "BUILD OK (eva2 battle ending free mini title)" || { tail -5 build/ninja.log | cut -c1-300; exit 1; }
cmp disc/PROG/BATTLE.BIN build/prog/battle.bin && cmp disc/PROG/FREE.BIN build/prog/free.bin || exit 1
.venv/bin/python tools/pcheck.py battle | tail -1 | grep "^0 symbols" || exit 1
git add src/prog/battle config/prog/battle*.txt
git -c user.name=sandrscore -c user.email=32625012+sandrscore@users.noreply.github.com commit -q -m "$1

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>" -- src/prog/battle config/prog/battle.txt config/prog/battle_syms.txt config/prog/battle_undef.txt "${@:2}" && git log --oneline | head -1
.venv/bin/python tools/progress.py | grep "^battle"
