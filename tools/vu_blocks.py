#!/usr/bin/env python3
"""Make C of the stretches of vertex programs in native/desktop/vu_blocks.txt, for native/desktop/vu.c.

Each line there is one stretch, a list of steps as `describe` in vu.c writes them:
NAME,s,t,lane,n,a,b,d,mask. a, b and d are places in the unit's registers (register * 4 + part),
q, i, or a factor of ITOF and FTOI. The compiled ones are found by the hash of that text. A stretch
that is not in the file runs in the interpreter, about four times slower, with the same results.

To add what is missing, play or replay with `eva2 --vu-blocks FILE`, then
    tools/vu_blocks.py --add FILE
"""
import argparse
import re
from pathlib import Path

LIST = Path("native/desktop/vu_blocks.txt")
ACC, TRASH = 32, 33
SCALES = [1, 16, 4096, 32768]
ARITHMETIC = {"ADD": "_mm_add_ps({a}, {b})", "SUB": "_mm_sub_ps({a}, {b})", "MUL": "_mm_mul_ps({a}, {b})",
              "MADD": "_mm_add_ps(v32, _mm_mul_ps({a}, {b}))", "MSUB": "_mm_sub_ps(v32, _mm_mul_ps({a}, {b}))"}
CROSS = "_mm_mul_ps(_mm_shuffle_ps({a}, {a}, _MM_SHUFFLE(3, 0, 2, 1)), _mm_shuffle_ps({b}, {b}, _MM_SHUFFLE(3, 1, 0, 2)))"
INTEGER = {"SUM": "+", "DIFFERENCE": "-", "AND": "&", "OR": "|"}
IF = {"IF_EQ": "i{s} == i{t}", "IF_NE": "i{s} != i{t}", "IF_LT": "(short)i{s} < 0", "IF_GT": "(short)i{s} > 0",
      "IF_LE": "(short)i{s} <= 0", "IF_GE": "(short)i{s} >= 0"}


def fnv(text):
    value = 0xCBF29CE484222325
    for c in text.encode():
        value = (value ^ c) * 0x100000001B3 & (1 << 64) - 1
    return value


