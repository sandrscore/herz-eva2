#!/usr/bin/env python3
"""Compare EVA2 rand traces, including changes in who consumes each draw."""
import argparse
from bisect import bisect_right
from collections import Counter
from pathlib import Path
from typing import NamedTuple


class Draw(NamedTuple):
    total: int
    ra: int
    caller: int
    renderer: int
    wide: int
    value: int
    tick: int
    cycles: int


def call_site(draw):
    # The only direct rand callers are the main loop, the RNG wrapper
    # and HahiGModelDraw. The latter two stay recompiled, so kResume in
    # the RA column identifies the native main loop. A kResume in the
    # wrapper caller column does not identify the native caller.
    return (0x1069D4 if draw.ra == 0x1657EC else draw.ra, draw.caller)


def read_trace(path):
    draws = []
    with path.open() as stream:
        for number, line in enumerate(stream, 1):
            if line.startswith("#") or not line.strip():
                continue
            if not line.endswith("\n"):  # bounded runs can stop mid-record
                break
            fields = line.split()
            if len(fields) != 8:
                raise ValueError(f"{path}:{number}: incomplete draw")
            bases = (10, 16, 16, 10, 10, 16, 10, 10)
            draws.append(Draw(*(int(x, base) for x, base in zip(fields, bases))))
    if not draws:
        raise ValueError(f"{path}: empty trace")
    return draws


def read_pad(path):
    ticks, states = [], []
    with path.open() as stream:
        for number, line in enumerate(stream, 1):
            if line.startswith("#") or not line.strip():
                continue
            if not line.endswith("\n"):
                break
            fields = line.split()
            if len(fields) != 7:
                raise ValueError(f"{path}:{number}: expected tick and six pad bytes")
            tick = int(fields[0])
            if ticks and tick < ticks[-1]:
                raise ValueError(f"{path}:{number}: pad tick went backwards")
            ticks.append(tick)
            states.append(bytes(int(x, 16) for x in fields[1:]))
    if not ticks:
        raise ValueError(f"{path}: empty pad recording")
    return ticks, states


def face_presses(path):
    """Guest-visible Cross/Circle down edges in recording order."""
    previous = 0xFF
    for tick, state in zip(*read_pad(path)):
        pressed = previous & ~state[1] & 0x60
        if pressed:
            yield tick, pressed
        previous = state[1]


def compare_buttons(source, recorded):
    # Stop at the first different button. Pairing later presses by ordinal
    # would silently assign a missed press to the next dialogue box.
    count = 0
    delta = None
    for (a, expected), (b, actual) in zip(face_presses(source), face_presses(recorded)):
        if expected != actual:
            print(f"Button order differs at source tick {a}, replay tick {b}")
            break
        count += 1
        if delta is None or abs(b - a - delta) >= 15:
            delta = b - a
            print(f"  Press {count}: source {a}, replay {b}, shift {delta:+d} ticks")
    print(f"Common Cross/Circle prefix: {count} presses")


def sample_pad(path, draws):
    """Last guest-visible state by the end of each main loop draw's VBlank.

    Pad reads and draws within the same tick have no shared sequence number.
    The sample therefore cannot prove what an individual update consumed.
    """
    ticks, states = read_pad(path)
    samples = []
    for d in draws:
        if call_site(d)[0] == 0x1069D4:
            end = bisect_right(ticks, d.tick)
            samples.append((d.tick, states[end-1] if end else None))
    return samples


def compare_pad(ref, run, start, stop):
    end = min(stop, len(ref), len(run))
    if end <= start:
        raise ValueError("no common main loop samples in the requested interval")
    different = buttons = unknown = 0
    for i in range(start, end):
        ta, a = ref[i]
        tb, b = run[i]
        if a is None or b is None:
            unknown += 1
        elif a != b:
            different += 1
            if a[:2] != b[:2]:
                buttons += 1
                if buttons <= 3:
                    print(f"  loop {i}: ref tick {ta} {a.hex()}, run tick {tb} {b.hex()}")
    print(f"Main loop samples [{start}, {end}): {different} different, "
          f"{buttons} with button differences, {unknown} unknown")


def bursts(draws, start):
    """Indices of renderer activity following at least one idle interval."""
    for i in range(max(2, start), len(draws)):
        if draws[i].renderer > draws[i - 1].renderer == draws[i - 2].renderer:
            yield i


