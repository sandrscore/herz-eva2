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


def fallbacks(port, output, module, sites):
    """Static exceptions to the live 'all' selection, before dynamic hooks."""
    assembly = {0x100008: "startup", 0x1001C8: "startup", 0x1001D0: "startup",
                0x13C0D4: "save context", 0x13C18C: "restore context"}
    reasons = {}
    for line in (module / "report.txt").read_text().splitlines():
        if line.startswith("recompiled\t"):
            _, _, name, reason = line.split("\t")
            reasons[name] = reason
    source = (port / "ps2xRuntime/src/lib/eva2_native.cpp").read_text()
    match = re.search(r"kInspected\[\]\s*=\s*\{([^}]*)\}", source)
    if not match:
        raise ValueError("Cannot identify kInspected in eva2_native.cpp")
    inspected = {int(x, 16) for x in re.findall(r"0x[0-9a-fA-F]+", match[1])}
    counts = collections.Counter()
    with (output / "fallbacks.tsv").open("w") as f:
        writer = csv.writer(f, delimiter="\t", lineterminator="\n")
        writer.writerow(["target", "function", "reason", "sites", "source_pcs"])
        for line in (module / "game.tsv").read_text().splitlines():
            if line.startswith("#"):
                continue
            guest, native, _, name = line.split("\t")
            addr = int(guest, 16)
            if not GAME_START <= addr < LIB_START:
                continue
            if not int(native, 16):
                reason = reasons.get(name, assembly.get(addr, "unclassified"))
            elif addr in inspected:
                reason = "inspected by runtime"
            else:
                continue
            pcs = sites.get(addr, [])
            writer.writerow([guest, name, reason, len(pcs), " ".join(pcs)])
            counts[reason.split(" 0x")[0]] += 1
    print(sum(counts.values()), "static game fallbacks:", dict(counts))


def inventory(port, output, module=None):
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
        if target >= GAME_START:
            sites[target].append(f"{pc:08X}")
    if module:
        fallbacks(port, output, module, sites)
    sites = {addr: pcs for addr, pcs in sites.items() if addr >= LIB_START}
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
    parser.add_argument("--module", type=Path, help="also inventory fallbacks from a native build directory")
    args = parser.parse_args()
    out = ROOT / "build/native-audit"
    out.mkdir(parents=True, exist_ok=True)
    inventory(args.port, out, args.module)
    if args.cc:
        probe(args.cc, out)
