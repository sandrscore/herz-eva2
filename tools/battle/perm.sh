#!/bin/bash
# perm.sh SECONDS JOBS FUNC... : low priority permuters, reports results
cd /home/deck/eva2-decomp; S=/tmp/claude-1000/s/614999242243/scratchpad; T=$1; J=$2; shift 2
for f in "$@"; do ( timeout -k 5 $T nice -n 15 tools/permute.sh $f -j$J --stop-on-zero --best-only > $S/perm.$f.log 2>&1
 echo "$f base $(tr '\r' '\n' < $S/perm.$f.log | grep -a -o 'base score = [0-9]*' | tail -1) best $(ls build/permuter/$f | grep output | sort -t- -k2n | head -1)" ) & done; wait
