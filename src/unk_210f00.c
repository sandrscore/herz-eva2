/* The battle status bars ("atbar"): one per character, with a face, a gauge and a number. */
#include "common.h"
#include "desktop_place.h"

#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct WinRect {
    int x, y;                       /* +0x0 */
    int w, h;                       /* +0x8 */
} WinRect;

/* One character's bar. */
typedef struct AtBar {
    int on;                         /* +0x00 */
    int face;                       /* +0x04 */
    int val;                        /* +0x08 the gauge, 0..100 */
    int unkC;                       /* +0x0C */
    int flash;                      /* +0x10 frames left */
    int spr[13];                    /* +0x14 face, frame, gauge (3), digits (3), ..., (4) */
} AtBar;

typedef struct AtBarWork {
    int sheet;                      /* +0x000 */
    int unk4;
    AtBar bar[17];                  /* +0x008 by character, 1..16 */
    int task;                       /* +0x4D0 */
    int cur;                        /* +0x4D4 the bar sliding in or out */
    int dir;                        /* +0x4D8 1 in */
    int anim;                       /* +0x4DC */
    int unk4E0;
} AtBarWork;

extern AtBarWork D_0031F168;
extern WinRect D_001E60C8[3];                                   /* gauge parts */

typedef struct AtPos {
    short x, y;
} AtPos;
extern AtPos D_001E6020[2];                                     /* bar position, by face */

/* Each sprite's place in a bar. */
typedef struct AtLayout {
    int x, y;
    int prio;
} AtLayout;
extern AtLayout D_001E6028[13];

typedef struct AtUnk60F8 {
    char unk0[0x30];
} AtUnk60F8;
extern AtUnk60F8 D_001E60F8[];

/* A sprite whose colour pulses between two colours. */
typedef struct AtPulse {
    int unk0;
    int spr;                        /* +0x4 */
    int unk8;
    int count;                      /* +0xC */
} AtPulse;
extern AtPulse D_0031F650;
extern unsigned char D_001F1438[8];                             /* the two colours */
extern int D_0031F648;
extern unsigned int D_001D3A38;                                 /* frame counter */

extern int func_0014FBD0(int v, int lo, int hi);                /* clamp */
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern void func_0014BCB8(int spr, int frame);
extern void func_0014BD80(int spr, WinRect *rect);              /* rectangle set */
extern void func_0014B6C8(int spr, int a);                      /* alpha */
extern void func_0014B410(int spr);                             /* show */
extern void func_0014B458(int spr);                             /* hide */
extern int func_0014FAA0(int from, int to, int t, int n);       /* interpolate */
extern int func_0014FAF8(int from, int to, int t, int n);
extern int func_0010CC00(int n);                                /* random below n */
extern AtBar *func_00180670(int id);
extern int func_0014BB88(int sheet, int part, int x, int y, int prio);  /* sprite from a sheet part */
extern void func_0014BCF8(int spr);                             /* sprite free */
extern int func_0014BF30(const char *name);                     /* sheet load */
extern void func_0014BF50(int sheet);                           /* sheet free */
extern int func_00145498(void (*func)(void), void *arg);        /* per-frame callback */
extern void func_00145530(int task);
extern int func_00159D20(void);                                 /* the stat player */
extern int func_00152BC8(int cid);
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern void func_0014B5A0(int spr, int x, int y);               /* move */
extern void func_0014B668(int spr, int prio);
extern int func_0014FB68(int from, int to, int t, int n);
extern int func_0017AE78(void);
extern void func_0014BDF0(int spr, unsigned char *rgba);        /* colour */
extern void hhTaskTrans(void);

void func_00180F80(int id);
void func_00180FF8(int id);
void func_00181258(int id, int x, int y);
void func_00181390(int id, int y);

/* The three digit frames for v (17 is a blank). */
void func_001806A8(int v, int *digit)
{
    char buf[16];
    int i;

    func_001BE248(buf, "%3d", func_0014FBD0(v, 0, 100));
    for (i = 0; i < 3; i++) {
        if (buf[i] == ' ')
            *digit = 17;
        else
            *digit = buf[i] - '/';
        digit++;
    }
}

void func_00180728(int id, int v)
{
    AtBar *b = func_00180670(id);
    int digit[3];

    if (b != NULL) {
        func_001806A8(v, digit);
        func_0014BCB8(b->spr[5], digit[0]);
        func_0014BCB8(b->spr[6], digit[1]);
        func_0014BCB8(b->spr[7], digit[2]);
    }
}

