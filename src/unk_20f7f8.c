/* Event screen effects: a screen shake, a fade of the whole screen, a sine pulse of a
 * colour layer, fade-in/out of the black layer, frame waits that the debug skip button can
 * cut short, and a scrolling banner. */
#include "common.h"

typedef struct ScreenFade {
    int mode;                       /* +0x0 0 ramp, 1 hold */
    int n;                          /* +0x4 frames */
    int t;                          /* +0x8 */
} ScreenFade;

typedef struct ColourPulse {
    unsigned int colour;            /* +0x0 */
    int layer;                      /* +0x4 */
    int n;                          /* +0x8 frames */
    int t;                          /* +0xC */
} ColourPulse;

typedef struct Banner {
    int unk0;
    int spr[2];                     /* +0x4 */
    int unkC;
    int unk10;
    int unk14;
    int x;                          /* +0x18 scroll */
    int unk1C;
} Banner;

typedef struct EvSeqHead {
    char unk0[0x64];
    unsigned char flags;            /* +0x64 */
} EvSeqHead;

extern ScreenFade D_0039A9C0;
extern ColourPulse D_0039A9D0;
extern Banner D_0031E788;
extern int D_001D3910;                                          /* debug flags */
extern EvSeqHead *D_001DE41C;

extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern void func_00142A80(int x, int y);                        /* screen offset */
extern void hhTaskTrans(void);
extern void hhTaskSleep(unsigned short count);
extern int func_001171F8(void (*func)(int task), void *free_func, void *work);
extern void func_001172A0(int task);
extern int func_0017C548(int n);
extern void func_0012A5B0(int a, int b, int level);
extern int func_0014FB68(int from, int to, int t, int n);
extern float func_001B51E8(float x);                            /* sinf */
extern void func_00138758(int id, int lev, unsigned int color);
extern void func_00138838(int id);
extern void func_001387F0(int id, int n, unsigned int color);
extern void func_001387A8(int id, int n, unsigned int color);
extern int func_0016DB68(void);
extern int func_0012A390(int port);
extern void func_0014B4A0(int spr, int x);
int func_0017A9F8(int n);
void func_0017A7C8(int mode, int n);
void func_0017A928(unsigned int colour, int layer, int n);

/* Shakes the screen for 34 frames. */
void func_0017A618(void)
{
    static const signed char tbl[40] = {
        -16, 0, 16, 0, -14, 0, 14, 0, -12, 0, 12, 0, -10, 0, 10, 0, -8, 0, 8, 0,
        -6, 0, 6, 0, -4, 0, 4, 0, -2, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    };
    int i, k;

    for (k = 0; k < 1; k++) {
        for (i = 0; i < 34; i++) {
            /* x, y pairs; each is held for two frames */
            func_00142A80((tbl + 0)[i / 2 * 2], (tbl + 1)[i / 2 * 2]);
            if (func_0017A9F8(1))
                goto end;
        }
    }
end:
    func_00142A80(0, 0);
}

void func_0017A6B8(int mode, int n)
{
    func_0017A7C8(mode, n);
    hhTaskSleep(n);
}

void func_0017A6E0(int task)
{
    D_0039A9C0.t++;
    switch (D_0039A9C0.mode) {
    case 0:
    default:
        if (D_0039A9C0.t > D_0039A9C0.n) {
            func_0012A5B0(0, 1, 0);
            func_001172A0(task);
        } else {
            func_0012A5B0(0, 1, func_0014FB68(0xFF, 0, D_0039A9C0.t, D_0039A9C0.n));
        }
        break;
    case 1:
        if (D_0039A9C0.t > D_0039A9C0.n) {
            func_0012A5B0(0, 1, 0);
            func_001172A0(task);
        } else {
            func_0012A5B0(0, 1, 0xFF);
            do { } while (0);
        }
        break;
    }
}

void func_0017A7C8(int mode, int n)
{
    if (!func_0017C548(2)) {
        D_0039A9C0.mode = mode;
        D_0039A9C0.n = n;
        D_0039A9C0.t = 0;
        func_001171F8(func_0017A6E0, 0, 0);
    }
}

void func_0017A840(unsigned int colour, int layer, int n)
{
    func_0017A928(colour, layer, n);
    hhTaskSleep(n);
}

void func_0017A868(int task)
{
    D_0039A9D0.t++;
    if (D_0039A9D0.t > D_0039A9D0.n) {
        func_00138838(D_0039A9D0.layer);
        func_001172A0(task);
        return;
    }
    {
        int lev = func_001B51E8(D_0039A9D0.t * 3.1415926f / D_0039A9D0.n) * 255.0f;

        func_00138758(D_0039A9D0.layer, lev, D_0039A9D0.colour);
    }
}

void func_0017A928(unsigned int colour, int layer, int n)
{
    D_0039A9D0.colour = colour;
    D_0039A9D0.layer = layer;
    D_0039A9D0.n = n;
    D_0039A9D0.t = 0;
    func_001171F8(func_0017A868, 0, &D_0039A9D0);
}

/* Fades the black layer in over n frames (4 when skipping). */
void func_0017A968(int n)
{
    if (func_0016DB68())
        n = 4;
    func_00138758(0x1F, 0xFF, 0xFF000000);
    func_001387F0(0x1F, n, 0xFF000000);
}

void func_0017A9B0(int n)
{
    if (func_0016DB68())
        n = 4;
    func_00138758(0x1F, 0, 0xFF000000);
    func_001387A8(0x1F, n, 0xFF000000);
}

int func_0017AA80(void);

/* Waits n frames; returns 1 when the debug skip button cuts the wait short. */
int func_0017A9F8(int n)
{
    while (n--) {
        hhTaskTrans();
        if (func_0016DB68() && n >= 5)
            n = 4;
        if (func_0017AA80())
            return 1;
    }
    return 0;
}

int func_0017AA80(void)
{
    if ((D_001D3910 & 1) && (func_0012A390(0) & 0x800)) {
        D_001DE41C->flags = 2;
        return 1;
    }
    return 0;
}

void func_0017AAD0(void)
{
    func_0014B4A0(D_0031E788.spr[0], D_0031E788.x - 0x5C);
    func_0014B4A0(D_0031E788.spr[1], -D_0031E788.x);
    D_0031E788.x = D_0031E788.x < 0x5B ? D_0031E788.x + 1 : 0;
}

void func_0017AB28(void)
{
    func_001BD148(&D_0031E788, 0, sizeof(D_0031E788));
    D_0031E788.unk0 = -1;
    D_0031E788.spr[0] = -1;
    D_0031E788.spr[1] = -1;
    D_0031E788.unkC = -1;
    D_0031E788.unk10 = -1;
}

void func_0017AB78(void)
{
    func_001BD148(&D_0031E788, 0, sizeof(D_0031E788));
}