def function(text):
    out, floats, ints, wrote, wrote_ints = [], set(), set(), set(), set()
    macs = clips = 0
    uses, sets = set(), set()   # of q and i

    def vector(place):
        assert int(place) % 4 == 0, text
        floats.add(int(place) // 4)
        return f"v{int(place) // 4}"

    def one(place):             # as four equal parts
        if place in "qi":
            uses.add(place)
            return f"_mm_set1_ps({place})"
        if place[0] in "ud":
            n = SCALES[int(place[1])]
            return f"_mm_set1_ps({n}.0f)" if place[0] == "u" else f"_mm_set1_ps(1 / {n}.0f)"
        r, k = divmod(int(place), 4)
        floats.add(r)
        return f"_mm_shuffle_ps(v{r}, v{r}, {k * 0x55})"

    def scalar(place):
        return f"_mm_cvtss_f32({one(place)})"

    def integer(n, write=False):
        ints.add(n)
        if write:
            wrote_ints.add(n)
        return f"i{n}"

    def store(place, value, mask, part):
        to = vector(place)
        wrote.add(int(place) // 4)
        out.append(f"{to} = PART({mask}, {to}, {value});" if part else f"{to} = {value};")

    for step in text.split():
        name, s, t, lane, n, a, b, d, mask = step.split(",")
        s, t, lane, n, mask = int(s), int(t), int(lane), int(n), int(mask)
        part = name.endswith("_PART")
        name = name.removesuffix("_PART")
        base, _, second = name.rpartition("_")
        if second in ("ONE", "VEC"):
            values = {"a": vector(a), "b": one(b) if second == "ONE" else vector(b)}
            if base in ("MADD", "MSUB"):
                floats.add(ACC)
            if base in ARITHMETIC:
                value = f"IN_RANGE({ARITHMETIC[base].format(**values)})"
            else:
                value = f"_mm_{'max' if base == 'MAX' else 'min'}_ps({values['a']}, {values['b']})"
            store(d, value, mask, part)
        elif name == "ABS":
            store(d, f"_mm_andnot_ps(_mm_set1_ps(-0.0f), {vector(a)})", mask, part)
        elif name == "ITOF":
            store(d, f"_mm_mul_ps(_mm_cvtepi32_ps(_mm_castps_si128({vector(a)})), {one(b)})", mask, part)
        elif name == "FTOI":
            store(d, f"to_int(_mm_mul_ps({vector(a)}, {one(b)}))", mask, part)
        elif name in ("OPMULA", "OPMSUB"):
            cross = CROSS.format(a=vector(a), b=vector(b))
            floats.add(ACC)
            store(d, f"IN_RANGE({cross if name == 'OPMULA' else f'_mm_sub_ps(v32, {cross})'})", mask, part)
        elif name == "LOAD":
            store(d, f"DATA({integer(s)} + {n})", mask, part)
        elif name == "STORE":
            place = f"({integer(t)} + {n}) & words"
            value = vector(a)
            out.append(f"_mm_store_ps(data[{place}], {f'PART({mask}, DATA(i{t} + {n}), {value})' if part else value});")
        elif name == "LOAD_NEXT":
            if n < 0 and s:
                out.append(f"{integer(s, True)}--;")
            store(d, f"DATA({integer(s)})", mask, True)
            if n > 0 and s:
                out.append(f"{integer(s, True)}++;")
        elif name == "STORE_NEXT":
            if n < 0 and t:
                out.append(f"{integer(t, True)}--;")
            out.append(f"_mm_store_ps(data[{integer(t)} & words], PART({mask}, DATA(i{t}), {vector(a)}));")
            if n > 0 and t:
                out.append(f"{integer(t, True)}++;")
        elif name == "MOVE":
            store(d, vector(a), mask, part)
        elif name == "TURN":
            store(d, f"_mm_shuffle_ps({vector(a)}, {vector(a)}, _MM_SHUFFLE(0, 3, 2, 1))", mask, part)
        elif name == "CLIP":
            clips += 1
            out.append(f"const unsigned c{clips} = clip_now = clip(clip_now, {vector(a)}, {one(str(int(b) + 3))}, vu->keep_all);")
        elif name == "SET_CLIP":
            clips += 1
            out.append(f"const unsigned c{clips} = clip_now = {n};")
        elif name == "TEST_CLIP":
            old = f"c{clips - lane + 1}" if lane <= clips else f"run->clip[(run->clips - {lane - clips}) & 7]"
            out.append(f"{integer(1, True)} = ({old} & {n}) != 0;")
        elif name == "MAC":
            macs += 1
            out.append(f"const __m128 m{macs} = _mm_and_ps(MASK({mask}), {vector(a)}), z{macs} = "
                       f"_mm_and_ps(MASK({mask}), _mm_cmpeq_ps({vector(a)}, _mm_setzero_ps()));")
        elif name == "TEST_MAC":
            k = macs - lane + 1
            old = f"flags(z{k}, m{k})" if k > 0 else f"old_flags(run, {lane - macs})"
            out.append(f"{integer(t, True)} = {integer(s)} & {old};")
        elif name == "SET_Q":
            sets.add("q")
            out.append("q = q_next;")
        elif name == "SET_I":
            sets.add("i")
            out.append(f"i = number({n});")
        elif name == "LOAD_INT":
            out.append(f"{integer(t, True)} = ((const unsigned short *)data[({integer(s)} + {n}) & words])[{lane}];")
        elif name == "STORE_INT":
            for k in range(4):
                if lane & 8 >> k:
                    out.append(f"((unsigned *)data[({integer(s)} + {n}) & words])[{k}] = {integer(t)};")
        elif name == "TO_INT":
            r, k = divmod(int(a), 4)
            floats.add(r)
            out.append(f"{integer(t, True)} = _mm_extract_epi16(_mm_castps_si128(v{r}), {k * 2});")
        elif name == "FROM_INT":
            store(d, f"_mm_castsi128_ps(_mm_set1_epi32((short){integer(s)}))", mask, True)
        elif name in ("DIVIDE", "DIVIDE_ROOT"):
            out.append(f"q_next = divide({scalar(a)}, {scalar(b)}, {int(name == 'DIVIDE_ROOT')});")
        elif name == "ROOT":
            out.append(f"q_next = sqrtf(fabsf({scalar(b)}));")
        elif name == "SET_INT":
            out.append(f"{integer(t, True)} = {n};")
        elif name in ("TOP", "ITOP"):
            out.append(f"{integer(t, True)} = vu->{name.lower()};")
        elif name == "KICK":
            out.append(f"vu->kick(vu, {integer(s)} & words);")
        elif name == "ADD_INT":
            out.append(f"{integer(t, True)} = {integer(s)} + {n};")
        elif name in INTEGER:
            out.append(f"{integer(lane, True)} = {integer(s)} {INTEGER[name]} {integer(t)};")
        elif name == "JUMP":
            out.append(f"run->target = {integer(s)}, taken = true;")
        elif name in IF:
            integer(s), integer(t)
            out.append(f"taken = {IF[name].format(s=s, t=t)};")
        elif name == "END":
            keep = macs if n else 0
        else:
            raise SystemExit(f"{LIST}: unknown step {name}")

    before = [f"__m128 v{r} = _mm_load_ps(vu->vf[{r}]);" for r in sorted(floats)]
    before += [f"unsigned short i{r} = vu->vi[{r}];" for r in sorted(ints)]
    before += [f"float {r} = vu->{r};" for r in "qi" if r in uses | sets]
    after = [f"_mm_store_ps(vu->vf[{r}], v{r});" for r in sorted(wrote) if r != TRASH]
    after += [f"vu->vi[{r}] = i{r};" for r in sorted(wrote_ints)]
    after += [f"vu->{r} = {r};" for r in "qi" if r in sets]
    if clips:
        after += [f"run->clip[(run->clips + {k - 1}) & 7] = c{k};" for k in range(max(1, clips - 7), clips + 1)]
        after += [f"run->clips += {clips}, run->clip_now = clip_now;"]
    if keep:
        after += [f"run->mac[(run->macs + {k - 1}) & 7].flags = m{k}, run->mac[(run->macs + {k - 1}) & 7].zero = z{k};"
                  for k in range(max(1, keep - 4), keep + 1)]
        after += [f"run->macs += {keep};"]
    head = ["float (*const data)[4] = vu->data;", "const unsigned words = vu->words - 1;", "bool taken = false;"]
    head += ["unsigned clip_now = run->clip_now;"] if clips else []
    if any("q_next" in line for line in out):
        head += ["float q_next = run->q_next;"]
        after += ["run->q_next = q_next;"]
    unused = [] if re.search(r"\bdata\b|DATA", " ".join(out)) else ["(void)data;"]
    unused += [] if re.search(r"\bwords\b|DATA", " ".join(out)) else ["(void)words;"]
    return head + unused + before + out + after + ["return taken;"]


def texts(path):
    return sorted({line for line in path.read_text().splitlines() if line})


def source():
    """What vu.c includes as vu_made.inc"""
    out, table = [], []
    for text in texts(LIST):
        name = f"{fnv(text):016x}"
        out += [f"static bool made_{name}(Vu *vu, Run *run)", "{", *("    " + line for line in function(text)), "}", ""]
        table.append(f"    {{0x{name}, made_{name}}},")
    return "\n".join([*out, "static const struct { unsigned long long hash; Made *run; } made[] = {", *table, "    {0, NULL}", "};", ""])


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--add", type=Path, nargs="+", required=True, help="files that eva2 --vu-blocks made")
    args = parser.parse_args()
    known = set(texts(LIST)) if LIST.exists() else set()
    new = known.union(*(texts(p) for p in args.add))
    for text in new - known:
        function(text)
    LIST.write_text("".join(t + "\n" for t in sorted(new)))
    print(f"{len(new) - len(known)} new, {len(new)} in all")