/* Sets the gauge's width for v (0..96). */
void func_00180790(int id, int v)
{
    AtBar *b = func_00180670(id);
    WinRect r;
    int w, i;

    if (b != NULL) {
        w = func_0014FBD0(v, 0, 0x60) / 3 * 4 + 1;
        for (i = 0; i < 3; i++) {
            r = D_001E60C8[i];
            r.w = w;
            func_0014BD80(b->spr[2 + i], &r);
        }
    }
}

/* Per frame: number, gauge (with a little shake) and the flash after a change. */
void func_00180850(int id)
{
    AtBar *b = func_00180670(id);
    int d, a;

    if (b != NULL) {
        if (D_0031F648 == 0)
            b->flash = 0;
        d = 0;
        if (b->val % 100 != 0) {
            if (func_0010CC00(2) == 0)
                d = 3;
            if (func_0010CC00(2) == 0)
                d -= 3;
        }
        func_00180728(id, b->val);
        func_00180790(id, b->val + d);
        func_0014BCB8(b->spr[8], D_001D3A38 % 140 < 20 ? 17 : 13);
        if (b->flash > 0) {
            a = 0x80;
            if (b->flash > 0xE0)
                a = func_0014FAA0(0, 0x80, 0xF1 - b->flash, 16);
            if (b->flash < 16)
                a = func_0014FAA0(0, 0x80, b->flash, 16);
            func_0014B6C8(b->spr[3], a);
            func_0014B6C8(b->spr[4], a);
            if (b->unkC > 0) {
                func_0014B410(b->spr[2]);
                func_0014B458(b->spr[3]);
                func_0014B410(b->spr[4]);
            } else {
                func_0014B410(b->spr[2]);
                func_0014B410(b->spr[3]);
                func_0014B458(b->spr[4]);
            }
            func_0014B410(b->spr[9]);
            func_0014B410(b->spr[10]);
            func_0014B410(b->spr[11]);
            func_0014B410(b->spr[12]);
            func_0014B6C8(b->spr[9], a);
            func_0014B6C8(b->spr[10], a);
            func_0014B6C8(b->spr[11], a);
            func_0014B6C8(b->spr[12], a);
            b->flash--;
        } else {
            func_0014B410(b->spr[2]);
            func_0014B458(b->spr[3]);
            func_0014B458(b->spr[4]);
            func_0014B458(b->spr[9]);
            func_0014B458(b->spr[10]);
            func_0014B458(b->spr[11]);
            func_0014B458(b->spr[12]);
        }
    }
}

/* Slides the current bar in or out. */
void func_00180A90(void)
{
    int dir;

    if (D_0031F168.anim > 0) {
        dir = D_0031F168.dir;
        if (dir == 1) {
            func_00181258(D_0031F168.cur, func_0014FAF8(0x10C, 0, D_0031F168.anim, 32), 0);
            if (D_0031F168.anim == dir)
                func_00180F80(D_0031F168.cur);
        } else {
            func_00181258(D_0031F168.cur, func_0014FAF8(0, 0x10C, D_0031F168.anim, 32), 0);
            if (D_0031F168.anim == 32) {
                func_00180FF8(D_0031F168.cur);
                D_0031F168.cur = 0;
            }
        }
        if (D_0031F168.anim < 32) {
            D_0031F168.anim++;
        } else {
            D_0031F168.dir = 0;
            D_0031F168.anim = 0;
        }
    }
}

void func_00180B78(void)
{
    int i;

    func_00180A90();
    for (i = 1; i < 17; i++)
        if (D_0031F168.bar[i].on)
            func_00180850(i);
}

void func_00180BD8(int id, int sheet, int part, int face, int val)
{
    AtBar *b = func_00180670(id);

    if (b != NULL) {
        if (face == 0)
            PLACE(HUD_LEFT);
        else
            PLACE(HUD_RIGHT);
        b->spr[0] = func_0014BB88(sheet, part, 0, 0, 0x40);
        b->spr[1] = func_0014BB88(D_0031F168.sheet, 0x10, 0, 0, 0x40);
        b->spr[2] = func_0014BB88(D_0031F168.sheet, 0xE, 0, 0, 0x40);
        b->spr[3] = func_0014BB88(D_0031F168.sheet, 0x22, 0, 0, 0x40);
        b->spr[4] = func_0014BB88(D_0031F168.sheet, 0xF, 0, 0, 0x40);
        b->spr[5] = func_0014BB88(D_0031F168.sheet, 0xC, 0, 0, 0x40);
        b->spr[6] = func_0014BB88(D_0031F168.sheet, 0xC, 0, 0, 0x40);
        b->spr[7] = func_0014BB88(D_0031F168.sheet, 0xC, 0, 0, 0x40);
        b->spr[8] = func_0014BB88(D_0031F168.sheet, 0xC, 0, 0, 0x40);
        b->spr[9] = func_0014BB88(D_0031F168.sheet, 0xC, 0, 0, 0x40);
        b->spr[10] = func_0014BB88(D_0031F168.sheet, 0xC, 0, 0, 0x40);
        b->spr[11] = func_0014BB88(D_0031F168.sheet, 0xC, 0, 0, 0x40);
        b->spr[12] = func_0014BB88(D_0031F168.sheet, 0xC, 0, 0, 0x40);
        PLACE(MIDDLE);
        b->face = face;
        b->on = 1;
        b->val = val;
        b->unkC = 0;
        b->flash = 0;
    }
}

