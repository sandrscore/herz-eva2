#!/bin/bash
# tools/md.sh NAME UNIT FUNC_SUFFIX... [-LINES]: only the differing lines of overlay functions, side by side.
n=$1; u=$2; shift 2; max=40
case "${!#}" in -[0-9]*) max=${!##-}; set -- "${@:1:$#-1}" ;; esac
for f in "$@"; do
    case $f in [0-9A-F][0-9A-F][0-9A-F][0-9A-F][0-9A-F]) f=func_${n}_01F$f ;; esac
    .venv/bin/python tools/match.py "src/prog/$n/$u.c" "$f" 2>&1 | grep '@\|!!\|rror' | sed 's/^!! 01f//; s/ *\[ee-gcc.*//; s/  *$//; s/   */  /g' | head -$((max + 1))
done
