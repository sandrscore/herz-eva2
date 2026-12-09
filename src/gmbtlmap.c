/* The battle map: the city's buildings, their damage and repair. */
#include "common.h"
#include "game_assert.h"

/* A battle map: size and one byte per cell (type in bits 4-6, 4 destroyed, 8 ...). */
typedef struct BtlMap {
    short w, h;
    signed char *cell;
} BtlMap;

extern BtlMap D_001E6000[2];                                    /* btlmap0: the maps as built */
extern BtlMap D_001E6010[2];                                    /* the maps in play */

typedef struct GmWorld {
    char unk0[0x7944];
    int broken;                     /* +0x7944 buildings destroyed */
    int repair;                     /* +0x7948 buildings repaired */
} GmWorld;
extern GmWorld D_00384738;
extern short D_0038C084;                                        /* city damage, percent */
extern int D_0038DAB8;

extern void func_001382D8(void);                                /* stop the fades */
extern void func_0015B740(const char *fmt, ...);                /* message and wait */
extern int func_001433A8(const char *fmt, ...);                 /* debug print */
extern void *func_0014A420(int size);                           /* malloc */
extern void func_0014A530(void *p);                             /* free */
extern int *func_00152A90(int *a, int n);                       /* random permutation */
extern int func_00164CA0(int id);
extern BtlMap *func_0017F800(int n);

#define Arraysize(a) ((int)(sizeof(a) / sizeof((a)[0])))
#define btlmap0 D_001E6000
#ifndef NULL
#define NULL ((void *)0)
#endif

void func_0017FA00(int id, int per, int kind);
void func_0017FC20(int id, int *all, int *live);

#line 105
void func_0017F840(int num)
{
#line 107
    ASSERT(num>=0);
    D_00384738.repair += num;
}

/* Buildings still to repair. */
int func_0017F890(void)
{
    int n = D_00384738.broken - D_00384738.repair;

    if (n < 0) {
        func_001382D8();
        func_0015B740("gmBuildBroken:%d , gmBuildRepair:%d", D_00384738.broken, D_00384738.repair);
        D_00384738.repair = D_00384738.broken;
        n = 0;
    }
    return n;
}

short func_0017F8F0(void)
{
    return D_0038C084;
}

/* The share of buildings standing. */
float func_0017F900(void)
{
    int all, live;

    live = 0;
    all = 0;
    func_0017FC20(0, &all, &live);
    func_0017FC20(1, &all, &live);
    func_001433A8("live:%d,all:%d\n", live, all);
    return (float)live / (float)all;
}

/* Sets the city damage to per percent and knocks down buildings to match. */
void func_0017F970(int per)
{
#line 163
    ASSERT(per>=0);
    ASSERT(per<=100);
    D_0038C084 = per;
    func_0017FA00(0, 100 - per, 1);
}

void func_0017F9E8(int id, int per)
{
    func_0017FA00(id, per, 0);
}

/* Goes over map id's cells in random order and destroys per percent of one kind of cell. */
void func_0017FA00(int id, int per, int kind)
{
    BtlMap *src, *dst;
    int *order;
    int n, i, k, acc;
    signed char c;

#line 199
    ASSERT(id>=0);
    ASSERT(id<Arraysize(btlmap0));
    src = &D_001E6000[id];
    dst = &D_001E6010[id];
    n = src->w * src->h;
    order = func_0014A420(n * 4);
#line 207
    ASSERT(order!=NULL);
    func_00152A90(order, n);
    acc = 0;
    for (i = 0; i < n; i++) {
        k = order[i];
        c = src->cell[k];
        switch (c & 0x70) {
        default:
#line 215
            ASSERT(0);
            break;
        case 0x10:
            if (kind == 1)
                goto hit;
            break;
        case 0x20:
        case 0x30:
        case 0x40:
        case 0x50:
            if (kind == 0) {
            hit:
                acc += per;
                if (acc >= 100)
                    acc -= 100;
                else
                    c |= 4;
            }
            break;
        case 0x00:
        case 0x60:
            break;
        }
        dst->cell[k] = c;
    }
    func_0014A530(order);
}

#ifdef NON_MATCHING /* the switch tree: the original checks c < 0x11 after the 0x10 case, which this source does not produce */
/* Counts map id's buildings and the ones standing. */
void func_0017FC20(int id, int *all, int *live)
{
    BtlMap *map = func_0017F800(id);
    int n = map->w * map->h;
    int i;
    signed char c;

    for (i = 0; i < n; i++) {
        c = map->cell[i];
        switch (c & 0x70) {
        case 0x10:
            break;
        case 0x20:
        case 0x30:
        case 0x40:
        case 0x50:
            (*all)++;
            if (func_00164CA0(0xA24) == 0 && (c & 8))
                break;
            if (!(c & 4))
                (*live)++;
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/gmbtlmap", func_0017FC20);
#endif

int *func_0017FD60(void)
{
    return &D_0038DAB8;
}

int func_0017FD70(int *p)
{
    if (p[0] == 1 && p[1] == 6)
        return 1;
    return 0;
}