void func_00180DC0(int id)
{
    AtBar *b = func_00180670(id);
    int i;

    if (b != NULL) {
        for (i = 0; i < 13; i++)
            func_0014BCF8(b->spr[i]);
        b->on = 0;
    }
}

void func_00180E20(void)
{
    func_001BD148(&D_0031F168, 0, sizeof(AtBarWork));
}

void func_00180E48(void)
{
    func_001BD148(&D_0031F168, 0, sizeof(AtBarWork));
}

void func_00180E70(void)
{
    int i;

    D_0031F168.sheet = func_0014BF30("atbar_ft");
    for (i = 1; i < 17; i++) {
        func_00180BD8(i, D_0031F168.sheet, i + 0x11, i != func_00159D20(), func_00152BC8(i));
        func_00181390(i, 0x40);
        func_00181258(i, 0x10C, 0);
    }
    D_0031F168.task = func_00145498(func_00180B78, 0);
}

void func_00180F28(void)
{
    int i;

    func_00145530(D_0031F168.task);
    for (i = 1; i < 17; i++)
        func_00180DC0(i);
    func_0014BF50(D_0031F168.sheet);
}

void func_00180F80(int id)
{
    AtBar *b = func_00180670(id);
    int i;

    if (b != NULL) {
        for (i = 0; i < 13; i++)
            func_0014B410(b->spr[i]);
        func_0014B458(b->spr[3]);
        func_0014B458(b->spr[4]);
        b->on = 1;
    }
}

void func_00180FF8(int id)
{
    AtBar *b = func_00180670(id);
    int i;

    if (b != NULL) {
        for (i = 0; i < 13; i++)
            func_0014B458(b->spr[i]);
        b->on = 0;
    }
}

void func_00181058(int id, int x, int y)
{
    AtBar *b = func_00180670(id);
    int i;

    if (b != NULL) {
        for (i = 0; i < 13; i++)
            func_0014B5A0(b->spr[i], D_001E6028[i].x + x, D_001E6028[i].y + y);
        b->flash = 0;
        b->unkC = 0;
    }
}


/* Shows the last change as a sign and two digits. */
void func_001810F8(AtBar *b)
{
    char buf[16];
    int d[4];

    func_001BE248(buf, "%d    ", b->unkC < 0 ? -b->unkC : b->unkC);
    d[0] = b->unkC > 0 ? 11 : 12;
    d[1] = buf[0] - '/';
    d[2] = buf[1] == ' ' ? 17 : buf[1] - '/';
    d[3] = buf[2] == ' ' ? 17 : buf[2] - '/';
    func_0014BCB8(b->spr[9], d[0]);
    func_0014BCB8(b->spr[10], d[1]);
    func_0014BCB8(b->spr[11], d[2]);
    func_0014BCB8(b->spr[12], d[3]);
}

int func_001811C0(int id)
{
    AtBar *b = func_00180670(id);

    int v = 0;

    if (b != NULL)
        v = b->val;
    return v;
}

/* Sets the gauge to v; returns the change. */
int func_001811F0(int id, int v)
{
    AtBar *b = func_00180670(id);
    int d;

    if (b != NULL) {
        if (v != b->val) {
            d = v - b->val;
            b->val = v;
            b->flash = 0xF0;
            b->unkC = d;
            func_001810F8(b);
            return d;
        }
    }
    return 0;
}

void func_00181258(int id, int x, int y)
{
    AtBar *b = func_00180670(id);

    if (b != NULL)
        func_00181058(id, D_001E6020[b->face].x + x, D_001E6020[b->face].y + y);
}

/* Slides bar id in (0 for none), sliding out the one shown. */
void func_001812E0(int id, int x)
{
    if (D_0031F168.cur) {
        func_00181258(D_0031F168.cur, 0x10C, 0);
        func_00180FF8(D_0031F168.cur);
        D_0031F168.cur = 0;
        D_0031F168.dir = 0;
        D_0031F168.anim = 0;
    }
    if (id) {
        D_0031F168.cur = id;
        D_0031F168.dir = 1;
        D_0031F168.anim = 1;
        func_00180F80(id);
    }
    D_0031F168.unk4E0 = x;
}

