#!/bin/bash
# tools/as.sh in.s out.o -- re-encode UTF-8 asm (splat decodes strings) to Shift-JIS, then assemble.
set -e
in=$1; out=$2
tmp="$out.sjis.s"
mkdir -p "$(dirname "$out")"
.venv/bin/python -c 'import sys; open(sys.argv[2],"wb").write(open(sys.argv[1],encoding="utf-8").read().encode("shift_jis"))' "$in" "$tmp"
tools/bin/mips-ps2-decompals-as -EL -march=r5900 -mabi=eabi -G0 -no-pad-sections -Iinclude -o "$out" "$tmp"
rm -f "$tmp"
