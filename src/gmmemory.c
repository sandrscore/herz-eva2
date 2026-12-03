#include "common.h"

#include "game_assert.h"


#ifndef NULL
#define NULL 0
#endif

/* gmmemory.c: each person's memories. A memory has a type (0 empty, 1 short, 2 middle and
 * 3 long term), the people and things it involves (bit masks), a time and a strength. Each
 * type has a capacity per person; promotion keeps the strongest, trimming drops the weakest. */
typedef struct Mem {
    unsigned int time;              /* +0x00 */
    int who;                        /* +0x04 person bits */
    int what;                       /* +0x08 */
    union {
        struct {
            unsigned char type;     /* +0x0C */
            unsigned char sub;      /* +0x0D */
            unsigned short tag;     /* +0x0E */
        } b;
        int word;                   /* +0x0C all of the above */
    } u;
    unsigned char kind;             /* +0x10 */
    unsigned char rate;             /* +0x11 */
    unsigned short power;           /* +0x12 strength */
} Mem;

typedef struct Person {
    char pad0[0x1F2];
    short last;                     /* +0x1F2 index of the newest memory */
    char pad1F4[0x48];
    Mem *mem;                       /* +0x23C */
} Person;

extern void *func_0014A420(int size);                           /* debug alloc */
extern void func_0014A530(void *p);                             /* debug free */
extern int func_001597B8(Person *p);                            /* person id */
extern int func_00158108(int id);                               /* memory slots */
extern int func_001585A8(int id);                               /* short-term capacity */
extern int func_00158600(int id);                               /* middle-term capacity */
extern int func_00158658(int id);                               /* long-term capacity */
extern int func_00166B80(int id);
extern int func_00158088(int id, int type);                     /* memory count */
extern void func_0015B4E8(int on);                              /* debug print on/off */
extern void func_001597E0(int id);                              /* print the person */
extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern char *func_0016DA78(void);                               /* message buffer */
extern void func_0016DA90(char *buf);                           /* release it */
extern void func_0015D900(char *buf);                           /* log */
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
int func_001518A0(Person *p);
int func_00151A28(Person *p, Mem *m);
Mem *func_001515A8(Person *p);
int func_00151958(Person *p, int type);
int func_00151AC0(Mem *a, Mem *b);
void func_00151BB8(Person *p, int from, int to, int rest, int max, void (*func)(Mem *m));
int func_00151D40(Person *p, int type);
int func_00151F48(Person *p, int type);
void func_00151B60(Mem *m);
void func_00151BB0(Mem *m);

typedef struct MemClock {
    int mode;                       /* +0x0 0: decay by rate per match, 1: divide by matches */
    int rate;                       /* +0x4 percent */
} MemClock;

extern MemClock D_001DA348;                                     /* memory clock */

#ifdef NON_MATCHING /* scheduling: the tag store goes before the p->last store in the original */
/* Remember something: take a slot and fill it; the strength falls with each similar memory.
 * A memory too weak to keep restores the slot and returns NULL. */
Mem *func_00151380(Person *p, unsigned int time, unsigned char sub, int who, int what,
                   unsigned short tag, unsigned char kind, int power)
{
    Mem *m;
    Mem old;
    int n;
    char *buf;

    m = func_001515A8(p);
    old = *m;
    m->u.b.type = 1;
    m->u.b.sub = sub;
    m->kind = kind;
    m->time = time;
    m->who = who;
    m->what = what;
    p->last = m - p->mem;
    m->u.b.tag = tag;
    if (power < 0)
        power = -power;
    switch (D_001DA348.mode) {
    case 0:
        for (n = func_00151A28(p, m) - 1; n > 0; n--)
            power = power * D_001DA348.rate / 100;
        break;
    case 1:
        n = func_00151A28(p, m);
        if (n > 0)
            power = power / n;
        break;
    }
    m->power = power;
    if (power <= 0) {
        *m = old;
        return NULL;
    }
    buf = func_0016DA78();
    func_001BE248(buf, "PID %2d: %4d <%3d %4d> %6d [%08x %08x] %3d\n", func_001597B8(p),
                  m->u.b.tag, m->kind, m->power, m->time, m->who, m->what, m->u.b.sub);
    func_0015D900(buf);
    func_0016DA90(buf);
    return m;
}
#else
INCLUDE_ASM("asm/nonmatchings/gmmemory", func_00151380);
#endif

/* The slot for a new memory: the first empty one while short-term memory has room, else the
 * weakest (then oldest) short-term memory. */
