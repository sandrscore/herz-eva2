/* unk_20d4a0: the slide-in background (two sheet parts that wipe in over a tiled, scrolling
 * backdrop) and the window-colour rectangles. */
#include "common.h"
#include "desktop_place.h"

#define NULL 0

typedef struct WinRect {
    int x, y;                       /* +0x0 */
    int w, h;                       /* +0x8 */
} WinRect;

typedef struct Slide {
    WinRect r;                      /* +0x00 where the part sits */
    int img;                        /* +0x10 sheet sprite, -1 when none */
    int prim;                       /* +0x14 its gradient edge, -1 when none */
} Slide;

/* D_0031D0A8; unk_20d3c8 scrolls spr[1..5]. */
typedef struct SlideBg {
    int sheet;                      /* +0x00 */
    int title;                      /* +0x04 sprite faded with the slide, -1 when none */
    int prio;                       /* +0x08 */
    Slide s[2];                     /* +0x0C left part, +0x24 right part */
    int on;                         /* +0x3C backdrop loaded */
    int t;                          /* +0x40 scroll time */
    int task;                       /* +0x44 scroll task, -1 when none */
    int tex;                        /* +0x48 "tile01" */
    int spr[7];                     /* +0x4C backdrop primitives */
} SlideBg;

/* Window primitives for func_00146000 (type, z, then shape and corner colours). */
typedef struct RectPrim {
    int type;
    int z;
    WinRect r;
    unsigned char col[4][4];
} RectPrim;

typedef struct LinePrim {
    int type;
    int z;
    WinRect r;
    unsigned char col[2][4];
} LinePrim;

typedef struct FlatPrim {
    int type;
    int z;
    WinRect r;
    unsigned char col[4];
} FlatPrim;

typedef struct TriPrim {
    int type;
    int z;
    int v[6];
    unsigned char col[4];
} TriPrim;

typedef struct WinSlots {
    char pad0[0x580];
    int used[16];                   /* +0x580 */
} WinSlots;

extern SlideBg D_0031D0A8;
extern WinSlots D_0031D110;
extern void *D_001DE3C0[7];                                     /* backdrop primitive templates */

extern int func_0014B898(const char *name, int a, int b, int prio);   /* texture load */
extern void func_0014B988(int no);                              /* free */
extern void func_0014BD80(int no, WinRect *rect);               /* rectangle set */
extern void func_0014BD10(int no, WinRect *rect);               /* rectangle get */
extern void func_0014BE90(int sheet, int part, WinRect *rect);  /* part size */
extern int func_0014BB88(int sheet, int part, int x, int y, int prio);
extern void func_0014BCF8(int spr);
extern void func_0014B410(int no);                              /* show */
extern void func_0014B458(int spr);                             /* hide */
extern void func_0014B5A0(int spr, int x, int y);
extern void func_0014B6C8(int no, int v);
extern int func_00146000(void *p);                              /* primitive create */
extern void func_00146130(int prim);                            /* primitive free */
extern void func_00146180(int i);                               /* show */
extern void func_001461C8(int i);                               /* hide */
extern void func_001462F0(int i, int a);                        /* fade */
extern int func_00145498(void (*func)(void), void *arg);        /* per-frame task */
extern void func_00145530(int task);
extern void func_001490B8(WinRect *r, int x, int y, int w, int h);
extern void func_00149160(WinRect *r, int x, int y, int w, int h);
extern void func_00149140(int *v, int x0, int y0, int x1, int y1, int x2, int y2);
extern void func_00149118(unsigned char *c, unsigned char r, unsigned char g, unsigned char b,
                          unsigned char a);                     /* set a colour */
extern int func_0014FAA0(int from, int to, int t, int n);       /* interpolate */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern void hhTaskTrans(void);
extern void func_00169F28(void);                                /* backdrop scroll */
extern int func_00169DD8(int tex, int x0, int y0, int x1, int y1, int w, int h, int a0, int a1);
extern void func_00169F10(int prim);
void func_0016A548(int t);
void func_0016A708(int t);

/* Loads the backdrop: the tile texture and its seven primitives, hidden. */
void func_0016A000(void)
{
    SlideBg *bg = &D_0031D0A8;
    
    WinRect r;
    int i;

    bg->on = 1;
    PLACE(REPEAT);
    bg->tex = func_0014B898("tile01", 0, 0, 100);
    PLACE(STRETCH);
    func_001490B8(&r, 0, 0, 0x200, 0x1C0);
    func_0014BD80(bg->tex, &r);
    for (i = 0; i < 7; i++) {
        D_0031D0A8.spr[i] = func_00146000(D_001DE3C0[i]);
        func_001461C8(D_0031D0A8.spr[i]);
    }
    PLACE(MIDDLE);
}

