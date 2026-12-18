#!/usr/bin/env python3
"""Inventory static game-to-library transfers and optionally probe a host C compiler."""
import argparse
import collections
import csv
from pathlib import Path
import re
import subprocess
import tomllib

ROOT = Path(__file__).resolve().parents[1]
GAME_START, LIB_START = 0x100008, 0x189998


def inventory(port, output):
    scan = (ROOT / "build/scan_asm/scan_text.s").read_text()
    labels = {int(addr, 16): name for name, addr in re.findall(
        r"^glabel (\w+)\n\s*/\* \w+ (\w+)", scan, re.M)}
    registry = (port / "ps2xRuntime/include/ps2_call_list.h").read_text()
    handlers = {}
    for kind, body in re.findall(r"#define PS2_(SYSCALL|STUB)_LIST\(X\)(.*?)(?=\n#define|\Z)", registry, re.S):
        for name in re.findall(r"\bX\((\w+)\)", body):
            handlers[name] = kind.lower()
    config = tomllib.loads((port / "eva2_export/config.toml").read_text())
    bindings = {}
    for stub in config["general"]["stubs"]:
        name, sep, addr = stub.partition("@")
        if sep:
            bindings[int(addr, 0)] = name

    sites = collections.defaultdict(list)
    indirect = 0
    for pc, raw, op in re.findall(r"/\* \w+ (\w+) (\w+) \*/\s+(jalr|jal|j)\b", scan):
        pc = int(pc, 16)
        if not GAME_START <= pc < LIB_START:
            continue
        if op == "jalr":
            indirect += 1
            continue
        target = (int.from_bytes(bytes.fromhex(raw), "little") & 0x3ffffff) << 2
        if target >= LIB_START:
            sites[target].append(f"{pc:08X}")
    counts = collections.Counter()
    with (output / "transfers.tsv").open("w") as f:
        writer = csv.writer(f, delimiter="\t", lineterminator="\n")
        writer.writerow(["target", "scan_label", "configured_stub", "registry", "sites", "source_pcs"])
        for addr, pcs in sorted(sites.items()):
            label = labels.get(addr, "")
            binding = bindings.get(addr, "")
            kind = handlers.get(binding or label, "")
            counts[kind or ("unresolved" if label else "outside scan labels")] += 1
            writer.writerow([f"{addr:08X}", label, binding, kind, len(pcs), " ".join(pcs)])
    print(f"{len(sites)} distinct direct targets at or above {LIB_START:#x}, {indirect} indirect jalr sites")
    print(dict(counts), "explicit address bindings:", len(sites.keys() & bindings.keys()))


def probe(cc, output):
    units = re.findall(r"^ \.text\s+(0x\w+)\s+0x\w+ build/src/(\S+)\.o$",
                       (ROOT / "build/eva2.map").read_text(), re.M)
    paths = sorted({f"src/{name}.c" for addr, name in units if 0x100000 <= int(addr, 16) < LIB_START})
    if not paths:
        raise ValueError("No game sources found in link map")
    print(subprocess.check_output([cc, "--version"], text=True).splitlines()[0])
    counts = collections.Counter()
    with (output / "host.tsv").open("w") as f:
        writer = csv.writer(f, delimiter="\t", lineterminator="\n")
        writer.writerow(["unit", "status", "first_diagnostic"])
        for path in paths:
            result = subprocess.run([cc, "-std=gnu11", "-DM2CTX", "-Iinclude", "-fsyntax-only", path],
                                    cwd=ROOT, capture_output=True, text=True, errors="replace")
            status = "error" if result.returncode else "warnings" if result.stderr else "clean"
            counts[status] += 1
            msg = next((line for line in result.stderr.splitlines() if "error:" in line or
                        (not result.returncode and "warning:" in line)), result.stderr[:160])
            writer.writerow([path, status, msg.strip()])
    print(len(paths), "game translation units", dict(counts))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", type=Path, default=ROOT.parent / "PS2Recomp")
    parser.add_argument("--cc", help="also run a syntax-only host probe, e.g. gcc")
    args = parser.parse_args()
    out = ROOT / "build/native-audit"
    out.mkdir(parents=True, exist_ok=True)
    inventory(args.port, out)
    if args.cc:
        probe(args.cc, out)
