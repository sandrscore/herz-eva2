/* cpitem.c: per-person item lists (up to ITEMSIZE item ids). */
#include "common.h"
#include "game_assert.h"

#define NULL 0
#define ITEMSIZE 16

/* debug.c: an assert with a printf message (0x1501b0). */
extern void func_001501B0(const char *expr, const char *file, int line, const char *fmt, ...);
#define ASSERTMSG(e, args...) ((e) ? (void)0 : func_001501B0(#e, __FILE__, __LINE__, args))

typedef struct ItemList {
    int size;                       /* +0x84 in the person record */
    unsigned char item[ITEMSIZE];
} ItemList;

extern char *func_001596F8(int id);                             /* gmchara.c: person record lookup */
extern int func_001433A8(const char *fmt, ...);                 /* debug print */
extern int func_0010CC00(int n);                                /* random below n */
extern int func_0014DAB0(int x, int y, int w, int h, int color); /* menu create */
extern void func_0014DCE0(int menu, int value, const char *s);  /* menu item */
extern void func_0014E6B0(int menu, int v);
extern int func_0014DDF8(int menu, int start);                  /* menu run: item or < 0 */
extern void func_0014DC50(int menu);                            /* menu delete */
extern int func_00168090(int cid);

/* unk_164ec8 and unk_209fa0: the item table */
extern void func_001650E0(int cid, int i);
extern int func_00165148(int a, int mode);
extern int func_00165160(int i);
extern int func_00165180(int i, int id);
extern int func_00165208(int i, int id);
extern int func_00165290(int i);
extern int func_001652B0(int i);
extern int func_001652D0(int i);
extern int func_001652F0(int i);
extern int func_00165310(int i);
extern int func_00165330(int i);
extern int func_00165350(int i);
extern int func_00165370(int id);
extern int func_001653D8(int n);

ItemList *func_00165B60(int id);
int func_00166838(int cid, int sno);

ItemList *func_00165B60(int id)
{
    char *person = func_001596F8(id);
#line 29
    ASSERT(person);
    return (ItemList *)(person + 132);
}

/* Close the gaps left by removed items. */
void func_00165BB0(int cid)
{
    ItemList *item = func_00165B60(cid);
    int i, j;

    for (i = 0; i < item->size; i++) {
        if (item->item[i] == 0) {
            for (j = i + 1; j < item->size; j++) {
                if (item->item[j] != 0) {
                    item->item[i] = item->item[j];
                    item->item[j] = 0;
                    break;
                }
            }
        }
    }
}

int func_00165C68(int cid)
{
    return func_00165B60(cid)->size;
}

int func_00165C88(int cid, int sno)
{
    ItemList *item = func_00165B60(cid);
#line 104
    ASSERT(sno<item->size);
    return func_001652F0(item->item[sno]);
}

int func_00165CE8(int cid, int sno)
{
    ItemList *item = func_00165B60(cid);
#line 127
    ASSERT(sno<item->size);
    return func_00165310(item->item[sno]);
}

int func_00165D48(int cid, int sno)
{
    ItemList *item = func_00165B60(cid);
#line 150
    ASSERT(sno<item->size);
    return func_00165330(item->item[sno]);
}

int func_00165DA8(int cid, int sno)
{
    ItemList *item = func_00165B60(cid);
#line 173
    ASSERT(sno<item->size);
    return func_00165350(item->item[sno]);
}

/* gmCharaItemGain */
void func_00165E08(int cid, int ino)
{
    ItemList *item = func_00165B60(cid);
#line 196
    ASSERTMSG(item->size<ITEMSIZE, "cid:(%d) ino:(%d) size:(%d)\n", cid, ino, item->size);
    if (func_001653D8(ino))
        item->item[item->size++] = ino;
    else
        func_001433A8("[!] gmCharaItemGain(%d,%d): 無効なアイテムＩＤです。\n", cid, ino);
}

void func_00165EC8(int cid, int sno)
{
    ItemList *item = func_00165B60(cid);
#line 222
    ASSERTMSG(sno<item->size, "cid:(%d) sno:(%d)\n", cid, sno);
    item->item[sno] = 0;
    func_00165BB0(cid);
    item->size--;
}

int func_00165F58(int cid, int mask)
{
    int i, n = 0;
    int size = func_00165C68(cid);

    for (i = 0; i < size; i++) {
        if (func_00165160(func_00166838(cid, i)) & mask)
            n++;
    }
    return n;
}

/* Sum of the first test over the distinct items held. */
int func_00165FE8(int cid, int id)
{
    ItemList *item = func_00165B60(cid);
    int i, j, n = 0;

    for (i = 0; i < item->size; i++) {
        for (j = 0; j < i; j++) {
            if (item->item[i] == item->item[j])
                break;
        }
        if (i == j)
            n += func_00165180(item->item[i], id);
    }
    return n;
}

int func_001660D0(int cid, int id)
{
    ItemList *item = func_00165B60(cid);
    int i, j, n = 100;

    for (i = 0; i < item->size; i++) {
        for (j = 0; j < i; j++) {
            if (item->item[i] == item->item[j])
                break;
        }
        if (i == j)
            n += func_00165208(item->item[i], id);
    }
    return n;
}

void func_001661B8(int cid, int sno)
{
    func_001650E0(cid, func_00166838(cid, sno));
}

int func_001661E8(int cid, int sno)
{
    return func_00165148(cid, func_00166838(cid, sno));
}