void func_0016A0B8(void)
{
    int i;

    if (D_0031D0A8.task != -1)
        func_00145530(D_0031D0A8.task);
    for (i = 0; i < 7; i++)
        func_00146130(D_0031D0A8.spr[i]);
    func_0014B988(D_0031D0A8.tex);
}

/* Fades the backdrop in (in != 0) or out at step t of 36. */
void func_0016A130(int in, int t)
{
    int a, i;

    if (D_0031D0A8.on) {
        if (!in)
            t = 36 - t;
        a = func_0014FAA0(0, 0x80, t, 36);
        for (i = 0; i < 7; i++)
            func_001462F0(D_0031D0A8.spr[i], a);
    }
}

void func_0016A1C0(int scroll)
{
    SlideBg *bg = &D_0031D0A8;

    if (!bg->on)
        return;
    if (!scroll) {
        func_00146180(bg->spr[0]);
        func_00146180(bg->spr[6]);
        return;
    }
    bg->task = func_00145498(func_00169F28, NULL);
    func_0014B410(bg->tex);
    func_00146180(bg->spr[1]);
    func_00146180(bg->spr[2]);
    func_00146180(bg->spr[3]);
    func_00146180(bg->spr[4]);
    func_00146180(bg->spr[5]);
}

void func_0016A268(int scroll)
{
    SlideBg *bg = &D_0031D0A8;

    if (!bg->on)
        return;
    if (!scroll) {
        func_00145530(bg->task);
        func_0014B458(bg->tex);
        func_001461C8(bg->spr[1]);
        func_001461C8(bg->spr[2]);
        func_001461C8(bg->spr[3]);
        func_001461C8(bg->spr[4]);
        func_001461C8(bg->spr[5]);
        bg->task = -1;
        return;
    }
    func_001461C8(bg->spr[0]);
    func_001461C8(bg->spr[6]);
}

void func_0016A308(void)
{
    int i;

    func_001BD148(&D_0031D0A8, 0, sizeof(D_0031D0A8));
    D_0031D0A8.sheet = -1;
    D_0031D0A8.title = -1;
    for (i = 0; i < 2; i++) {
        D_0031D0A8.s[i].img = -1;
        D_0031D0A8.s[i].prim = -1;
    }
    D_0031D0A8.task = -1;
    D_0031D0A8.tex = -1;
    for (i = 6; i >= 0; i--)
        D_0031D0A8.spr[i] = -1;
}

void func_0016A3B0(void)
{
    func_001BD148(&D_0031D0A8, 0, sizeof(D_0031D0A8));
}

/* Sets up the slide: part0 enters from the left, part1 from the right along the bottom. */
void func_0016A3D8(int sheet, int part0, int part1, int title, int prio)
{
    WinRect r;

    func_0016A308();
    D_0031D0A8.title = title;
    D_0031D0A8.sheet = sheet;
    D_0031D0A8.prio = prio;
    PLACE(BAR_LEFT);
    if (part0 != -1) {
        D_0031D0A8.s[0].img = func_0014BB88(sheet, part0, 0, 0, prio);
        func_0014BD10(D_0031D0A8.s[0].img, &D_0031D0A8.s[0].r);
    }
    PLACE(BAR_RIGHT);
    if (part1 != -1) {
        func_0014BE90(D_0031D0A8.sheet, part1, &r);
        D_0031D0A8.s[1].img = func_0014BB88(D_0031D0A8.sheet, part1, 0, 0x1C0 - r.h, prio);
        func_0014BD10(D_0031D0A8.s[1].img, &D_0031D0A8.s[1].r);
    }
    PLACE(MIDDLE);
}

void func_0016A4C8(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (D_0031D0A8.s[i].img != -1)
            func_0014BCF8(D_0031D0A8.s[i].img);
        if (D_0031D0A8.s[i].prim != -1)
            func_00169F10(D_0031D0A8.s[i].prim);
    }
    func_0016A3B0();
}

