#!/bin/bash
# strs.sh TU FUNC... : own rodata strings, referenced D_ symbols, assert line numbers
tu=$1; shift
for f in "$@"; do
  s=asm/nonmatchings/$tu/$f.s
  echo "== $f: own=[$(grep -h 'asciz' $s | grep -v '""' | sed 's/.*asciz //' | tr '\n' ' ')] refs=[$(grep -o '%hi(D_[0-9A-F]*)' $s | sed 's/%hi(//;s/)//' | grep -v 'D_002158' | sort -u | tr '\n' ' ')] lines=[$(grep -B1 -A0 '%lo(D_00215840)' $s | grep -o 'addiu *\$[0-9]*, \$0, 0x[0-9A-F]*' | awk '{print $NF}' | tr '\n' ' ')]"
done
