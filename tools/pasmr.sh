#!/bin/sh
# Compact assembly of an overlay's remaining functions in an address range.
# usage: pasmr.sh NAME START END   (five-digit addresses, END exclusive)
cd "$(dirname "$0")/.." || exit 1
set -- "$1" $(printf '%d %d' "0x$2" "0x$3")
.venv/bin/python tools/pasm.py "$1" $(grep -ho "^nonmatching func_$1_01F[0-9A-F]*" asm/prog/"$1"/scan.s | sed 's/.*_01F/1f/' |
    while read -r a; do n=$((0x$a - 0x1f00000)); [ $n -ge "$2" ] && [ $n -lt "$3" ] && echo "$a"; done) -n 2>/dev/null |
    cut -c1-62 | grep -v "  ld \|sd ra"