Mem *func_001515A8(Person *p)
{
    int i;
    unsigned int time = 0xFFFFFFFF;
    int power = 0x7FFFFFFF;
    int weak;
    int cnt;
    int cap;
    int empty;
    int n;
    int index;

    cap = func_001518A0(p);
    n = func_00158108(func_001597B8(p));
    weak = -1;
    empty = -1;
    cnt = 0;
    for (i = 0; i < n; i++) {
        switch (p->mem[i].u.b.type) {
        case 1:
            if (p->mem[i].power < power) {
                time = p->mem[i].time;
                power = p->mem[i].power;
                weak = i;
            } else if (power == p->mem[i].power && !(time < p->mem[i].time)) {
                weak = i;
                time = p->mem[i].time;
            }
            cnt++;
            break;
        case 0:
            if (empty < 0)
                empty = i;
            break;
        case 2:
        case 3:
            break;
        default:
            func_0015B4E8(1);
            func_001597E0(func_001597B8(p));
            func_0015B4E8(0);
#line 241
            ASSERT(0);
            break;
        }
    }
    index = cnt < cap ? empty : weak;
    if (index < 0) {
        func_0015B4E8(1);
        func_001597E0(func_001597B8(p));
        func_0015B4E8(0);
        func_001433A8("%2d:%4d [%4d/%4d][%4d/%4d][%4d/%4d][%4d] %d %d %d : %d %d\n",
                      func_001597B8(p), n,
                      func_00158088(func_001597B8(p), 1), func_001585A8(func_001597B8(p)),
                      func_00158088(func_001597B8(p), 2), func_00158600(func_001597B8(p)),
                      func_00158088(func_001597B8(p), 3), func_00158658(func_001597B8(p)),
                      func_00158088(func_001597B8(p), 0), cnt, cap, index, weak, empty);
#line 269
        ASSERT(index >= 0);
    }
    return &p->mem[index];
}

int func_001518A0(Person *p)
{
    return func_001585A8(func_001597B8(p));
}

int func_001518C0(Person *p)
{
    return func_00158600(func_001597B8(p));
}

int func_001518E0(Person *p)
{
    return func_00158658(func_001597B8(p));
}

int func_00151900(Person *p)
{
    return func_001518A0(p) + func_001518C0(p) + func_001518E0(p);
}

/* Memories of a type. */
int func_00151958(Person *p, int type)
{
    int n;
    int c;
    int i;

    n = func_00158108(func_001597B8(p));
    c = 0;
    for (i = 0; i < n; i++) {
        if (p->mem[i].u.b.type == type)
            c++;
    }
    return c;
}

int func_001519D0(Person *p)
{
    int c;

    c = func_00151958(p, 1);
    c += func_00151958(p, 2);
    return c + func_00151958(p, 3);
}

/* Memories equal to m. */
int func_00151A28(Person *p, Mem *m)
{
    int c = 0;
    int n;
    int i;

    n = func_00158108(func_001597B8(p));
    for (i = 0; i < n; i++) {
        if (p->mem[i].u.b.type != 0)
            c += func_00151AC0(&p->mem[i], m);
    }
    return c;
}

/* Same people, things, details and kind (the type and time may differ). */
int func_00151AC0(Mem *a, Mem *b)
{
    int r = 0;

    if (a->who == b->who && a->what == b->what && (a->u.word & ~0xFF) == (b->u.word & ~0xFF))
        r = a->kind == b->kind;
    return r;
}

/* Promote the 20 strongest short-term memories to middle term. */
void func_00151B18(Person *p)
{
    func_00151BB8(p, 1, 2, 1, 20, func_00151B60);
    func_00151D40(p, 2);
}

void func_00151B60(Mem *m)
{
}

/* Promote the 20 strongest middle-term memories to long term. */
void func_00151B68(Person *p)
{
    func_00151BB8(p, 2, 3, 2, 20, func_00151BB0);
    func_00151D40(p, 3);
}

void func_00151BB0(Mem *m)
{
}

/* Of the memories of type `from`, the `max` strongest become `to` and call func; the rest become
 * `rest`. */
void func_00151BB8(Person *p, int from, int to, int rest, int max, void (*func)(Mem *m))
{
    Mem **list;
    Mem *m;
    int cnt = 0;
    int n;
    int i, j, k;
    int min;

    list = func_0014A420(max * sizeof(Mem *));
    n = func_00158108(func_001597B8(p));
    for (i = 0; i < n; i++) {
        m = &p->mem[i];
        if (m->u.b.type == from) {
            if (cnt < max) {
                list[cnt++] = m;
            } else {
                k = -1;
                min = 0x7FFFFFFF;
                for (j = 0; j < max; j++) {
                    if (list[j]->power < min) {
                        min = list[j]->power;
                        k = j;
                    }
                }
                if (min < m->power)
                    list[k] = m;
            }
            m->u.b.type = rest;
        }
    }
    for (i = 0; i < cnt; i++) {
        m = list[i];
        m->u.b.type = to;
        if (func != NULL)
            func(m);
    }
    do {                        /* the original does not tail-call */
        func_0014A530(list);
    } while (0);
}

