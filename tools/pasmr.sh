#!/bin/sh
# Compact assembly of an overlay's functions in an address range.
# usage: pasmr.sh NAME START END   (five-digit addresses, END exclusive)
cd "$(dirname "$0")/.." || exit 1
.venv/bin/python tools/pasm.py "$1" $(.venv/bin/python -c "
import sys; sys.path.insert(0, 'tools')
import pasm
lo, hi = 0x1f00000 + 0x$2, 0x1f00000 + 0x$3
print(*('%x' % a for a in sorted(pasm.functions('$1')) if lo <= a < hi))") -n 2>/dev/null |
    cut -c1-62 | grep -v "  ld \|sd ra"
