#include "common.h"


#ifndef NULL
#define NULL 0
#endif

/* Per-frame callbacks: one task runs up to 16 callbacks; each can be paused and carries
 * a value the callback reads back with func_00148E70. */
typedef struct FrameCb {
    void (*func)(void);             /* +0x0 */
    int arg;                        /* +0x4 */
    int paused;                     /* +0x8 */
} FrameCb;

typedef struct FrameCbs {
    void *task;                     /* +0x000 */
    int cur;                        /* +0x004 running callback or -1 */
    struct FrameCbTbl {
        FrameCb cb[16];             /* +0x008 */
        FrameCb *used[16];          /* +0x0C8 */
    } tbl;
} FrameCbs;

extern FrameCbs D_002CA8F8;
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern void *func_001171F8(void (*func)(void), int a, int b);   /* task create */
extern void func_001172A0(void *task);                          /* task delete */
void func_00148CD8(void);

#define my D_002CA8F8

int func_00148C00(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (my.tbl.used[i] == NULL)
            return i;
    }
    return -1;
}

void func_00148C48(void)
{
    func_00148CD8();
}

void func_00148C60(void)
{
    func_001BD148(&my, 0, sizeof(my));
    my.cur = -1;
}

void func_00148CA0(void)
{
    func_001172A0(my.task);
    func_001BD148(&my, 0, sizeof(my));
}

void func_00148CD8(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        my.cur = i;
        if (my.tbl.used[i] != NULL && my.tbl.used[i]->paused == 0)
            my.tbl.used[i]->func();
    }
    my.cur = -1;
}

void func_00148D68(void)
{
    my.task = func_001171F8(func_00148C48, 0, 0);
}

#ifdef NON_MATCHING /* address order: the original keeps &D_002CA8F8.tbl in a register and adds the scaled index to it (as unk_204670 func_00145498) */
int func_00148D98(void (*func)(void))
{
    int i;

    FrameCb *cb;

    i = func_00148C00();
    cb = &my.tbl.cb[i];
    if (i != -1) {
        my.tbl.used[i] = cb;
        cb->func = func;
        cb->paused = 0;
        cb->arg = 0;
    }
    return i;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_2050c8", func_00148D98);
#endif

void func_00148E00(int i)
{
    if (i != -1)
        my.tbl.used[i] = NULL;
}

void func_00148E20(int i)
{
    if (i != -1)
        my.tbl.used[i]->paused = 1;
}

void func_00148E48(int i)
{
    if (i != -1)
        my.tbl.used[i]->paused = 0;
}

/* The running callback's value. */
int func_00148E70(void)
{
    if (my.cur != -1 && my.tbl.used[my.cur] != NULL)
        return my.tbl.used[my.cur]->arg;
    return 0;
}

void func_00148EA8(int i, int arg)
{
    if (i != -1)
        my.tbl.used[i]->arg = arg;
}