/* Forget the weakest memories of a type beyond its capacity; returns how many. */
int func_00151D40(Person *p, int type)
{
    Mem **list;
    Mem *m;
    int cap;
    int over;
    int cnt;
    int n;
    int i, j, k;
    int max;

    switch (type) {
    case 1:
        cap = func_001518A0(p);
        break;
    case 2:
        cap = func_001518C0(p);
        break;
    case 3:
        cap = func_001518E0(p);
        break;
    default:
        return 0;
    }
    over = func_00151958(p, type) - cap;
    if (over <= 0)
        return 0;
    {
        cnt = 0;
        list = func_0014A420(over * sizeof(Mem *));
        n = func_00158108(func_001597B8(p));
        for (i = 0; i < n; i++) {
            m = &p->mem[i];
            if (m->u.b.type == type) {
                if (cnt < over) {
                    list[cnt++] = m;
                } else {
                    k = -1;
                    max = 0x80000000;
                    for (j = 0; j < over; j++) {
                        if (max < list[j]->power) {
                            max = list[j]->power;
                            k = j;
                        }
                    }
                    if (m->power < max)
                        list[k] = m;
                }
            }
        }
        for (i = 0; i < over; i++) {
            m = list[i];
            m->u.b.type = 0;
        }
        func_0014A530(list);
        return over;
    }
}

void func_00151F18(Person *p)
{
    func_00151F48(p, 1);
}

void func_00151F30(Person *p)
{
    func_00151F48(p, 2);
}

/* Weaken memories of a type that involve people for whom func_00166B80 holds (down to 1). */
int func_00151F48(Person *p, int type)
{
    Mem *m;
    int mask = 0;
    int n;
    int i, j;
    int v;

    for (i = 1; i < 17; i++) {
        if (func_00166B80(i))
            mask |= 1 << i;
    }
    n = func_00158108(func_001597B8(p));
    for (j = 0; j < n; j++) {
        m = &p->mem[j];
        if (m->u.b.type == type) {
            v = m->power;
            if ((m->who | m->what) & mask)
                v--;
            if (v < 1)
                v = 1;
            m->power = v;
        }
    }
    return 0;
}

/* The `max` newest memories into list; returns how many. */
int func_00152028(Person *p, Mem **list, int max)
{
    Mem *m;
    int cnt = 0;
    int n;
    int i, j, k;
    unsigned int min;

    n = func_00158108(func_001597B8(p));
    for (i = 0; i < n; i++) {
        m = &p->mem[i];
        if (m->u.b.type != 0) {
            min = 0xFFFFFFFF;
            if (cnt < max) {
                list[cnt++] = m;
            } else {
                k = -1;
                for (j = 0; j < cnt; j++) {
                    if (m->time < min) {        /* sic: list[j]->time intended */
                        min = m->time;
                        k = j;
                    }
                }
                if (m->time < min)
                    list[k] = m;
            }
        }
    }
    return cnt;
}

/* The `max` oldest memories into list; returns how many. */
int func_00152128(Person *p, Mem **list, int max)
{
    Mem *m;
    int cnt = 0;
    int n;
    int i, j, k;
    unsigned int best;

    n = func_00158108(func_001597B8(p));
    for (i = 0; i < n; i++) {
        m = &p->mem[i];
        if (m->u.b.type != 0) {
            if (cnt < max) {
                list[cnt++] = m;
            } else {
                k = -1;
                best = 0;
                for (j = 0; j < cnt; j++) {
                    if (best < m->time) {       /* sic: list[j]->time intended */
                        best = m->time;
                        k = j;
                    }
                }
                if (best < m->time)
                    list[k] = m;
            }
        }
    }
    return cnt;
}

/* The `max` strongest memories involving person `bit` (all with 0) into list. */
int func_00152228(Person *p, int bit, Mem **list, int max)
{
    Mem *m;
    int mask;
    int cnt;
    int n;
    int i, j, k;
    int min;

    if (bit == 0)
        mask = -1;
    else
        mask = 1 << bit;
    cnt = 0;
    n = func_00158108(func_001597B8(p));
    for (i = 0; i < n; i++) {
        m = &p->mem[i];
        if (m->u.b.type != 0 && (mask & (m->who | m->what))) {
            if (cnt < max) {
                list[cnt++] = m;
            } else {
                k = -1;
                min = 0x7FFFFFFF;
                for (j = 0; j < cnt; j++) {
                    if (m->power < min) {       /* sic: list[j]->power intended */
                        min = m->power;
                        k = j;
                    }
                }
                if (min < m->power)
                    list[k] = m;
            }
        }
    }
    return cnt;
}

#ifdef NON_MATCHING /* the original keeps the last sdr out of the jr delay slot */
void func_00152370(MemClock *d)
{
    *d = D_001DA348;
}
#else
INCLUDE_ASM("asm/nonmatchings/gmmemory", func_00152370);
#endif

#ifdef NON_MATCHING /* the original keeps the last sdr out of the jr delay slot */
void func_00152390(MemClock *s)
{
    D_001DA348 = *s;
}
#else
INCLUDE_ASM("asm/nonmatchings/gmmemory", func_00152390);
#endif

void func_001523B0(Mem *m, int pct, int rate)
{
    m->power = m->power * pct / 100;
    m->rate = rate;
}