def compare_bursts(ref, run, start):
    # The wrapper caller is read from an EE stack slot. Native callers can
    # leave unrelated data there, so keep all non-overlay wrappers together.
    def origin(d):
        if call_site(d)[0] == 0x1069D4:
            return "main loop"
        if d.ra == 0x10CC14 and 0x1F00000 <= d.caller < 0x2000000:
            return f"overlay {d.caller:08x}"
        return f"other via {d.ra:08x}"

    number = 0
    for number, (a, b) in enumerate(zip(bursts(ref, start), bursts(run, start)), 1):
        print(f"Renderer burst {number}: ref {a} (tick {ref[a].tick}), run {b} (tick {run[b].tick})")
        left = Counter(map(origin, ref[start:a]))
        right = Counter(map(origin, run[start:b]))
        for key in sorted(left.keys() | right.keys()):
            if left[key] != right[key]:
                print(f"  {key}: {left[key]} -> {right[key]} ({right[key]-left[key]:+d})")
        if number == 2:
            break
    if number < 2:
        print(f"Only {number} paired renderer bursts from index {start}")


def post_battle_ticks(draws):
    """Locate the tutorial's last 0x1F31770 battle draw followed by a FREE.BIN draw."""
    battle_tick = None
    for d in draws:
        if d.ra != 0x10CC14:
            continue
        if d.caller == 0x1F31770:
            battle_tick = d.tick
        elif d.caller == 0x1F760E0 and battle_tick is not None:
            return battle_tick, d.tick
    return None


def compare(ref, run):
    n = min(len(ref), len(run))
    print(f"Logged draws: reference {len(ref)}, run {len(run)}. Indices start at zero.")
    for label, key in [('call site', call_site),
                       ('renderer count', lambda d: d.renderer),
                       ('value', lambda d: d.value)]:
        at = next((i for i in range(n) if key(ref[i]) != key(run[i])), None)
        if at is None:
            print(f"{label}: equal through {n} draws")
            continue
        print(f"First {label} difference at {at}")
        for name, trace in [('ref', ref), ('run', run)]:
            d = trace[at]
            print(f"  {name} tick={d.tick} ra={d.ra:08x} caller={d.caller:08x} "
                  f"renderer={d.renderer} total={d.total} value={d.value:08x}")
        if label == 'value':
            counts = [Counter(call_site(d)[0] for d in trace[:at]) for trace in (ref, run)]
            for ra in sorted(counts[0].keys() | counts[1].keys()):
                print(f"  preceding calls via {ra:08x}: {counts[0][ra]} -> {counts[1][ra]}")


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('reference', type=Path)
    parser.add_argument('runs', nargs='+', type=Path)
    parser.add_argument('--require-post-battle', action='store_true',
                        help='fail if any tutorial run lacks the transition into FREE.BIN')
    parser.add_argument('--bursts-from', type=int, metavar='INDEX',
                        help='compare cumulative call counts up to the next two renderer bursts')
    parser.add_argument('--buttons', type=Path, metavar='PAD',
                        help='compare recorded Cross/Circle press timing to the original pad file')
    parser.add_argument('--pad-loops', type=int, nargs=2, metavar=('START', 'STOP'),
                        help='compare sibling pad files at main loop ticks, zero-based, stop exclusive')
    args = parser.parse_args()
    if args.pad_loops and not 0 <= args.pad_loops[0] < args.pad_loops[1]:
        parser.error('expected 0 <= START < STOP')
    if args.bursts_from is not None and args.bursts_from < 0:
        parser.error('INDEX must be nonnegative')
    ref = read_trace(args.reference)
    if args.pad_loops:
        ref_pad = sample_pad(args.reference.with_name("pad"), ref)
    missing = []
    for path in args.runs:
        print(path)
        run = read_trace(path)
        compare(ref, run)
        if args.buttons:
            compare_buttons(args.buttons, path.with_name("pad"))
        if args.require_post_battle:
            ticks = post_battle_ticks(run)
            if ticks is None:
                missing.append(str(path))
            else:
                print(f"Battle marker at tick {ticks[0]}, FREE.BIN at tick {ticks[1]}")
        if args.bursts_from is not None:
            compare_bursts(ref, run, args.bursts_from)
        if args.pad_loops:
            compare_pad(ref_pad, sample_pad(path.with_name("pad"), run), *args.pad_loops)
    if missing:
        raise SystemExit("Missing post-battle transition in " + ", ".join(missing))
