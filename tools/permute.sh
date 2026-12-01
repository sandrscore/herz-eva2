#!/bin/bash
# tools/permute.sh FUNC [permuter args...]  -- run decomp-permuter on build/permuter/FUNC
R="$(cd "$(dirname "$0")/.." && pwd)"
f=$1; shift
PATH="$R/tools/shim:$PATH" exec "$R/.venv/bin/python" "$R/tools/decomp-permuter/permuter.py" "$R/build/permuter/$f" "$@"
