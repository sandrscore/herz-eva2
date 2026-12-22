#define EVA2_NO_HEADER_STRINGS /* this TU has no rodata */
#include "common.h"

/* Display packets: for each field (interlace) a GIF packet is kicked on DMA channel 2. Each
 * packet set has two copies; the second has its Y coordinates moved for the other field.
 * Mode D_001D84F4 picks the set. */
typedef unsigned long u_long;       /* EE: 64-bit */
typedef struct GsQword { u_long lo, hi; } GsQword;
typedef struct GsPacket19 { GsQword q[19]; } GsPacket19;
typedef struct GsPacket25 { GsQword q[25]; } GsPacket25;
typedef struct GsPacket38 { GsQword q[38]; } GsPacket38;
typedef struct GsXyz {              /* an XYZ2 value as the game declares it */
    u_long X : 14;
    u_long pad0 : 2;
    u_long Y : 14;
    u_long pad1 : 2;
    u_long Z : 32;
} GsXyz;
typedef struct GsBlurPacket {       /* sprite: the previous frame over the screen */
    GsQword head[13];
    GsXyz xy0;                      /* +0xD0 XYZ2 (upper left) */
    u_long pad0;
    GsQword uv1;
    GsXyz xy1;                      /* +0xF0 XYZ2 (lower right) */
    u_long pad1;
    GsQword tail[3];
} GsBlurPacket;
typedef struct ScreenFx {           /* func_00139138() */
    char pad[0x14];
    int fade;                       /* +0x14 */
    float blur;                     /* +0x18 */
} ScreenFx;
struct GsEnvCtx;
typedef struct GsRgbaq {           /* sceGsRgbaq */
    u_long R : 8;
    u_long G : 8;
    u_long B : 8;
    u_long A : 8;
    u_long Q : 32;
} GsRgbaq;

extern int D_001D84F0;                                          /* blur active (packet C sent) */
extern int D_001D84F4;                                          /* display mode */
extern char D_001D84F8[];
extern GsPacket19 D_001D8540[2];                                /* mode 0 */
extern GsPacket19 D_001D87A0;                                   /* fade */
extern GsBlurPacket D_001D88D0[4];                              /* blur */
extern GsPacket38 D_001D8D90[2];                                /* mode 1 */
extern GsPacket25 D_001D9250[2];                                /* mode 2 */
extern void *D_001F19D0, *D_001F19D4;                           /* draw buffers */
extern struct GsEnvCtx D_00333870;
extern ScreenFx *func_00139138(void);
extern void sceGsSyncPath(int a, int b);
extern void func_001095A8(void *p, int qwc);                    /* send */
extern void func_00109130(void);
extern unsigned long func_001B9A70(float f);                    /* float to u_long (__fixunssfdi) */
extern void func_0013F9C8(struct GsEnvCtx *env, int a, int b, int c, int d, int fix);
extern void func_0013FC00(struct GsEnvCtx *env, int ofx, int ofy);
extern void func_0013FE70(struct GsEnvCtx *env, int fbp, int unused, int fbw, int psm, int fbmsk);
extern void func_0018DFB0(void);
extern void func_0018F160(void);
extern int func_00190950(void *buf);   /* int: declared void, its result register is free and func_001426F8 loads %hi into v0 */
extern void func_00190F88(void *buf, int x, int y, int w, int h, int c);
extern void func_00191770(void *buf, int a, int b, int c, int d, int e);
extern void func_001917E0(void *buf, int a, int b, int c);
extern void func_00191F38(void *buf, void *a);
extern void func_00192210(void *buf, int a);
void func_00142210(void);
void func_001423B8(int field);
void func_001427B0(void);
void func_00142878(int field);
void func_001428F0(void);
void func_001429A0(int field);

#ifdef EVA2_DESKTOP
extern void desktop_present(const void *even, const void *odd, int qwc);
#endif

/* Set the Y field (bits 16-29, 12.4 fixed point) of an XYZ2 value. */
#define GS_SET_Y(v, y) ((v) = ((v) & ~0x3FFF0000) | (y))

void func_00142090(void)
{
    func_0018DFB0();
    func_0018F160();
    ((char *)D_001F19D0)[0xEA] = 0;
    func_00191770(D_001F19D0, 0x38, 0x38, 8, 1, 0);
    func_001917E0(D_001F19D0, 0xA8, 0x30, 0);
    func_00190F88(D_001F19D0, 0, 0, 512, 448, -2);
    func_00191F38(D_001F19D4, D_001D84F8);
    func_00192210(D_001F19D4, 0);
    func_00142210();
    func_001427B0();
    func_001428F0();
    D_001D84F0 = 0;
}

void func_00142158(int field)
{
    switch (D_001D84F4) {
    case 0:
        func_001423B8(field == 0);
        break;
    case 1:
        func_00142878(field == 0);
        break;
    case 2:
        func_001429A0(field == 0);
        break;
    }
}

void func_001421D8(int mode)
{
    D_001D84F4 = mode;
}

int func_001421E8(void)
{
    return D_001D84F4;
}

void func_001421F8(int field)
{
    func_001423B8(field == 0);
}

