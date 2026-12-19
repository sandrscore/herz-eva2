#!/bin/bash
# tools/pm.sh NAME UNIT...: regenerate prototypes, then batch_match the units, listing what does not match.
n=$1; shift
python3 tools/pgen.py "$n" > /dev/null
for u in "$@"; do
    echo "== $u"
    .venv/bin/python tools/batch_match.py "src/prog/$n/$u.c" 2>&1 | grep -v "^MATCH\|warning\|In function\|At top level\|^ *from\|included from" | cut -c1-150 | awk '/^(SHAPE|DIFF|summary|ERROR)/ || n++ < 6'
done
