#define EVA2_NO_HEADER_STRINGS /* this TU has no rodata */
#include "common.h"

#define NULL 0

/* unk_164ec8: the item table D_001DCD00 (0x1C-byte entries) and item effects. */

/* An item effect: 0x10 + n characteristic test, 0x20 + n parameter, 0x40 + n emotion,
 * 0x80 + n second test. */
typedef struct ItemEffect {
    unsigned char kind;
    signed char val;
} ItemEffect;

typedef struct ItemInfo {
    unsigned short id;              /* +0x10 */
    unsigned char x12;              /* +0x12 */
    unsigned char flags;            /* +0x13 */
    unsigned char x14;              /* +0x14 */
    unsigned char x15;              /* +0x15 */
    ItemEffect eff[3];              /* +0x16 */
} ItemInfo;

typedef struct Item {
    int a, b, c, d;                 /* +0x00 */
    ItemInfo info;                  /* +0x10 */
} Item;                             /* 0x1C */

extern Item D_001DCD00[];
extern int D_001DD3E8[4];

extern void func_00180388(int cid, int k, int v);
extern void func_001804A8(int cid, int k, int v);
extern void func_001581C0(int cid, int emo, int n);
extern void func_001671A8(int a, int r);
extern int func_00167220(int a, int n);
extern void func_001683C8(int n);
extern void func_00168410(int k, int v);
extern int func_001684A8(int n);

/* Apply one item effect to a character. */
void func_00164EC8(int cid, int kind, int val)
{
    int k;

    if (kind & 0x20) {
        k = kind - 0x20;
        if (val > 0)
            func_00180388(cid, k, val);
        if (val < 0)
            func_001804A8(cid, k, -val);
    }
    if (kind & 0x40)
        func_001581C0(cid, kind - 0x40, val);
}

int func_00164F70(int a, int mode)
{
    int n, r;

    func_001683C8(0);
    if (mode == 0x31) {
        func_00168410(1, 90);
        func_00168410(2, 10);
        func_00168410(3, 0);
    }
    if (mode == 0x32) {
        func_00168410(1, 45);
        func_00168410(2, 45);
        func_00168410(3, 10);
    }
    if (mode == 0x33) {
        func_00168410(1, 0);
        func_00168410(2, 70);
        func_00168410(3, 30);
    }
    n = func_001684A8(0);
    while (n > 0) {
        r = func_00167220(a, n--);
        if (r != 0) {
            func_001671A8(a, r);
            return r;
        }
    }
    return 0;
}

int func_00165090(int id, int kind, int val)
{
    if ((kind & 0x10) && id == kind - 0x10)
        return val;
    return 0;
}

int func_001650B8(int id, int kind, int val)
{
    if ((kind & 0x80) && id == kind - 0x80)
        return val;
    return 0;
}

/* Use item i on a character. */
void func_001650E0(int cid, int i)
{
    ItemInfo *p = &D_001DCD00[i].info;

    func_00164EC8(cid, p->eff[0].kind, p->eff[0].val);
    func_00164EC8(cid, p->eff[1].kind, p->eff[1].val);
    func_00164EC8(cid, p->eff[2].kind, p->eff[2].val);
}

int func_00165148(int a, int mode)
{
    return func_00164F70(a, mode);
}

int func_00165160(int i)
{
    return D_001DCD00[i].info.x15;
}

int func_00165180(int i, int id)
{
    ItemInfo *p = &D_001DCD00[i].info;
    int n;

    n = func_00165090(id, p->eff[0].kind, p->eff[0].val);
    n += func_00165090(id, p->eff[1].kind, p->eff[1].val);
    return n + func_00165090(id, p->eff[2].kind, p->eff[2].val);
}

int func_00165208(int i, int id)
{
    ItemInfo *p = &D_001DCD00[i].info;
    int n;

    n = func_001650B8(id, p->eff[0].kind, p->eff[0].val);
    n += func_001650B8(id, p->eff[1].kind, p->eff[1].val);
    return n + func_001650B8(id, p->eff[2].kind, p->eff[2].val);
}

int func_00165290(int i)
{
    return D_001DCD00[i].info.x12;
}

int func_001652B0(int i)
{
    return D_001DCD00[i].info.x14;
}

int func_001652D0(int i)
{
    return D_001DCD00[i].info.id;
}

/* Keeps the old assembler from turning the next lui into a lw (notes/BUILD.md). */
__asm__(".align 3");
int func_001652F0(int i)
{
    return D_001DCD00[i].a;
}

int func_00165310(int i)
{
    return D_001DCD00[i].b;
}

int func_00165330(int i)
{
    return D_001DCD00[i].c;
}

int func_00165350(int i)
{
    return D_001DCD00[i].d;
}

int func_00165370(int id)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (id == D_001DD3E8[i])
            return i;
    }
    return -1;
}

int func_001653B0(int i, int mask)
{
    return (D_001DCD00[i].info.flags & mask) != 0;
}

int func_001653D8(int n)
{
    if (n <= 0)
        return 0;
    return n < 63;
}

int func_001653F0(void)
{
    return 63;
}
