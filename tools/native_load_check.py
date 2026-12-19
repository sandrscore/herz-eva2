#!/usr/bin/env python3
"""Check a completed load against the source save and compare both copied cards."""
import argparse
from pathlib import Path

# D_00333A30 and the on-card layout used by saveload.c.
STATE = 0x333A30
SIZE = 0x66EE8


def files(root):
    return {p.relative_to(root) for card in ("mc0", "mc1")
            for p in (root / card).rglob("*") if p.is_file()}


def check(source, run, ram, slot):
    if slot.is_absolute() or ".." in slot.parts or not slot.parts or slot.parts[0] not in ("mc0", "mc1"):
        raise ValueError("specify the save path relative to the original card pair")
    if source.resolve() == run.resolve():
        raise ValueError("expected a separate copy of the cards")
    save = (source / slot).read_bytes()
    if len(save) != SIZE or int.from_bytes(save[:4], "little") != 0x20030729:
        raise ValueError("expected a complete EVA2 save")
    if ram.stat().st_size != (32 << 20):
        raise ValueError("expected a 32 MiB RAM snapshot")
    with ram.open("rb") as stream:
        stream.seek(STATE)
        loaded = stream.read(SIZE)
    if len(loaded) != SIZE:
        raise ValueError("incomplete state in RAM snapshot")
    if loaded != save:
        diff = [i for i, (a, b) in enumerate(zip(loaded, save)) if a != b]
        raise ValueError(f"{len(diff)} state bytes differ, first at {STATE + diff[0]:#x}")
    before, after = files(source), files(run)
    if before != after:
        raise ValueError(f"card file added or removed: {min(before ^ after)}")
    for name in sorted(before):
        if (source / name).read_bytes() != (run / name).read_bytes():
            raise ValueError(f"card file changed: {name}")
    return len(before)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path, help="original directory containing mc0 and mc1")
    parser.add_argument("run", type=Path, help="replay directory containing copied cards")
    parser.add_argument("ram", type=Path, help="RAM captured on the loading-complete screen")
    parser.add_argument("slot", type=Path, help="save file relative to source, starting with mc0/ or mc1/")
    args = parser.parse_args()
    try:
        count = check(args.source, args.run, args.ram, args.slot)
    except (OSError, ValueError) as error:
        raise SystemExit(str(error))
    print(f"{SIZE} state bytes match at {STATE:#x}, {count} card files unchanged")
