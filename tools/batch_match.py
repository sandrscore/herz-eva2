#!/usr/bin/env python3
"""Match status of every function defined in C in one source file.

usage: batch_match.py src/FILE.c [--cc CC] [--guarded]
Compile the source once using the same settings and comparison as match.py.
"""
import argparse
from collections import Counter
from contextlib import redirect_stdout
from io import StringIO
import os
from pathlib import Path
import re

from match import compiled_object, load_symbols, match, overlay_of, unit_cc


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("src")
    parser.add_argument("--cc", default=os.environ.get("EVA_CC"))
    parser.add_argument("--guarded", action="store_true", help="Only check C drafts with an assembly fallback")
    args = parser.parse_args()
    src = Path(args.src).read_text(encoding="utf-8")
    # A parameter list can span lines, but it cannot swallow the next definition.
    definitions = re.finditer(r"^[A-Za-z_][^;\n{]*?\b(\w+)\s*\([^;{}]*(\{\s*\}[ \t]*)?$", src, re.M)
    names = dict.fromkeys(m[1] for m in definitions)
    if args.guarded:
        fallbacks = set(re.findall(r'INCLUDE_ASM\("[^"]+",\s*(\w+)\);', src))
        names = [name for name in names if name in fallbacks]
    else:
        overlay = overlay_of(args.src)
        known = load_symbols(overlay) if overlay else {}
        names = [name for name in names
                 if name in known or re.search(r"_[0-9A-F]{8}$", name) or name.startswith("hh")]

    counts = Counter()
    if names:
        cc = args.cc or unit_cc(args.src)
        flags = os.environ.get("EVA_CFLAGS", "-O2 -G0")
        with compiled_object(args.src, cc, flags) as obj:
            for name in names:
                output = StringIO()
                try:
                    with redirect_stdout(output):
                        status = match(args.src, name, cc, flags, False, obj=obj, summary=True)
                except SystemExit:
                    status = "ERROR"
                counts[status] += 1
                diff = re.search(r"diff=(\d+)", output.getvalue())
                detail = f"diff={diff[1]}" if diff and status != "MATCH" else ""
                print(f"{status:13} {name:36} {detail}")
    print("summary:", dict(counts))


if __name__ == "__main__":
    main()
