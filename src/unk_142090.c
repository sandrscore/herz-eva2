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
extern GsPacket19 D_001D88D0[4];                                /* blur */
extern GsPacket38 D_001D8D90[2];                                /* mode 1 */
extern GsPacket25 D_001D9250[2];                                /* mode 2 */
extern void *D_001F19D0, *D_001F19D4;                           /* draw buffers */
extern struct GsEnvCtx D_00333870;
extern ScreenFx *func_00139138(void);
extern void func_00197AA8(int a, int b);
extern void func_001095A8(void *p, int qwc);                    /* send */
extern void func_00109130(void);
extern int func_001B9A70(float f);                              /* float to int */
extern void func_0013F9C8(struct GsEnvCtx *env, int a, int b, int c, int d, int fix);
extern void func_0013FC00(struct GsEnvCtx *env, int ofx, int ofy);
extern void func_0013FE70(struct GsEnvCtx *env, int fbp, int unused, int fbw, int psm, int fbmsk);
extern void func_0018DFB0(void);
extern void func_0018F160(void);
extern void func_00190950(void *buf);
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

#ifdef NON_MATCHING /* register allocation and scheduling of the four packet copies */
void func_00142210(void)
{
    GsPacket19 *p;

    p = &D_001D8540[1];
    *p = p[-1];
    GS_SET_Y(D_001D8540[1].q[13].lo, 0x100000);
    GS_SET_Y(D_001D8540[1].q[15].lo, 0x1C100000);
    p = &D_001D88D0[1];
    *p = p[-1];
    p = &D_001D88D0[2];
    *p = p[-2];
    p = &D_001D88D0[3];
    *p = p[-3];
    D_001D88D0[0].q[11].lo &= ~0x40;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_142090", func_00142210);
#endif

void func_001423B8(int field)
{
    *(volatile int *)0x1000A020 = 19;
    *(volatile int *)0x1000A010 = (int)&D_001D8540[field] & 0x0FFFFFFF;
    *(volatile int *)0x1000A000 = 0x101;
    func_00197AA8(0, 0);
}

INCLUDE_ASM("asm/nonmatchings/unk_142090", func_00142430);

#ifdef NON_MATCHING /* the original loads the fade as a word and stores the byte through the packet base */
void func_00142608(void)
{
    if (D_001D84F0 && func_00139138()->fade) {
        ((unsigned char *)&D_001D87A0.q[12])[3] = -0x80 - func_00139138()->fade;
        func_001095A8(&D_001D87A0, 19);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_142090", func_00142608);
#endif

void func_00142668(int fbmsk)
{
    if (func_00139138()->fade == 0 && func_00139138()->blur == 0.0f)
        func_0013FE70(&D_00333870, 0x38, 0x38, 8, 1, fbmsk);
    else
        func_0013FE70(&D_00333870, 0x118, 0x118, 8, 1, fbmsk);
}

#ifdef NON_MATCHING /* the original loads %hi of the flag into v1, not v0 */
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
#else
INCLUDE_ASM("asm/nonmatchings/unk_142090", func_001426F8);
#endif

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
    *(volatile int *)0x1000A020 = 38;
    *(volatile int *)0x1000A010 = (int)&D_001D8D90[field] & 0x0FFFFFFF;
    *(volatile int *)0x1000A000 = 0x101;
    func_00197AA8(0, 0);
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
    *(volatile int *)0x1000A020 = 25;
    *(volatile int *)0x1000A010 = (int)&D_001D9250[field] & 0x0FFFFFFF;
    *(volatile int *)0x1000A000 = 0x101;
    func_00197AA8(0, 0);
}
