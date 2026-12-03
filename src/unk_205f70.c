#include "common.h"


#ifndef NULL
#define NULL 0
#endif

/* Menu cursors: a bar of two debug gradient rectangles (top and bottom halves). */
typedef struct WinRect {
    int x, y;                       /* +0x0 */
    int w, h;                       /* +0x8 */
} WinRect;

typedef struct GradDesc {           /* debug primitive description, type 5 */
    int type;                       /* +0x00 */
    int pri;                        /* +0x04 */
    WinRect rect;                   /* +0x08 */
    unsigned char col[4][4];        /* +0x18 */
} GradDesc;

typedef struct Cursor {
    int prim[2];                    /* +0x00 top, bottom */
    int prio;                       /* +0x08 */
    WinRect rect;                   /* +0x0C */
} Cursor;

typedef struct Cursors {
    Cursor ent[32];                 /* +0x000 */
    Cursor *slot[32];               /* +0x380 */
} Cursors;

extern Cursors D_00314260;
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern void func_00147B78(WinRect *r, int x, int y, int cols, int rows);
extern void func_001490B8(WinRect *r, int x, int y, int w, int h);  /* aligned rectangle */
extern void func_00149118(unsigned char *c, int r, int g, int b, int a);
extern int func_00146000(GradDesc *d);                          /* debug primitive create */
extern void func_00146130(int i);                               /* delete */
extern void func_00146180(int i);                               /* show */
extern void func_001461C8(int i);                               /* hide */
extern void func_00146210(int i, int x, int y);                 /* move */
extern void func_001462A0(int i, int prio);
extern void func_001462F0(int i, int a);                        /* fade */
extern void func_00146368(int i, int v);                        /* brightness */
extern void func_00146420(int i, int w, int h);                 /* size */
extern void func_001464D8(GradDesc *d, int type, int pri);      /* description clear */
void func_0014ECB0(int i);
void func_0014EED8(int i);

#define my D_00314260

int func_0014EC68(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (my.slot[i] == NULL)
            return i;
    }
    return -1;
}

/* Build the two halves. */
void func_0014ECB0(int i)
{
    GradDesc d;
    Cursor *c;
    WinRect *r;
    int prio;

    c = my.slot[i];
    prio = c->prio;
    r = &c->rect;
    func_001464D8(&d, 5, prio);
    func_001490B8(&d.rect, 0, 0, 0x200, 0x1C0);
    func_00149118(d.col[0], 0x50, 0, 0, 0x80);
    func_00149118(d.col[1], 0x50, 0, 0, 0x80);
    func_00149118(d.col[2], 0x3C, 0, 0, 0x80);
    func_00149118(d.col[3], 0x3C, 0, 0, 0x80);
    my.slot[i]->prim[0] = func_00146000(&d);
    func_00146420(my.slot[i]->prim[0], r->w, r->h / 2);
    func_00146210(my.slot[i]->prim[0], r->x, r->y);
    func_001464D8(&d, 5, prio);
    func_001490B8(&d.rect, 0, 0, 0x200, 0x1C0);
    func_00149118(d.col[0], 0x3C, 0, 0, 0x80);
    func_00149118(d.col[1], 0x3C, 0, 0, 0x80);
    func_00149118(d.col[2], 0x28, 0, 0, 0x80);
    func_00149118(d.col[3], 0x28, 0, 0, 0x80);
    my.slot[i]->prim[1] = func_00146000(&d);
    func_00146420(my.slot[i]->prim[1], r->w, r->h / 2);
    func_00146210(my.slot[i]->prim[1], r->x, r->y + r->h / 2);
}

void func_0014EED8(int i)
{
    func_00146130(my.slot[i]->prim[0]);
    func_00146130(my.slot[i]->prim[1]);
}

void func_0014EF18(void)
{
    func_001BD148(&my, 0, sizeof(my));
}

int func_0014EF40(int x, int y, int cols, int rows, int prio)
{
    int i;

    i = func_0014EC68();
    if (i != -1) {
        my.slot[i] = &my.ent[i];
        if (prio < 0)
                prio = 0x18;
        my.slot[i]->prio = prio;
        func_00147B78(&my.slot[i]->rect, x, y, cols, rows);
        func_0014ECB0(i);
    }
    return i;
}

void func_0014F000(int i)
{
    if (i != -1) {
        func_0014EED8(i);
        my.slot[i] = NULL;
    }
}

void func_0014F040(int i, int x, int y)
{
    Cursor *c;
    int half;

    if (i != -1) {
        c = my.slot[i];
        half = c->rect.h / 2;
        c->rect.x = x;
        c->rect.y = y;
        func_00146210(c->prim[0], x, y);
        func_00146210(my.slot[i]->prim[1], x, y + half);
    }
}

void func_0014F0E8(int i, int w, int h)
{
    if (i != -1) {
        my.slot[i]->rect.w = w;
        my.slot[i]->rect.h = h;
        func_00146420(my.slot[i]->prim[0], w, h / 2);
        func_00146420(my.slot[i]->prim[1], w, h / 2);
    }
}

void func_0014F180(int i)
{
    if (i != -1) {
        func_00146180(my.slot[i]->prim[0]);
        func_00146180(my.slot[i]->prim[1]);
    }
}

void func_0014F1D8(int i)
{
    if (i != -1) {
        func_001461C8(my.slot[i]->prim[0]);
        func_001461C8(my.slot[i]->prim[1]);
    }
}

void func_0014F230(int i, int prio)
{
    if (i != -1) {
        func_001462A0(my.slot[i]->prim[0], prio);
        func_001462A0(my.slot[i]->prim[1], prio);
    }
}

void func_0014F2A0(int i, int a)
{
    if (i != -1) {
        func_001462F0(my.slot[i]->prim[0], a);
        func_001462F0(my.slot[i]->prim[1], a);
    }
}

void func_0014F310(int i, int v)
{
    if (i != -1) {
        func_00146368(my.slot[i]->prim[0], v);
        func_00146368(my.slot[i]->prim[1], v);
    }
}

