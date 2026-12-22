/* unk_20d3c8: game fades (gmFadeIn and friends) on top of the fade levels in unk_20c970,
 * a two-rectangle gradient primitive, and a five-sprite scrolling background. */
#include "common.h"

typedef struct WinRect {
    int x, y;                       /* +0x0 */
    int w, h;                       /* +0x8 */
} WinRect;

/* A two-rectangle primitive with a colour per corner (func_00146000). */
typedef struct GradPrim {
    int type;                       /* +0x00 */
    int z;                          /* +0x04 */
    WinRect a, b;                   /* +0x08 */
    unsigned char col[4][4];        /* +0x28 */
} GradPrim;

/* The scrolling background: five sprites around a centre that wraps every 300 frames. */
typedef struct ScrollBg {
    char pad0[8];
    int z;                          /* +0x08 D_0031D0B0 */
    char padC[0x34];
    int t;                          /* +0x40 */
    char pad44[0xC];
    int spr[5];                     /* +0x50 centre, above, left, right, below */
} ScrollBg;

extern int D_0031CCA8[0x100];                                   /* fade levels (unk_20c970) */
extern ScrollBg D_0031D0A8;
extern int D_0031D0B0;                                          /* D_0031D0A8.z */

extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern void func_00169B08(int id, int time, int from, int to);  /* fade */
extern void func_00169B98(int id);
extern void func_00169BC8(int id);                              /* fade off */
extern void *func_0014BE58(int no);                             /* texture */
extern void func_001462E0(void *tex);
extern void func_001490B8(WinRect *r, int x, int y, int w, int h);
extern void func_00149118(unsigned char *c, unsigned char r, unsigned char g, unsigned char b,
                          unsigned char a);                     /* set a colour */
extern int func_00146000(GradPrim *p);
extern void func_00146130(int prim);
extern void func_00146210(int i, int x, int y);                 /* move */
extern int func_0014FAA0(int from, int to, int t, int n);       /* interpolate */

/* Fades id in from its current level over time frames. */
void func_00169BE0(const char *by, int id, int time)
{
    func_001433A8("gmFadeIn By %s (%d, %d)\n", by, id, time);
    func_00169B08(id, time, D_0031CCA8[id], 0);
    func_00169B98(id);
}

/* Fades id out to black. */
void func_00169C48(int id, int time)
{
    func_00169B08(id, time, D_0031CCA8[id], 0x80);
    func_00169B98(id);
}

/* Fades id to half. */
void func_00169C88(int id, int time)
{
    func_00169B08(id, time, D_0031CCA8[id], 0x40);
    func_00169B98(id);
}

void func_00169CC8(int id, int time)
{
    func_00169B08(id, time, D_0031CCA8[id], 0x40);
    func_00169B98(id);
}

void func_00169D08(int id, int time)
{
    func_00169B08(id, time, D_0031CCA8[id], 0);
}

/* The first fade with a level set, 0 when none. */
int func_00169D30(void)
{
    int i;

    for (i = 1; i < 0x100; i++) {
        if (D_0031CCA8[i])
            return i;
    }
    return 0;
}

/* Clears every fade. */
void func_00169D78(void)
{
    int i;

    for (i = 1; i < 0x100; i++) {
        if (D_0031CCA8[i])
            func_00169BC8(i);
    }
}

/* Draws texture tex as two w*h rectangles with alpha a0 at corners 0 and 3, a1 at 1 and 2. */
int func_00169DD8(int tex, int x0, int y0, int x1, int y1, int w, int h, int a0, int a1)
{
    GradPrim p;

    func_001462E0(func_0014BE58(tex));
    p.type = 6;
    func_001490B8(&p.a, x0, y0, w, h);
    func_001490B8(&p.b, x1, y1, w, h);
    func_00149118(p.col[0], 0x80, 0x80, 0x80, a0);
    func_00149118(p.col[1], 0x80, 0x80, 0x80, a1);
    func_00149118(p.col[2], 0x80, 0x80, 0x80, a1);
    func_00149118(p.col[3], 0x80, 0x80, 0x80, a0);
    p.z = D_0031D0B0;
    return func_00146000(&p);
}

void func_00169F10(int prim)
{
    func_00146130(prim);
}

/* Moves the five background sprites one frame along their 300-frame loop. */
void func_00169F28(void)
{
    ScrollBg *bg = &D_0031D0A8;
    int x = func_0014FAA0(0x200, -0x200, bg->t, 0xF0);
    int y = func_0014FAA0(0x1C0, -0x1C0, bg->t, 0xF0);

    func_00146210(bg->spr[0], x, y);
    func_00146210(bg->spr[1], x, y - 0x1C0);
    func_00146210(bg->spr[2], x - 0x200, y);
    func_00146210(bg->spr[3], x + 0x200, y);
    func_00146210(bg->spr[4], x, y + 0x1C0);
    bg->t = (bg->t + 1) % 300;
}
