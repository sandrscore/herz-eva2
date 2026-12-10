#include "common.h"


#ifndef NULL
#define NULL 0
#endif

/* Number input: an eight-digit value edited digit by digit in a small window (one at a time). */
typedef struct WinRect {
    int x, y;                       /* +0x0 */
    int w, h;                       /* +0x8 */
} WinRect;

typedef struct NumIn {
    int win;                        /* +0x00 */
    int text;                       /* +0x04 */
    int cursor;                     /* +0x08 */
    int x, y;                       /* +0x0C */
    int value;                      /* +0x14 */
    int min;                        /* +0x18 */
    int max;                        /* +0x1C */
    int digit;                      /* +0x20 cursor digit, 0 (left) .. 7 */
    void (*func)(int value, void *arg);  /* +0x24 called when the value changes */
    void *arg;                      /* +0x28 */
} NumIn;

typedef struct NumIns {
    NumIn *slot[1];
} NumIns;

extern NumIns D_00314660;
extern unsigned short D_00215804;                               /* pad: held */
extern unsigned short D_00215814;                               /* pad: repeat */
extern void *func_0014A420(int size);                           /* debug alloc */
extern void func_0014A530(void *p);                             /* debug free */
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern void hhTaskTrans(void);
extern int *func_00147A48(void);                                /* font cell size */
extern int func_0014C5D0(int x, int y, int cols, int rows, int prio);  /* window create */
extern void func_0014C610(int win);
extern void func_0014C918(int win, int prio);
extern void func_0014C9B8(int win, WinRect *r);                 /* window rectangle */
extern int func_0014CFB0(int x, int y, int cols, int rows, int prio);  /* text create */
extern void func_0014D0A0(int text);
extern void func_0014D0E8(int text, int prio);
extern void func_0014D1B8(int text);                            /* text clear */
extern void func_0014D1F8(int text, const char *s);             /* text print */
extern int func_0014EF40(int x, int y, int cols, int rows, int prio);  /* cursor create */
extern void func_0014F000(int cur);
extern void func_0014F040(int cur, int x, int y);
extern void func_0014F0E8(int cur, int w, int h);
extern void func_0014F230(int cur, int prio);
int func_0014F660(int i, int n);
int func_0014F6C8(int i, int n);

#define my D_00314660

/* Held and repeating pad buttons. */
static __inline__ unsigned short padheld(void)
{
    return D_00215804;
}

static __inline__ unsigned short padrepeat(void)
{
    return D_00215814;
}

int func_0014F380(void)
{
    int i;

    for (i = 0; i < 1; i++) {
        if (my.slot[i] == NULL)
            return i;
    }
    return -1;
}

int func_0014F398(int x, int y)
{
    WinRect r;
    int *cell;
    int i;

    i = func_0014F380();
    if (i != -1) {
        my.slot[i] = func_0014A420(sizeof(NumIn));
        my.slot[i]->win = func_0014C5D0(x, y, 4, 1, -1);
        my.slot[i]->cursor = func_0014EF40(x, y, 1, 1, -1);
        my.slot[i]->text = func_0014CFB0(x, y, 4, 1, -1);
        func_0014C9B8(my.slot[i]->win, &r);
        my.slot[i]->digit = 7;
        my.slot[i]->max = 99999999;
        my.slot[i]->value = 0;
        my.slot[i]->min = 0;
        my.slot[i]->arg = NULL;
        my.slot[i]->func = NULL;
        my.slot[i]->x = r.x;
        my.slot[i]->y = r.y;
        cell = func_00147A48();
        func_0014F0E8(my.slot[i]->cursor, cell[0] / 2, cell[1]);
        func_0014F040(my.slot[i]->cursor, cell[0] / 2 * 7 + r.x, r.y);
    }
    return i;
}

void func_0014F500(int i)
{
    if (i != -1) {
        func_0014F000(my.slot[i]->cursor);
        func_0014D0A0(my.slot[i]->text);
        func_0014C610(my.slot[i]->win);
        func_0014A530(my.slot[i]);
        my.slot[i] = NULL;
    }
}

