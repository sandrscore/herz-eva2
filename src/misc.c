/* Small helpers: an integer atan2, a picture loader, the wait for CD reads, a copy wrapper,
 * the fixed-point sine and the sound start-up and shut-down. */
#define EVA2_NO_HEADER_STRINGS /* this TU has no header block */
#include "common.h"
#include "game_assert.h"
#include "game/texture.h"

extern short D_002826A0[0x401];         /* sin, quarter wave (gsbuf.c) */
extern short D_00282EA8[0x401];         /* atan(i / 1024) (gsbuf.c) */
extern int D_001D838C;                  /* nonzero while tasks run */
extern char D_002876B8[];

extern void func_001051D0(const char *file, int line, const char *expr);
extern void *func_0014A420(int size);                           /* debug alloc */
extern void func_0014A530(void *p);                             /* debug free */
extern void func_00135DC8(int *ent, void *buf);
extern TexInfo *func_0010A628(char *pp, int trans);
extern int func_001962F0(int mode);
extern void hhTaskTrans(void);
extern void *func_001BCF94(void *d, const void *s, int n);      /* memcpy */
extern void func_001ABA60(int);
extern void func_001ABA68(int);
extern void func_001AD440(void);
extern void func_001AD518(void *buf, int n, int x);
extern void func_001AD618(void);
extern void func_001AD4A8(void);
extern int func_001ABA98(int core, int cmd, ...);
extern void func_0010F278(void);
extern void func_0010D118(void);
extern void func_00110D08(void);
extern void func_0010DCA8(void);
extern void func_0010F6C0(void);
extern void func_00110528(void);
extern void func_0010D268(int);
extern void func_0010EEF0(int, int);
extern void func_001105C0(void);
extern void func_0010F778(void);
extern void func_0010DDD0(void);
extern void func_00110D48(void);

void func_0010D0A8(void);

/* Integer angle (4096 = one turn) of the vector (x, y), from the arctangent table. */
int func_0010CDD0(int y, int x)
{
    int oct;
    int t;

    oct = 0;
    if (x < 0) {
        x = -x;
        oct = 3;
    }
    if (y < 0) {
        y = -y;
        oct ^= 7;
    }
    if (x < y) {
        int tmp = x;
        x = y;
        oct ^= 1;
        y = tmp;
    }
#line 127
    ASSERT(x!=0);
    t = D_00282EA8[(int)((((long)y << 10) + (x >> 1)) / x)];
    if (!(oct & 1)) {
        t += oct << 9;
    } else {
        t = ((oct + 1) << 9) - t;
    }
    return t;
}

/* Loads a picture from a file entry and turns it into a texture. */
TexInfo *func_0010CEB8(int *ent, int trans)
{
    char *pp;
    TexInfo *tex;

    pp = func_0014A420(*ent);
    func_00135DC8(ent + 1, pp);
    tex = func_0010A628(pp, trans);
    func_0014A530(pp);
    return tex;
}

void func_0010CF20(void)
{
    while (func_001962F0(1) != 2) {
        if (D_001D838C) {
            hhTaskTrans();
        }
    }
}

void func_0010CF78(void *dst, const void *src, int n)
{
    func_001BCF94(dst, src, n);
}

/* Fixed-point sine: 4096 = one turn and 1.0. */
int func_0010CF90(int a)
{
    int i;

    i = a & 0x3FF;
    if (a & 0x400) {
        i = 0x400 - i;
    }
    if (a & 0x800) {
        return -D_002826A0[i];
    }
    return D_002826A0[i];
}

void func_0010CFE0(void)
{
    func_001ABA60(0);
    func_001ABA68(0x20);
    func_001AD440();
    func_001AD518(D_002876B8, 0x20, 0);
    func_0010F278();
    func_0010D0A8();
    func_0010D118();
    func_00110D08();
    func_0010DCA8();
    func_0010F6C0();
    func_00110528();
    func_0010D268(1);
    func_0010EEF0(0x7F, 0x7F);
}

void func_0010D068(void)
{
    func_001105C0();
    func_0010F778();
    func_0010DDD0();
    func_00110D48();
    func_001AD618();
    func_001AD4A8();
}

void func_0010D0A8(void)
{
    func_001ABA98(0, 0x8F, 0);
    func_001ABA98(3, 0x83, 0x104, 0, 0);
    func_001ABA98(3, 0x82, 1);
    func_001ABA98(3, 0x84, 0x3F, 0x3F);
    func_001ABA98(3, 0x80, 0x7F, 0x7F);
}
