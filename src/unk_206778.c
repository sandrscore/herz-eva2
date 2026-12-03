#include "common.h"


/* Game utilities: clamps, interpolation, angle steps, dice, full-width numbers, a shuffle,
 * a sort, letterbox bars, and accessors for person records (gmchara.c). */
typedef struct HHObject HHObject;

typedef struct PersonStat {
    int a, b, c;                    /* +0x0 */
} PersonStat;

typedef struct PersonBlock {
    int w[17];                      /* 0x44 bytes, copied whole */
} PersonBlock;

typedef struct Person {
    char pad0[0x124];
    PersonStat stat[17];            /* +0x124 */
    unsigned char b1F0;             /* +0x1F0 */
    unsigned char b1F1;             /* +0x1F1 */
    char pad1F2[2];
    PersonBlock block;              /* +0x1F4 */
} Person;

extern char D_001DA350[];                                       /* "０１２３４５６７８９" */
extern char D_00314F08[];                                       /* number text */
extern int func_001BE7EC(const char *s);                        /* strlen */
extern int func_0010CC00(int n);                                /* random below n */
extern Person *func_001596F8(int id);                           /* gmchara.c: person record */
extern HHObject *hhPrimCreate(int prio);
extern void func_0012B7A0(HHObject *prim);                      /* primitive begin */
extern void func_0012B4A8(HHObject *prim);                      /* primitive end */
extern void hhPrimAddFRect(HHObject *prim, short *rect, unsigned int col);
char *func_00152740(int v, char *p);

int func_001523D8(int v, int lo, int hi)
{
    do {                        /* a statement macro in the original */
        v = v < lo ? lo : v;
    } while (0);
    return hi < v ? hi : v;
}

float func_001523F0(float v, float lo, float hi)
{
    if (v < lo)
        v = lo;
    if (hi < v)
        v = hi;
    return v;
}

int func_00152418(short *p, short v)
{
    *p = v;
    return 1;
}

int func_00152428(short *a, short *b, short va, short vb)
{
    return func_00152418(a, va) & func_00152418(b, vb);
}

/* Linear from `from` to `to` at step t of n (rounded). */
int func_00152480(int from, int to, int t, int n)
{
    if (n > 0)
        return from + ((to - from) * t * 10 / n + 5) / 10;
    return to;
}

/* Ease out. */
int func_001524D0(int from, int to, int t, int n)
{
    if (n > 0)
        return from + ((to - from) * (t * (n * 2 - t)) * 10 / n / n + 5) / 10;
    return to;
}

/* Ease in. */
int func_00152530(int from, int to, int t, int n)
{
    if (n > 0)
        return from + ((to - from) * (t * t) * 10 / n / n + 5) / 10;
    return to;
}

/* Longest of n strings. */
int func_00152588(const char **s, int n)
{
    int max = 0;
    int len;
    int i;

    for (i = 0; i < n; i++) {
        len = func_001BE7EC(s[i]);
        max = max < len ? len : max;
    }
    return max;
}

/* Turn a 16-bit angle a quarter of the way to target; 1 when there. */
int func_001525E8(int *a, int target)
{
    int d = (target - *a) & 0xFFFF;

    if (d > 0x7FFF)
        d -= 0x10000;
    if ((unsigned int)(d + 4) < 8) {
        *a = target;
        return 1;
    }
    *a += d >> 2;
    return 0;
}

/* Turn a 16-bit angle by step toward target; 1 when there. */
int func_00152638(int *a, int target, int step)
{
    int d = (target - *a) & 0xFFFF;

    if (d > 0x7FFF)
        d -= 0x10000;
    if (d < step && -step < d) {
        *a = target;
        return 1;
    }
    if (d >= 0)
        *a += step;
    else
        *a -= step;
    return 0;
}

/* Roll n dice of m sides. */
int func_00152690(int n, int m)
{
    int sum = 0;

    while (n > 0) {
        n--;
        sum += func_0010CC00(m) + 1;
    }
    return sum;
}

