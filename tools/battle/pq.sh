#!/bin/bash
# pq.sh SECONDS WORKERS UNIT:FUNC... : queue of low priority permuters (2 threads each); keeps the best
cd /home/deck/eva2-decomp; S=/tmp/claude-1000/s/614999242243/scratchpad; T=$1; W=$2; shift 2
job(){ u=${1%%:*}; f=${1#*:}; [ -z "$KEEP" ] && { rm -rf build/permuter/$f; .venv/bin/python tools/permute_setup.py src/prog/free/$u.c $f > $S/pq.$f.set 2>&1; }
 timeout -k 5 $T nice -n 15 tools/permute.sh $f -j2 --stop-on-zero --best-only > $S/perm.$f.log 2>&1
 echo "$f base $(tr '\r' '\n' < $S/perm.$f.log | grep -a -o 'base score = [0-9]*' | tail -1) best $(ls build/permuter/$f | grep output | sort -t- -k2n | head -1)" >> $S/pq.out; }
export -f job; export S T KEEP
printf '%s\n' "$@" | xargs -P $W -I{} bash -c 'job {}'
