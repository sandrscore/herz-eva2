#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 600: noticing what somebody near is doing with another person, and remembering it. */

typedef struct Near {
    int cid;
    int dist;
} Near;

typedef struct Reaction {
    unsigned char kind;             /* of memory */
    unsigned char power;
} Reaction;

/* Column of D_free_01F7D8D0 by event number; 11: not worth noticing. */
signed char D_free_01F7D508[968] = {
    11, 11, 0, 0, 6, 0, 0, 0, 5, 0, 0, 6, 0, 6, 9, 0, 6, 3, 7, 0, 0, 0,
    0, 0, 0, 2, 4, 2, 6, 0, 9, 0, 2, 0, 2, 3, 0, 9, 2, 0, 0, 6, 0, 4,
    8, 0, 8, 0, 0, 0, 0, 0, 0, 0, 8, 10, 6, 0, 6, 6, 9, 4, 8, 6, 6, 4,
    0, 0, 9, 6, 6, 5, 6, 6, 6, 7, 9, 6, 7, 3, 0, 6, 6, 0, 6, 0, 2, 0,
    0, 0, 0, 7, 0, 7, 0, 0, 0, 0, 7, 7, 7, 7, 6, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 9, 0, 9, 0, 0, 0, 2, 4, 0, 7, 2, 0, 9, 0, 2, 0,
    2, 2, 2, 2, 2, 9, 10, 6, 9, 9, 4, 8, 8, 4, 0, 4, 4, 4, 4, 4, 4, 4,
    4, 4, 4, 6, 0, 0, 2, 0, 0, 2, 0, 0, 0, 0, 0, 2, 0, 0, 0, 2, 2, 8,
    4, 0, 4, 0, 0, 0, 0, 4, 8, 9, 6, 4, 6, 0, 6, 0, 0, 8, 0, 0, 3, 0,
    6, 6, 0, 0, 0, 0, 0, 0, 8, 0, 11, 0, 6, 6, 11, 0, 11, 11, 11, 0, 6, 2,
    4, 0, 0, 11, 11, 0, 0, 0, 0, 0, 6, 0, 0, 4, 2, 3, 0, 0, 0, 11, 11, 11,
    0, 8, 8, 0, 9, 0, 1, 2, 4, 3, 11, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0,
    0, 6, 0, 0, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 9, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 3, 8, 9, 9, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 11, 11, 11, 11, 11, 11, 11, 11, 0, 0, 11,
    11, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 3, 0, 0,
    0, 0, 0, 0, 0, 0, 4, 4, 10, 0, 3, 0, 5, 8, 9, 4, 8, 8, 8, 9, 2, 2,
    2, 9, 0, 0, 4, 0, 0, 0, 4, 0, 6, 6, 0, 0, 6, 5, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 4, 8, 6, 5, 9, 6, 0,
    0, 5, 0, 4, 6, 8, 0, 2, 8, 0, 2, 8, 0, 2, 8, 0, 2, 8, 0, 2, 8, 0,
    2, 8, 0, 2, 8, 0, 2, 8, 0, 2, 8, 0, 2, 8, 0, 2, 8, 0, 2, 8, 0, 2,
    8, 0, 2, 8, 0, 2, 8, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 6, 3, 0, 0, 6,
    0, 0, 0, 6, 0, 0, 6, 0, 0, 6, 0, 0, 6, 0, 0, 6, 0, 0, 6, 0, 0, 6,
    0, 0, 6, 0, 8, 6, 4, 0, 0, 0, 0, 0, 2, 2, 4, 2, 9, 0, 3, 0, 0, 0,
    0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 11, 0, 0, 0, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 11, 0, 0, 0, 0, 11, 0, 0, 6, 0, 11, 11, 11, 11, 11, 6,
    6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 6, 2, 0, 0, 2, 0, 0, 2, 2, 2, 0, 0, 3, 2, 2, 0, 0, 0, 0, 0,
    11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 0, 8, 0, 2, 0, 0, 0, 0, 0, 2,
    0, 0, 0, 9, 10, 0, 0, 0, 4, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    6, 0, 0, 0, 3, 0, 0, 0, 0, 2, 2, 0, 0, 9, 2, 0, 9, 0, 9, 4, 3, 11,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 11, 0, 6, 0, 0, 0, 11, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 11, 11, 0, 0, 0, 0, 0, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 4, 0, 0, 0, 0, 2, 0, 2, 0, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0,
    0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 5, 3, 5, 5, 3, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 11, 0,
    0, 0, 0, 0, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 11, 11, 11, 11, 11, 0, 11, 11, 11, 11, 11, 11, 11,
    11, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* By relation (good, neutral, bad). */
Reaction D_free_01F7D8D0[3][11] = {
    {{22, 10}, {5, 17}, {10, 12}, {29, 17}, {27, 12}, {27, 17}, {32, 12}, {6, 12}, {32, 12}, {32, 12}, {32, 12}},
    {{22, 5}, {2, 12}, {22, 7}, {27, 12}, {32, 7}, {32, 12}, {31, 7}, {7, 7}, {33, 7}, {33, 7}, {33, 7}},
    {{22, 5}, {35, 20}, {31, 12}, {28, 20}, {31, 12}, {35, 20}, {31, 12}, {40, 12}, {28, 12}, {31, 12}, {31, 12}},
};

int func_free_01F152C8(const void *a, const void *b)
{
    return ((Near *)a)->dist - ((Near *)b)->dist;
}

/* Whom cid could notice, nearest first. */
int func_free_01F152D8(int cid, int *list)
{
    Near *near = func_0014A420(CP_MAX * sizeof(Near));
    int n = 0;
    int i, j;

    for (i = CP_SHINJI; i < CP_MAX; i++) {
        int d;
        Im *im;

        if (cid == i || func_00167FB8(i) || !func_free_01F4F248(cid, i))
            continue;
        d = func_free_01F4BD50(cid, i);
        if (d < 0)
            continue;
        im = func_free_01F31348(i, "im0600_target_list");
        if (im->pas == i || im->number < 2 || D_free_01F7D508[im->number] >= 11)
            continue;
        near[n].cid = i;
        near[n].dist = d;
        n++;
    }
    if (n > 1)
        func_001BD2D8(near, n, sizeof(Near), func_free_01F152C8);
    for (j = 0; j < n; j++)
        list[j] = near[j].cid;
    func_0014A530(near);
    return n;
}

/* Whether cid cares. */
int func_free_01F15458(int cid, int other)
{
    int n = 1;
    int range = 64;
    int v = func_00152BC8(cid);
    int emo;
    Mem *m;

    if (v >= 30 && v < 70)
        range = 32;
    v = func_00152CB0(cid, other);
    if (v >= 1000)
        n = 2;
    if (v >= 2000)
        n *= 2;
    emo = func_001582F0(other);
    if (func_001582A8(other, emo) >= 30)
        n *= 2;
    if (func_001582A8(other, emo) >= 50)
        n *= 2;
    if (func_001582A8(other, emo) >= 60)
        n *= 2;
    m = func_0015F3A8(cid, other);
    if (m) {
        int dt = func_0015ABD0() - m->time;

        if (dt < 10)
            range *= 10;
        if (dt < 3)
            range *= 10;
    }
    if (range / n > 10)
        return 0;
    return func_0010CC00(range) < n;
}

int func_free_01F155B0(int cid)
{
    int list[CP_MAX];
    int hit[CP_MAX];
    int n = 0;
    int num = func_free_01F152D8(cid, list);
    int i;

    for (i = 0; i < num; i++) {
        int other = list[i];

        if (func_free_01F15458(cid, other))
            hit[n++] = other;
    }
    if (n > 0)
        return hit[func_0010CC00(n)];
    return -1;
}

/* Row of D_free_01F7D8D0. */
static inline int relation(int v)
{
    if (v >= 300)
        return 0;
    if (v > -300)
        return 1;
    return 2;
}

/* Strong feelings either way make the wave swing. */
static inline float wave(int v)
{
    return func_001B51E8((v - 1500.0f) * 3.14159265358979323846 / 3000.0);
}

Mem *func_free_01F15668(int cid, int other)
{
    Im *im = func_free_01F31348(other, "target_memory_make");
    int v = func_00152CB0(cid, other);
    int rel = relation(v);
    int col = D_free_01F7D508[im->number];
    Reaction *r = &D_free_01F7D8D0[rel][col];
    int power = r->power;
    float f = wave(v);
    Mem *m;

    m = func_001579C8(cid, -1, 0, im->act, im->pas, im->number, r->kind,
                      (f + 1.0f) * 250.0f * power / 10.0f);
    func_001433A8("--------------- im0600 target im%04d\n", im->number);
    return m;
}

void func_free_01F157E8(Im *im)
{
    int cid = im->act;
    int other = -1;
    char *name;
    unsigned int end;

    if (cid != func_00159D20())
        other = func_free_01F155B0(cid);
    if (other == -1) {
        func_free_01F03AD8(im, 1);
        return;
    }
    name = func_001697A8(cid);
    func_001433A8("%sが%sを気にした。\n", name, func_001697A8(other));
    func_free_01F15668(cid, other);
    end = func_free_01F03B98(im);
    end += func_0015ABD0();
    do {
        func_free_01F4E030(cid, other, 0);
        func_free_01F03AD8(im, 1);
    } while (func_0015ABD0() < end);
    func_free_01F4BAE0(cid);
}