void func_00142210(void)
{
    GsPacket19 *p;
    GsBlurPacket *b, *dst;

    p = &D_001D8540[1];
    *p = p[-1];
    GS_SET_Y(D_001D8540[1].q[13].lo, 0x100000);
    GS_SET_Y(D_001D8540[1].q[15].lo, 0x1C100000);
    b = &D_001D88D0[1];
    *b = b[-1];
    b = &D_001D88D0[2];
    dst = b;
    *dst = dst[-2];
    b = &D_001D88D0[3];
    dst = b;
    *dst = dst[-3];
    D_001D88D0[0].head[11].lo &= ~0x40;
}

void func_001423B8(int field)
{
#ifdef EVA2_DESKTOP
    desktop_present(&D_001D8540[0], &D_001D8540[1], 19);
#else
    *(volatile int *)0x1000A020 = 19;
    *(volatile int *)0x1000A010 = (int)&D_001D8540[field] & 0x0FFFFFFF;
    *(volatile int *)0x1000A000 = 0x101;
#endif
    sceGsSyncPath(0, 0);
}

/* Blur: draw the previous frame over the screen, squeezed by the blur amount. */
void func_00142430(void)
{
    GsBlurPacket *pk;
    float b;
    int right;

    if (D_001D84F0 && func_00139138()->blur != 0.0f && func_00139138()->fade == 0) {
        func_0013F9C8(&D_00333870, 0, 2, 0, 1, 0);
        func_00109130();
        b = func_00139138()->blur * 0.8f;
        pk = &D_001D88D0[0];
        D_001D88D0[0].xy0.X = func_001B9A70(b * 16.0f);
        D_001D88D0[0].xy0.Y = 0;
        right = 512 * 16;
        D_001D88D0[0].xy1.X = right;
        D_001D88D0[0].xy1.Y = 448 * 16;
        D_001D88D0[1].xy0.X = 0;
        D_001D88D0[1].xy0.Y = 0;
        D_001D88D0[1].xy1.X = func_001B9A70((512.0f - b) * 16.0f);
        D_001D88D0[1].xy1.Y = 448 * 16;
        func_001095A8(pk, 19);
        func_001095A8(&D_001D88D0[1], 19);
        func_0013FE70(&D_00333870, 0x38, 0x38, 8, 1, 0);
        func_0013FC00(&D_00333870, 0x7000, 0x7200);
        func_0013F9C8(&D_00333870, 0, 1, 0, 1, 0);
        do {                    /* the original does not tail-call */
            func_00109130();
        } while (0);
    }
}

void func_00142608(void)
{
    if (D_001D84F0 && func_00139138()->fade) {
        do {                    /* no tail call; the packet base stays in a register */
            int fade = func_00139138()->fade;
            GsPacket19 *pk = &D_001D87A0;

            ((unsigned char *)&pk->q[12])[3] = -0x80 - fade;
            func_001095A8(pk, 19);
        } while (0);
    }
}

void func_00142668(int fbmsk)
{
    if (func_00139138()->fade == 0 && func_00139138()->blur == 0.0f)
        func_0013FE70(&D_00333870, 0x38, 0x38, 8, 1, fbmsk);
    else
        func_0013FE70(&D_00333870, 0x118, 0x118, 8, 1, fbmsk);
}

void func_001426F8(void)
{
    if (func_00139138()->fade == 0 && func_00139138()->blur == 0.0f) {
        func_00191770(D_001F19D0, 0x38, 0x38, 8, 1, 0);
        func_00190950(D_001F19D0);
        D_001D84F0 = 0;
    } else {
        func_00191770(D_001F19D0, 0x118, 0x118, 8, 1, 0);
        func_00190950(D_001F19D0);
        D_001D84F0 = 1;
    }
}

void func_001427B0(void)
{
    GsPacket38 *p = &D_001D8D90[1];

    *p = p[-1];
    GS_SET_Y(D_001D8D90[1].q[24].lo, 0x180000);
    GS_SET_Y(D_001D8D90[1].q[26].lo, 0x1C180000);
    GS_SET_Y(D_001D8D90[1].q[14].lo, 0x280000);
    GS_SET_Y(D_001D8D90[1].q[16].lo, 0x1C280000);
    GS_SET_Y(D_001D8D90[1].q[19].lo, 0x280000);
    GS_SET_Y(D_001D8D90[1].q[21].lo, 0x1C280000);
}

void func_00142878(int field)
{
#ifdef EVA2_DESKTOP
    desktop_present(&D_001D8D90[0], &D_001D8D90[1], 38);
#else
    *(volatile int *)0x1000A020 = 38;
    *(volatile int *)0x1000A010 = (int)&D_001D8D90[field] & 0x0FFFFFFF;
    *(volatile int *)0x1000A000 = 0x101;
#endif
    sceGsSyncPath(0, 0);
}

void func_001428F0(void)
{
    GsPacket25 *p = &D_001D9250[1];

    *p = p[-1];
    GS_SET_Y(D_001D9250[1].q[14].lo, 0x100000);
    GS_SET_Y(D_001D9250[1].q[16].lo, 0x1C100000);
    GS_SET_Y(D_001D9250[1].q[19].lo, 0x100000);
    GS_SET_Y(D_001D9250[1].q[21].lo, 0x1C100000);
}

void func_001429A0(int field)
{
#ifdef EVA2_DESKTOP
    desktop_present(&D_001D9250[0], &D_001D9250[1], 25);
#else
    *(volatile int *)0x1000A020 = 25;
    *(volatile int *)0x1000A010 = (int)&D_001D9250[field] & 0x0FFFFFFF;
    *(volatile int *)0x1000A000 = 0x101;
#endif
    sceGsSyncPath(0, 0);
}