#ifdef EVA2_DESKTOP
/* The same wipes from the edges of a wider picture (0 left, 1 right). */
static int slide_wide(int side, int t)
{
    Slide *s = &D_0031D0A8.s[side];
    int m = desktop_margin();
    int end = s->r.w >= 511 ? 512 + m : s->r.w;     /* its thin end goes on too */
    int front = (end + m + 64) * t / 36 - m - 64;
    WinRect r = s->r;

    if (m == 0)
        return 0;
    if (s->prim != -1) {
        func_00169F10(s->prim);
        s->prim = -1;
    }
    if (side)
        r.x = 0x200 - r.w;
    func_0014BD80(s->img, &r);
    if (side)
        func_0014B5A0(s->img, r.x, 0x8000);
    desktop_place_sprite(s->img, t < 36 ? PLACE_WIPE(PLACE_BAR_LEFT + side, side ? 512 - front : front) : PLACE_BAR_LEFT + side);
    if (t > 0)
        func_0014B410(s->img);
    else
        func_0014B458(s->img);
    return 1;
}
#endif

/* Wipes the left part in at step t: its width grows from step 5, with a soft edge. */
void func_0016A548(int t)
{
    Slide *s = &D_0031D0A8.s[0];
    WinRect r;
    int x, y, h, e, k;

#ifdef EVA2_DESKTOP
    if (slide_wide(0, t))
        return;
#endif
    if (t >= 5) {
        r = s->r;
        r.w = r.w * (t - 4) / 32;
        func_0014BD80(s->img, &r);
        func_0014B410(s->img);
    } else {
        func_0014B458(s->img);
    }
    if (s->prim != -1) {
        func_00169F10(s->prim);
        s->prim = -1;
    }
    r = s->r;
    r.w = r.w * (t - 4) / 32;
    x = r.x;
    y = r.y;
    h = r.h;
    e = x + r.w;
    if (t < 5) {
        k = t;
        s->prim = func_00169DD8(s->img, 0, 0, x, y, k * 16, h, k * 32, 0);
    } else if (t <= 32) {
        s->prim = func_00169DD8(s->img, r.w, 0, e, y, 0x40, h, 0x80, 0);
    } else if (t < 36) {
        k = t - 32;
        s->prim = func_00169DD8(s->img, r.w, 0, e, y, (4 - k) * 16, h, 0x80, k * 32);
    }
}

/* Wipes the right part in at step t from the right edge. */
void func_0016A708(int t)
{
    Slide *s = &D_0031D0A8.s[1];
    WinRect r;
    int x, y, ry;

#ifdef EVA2_DESKTOP
    if (slide_wide(1, t))
        return;
#endif
    if (t >= 5) {
        r = s->r;
        r.w = r.w * (t - 4) / 32;
        r.x = 0x200 - r.w;
        func_0014BD80(s->img, &r);
        func_0014B5A0(s->img, r.x, 0x8000);
        func_0014B410(s->img);
    } else {
        func_0014B458(s->img);
    }
    if (s->prim != -1) {
        func_00169F10(s->prim);
        s->prim = -1;
    }
    r = s->r;
    y = 0x1C0 - r.h;
    ry = r.y;
    if (t < 5) {
        r.w = r.w * t / 32;
        x = 0x200 - r.w;
        s->prim = func_00169DD8(s->img, x, y, x, ry, t * 16, r.h, 0, t * 32);
    } else if (t <= 32) {
        r.w = r.w * (t - 4) / 32;
        x = 0x1C0 - r.w;    /* sic: the game uses 0x1C0 (the screen height) here, 0x200 elsewhere */
        s->prim = func_00169DD8(s->img, x, y, x, ry, 0x40, r.h, 0, 0x80);
    } else if (t < 36) {
        r.w = r.w * (t - 4) / 32;
        s->prim = func_00169DD8(s->img, 0, y, r.x, ry, (36 - t) * 16, r.h, (t - 32) * 32, 0x80);
    }
}

/* One step of the slide in (in != 0) or out. */
void func_0016A928(int in, int t)
{
    if (!in)
        t = 36 - t;
    if (D_0031D0A8.s[0].img != -1)
        func_0016A548(t);
    if (D_0031D0A8.s[1].img != -1)
        func_0016A708(t);
    if (D_0031D0A8.title != -1) {
        int a = func_0014FAA0(0, 0x80, t, 36);

        func_0014B6C8(D_0031D0A8.title, a);
    }
}

/* Runs the slide in over 36 frames. */
void func_0016A9D8(void)
{
    int i;

    func_0014B410(D_0031D0A8.title);
    func_0016A1C0(0);
    for (i = 1; i < 37; i++) {
        func_0016A928(1, i);
        func_0016A130(1, i);
        hhTaskTrans();
    }
    hhTaskTrans();
    func_0016A1C0(1);
}

