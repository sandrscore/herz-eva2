#include "common.h"


/* Utilities: interpolation, clamping, screen alignment and message boxes. */
typedef struct WinRect {
    int x, y;                       /* +0x0 */
    int w, h;                       /* +0x8 */
} WinRect;

extern void func_00147E38(WinRect *r, const char *s);           /* text extent */
extern int func_0014C5D0(int x, int y, int cols, int rows, int prio);  /* window create */
extern void func_0014C610(int win);
extern void func_0014C670(int win, const char *s);              /* window print */
extern void func_0014C7A0(int win);                             /* wait for a key */
extern void func_0014CD10(int win);                             /* fade in */
extern void func_0014CD38(int win);                             /* wait for the fade */
extern void func_0014CDF0(int win, int k, int se);              /* sound effect */
extern void func_0014CE20(int win, int mask);                   /* key mask */

/* Linear from `from` to `to` at step t of n (rounded). */
int func_0014FAA0(int from, int to, int t, int n)
{
    if (t < n) {
        if (n > 0)
            return from + ((to - from) * t * 10 / n + 5) / 10;
        return to;
    }
    return to;
}

#ifdef NON_MATCHING /* the inline gives the original's argument copies; the result still goes through v1 (an extra move at the end) */
/* Ease out. */
static inline int ease_out_(int from, int to, int t, int n)
{
    if (t < n && n > 0)
        to = from + ((to - from) * (t * (n * 2 - t)) * 10 / n / n + 5) / 10;
    return to;
}

int func_0014FAF8(int from, int to, int t, int n)
{
    return ease_out_(from, to, t, n);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_2060e8", func_0014FAF8);
#endif

#ifdef NON_MATCHING /* the inline gives the original's argument copies; the result still goes through v1 (an extra move at the end) */
/* Ease in. */
static inline int ease_in_(int from, int to, int t, int n)
{
    if (t < n) {
        if (n > 0)
            return from + ((to - from) * (t * t) * 10 / n / n + 5) / 10;
        return to;
    }
    return to;
}

int func_0014FB68(int from, int to, int t, int n)
{
    return ease_in_(from, to, t, n);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_2060e8", func_0014FB68);
#endif

int func_0014FBD0(int v, int lo, int hi)
{
    v = v < lo ? lo : v;
    return hi < v ? hi : v;
}

/* 0x4000 centres on the 512-pixel screen. */
int func_0014FBE8(int x, int w)
{
    if (x == 0x4000)
        x = (0x200 - w) / 2;
    return x;
}

/* 0x4000 centres on the 448-line screen. */
int func_0014FC10(int y, int h)
{
    if (y == 0x4000)
        y = (0x1C0 - h) / 2;
    return y;
}

/* Show s in a centred window until a key is pressed. */
void func_0014FC38(const char *s)
{
    WinRect r;
    int win;

    func_00147E38(&r, s);
    win = func_0014C5D0(r.x, r.y, r.w, r.h, 0x18);
    func_0014CD10(win);
    func_0014CD38(win);
    func_0014C670(win, s);
    func_0014C7A0(win);
    func_0014C610(win);
}

void func_0014FCB8(const char *s, int se, int mask)
{
    WinRect r;
    int win;

    func_00147E38(&r, s);
    win = func_0014C5D0(r.x, r.y, r.w, r.h, 0x18);
    func_0014CDF0(win, 0, se);
    func_0014CE20(win, mask);
    func_0014CD10(win);
    func_0014CD38(win);
    func_0014C670(win, s);
    func_0014C7A0(win);
    func_0014C610(win);
}

