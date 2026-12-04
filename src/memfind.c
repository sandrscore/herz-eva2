#include "common.h"
#include "game_assert.h"

#define NULL 0

/* memfind.c: searches a character's memories. Each search fills a list with the memories a
 * predicate accepts, sorts it and picks one at random; memstr.c turns it into a sentence. */

typedef struct Mem {
    unsigned int time;              /* +0x00 */
    unsigned int who;               /* +0x04 person bits */
    unsigned int what;              /* +0x08 person bits */
    unsigned char type;             /* +0x0C */
    unsigned char sub;              /* +0x0D place */
    unsigned short tag;             /* +0x0E action */
    unsigned char kind;             /* +0x10 */
    unsigned char rate;             /* +0x11 */
    unsigned short power;           /* +0x12 */
} Mem;

typedef struct Chara {
    char pad0[0x23C];
    Mem *mem;                       /* +0x23C */
} Chara;

#define GM_MEMORY_SIZE_MAX 0x820

typedef struct MemList {
    Mem *mem[GM_MEMORY_SIZE_MAX];
    int count;                      /* +0x2080 */
} MemList;

typedef int (*MemPred)(Mem *m, unsigned int self, unsigned int other);

/* The person chosen by func_0015F6B8. */
typedef struct PersonPick {
    int pid;                        /* +0x00 */
    int rank;                       /* +0x04 1.. */
    unsigned char order[16];        /* +0x08 */
} PersonPick;

extern int func_001433A8(const char *fmt, ...);                 /* debug print */
extern void *func_0014A420(int size);                           /* alloc */
extern void func_0014A530(void *p);                             /* free */
extern void func_001BD2D8(void *base, int n, int size, int (*cmp)(const void *, const void *)); /* qsort */
extern int func_0010CC00(int n);                                /* random below n */
extern Chara *func_001596F8(int cid);
extern int func_00158108(int cid);                              /* memory slots */
extern unsigned int func_00159618(int cid);                     /* person bit */
extern int func_00159650(int kind);
extern unsigned int func_0015ABD0(void);                        /* now */
extern unsigned int func_0015AF80(void);                        /* start of today */
extern void func_001523B0(Mem *m, int pct, int rate);
extern void func_00155B40(int cid);
extern void func_00152D08(int cid, int *rel);
extern void func_001576E8(int cid, int other, int *rel);
extern void func_001410F0(int a, int b, int c);
extern int func_00140BE0(int *msg);
extern void func_0014E508(int arg);
extern void hhTaskTrans(void);

extern MemList *D_0031BBC8;             /* memlist */
extern int (*D_001DCC88[])(const void *, const void *);    /* sort orders */
extern struct { char pad[0x10]; int x10; } D_0031BBD0;

#define memlist D_0031BBC8

void func_0015EA18(void);
void func_0015EA70(void);
void func_0015EA90(Mem *m);
void func_0015EB50(int cid, int other, MemPred pred);
Mem *func_0015EC60(int n, int lo);
void func_0015F840(int *rel, unsigned char *order, int range, int times);
int func_0015F688(int cid, unsigned int *list, int n, PersonPick *out);
int func_0015F6B8(int cid, int who, unsigned int *list, int n, PersonPick *out);
Mem *func_0015EC48(int n);
void func_0015ED40(int order);
void func_0015EB08(int cid, int other, MemPred pred);

void func_0015EA18(void)
{
#line 33 "memfind.c"
    memlist = func_0014A420(sizeof(MemList));
    ASSERT(memlist!=NULL);
    memlist->count = 0;
}

void func_0015EA70(void)
{
    func_0014A530(memlist);
}

void func_0015EA90(Mem *m)
{
#line 49 "memfind.c"
    ASSERT(memlist->count<=GM_MEMORY_SIZE_MAX);
    memlist->mem[memlist->count++] = m;
}

void func_0015EB08(int cid, int other, MemPred pred)
{
    func_0015EA18();
    func_0015EB50(cid, other, pred);
}

/* Add each of cid's memories (up to now) that `pred` accepts. */
void func_0015EB50(int cid, int other, MemPred pred)
{
    unsigned int now = func_0015ABD0();
    Chara *c = func_001596F8(cid);
    unsigned int self = func_00159618(cid);
    unsigned int whom = func_00159618(other);
    int n = func_00158108(cid);
    int i;

    for (i = 0; i < n; i++) {
        Mem *m = &c->mem[i];

        if (m->type != 0 && now >= m->time && pred(m, self, whom))
            func_0015EA90(m);
    }
}

Mem *func_0015EC48(int n)
{
    return func_0015EC60(n, 0);
}

/* A random memory among list entries lo..n-1 (n of -1: all). */
Mem *func_0015EC60(int n, int lo)
{
    int count = memlist->count;
    int i;

    if (count == 0)
        return NULL;
    if (n == -1 || count < n)
        n = count;
    if (lo >= n)
        lo = 0;
    i = lo + func_0010CC00(n - lo);
    return memlist->mem[i];
}