/* Runs the slide out over 36 frames. */
void func_0016AA48(void)
{
    int i;

    func_0016A268(0);
    for (i = 1; i < 37; i++) {
        func_0016A928(0, i);
        func_0016A130(0, i);
        hhTaskTrans();
    }
    hhTaskTrans();
    func_0014B458(D_0031D0A8.title);
    func_0016A268(1);
}

/* Slides in parts 1 and 2 of sheet over the backdrop. */
void func_0016AAC0(int sheet, int prio)
{
    func_0016A3D8(sheet, 1, 2, -1, prio);
    func_0016A000();
    func_0016A9D8();
}

void func_0016AAF0(void)
{
    func_0016AA48();
    func_0016A0B8();
    func_0016A4C8();
}

#ifdef EVA2_DESKTOP
enum { BAR_CORNER = 150, BAR_EDGE = 15 };   /* the words are left of and above these */
static int bar_corner = -1;
#endif

/* Swaps the right part for another part of the sheet. */
void func_0016AB18(int part)
{
    WinRect r;

#ifdef EVA2_DESKTOP
    func_0014BCF8(bar_corner);
    bar_corner = -1;
#endif
    if (D_0031D0A8.s[1].img != -1) {
        func_0014B988(D_0031D0A8.s[1].img);
        func_0014BE90(D_0031D0A8.sheet, part, &r);
        PLACE(BAR_RIGHT);
        D_0031D0A8.s[1].img = func_0014BB88(D_0031D0A8.sheet, part, 0, 0x1C0 - r.h, D_0031D0A8.prio);
        PLACE(MIDDLE);
        func_0014BD10(D_0031D0A8.s[1].img, &D_0031D0A8.s[1].r);
        func_0014B410(D_0031D0A8.s[1].img);
    }
}

#ifdef EVA2_DESKTOP
/* The same without the words in the dark corner at its left, where the caller puts others. The bar
 * is then in two pieces, so another part must be back before it slides out. */
void desktop_bar_blank(int part)
{
    WinRect r, piece;

    func_0016AB18(part);
    if (D_0031D0A8.s[1].img == -1)
        return;
    r = D_0031D0A8.s[1].r;
    piece = r;
    piece.x += BAR_CORNER;
    piece.w -= BAR_CORNER;
    piece.h = BAR_EDGE;
    PLACE(BAR_RIGHT);
    bar_corner = func_0014BB88(D_0031D0A8.sheet, part, 0, 0, D_0031D0A8.prio);
    PLACE(MIDDLE);
    func_0014BD80(bar_corner, &piece);
    func_0014B5A0(bar_corner, BAR_CORNER, 0x1C0 - r.h);
    func_0014B410(bar_corner);
    piece = r;
    piece.y += BAR_EDGE;
    piece.h -= BAR_EDGE;
    func_0014BD80(D_0031D0A8.s[1].img, &piece);
    func_0014B5A0(D_0031D0A8.s[1].img, 0, 0x1C0 - piece.h);
}
#endif

/* A rank 0 (best) to 4 for a value out of 100. */
int func_0016ABA8(int v)
{
    if (v > 80)
        return 0;
    if (v > 50)
        return 1;
    if (v > 30)
        return 2;
    if (v > 10)
        return 3;
    return 4;
}

/* The first free window slot, -1 when all 16 are used. */
int func_0016ABE8(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (!D_0031D110.used[i])
            return i;
    }
    return -1;
}

void func_0016AC30(void)
{
    func_001BD148(&D_0031D110, 0, sizeof(D_0031D110));
}

void func_0016AC58(void)
{
    func_001BD148(&D_0031D110, 0, sizeof(D_0031D110));
}

/* The window colour at step t of n, from light (0) to dark (n). */
void func_0016AC80(unsigned char *c, int t, int n)
{
    c[0] = func_0014FAA0(0xF0, 0xA0, t, n);
    c[1] = func_0014FAA0(0xD0, 0x80, t, n);
    c[2] = 0x20;
    c[3] = 0x80;
}