/* v in full-width digits. */
char *func_001526F0(int v, char *buf)
{
    char *p = buf;

    if (v < 0) {
        *p++ = 0x81;                    /* － */
        *p++ = 0x7C;
        v = -v;
    }
    *func_00152740(v, p) = '\0';
    return buf;
}

char *func_00152740(int v, char *p)
{
    if (v >= 10) {
        p = func_00152740(v / 10, p);
        v %= 10;
    }
    *p++ = D_001DA350[v * 2];
    *p++ = D_001DA350[v * 2 + 1];
    return p;
}

char *func_001527C8(int v)
{
    func_001526F0(v, D_00314F08);
    return D_00314F08;
}

#ifdef NON_MATCHING /* loop layout and registers: the original pops the stack at the loop top and keeps l, r, sp in t9, t6, t8 */
/* Sort key[0..n-1] ascending, moving val[] along: quicksort down to runs of 9, then insertion. */
void func_001527F8(int *key, int n, int *val)
{
    int lo[32];
    int hi[32];
    int sp;
    int l, r;
    int i, j;
    int pivot;
    int t, tv;

    l = 0;
    r = n - 1;
    sp = 0;
    while (1) {
        if (r - l < 9) {
            if (sp == 0)
                break;
            sp--;
            r = hi[sp];
            l = lo[sp];
        }
        pivot = key[(l + r) / 2];
        i = l;
        j = r;
        while (1) {
            while (key[i] < pivot)
                i++;
            while (pivot < key[j])
                j--;
            if (i >= j)
                break;
            t = key[i];
            key[i] = key[j];
            key[j] = t;
            tv = val[i];
            val[i] = val[j];
            val[j] = tv;
            i++;
            j--;
        }
        if (r - j < i - l) {
            if (i - l >= 9) {
                lo[sp] = l;
                hi[sp] = i - 1;
                sp++;
            }
            l = j + 1;
        } else {
            if (r - j >= 9) {
                lo[sp] = j + 1;
                hi[sp] = r;
                sp++;
            }
            r = i - 1;
        }
        if (sp >= 32)
            break;
    }
    for (i = 1; i < n; i++) {
        t = key[i];
        tv = val[i];
        for (j = i - 1; j >= 0 && t < key[j]; j--) {
            key[j + 1] = key[j];
            val[j + 1] = val[j];
        }
        key[j + 1] = t;
        val[j + 1] = tv;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_206778", func_001527F8);
#endif

/* A random permutation of 0..n-1. */
int *func_00152A90(int *a, int n)
{
    int i;
    int k;
    int t;

    for (i = 0; i < n; i++)
        a[i] = i;
    for (i = 0; i < n; i++) {
        k = func_0010CC00(n);
        t = a[i];
        a[i] = a[k];
        a[k] = t;
    }
    return a;
}

/* Black bars of height h at the top and bottom of the screen. */
HHObject *func_00152B40(int prio, int h)
{
    HHObject *prim;
    short r[4];

    prim = hhPrimCreate(prio);
    func_0012B7A0(prim);
    r[2] = 0x200;
    r[3] = h;
    r[0] = 0;
    r[1] = 0;
    hhPrimAddFRect(prim, r, 0x80000000);
    r[1] = 0x1C0 - h;
    r[3] = 0x1C0;
    hhPrimAddFRect(prim, r, 0x80000000);
    func_0012B4A8(prim);
    return prim;
}

int func_00152BC8(int id)
{
    return func_001596F8(id)->b1F0;
}

int func_00152BE8(int id)
{
    return func_001596F8(id)->b1F1;
}

int func_00152C08(int id, int i)
{
    return func_001596F8(id)->stat[i].a;
}

int func_00152C40(int id, int i)
{
    return func_001596F8(id)->stat[i].b;
}

int func_00152C78(int id, int i)
{
    return func_001596F8(id)->stat[i].c;
}

int func_00152CB0(int id, int i)
{
    Person *p = func_001596F8(id);

    return p->stat[i].a + p->stat[i].b + p->stat[i].c;
}

void func_00152D08(int id, PersonBlock *dst)
{
    *dst = func_001596F8(id)->block;
}