/* Sort orders: power, newest first, shuffled. */
int func_0015ECD8(Mem **a, Mem **b)
{
    int pa = (*a)->power;
    int pb = (*b)->power;

    if (pa < pb)
        return 1;
    if (pb < pa)
        return -1;
    return 0;
}

int func_0015ED08(Mem **a, Mem **b)
{
    return (*b)->time - (*a)->time;
}

int func_0015ED20(void)
{
    return func_0010CC00(3) - 1;
}

void func_0015ED40(int order)
{
    func_001BD2D8(memlist->mem, memlist->count, sizeof(Mem *), D_001DCC88[order]);
}

/* Yesterday, power 300..550, not about `other`. */
int func_0015ED78(Mem *m, unsigned int self, unsigned int other)
{
    unsigned int today, from, to;

    if ((m->who | m->what) & other)
        return 0;
    if ((unsigned short)(m->power - 300) > 250)
        return 0;
    today = func_0015ABD0();
    today -= func_0015AF80();
    from = today - 1440;
    to = today - 1;
    if (m->time < from || to < m->time)
        return 0;
    return 1;
}

Mem *func_0015EE10(int cid, int other)
{
    Mem *m;

    func_001433A8("gmMemfindYesterday\n");
    func_0015EB08(cid, other, func_0015ED78);
    m = func_0015EC48(-1);
    func_0015EA70();
    return m;
}

/* Within the last 30 days, power 300..400. */
int func_0015EE70(Mem *m, unsigned int self, unsigned int other)
{
    if ((m->who | m->what) & other)
        return 0;
    if ((unsigned short)(m->power - 300) > 100)
        return 0;
    if (m->time < func_0015ABD0() - 43200)
        return 0;
    return 1;
}

Mem *func_0015EEE8(int cid, int other)
{
    Mem *m;

    func_001433A8("gmMemfindInMonthLow\n");
    func_0015EB08(cid, other, func_0015EE70);
    m = func_0015EC48(-1);
    func_0015EA70();
    return m;
}

/* Within the last 30 days, power 300..550. */
int func_0015EF48(Mem *m, unsigned int self, unsigned int other)
{
    if ((m->who | m->what) & other)
        return 0;
    if ((unsigned short)(m->power - 300) > 250)
        return 0;
    if (func_0015ABD0() - 43200 < m->time)
        return 0;
    return 1;
}

Mem *func_0015EFC0(int cid, int other)
{
    Mem *m;

    func_001433A8("gmMemfindInMonthHigh\n");
    func_0015EB08(cid, other, func_0015EF48);
    m = func_0015EC48(-1);
    func_0015EA70();
    return m;
}

/* About someone other than self and `other`. */
int func_0015F020(Mem *m, unsigned int self, unsigned int other)
{
    unsigned int bits = m->who | m->what;

    if (bits & self)
        return 0;
    return !(bits & other);
}

Mem *func_0015F048(int cid, int other)
{
    Mem *m;

    func_001433A8("gmMemfindOtherPerson\n");
    func_0015EB08(cid, other, func_0015F020);
    func_0015ED40(1);
    m = func_0015EC48(3);
    func_0015EA70();
    return m;
}

int func_0015F0B0(Mem *m, unsigned int self, unsigned int other)
{
    switch (m->kind) {
    default:
        return 0;
    case 2:
    case 4:
    case 8:
    case 9:
    case 21:
        if ((m->who | m->what) & other)
            return 0;
        if (m->power < 400)
            return 0;
        return 1;
    }
}

Mem *func_0015F118(int cid, int other)
{
    Mem *m;

    func_001433A8("gmMemfindBoast\n");
    func_0015EB08(cid, other, func_0015F0B0);
    func_0015ED40(1);
    m = func_0015EC48(6);
    func_0015EA70();
    return m;
}

int func_0015F180(Mem *m, unsigned int self, unsigned int other)
{
    switch (m->kind) {
    default:
        return 0;
    case 4:
    case 5:
    case 9:
    case 10:
        if ((m->who | m->what) & other)
            return 0;
        if (m->power < 400)
            return 0;
        return 1;
    }
}

Mem *func_0015F1E8(int cid, int other)
{
    Mem *m;

    func_001433A8("gmMemfindFunny\n");
    func_0015EB08(cid, other, func_0015F180);
    func_0015ED40(1);
    m = func_0015EC48(6);
    func_0015EA70();
    return m;
}

int func_0015F250(Mem *m, unsigned int self, unsigned int other)
{
    switch (m->kind) {
    default:
        return 0;
    case 38:
    case 45:
    case 50:
    case 53:
    case 54:
        if ((m->who | m->what) & other)
            return 0;
        if (m->power < 400)
            return 0;
        return 1;
    }
}

Mem *func_0015F2B8(int cid, int other)
{
    Mem *m;

    func_001433A8("gmMemfindWorry\n");
    func_0015EB08(cid, other, func_0015F250);
    func_0015ED40(1);
    m = func_0015EC48(6);
    func_0015EA70();
    return m;
}