/* A w*h window in the light colour. */
int func_0016ACF8(int w, int h, int z)
{
    RectPrim p;
    unsigned char c[4];

    func_0016AC80(c, 0, 1);
    p.type = 5;
    p.z = z;
    func_001490B8(&p.r, 0, 0, w, h);
    func_00149118(p.col[0], c[0], c[1], c[2], c[3]);
    func_00149118(p.col[1], c[0], c[1], c[2], c[3]);
    func_00149118(p.col[2], c[0], c[1], c[2], c[3]);
    func_00149118(p.col[3], c[0], c[1], c[2], c[3]);
    return func_00146000(&p);
}

/* A w*h window in the dark colour. */
int func_0016ADD0(int w, int h, int z)
{
    RectPrim p;
    unsigned char c[4];

    func_0016AC80(c, 1, 1);
    p.type = 5;
    p.z = z;
    func_001490B8(&p.r, 0, 0, w, h);
    func_00149118(p.col[0], c[0], c[1], c[2], c[3]);
    func_00149118(p.col[1], c[0], c[1], c[2], c[3]);
    func_00149118(p.col[2], c[0], c[1], c[2], c[3]);
    func_00149118(p.col[3], c[0], c[1], c[2], c[3]);
    return func_00146000(&p);
}

/* A w*h window shaded from light (corners 0 and 3) to dark (1 and 2). */
int func_0016AEA8(int w, int h, int z)
{
    RectPrim p;
    unsigned char a[4], b[4];

    func_0016AC80(a, 0, 1);
    func_0016AC80(b, 1, 1);
    p.type = 5;
    p.z = z;
    func_001490B8(&p.r, 0, 0, w, h);
    func_00149118(p.col[0], a[0], a[1], a[2], a[3]);
    func_00149118(p.col[1], b[0], b[1], b[2], b[3]);
    func_00149118(p.col[2], b[0], b[1], b[2], b[3]);
    func_00149118(p.col[3], a[0], a[1], a[2], a[3]);
    return func_00146000(&p);
}

/* As func_0016AEA8 with the dark side at step t of n. */
int func_0016AF90(int t, int n, int w, int h, int z)
{
    RectPrim p;
    unsigned char a[4], b[4];

    func_0016AC80(a, 0, 1);
    func_0016AC80(b, t, n);
    p.type = 5;
    p.z = z;
    func_001490B8(&p.r, 0, 0, w, h);
    func_00149118(p.col[0], a[0], a[1], a[2], a[3]);
    func_00149118(p.col[1], b[0], b[1], b[2], b[3]);
    func_00149118(p.col[2], b[0], b[1], b[2], b[3]);
    func_00149118(p.col[3], a[0], a[1], a[2], a[3]);
    return func_00146000(&p);
}

/* As func_0016AEA8 with the light side at step t of n. */
int func_0016B090(int t, int n, int w, int h, int z)
{
    RectPrim p;
    unsigned char a[4], b[4];

    func_0016AC80(a, t, n);
    func_0016AC80(b, 1, 1);
    p.type = 5;
    p.z = z;
    func_001490B8(&p.r, 0, 0, w, h);
    func_00149118(p.col[0], a[0], a[1], a[2], a[3]);
    func_00149118(p.col[1], b[0], b[1], b[2], b[3]);
    func_00149118(p.col[2], b[0], b[1], b[2], b[3]);
    func_00149118(p.col[3], a[0], a[1], a[2], a[3]);
    return func_00146000(&p);
}

/* A line of length w shaded from step t to step t + w of n. */
int func_0016B180(int t, int n, int w, int h, int z)
{
    LinePrim p;
    unsigned char a[4], b[4];

    func_0016AC80(a, t, n);
    func_0016AC80(b, t + w, n);
    p.type = 1;
    p.z = z;
    func_00149160(&p.r, 0, 0, w, h);
    func_00149118(p.col[0], a[0], a[1], a[2], a[3]);
    func_00149118(p.col[1], b[0], b[1], b[2], b[3]);
    return func_00146000(&p);
}

/* A translucent black w*h shadow. */
int func_0016B250(int w, int h, int z)
{
    FlatPrim p;

    p.type = 4;
    p.z = z;
    func_001490B8(&p.r, 0, 0, w, h);
    func_00149118(p.col, 0, 0, 0, 0x60);
    return func_00146000(&p);
}

/* A translucent black triangle shadow. */
int func_0016B2A8(int w, int h, int z)
{
    TriPrim p;

    p.type = 2;
    p.z = z;
    func_00149140(p.v, 0, 0, 0, h, w, h);
    func_00149118(p.col, 0, 0, 0, 0x60);
    return func_00146000(&p);
}