/* The highest-valued item of a kind, or -1. It returns the first match's item id, but
 * the slot of any better one. */
int func_00166218(int cid, int kind)
{
    ItemList *item = func_00165B60(cid);
    int i, j, best, v, sno;

    for (i = 0; i < item->size; i++) {
        if (kind == func_001652B0(item->item[i]))
            break;
    }
    if (i == item->size)
        return -1;
    sno = item->item[i];
    best = func_001652D0(sno);
    for (j = i + 1; j < item->size; j++) {
        if (kind == func_001652B0(item->item[j])) {
            v = func_001652D0(item->item[j]);
            if (best < v) {
                best = v;
                sno = j;
            }
        }
    }
    return sno;
}

int func_00166320(int cid)
{
    ItemList *item = func_00165B60(cid);
    int i, k, sno = -1, best = -1;

    for (i = 0; i < item->size; i++) {
        k = func_00165370(item->item[i]);
        if (best < k) {
            best = k;
            sno = i;
        }
    }
    return sno;
}

int func_001663C0(int cid)
{
    int sno = func_00166320(cid);

    if (sno == -1)
        return 0;
    return func_00165B60(cid)->item[sno];
}

int func_00166410(int cid)
{
    int ino = func_001663C0(cid);

    if (ino != 0)
        return func_00165370(ino);
    return -1;
}

/* Drop the cheapest item that has a price. */
void func_00166450(int cid)
{
    ItemList *item = func_00165B60(cid);
    int i, v, min = 0x7FFFFFFF, sno = -1;

    for (i = 0; i < item->size; i++) {
        v = func_001652D0(item->item[i]);
        if (v != 0 && v < min) {
            min = v;
            sno = i;
        }
    }
    if (sno >= 0)
        func_00165EC8(cid, sno);
}

/* Drop a random item that has one of the flags; returns its id. */
int func_00166530(int cid, int mask)
{
    unsigned char slot[ITEMSIZE];
    ItemList *item;
    int i, n, sno, ino;

    i = 0;
    n = 0;
    item = func_00165B60(cid);
    for (; i < item->size; i++) {
        if (func_00165160(item->item[i]) & mask)
            slot[n++] = i;
    }
    sno = slot[func_0010CC00(n)];
    ino = item->item[sno];
    func_00165EC8(cid, sno);
    return ino;
}

int func_001665F0(int cid)
{
    ItemList *item = func_00165B60(cid);
    int sno = func_0010CC00(item->size);
    int ino = item->item[sno];

    func_001433A8("item slot%d/%d = %d\n", sno, item->size, ino);
    return ino;
}

/* Pick an item with one of the flags from a menu. */
int func_00166650(int cid, int mask)
{
    ItemList *item = func_00165B60(cid);
    int i, n = 0, menu, r;

    for (i = 0; i < item->size; i++) {
        if (func_00165160(item->item[i]) & mask)
            n++;
    }
    menu = func_0014DAB0(0x4000, 160, 10, n < 9 ? n : 8, -1);
    for (i = 0; i < item->size; i++) {
        if (func_00165160(item->item[i]) & mask)
            func_0014DCE0(menu, i, (const char *)func_001652F0(item->item[i]));
    }
    func_0014E6B0(menu, 2);
    r = func_0014DDF8(menu, 0);
    func_0014DC50(menu);
    return r;
}

int func_00166790(int cid, int mask)
{
    int sno, ino;

    do {
        sno = func_00166650(cid, mask);
    } while (sno == -1);
    ino = func_00165B60(cid)->item[sno];
    func_00165EC8(cid, sno);
    return ino;
}

int func_00166808(int cid, int sno)
{
    return func_00165B60(cid)->item[sno];
}

int func_00166838(int cid, int sno)
{
    return func_00165B60(cid)->item[sno];
}

int func_00166868(int cid, int ino)
{
    ItemList *item = func_00165B60(cid);
    int i;

    for (i = 0; i < item->size; i++) {
        if (ino == item->item[i])
            return 1;
    }
    return 0;
}

int func_001668D0(int cid, int ino)
{
    ItemList *item = func_00165B60(cid);
    int i;

    for (i = 0; i < item->size; i++) {
        if (ino == item->item[i])
            return i;
    }
    return -1;
}

/* The slot with the lowest value (the original passes the slot number, not the item). */
int func_00166938(int cid)
{
    ItemList *item = func_00165B60(cid);
    int v[2];
    int i, sno = -1;

    if (item->size > 0) {
        sno = 0;
        for (i = 1; i < item->size; i++) {
            v[0] = func_001652D0(sno);
            v[1] = func_001652D0(i);
            if (v[1] < v[0])
                sno = i;
        }
    }
    return sno;
}

void func_001669D0(int cid)
{
    int sno = func_00166938(cid);
#line 891
    ASSERT(sno>=0);
    func_00165EC8(cid, sno);
}

int func_00166A28(int cid, int sno)
{
    return func_00165160(func_00166838(cid, sno));
}

int func_00166A48(int cid, int sno)
{
    return func_001652D0(func_00166838(cid, sno));
}

/* Hand the item in a slot to another person. */
void func_00166A68(int from, int to, int sno)
{
    int ino = func_00166838(from, sno);

    func_00165EC8(from, sno);
    func_00165E08(to, ino);
}

int func_00166AC8(int cid, int sno)
{
    int ino = func_00166838(cid, sno);
    int v = func_00165290(ino);

    if (ino == 11 && func_00168090(cid))
        return 0;
    return v;
}