int func_0015F320(Mem *m, unsigned int self, unsigned int other)
{
    return ((m->who | m->what) & other) != 0;
}

Mem *func_0015F338(int cid, int other)
{
    Mem *m;

    func_001433A8("gmMemfindAboutOther\n");
    func_0015EB08(cid, other, func_0015F320);
    func_0015ED40(0);
    m = func_0015EC60(16, 4);
    func_0015EA70();
    return m;
}

/* The strongest memory about `other`. */
Mem *func_0015F3A8(int cid, int other)
{
    Mem *m;

    func_0015EB08(cid, other, func_0015F320);
    if (memlist->count > 0) {
        func_0015ED40(1);
        m = memlist->mem[0];
    } else {
        m = NULL;
    }
    func_0015EA70();
    return m;
}

/* Within the last 180 days. */
int func_0015F410(Mem *m)
{
    if (func_0015ABD0() - 259200 < m->time)
        return 0;
    return 1;
}

Mem *func_0015F450(int cid, int other)
{
    Mem *m;

    func_001433A8("gmMemfindAboutPast\n");
    func_0015EB08(cid, other, (MemPred)func_0015F410);
    func_0015ED40(0);
    m = func_0015EC60(32, 8);
    func_0015EA70();
    return m;
}

int func_0015F4C0(Mem *m)
{
    return (unsigned int)(m->tag - 931) < 25;
}

Mem *func_0015F4D0(int cid, int other)
{
    Mem *m;

    func_0015EB08(cid, other, (MemPred)func_0015F4C0);
    func_0015ED40(1);
    m = func_0015EC48(16);
    func_0015EA70();
    return m;
}

int func_0015F518(int cid, int other)
{
    int n;

    func_0015EB08(cid, other, (MemPred)func_0015F4C0);
    n = memlist->count;
    func_0015EA70();
    return n;
}

int func_0015F558(Mem *m, unsigned int self, unsigned int other)
{
    if (!((m->who | m->what) & other))
        return 0;
    return func_00159650(m->kind) > 0;
}

/* Spread up to 20 of cid's memories about the people in `list` (shuffled). */
void func_0015F598(int cid, int *list, int n)
{
    int i, count;

    func_0015EA18();
    for (i = 0; i < n; i++) {
        if (cid != list[i])
            func_0015EB50(cid, list[i], func_0015F558);
    }
    func_0015ED40(2);
    count = memlist->count;
    if (count > 20)
        count = 20;
    for (i = 0; i < count; i++)
        func_001523B0(memlist->mem[i], 105, 1);
    func_0015EA70();
}

int func_0015F670(int cid, unsigned int *list, int n)
{
    return func_0015F688(cid, list, n, NULL);
}

int func_0015F688(int cid, unsigned int *list, int n, PersonPick *out)
{
    return func_0015F6B8(cid, 0, list, n, out);
}

/* Rank the people by cid's (randomized) relation and pick a list entry whose person bits
 * include the best-ranked person; -1 if... a random entry when none matches. */
int func_0015F6B8(int cid, int who, unsigned int *list, int n, PersonPick *out)
{
    int rel[20];
    unsigned char order[32];
    unsigned char *p;
    unsigned char *o;
    unsigned int bit;
    int i, j, cnt, pick;

    func_00155B40(cid);
    func_00152D08(cid, rel);
    if ((unsigned int)(who - 1) < 16)
        func_001576E8(cid, who, rel);
    o = order;
    func_0015F840(rel, o, 100, 3);
    if (out != NULL) {
        for (j = 0, i = 1; i < 17; i++, j++)
            out->order[j] = order[i];
    }
    p = o + 1;
    pick = -1;
    cnt = 0;
    for (i = 1; i < 17; i++, p++) {
        bit = 1 << *p;
        for (j = 0; j < n; j++) {
            if (bit & list[j]) {
                cnt++;
                if (func_0010CC00(cnt) == 0)
                    pick = j;
            }
        }
        if (cnt != 0) {
            if (out != NULL) {
                out->rank = i;
                out->pid = *p;
            }
            return pick;
        }
    }
    return func_0010CC00(n);
}

/* order[1..16] = people sorted by rel[i] times a random factor (times + `times` dice of range). */
void func_0015F840(int *rel, unsigned char *order, int range, int times)
{
    int score[17];
    int i, j, k, r;
    unsigned char t;

    for (i = 1; i < 17; i++) {
        r = times;
        for (k = 0; k < times; k++)
            r += func_0010CC00(range);
        score[i] = rel[i] * r;
        order[i] = i;
    }
    for (i = 1; i < 16; i++) {
        for (j = i + 1; j < 17; j++) {
            if (score[order[i]] < score[order[j]]) {
                t = order[i];
                order[i] = order[j];
                order[j] = t;
            }
        }
    }
}

void func_0015F960(void)
{
    int msg[4];

    while (1) {
        func_001410F0(0, 0, 0);
        while (func_00140BE0(msg) == 0)
            hhTaskTrans();
        if (msg[0] != 0)
            func_0014E508(D_0031BBD0.x10);
    }
}