void func_00181368(void)
{
    if (D_0031F168.cur) {
        D_0031F168.anim = 1;
        D_0031F168.dir = 2;
    }
    D_0031F168.unk4E0 = 0;
}

void func_00181390(int id, int prio)
{
    AtBar *b = func_00180670(id);
    int i;

    if (b != NULL)
        for (i = 0; i < 13; i++)
            func_0014B668(b->spr[i], prio + D_001E6028[i].prio);
}

void func_00181410(int id, int a)
{
    AtBar *b = func_00180670(id);
    int i;

    if (b != NULL)
        for (i = 0; i < 13; i++)
            func_0014B6C8(b->spr[i], a);
}

#ifdef EVA2_DESKTOP
static void place_bar(AtBar *b, int place)
{
    int i;

    for (i = 0; i < 13; i++)
        desktop_place_sprite(b->spr[i], place);
}
#endif

void func_00181470(int id, int x, int y, int prio)
{
    AtBar *b = func_00180670(id);

    if (b != NULL) {
        func_00180F80(id);
        func_0014B458(b->spr[0]);
        func_0014B458(b->spr[1]);
        func_00181390(id, prio);
        func_00181058(id, x, y);
#ifdef EVA2_DESKTOP
        place_bar(b, PLACE_MIDDLE);     /* on the status page */
#endif
    }
}

void func_00181520(int id)
{
    AtBar *b = func_00180670(id);

    if (b != NULL) {
        func_00180FF8(id);
        func_0014B410(b->spr[0]);
        func_0014B410(b->spr[1]);
        func_00181390(id, 0x40);
        func_00181058(id, D_001E6020[b->face].x, D_001E6020[b->face].y);
        func_00181410(id, 0x80);
#ifdef EVA2_DESKTOP
        place_bar(b, b->face == 0 ? PLACE_HUD_LEFT : PLACE_HUD_RIGHT);
#endif
    }
}

/* Step t of n of the player's bar sliding in from the left and the current one from the right. */
void func_001815C8(int t, int n)
{
    int x, y;

    func_00159D20();                    /* result unused in the original */
    x = D_001E6020[0].x + func_0014FB68(0, -0x10C, t, n);
    y = D_001E6020[0].y;
    func_00181058(func_00159D20(), x, y);
    if (D_0031F168.cur) {
        x = D_001E6020[1].x + func_0014FB68(0, 0x10C, t, n);
        func_00181058(D_0031F168.cur, x, D_001E6020[1].y);
    }
}

void func_001816A8(void)
{
    while (D_0031F168.anim)
        hhTaskTrans();
}

/* Shows the two bars of a duel and slides them in. */
void func_001816F0(int val1, int val2)
{
    int i;
    int e = 15;
    int n = 32;

    D_0031F168.sheet = func_0014BF30("atbar_ft");
    D_0031F168.unk4 = func_0014BF30("atbar_bt");
    func_00180BD8(1, D_0031F168.sheet, func_0014FBD0(0x12, 0x12, 0x21), 0, val1);
    func_00180F80(1);
    func_00181258(1, 0, 0);
    func_00180BD8(e, D_0031F168.unk4, func_0014FBD0(func_0017AE78(), 1, 15), 1, val2);
    func_00180F80(e);
    func_00181258(e, 0, 0);
    D_0031F168.cur = e;
    D_0031F168.unk4E0 = 1;
    D_0031F168.task = func_00145498(func_00180B78, 0);
    for (i = 1; i <= 32; i++) {
        func_001815C8(n - i, i);
        hhTaskTrans();
    }
    hhTaskTrans();
}

void func_00181828(void)
{
    D_0031F168.cur = 0;
    D_0031F168.unk4E0 = 0;
    func_00145530(D_0031F168.task);
    func_00180DC0(1);
    func_00180DC0(15);
    func_0014BF50(D_0031F168.sheet);
    func_0014BF50(D_0031F168.unk4);
}

AtUnk60F8 *func_00181878(int i)
{
    return &D_001E60F8[i];
}

int func_00181898(void)
{
    return 0x3BC;
}

void func_001818A0(void)
{
    unsigned char c[4];
    int t = D_0031F650.count % 120;

    t = t > 60 ? 120 - t : t;
    c[0] = func_0014FAA0(D_001F1438[0], D_001F1438[4], t, 60);
    c[1] = func_0014FAA0(D_001F1438[1], D_001F1438[5], t, 60);
    c[2] = func_0014FAA0(D_001F1438[2], D_001F1438[6], t, 60);
    c[3] = func_0014FAA0(D_001F1438[3], D_001F1438[7], t, 60);
    func_0014BDF0(D_0031F650.spr, c);
    D_0031F650.count++;
}
