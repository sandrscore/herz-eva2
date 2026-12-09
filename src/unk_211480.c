/* Bobbing window sprites (up to 16), driven by func_00183020 in gmaround.c. */
#include "common.h"

typedef struct GmBob {
    int x, y;
    int dir;                        /* +0x08 10: bob the other way */
    int task;                       /* +0x0C */
    int count;                      /* +0x10 */
    int spr;                        /* +0x14 */
} GmBob;

typedef struct GmBobs {
    GmBob bob[16];
    GmBob *used[16];                /* +0x180 */
} GmBobs;
extern GmBobs D_0031F6A8;

extern int func_00182FD8(void);                                 /* free bob */
extern void func_00183020(GmBob *p);
extern int func_0014BF30(const char *name);
extern void func_0014BF50(int no);
extern int func_0014BB88(int src, int part, int x, int y, int prio);
extern void func_0014BCF8(int no);
extern void func_0014B410(int no);                              /* show */
extern void func_0014B458(int no);                              /* hide */
extern int func_00145498(void (*func)(GmBob *), void *arg);     /* per-frame callback */
extern void func_00145530(int task);
extern int func_001835F8(int n);
extern void func_00183298(int n, int b);

#ifdef NON_MATCHING /* table addresses: the original adds 0x180 to the shared base at run time; register choice of the arguments */
/* A bobbing piece `part` of "window01"; returns its number or -1. */
int func_001830A0(int part, int x, int y, int prio)
{
    int i = func_00182FD8();
    GmBob **s = &D_0031F6A8.used[i];
    GmBob *b = &D_0031F6A8.bob[i];
    int sheet;

    if (i != -1) {
        *s = b;
        sheet = func_0014BF30("window01");
        (*s)->count = 0;
        (*s)->x = x;
        (*s)->y = y;
        (*s)->dir = part;
        (*s)->spr = func_0014BB88(sheet, part, x, y, prio);
        (*s)->task = func_00145498(func_00183020, *s);
        func_0014BF50(sheet);
    }
    return i;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_211480", func_001830A0);
#endif

void func_00183198(int i)
{
    GmBob **s;

    if (i != -1) {
        s = &D_0031F6A8.used[i];
        func_00145530((*s)->task);
        func_0014BCF8((*s)->spr);
        *s = 0;
    }
}

void func_001831E8(int i)
{
    if (i != -1)
        func_0014B458(D_0031F6A8.used[i]->spr);
}

void func_00183228(int i)
{
    if (i != -1)
        func_0014B410(D_0031F6A8.used[i]->spr);
}

void func_00183268(int n)
{
    func_00183298(n, func_001835F8(n));
}