void func_0014F568(int i, int prio)
{
    if (i != -1) {
        func_0014C918(my.slot[i]->win, prio);
        func_0014F230(my.slot[i]->cursor, prio);
        func_0014D0E8(my.slot[i]->text, prio);
    }
}

void func_0014F5E8(int i, int min)
{
    if (i != -1)
        my.slot[i]->min = min;
}

void func_0014F610(int i, int max)
{
    if (i != -1)
        my.slot[i]->max = max;
}

void func_0014F638(int i, int value)
{
    if (i != -1)
        my.slot[i]->value = value;
}

/* Add 10^n, up to max. */
int func_0014F660(int i, int n)
{
    int v;
    int p;
    int k;

    if (i != -1) {
        p = 1;
        for (k = 0; k < n; k++)
            p *= 10;
        v = my.slot[i]->value + p;
        if (v > my.slot[i]->max)
            v = my.slot[i]->max;
        my.slot[i]->value = v;
        return v;
    }
    return 0;
}

/* Subtract 10^n, down to min. */
int func_0014F6C8(int i, int n)
{
    int v;
    int p;
    int k;

    if (i != -1) {
        p = 1;
        for (k = 0; k < n; k++)
            p *= 10;
        v = my.slot[i]->value - p;
        if (v < my.slot[i]->min)
            v = my.slot[i]->min;
        my.slot[i]->value = v;
        return v;
    }
    return 0;
}

void func_0014F730(int i, void (*func)(int value, void *arg), void *arg)
{
    if (i != -1) {
        my.slot[i]->func = func;
        my.slot[i]->arg = arg;
    }
}

#ifdef NON_MATCHING /* registers: the original keeps &my.slot[i] in v1 and the slot in v0 (spilled to the stack) */
/* Edit until decide (returns the value) or cancel (-1). */
int func_0014F758(int i)
{
    char buf[16];
    int *cell;
    NumIn *n;
    int x, y;
    int cursor, text;
    int value, digit;
    int redraw = 1;

    cell = func_00147A48();
    n = my.slot[i];
    cursor = n->cursor;
    text = n->text;
    value = n->value;
    digit = n->digit;
    x = n->x;
    y = n->y;
    do {
        if (redraw) {
            func_001BE248(buf, "%08d", value);
            func_0014D1B8(text);
            redraw = 0;
            func_0014D1F8(text, buf);
            if (my.slot[i]->func != NULL)
                my.slot[i]->func(value, my.slot[i]->arg);
        }
        hhTaskTrans();
        if (padrepeat() & 0x2000) {
            digit++;
            if (digit >= 8)
                digit = 0;
            func_0014F040(cursor, digit * (cell[0] / 2) + x, y);
        }
        if (padrepeat() & 0x8000) {
            digit--;
            if (digit < 0)
                digit = 7;
            func_0014F040(cursor, digit * (cell[0] / 2) + x, y);
        }
        if (padrepeat() & 0x1000) {
            redraw = 1;
            value = func_0014F660(i, 7 - digit);
        }
        if (padrepeat() & 0x4000) {
            redraw = 1;
            value = func_0014F6C8(i, 7 - digit);
        }
        if (padheld() & 0x43) {
            value = -1;
            break;
        }
    } while (!(padheld() & 0x2C));
    my.slot[i]->digit = digit;
    return value;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_206028", func_0014F758);
#endif

int func_0014F968(int x, int y)
{
    int i;
    int v;

    i = func_0014F398(x, y);
    func_0014F638(i, 0);
    func_0014F5E8(i, 0);
    func_0014F610(i, 99999999);
    v = func_0014F758(i);
    func_0014F500(i);
    return v;
}

int func_0014F9D8(int x, int y, int value, int min, int max, int prio,
                  void (*func)(int value, void *arg), void *arg)
{
    int i;

    i = func_0014F398(x, y);
    func_0014F638(i, value);
    func_0014F5E8(i, min);
    func_0014F610(i, max);
    func_0014F568(i, prio);
    func_0014F730(i, func, arg);
    value = func_0014F758(i);
    func_0014F500(i);
    return value;
}
