#include "common.h"

extern HHObject *hhObjectCreate(void);
extern void *hhMemPoolAlloc(void *pool);
extern void hhMemPoolFree(void *pool, void *p);
extern void func_00122820(HHObject *obj, void *draw);           /* draw callback set */
extern void hhObjectUpdatePrioSet(HHObject *obj, int prio);
extern HHObject *func_001214A8(HHObject *self, int id);         /* object by ID */
extern void func_00127490(HHObject *obj, int id);               /* motion set */
extern void func_0011E130(HHObject *obj, int node, HHObject *target);
extern void func_0011F1A0(HHObject *obj, int v);
void func_001354C0();
void func_001356C8();
void func_001359C0(void);
void func_001359C8();
HHObject *func_00135A08(void);
void func_00135B10(HHObject *self, int id);
#include "hahig/hhobject.h"
#include "game_assert.h"

#ifndef NULL
#define NULL 0
#endif

/* Statement form: a constant condition still emits its strings (the ?: form folds them away). */
#define HH_ASSERTMSG_STMT(e, msg)                                                                 \
    if (!(e)) {                                                                                   \
        D_00215848 = #e;                                                                          \
        D_00215844 = __FUNCTION__;                                                                \
        D_0021583C = __FILE__;                                                                    \
        D_00215840 = __LINE__;                                                                    \
        func_00134B58 msg;                                                                        \
    }

extern void *D_002C06D0;                                        /* MotionLink work pool */
extern HHObject *hhObjectGetByID(int id);
extern void hhObjectDestroy(HHObject *obj);
extern void func_001213D8(HHObject *obj, int show);
extern void func_001214E0(HHObject *self, HHObject *parent);    /* parent set */
extern void func_00123280(HHObject *self, int on);
extern void func_00127648(HHObject *self);
extern void func_00127710(HHObject *self);
extern HHObject *func_00122A38(HHObject *self);                 /* next in group ring */
extern void func_00120FF8(int type, void *msg, void *lookup);   /* register object class */
extern void *func_00119868(int a, int size);                    /* create work pool */
extern void func_00119C70(void *pool, const char *name);
extern void func_00119CB8(void *pool);
int func_001357F8(HHObject *self, int msg, unsigned short *param);
void *func_00135970(int msg);

/* MotionLink ("ML"): an object that carries another object (by ID) as its child. */
typedef struct HHMotionLink {
    HHObject *obj;              /* +0 */
    int id;                     /* +4 */
} HHMotionLink;

void func_001354B8(void) {
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhtask", func_001354C0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtask", func_001356C8);

/* Class messages. */
int func_001357F8(HHObject *self, int msg, unsigned short *param)
{
    int ret = 0;
    HHObject *obj;

    switch (msg) {
    case 0x10001:
        ret = (int)func_00135A08();
        break;
    case 0x31:
        func_00135B10(self, param[0] | (param[1] << 16));
        break;
    case 0x32:
        if (((HHMotionLink *)self->work)->obj != NULL)
            func_00127490(((HHMotionLink *)self->work)->obj, param[0] | (param[1] << 16));
        break;
    case 0x39:
        if (((HHMotionLink *)self->work)->obj != NULL) {
            if (param[1] == 0 && param[2] == 0) {
                func_0011E130(((HHMotionLink *)self->work)->obj, param[0], NULL);
            } else {
                obj = func_001214A8(self, param[1] | (param[2] << 16));
                if (obj != NULL)
                    func_0011E130(((HHMotionLink *)self->work)->obj, param[0], obj);
            }
        }
        break;
    case 0x40:
        if (((HHMotionLink *)self->work)->obj != NULL)
            func_0011F1A0(((HHMotionLink *)self->work)->obj, (short)param[0]);
        break;
    }
    return ret;
}

void *func_00135970(int msg)
{
    if (msg == 0x32)
        return func_001356C8;
    if (msg == 0x33)
        return func_001354C0;
    if (msg == 0x39)
        return func_001354B8;
    return NULL;
}

void func_001359C0(void) {
}

void func_001359C8(HHObject *self, HHMotionLink *ml)
{
    if (ml->obj != NULL)
        hhObjectDestroy(ml->obj);
    hhMemPoolFree(D_002C06D0, ml);
}

HHObject *func_00135A08(void)
{
    HHObject *self = hhObjectCreate();
    HHMotionLink *ml;

    self->objtype = 0x4C4D;
    ml = hhMemPoolAlloc(D_002C06D0);
    ml->id = -1;
    self->work = ml;
    self->free_func = func_001359C8;
    ml->obj = NULL;
    func_00122820(self, func_001359C0);
    hhObjectUpdatePrioSet(self, 1);
    func_001213D8(self, 1);
    return self;
}

void func_00135A90(void)
{
    func_00120FF8(0x4C4D, func_001357F8, func_00135970);
    D_002C06D0 = func_00119868(0, sizeof(HHMotionLink));
    func_00119C70(D_002C06D0, "MotionLink");
}

void func_00135AE0(void)
{
    func_00119CB8(D_002C06D0);
}

void func_00135B00(HHObject *self, HHObject *obj)
{
    ((HHMotionLink *)self->work)->obj = obj;
}

void func_00135B10(HHObject *self, int id)
{
    HHMotionLink *ml = self->work;

    if (ml->obj != NULL)
        hhObjectDestroy(ml->obj);
    ml->obj = hhObjectGetByID(id);
    func_001214E0(ml->obj, self);
    ml->id = id;
}

void func_00135B78(HHObject *self, int show)
{
    HHMotionLink *ml = self->work;

    if (ml->obj != NULL)
        func_001213D8(ml->obj, show);
}

void func_00135BB0(HHObject *self, int on)
{
    HHMotionLink *ml = self->work;

    if (ml->obj != NULL) {
        func_00123280(ml->obj, on);
        func_001213D8(ml->obj, on);
    }
}

void func_00135C10(HHObject *self)
{
    HHMotionLink *ml = self->work;

    if (ml->obj != NULL)
        func_00127648(ml->obj);
}

void func_00135C48(HHObject *self)
{
    HHMotionLink *ml = self->work;

    if (ml->obj != NULL)
        func_00127710(ml->obj);
}

/* Set flag 0x1000 on the linked object's group and on the link itself. */
void func_00135C80(HHObject *self, int on)
{
    HHObject *obj;

    if (((HHMotionLink *)self->work)->obj != NULL) {
        obj = ((HHMotionLink *)self->work)->obj;
        do {
            obj->flags = (obj->flags & ~0x1000) | ((on & 1) << 12);
            obj = func_00122A38(obj);
        } while (obj != ((HHMotionLink *)self->work)->obj);
    }
    self->flags = (self->flags & ~0x1000) | ((on & 1) << 12);
}

/* Inflate (deflate decoder): func_00135E80 decodes one block, func_00136410 builds a Huffman
 * table, func_00136A40 decodes literal/length codes. Input is read 16 bits at a time. */
typedef struct InfState {
    unsigned long *bb;          /* bit buffer */
    int *bk;                    /* bits in the buffer */
    int *n;
    unsigned short **in;
    char **out;
} InfState;

extern unsigned long D_002C1048;                                /* bit buffer */
extern int D_002C1050;                                          /* bits in the buffer */
extern char *D_002C1054;                                        /* output */
extern unsigned short *D_002C1058;                              /* input */
extern char *D_002C105C;                                        /* table heap */
extern char D_002C1060[];
extern int D_001D8384;
extern int D_001D8388;                                          /* tables built in this block */
extern struct HHTask *D_001D838C;                               /* current task */
int func_00135E80(void);
int func_00136A28(void *t);
int func_00136EB0(InfState *st);
void hhTaskTrans(void);

int func_00135D28(unsigned short *src, char *dst)
{
    D_002C1048 = 0;
    D_002C1050 = 0;
    D_001D8384 = 0;
    D_001D8388 = 0;
    D_002C105C = D_002C1060;
    D_002C1058 = src;
    D_002C1054 = dst;
    while (!func_00135E80())
        D_001D8388 = 0;
    return D_002C1054 - dst + D_001D8384;
}

int func_00135DC8(unsigned short *src, char *dst)
{
    InfState st;
    unsigned long bb;
    int bk;
    int n;
    char *out;
    unsigned short *in;

    st.bb = &bb;
    st.bk = &bk;
    st.n = &n;
    st.out = &out;
    st.in = &in;
    in = src;
    bb = 0;
    bk = 0;
    n = 0;
    out = dst;
    if (D_001D838C)
        hhTaskTrans();
    while (!func_00136EB0(&st)) {
        if (D_001D838C)
            hhTaskTrans();
    }
    return out - dst + n;
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhtask", func_00135E80);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtask", func_00136410);

int func_00136A28(void *t)
{
    D_002C105C = D_002C1060;
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhtask", func_00136A40);

int func_00136EB0(InfState *st)
{
    int r;

    D_002C1048 = *st->bb;
    D_002C1050 = *st->bk;
    D_001D8384 = *st->n;
    D_002C1058 = *st->in;
    D_002C1054 = *st->out;
    D_001D8388 = 0;
    D_002C105C = D_002C1060;
    r = func_00135E80();
    *st->bb = D_002C1048;
    *st->bk = D_002C1050;
    *st->n = D_001D8384;
    *st->in = D_002C1058;
    *st->out = D_002C1054;
    return r;
}

/* Cooperative tasks: each has a saved context (func_0013C0D4/func_0013C18C, setjmp and longjmp),
 * its own stack with a check word at the top, a priority and a sleep count. */
#define HHTASK_PRIO_HI 0
#define HHTASK_PRIO_LOW 0xFFFF
#define USHRT_MAX 0xFFFF
#define STACK_CHK_DATA 0xDDDDDDDD
#define HHTASK_STACK 16*1024     /* unparenthesized: idx * 16 folds into the exact division */
#define HHTASK_NUM 32
typedef unsigned int uint32;
typedef unsigned long u_long;
typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef struct HHTask {
    char ctx[0x90];             /* +0x000 saved registers */
    char *sp;                   /* +0x090 */
    char pad94[0xC];
    void (*entry)(void);        /* +0x0A0 return address slot: where the task starts */
    char padA4[0x130 - 0xA4];
    struct HHTask *next;        /* +0x130 run list (by priority) or free list */
    unsigned short prio;        /* +0x134 */
    unsigned short sleep;       /* +0x136 frames to sleep; 0xFFFF: suspended */
    void *stktop;               /* +0x138 lowest stack address (holds the check word) */
    int pad13C;
    u_long ra;                  /* +0x140 caller of the last hhTaskTrans */
    int user;                   /* +0x148 */
    char *sp_saved;             /* +0x14C */
    char name[16];              /* +0x150 */
} HHTask;

extern HHTask D_002C3060[HHTASK_NUM];                           /* tasks */
extern char *D_002C5C60;                                        /* task stacks */
extern char *D_002C5C64;                                        /* large task stack */
extern HHTask D_002C5C70;                                       /* idle task: head of the run list */
extern HHTask *D_002C5DA0;
extern HHTask *D_002C5DD0;                                      /* free list */
extern int D_002C5DD4;                                          /* task count */
extern HHTask *D_001D838C;                                      /* current task */
#define tasknow D_001D838C
extern int func_0013C0D4(HHTask *t);                            /* save context (setjmp) */
extern void func_0013C18C(HHTask *t, int v);                    /* restore context (longjmp) */
extern void func_0019A520(int mode);                            /* FlushCache */
extern char *func_001BED68(char *d, const char *s, int n);      /* strncpy */
extern int func_001BEBB0(const char *a, const char *b, int n);  /* strncmp */
extern void hhDbgPrintBegin(const char *name);
extern void func_001137C8(int x, int y, const char *fmt, ...);  /* debug print line */
extern void func_00113620(void);                                /* debug print end */
void hhTaskTrans(void);
void hhTaskKill(HHTask *t);
void hh_task_set_stack(HHTask *t, void *stack, int size);
char *func_00137680(HHTask *t);
void func_001376E0(void);

static inline HHTask *hh_task_free_get(void)
{
    HHTask *t = D_002C5DD0;

#line 144
    HH_ASSERTMSG(t!=NULL, ("フリーワークがありません。"));
    D_002C5DD0 = t->next;
    return t;
}

void func_00136FB8(void)
{
    func_0019A520(2);
}





void hh_task_set_stack(HHTask *t, void *stack, int size)
{
#line 167
    HH_ASSERTMSG((size&0xf)==0, (""));
    t->stktop = stack;
    t->sp = (char *)stack + size;
    *(u_long128 *)stack = STACK_CHK_DATA;
}

int func_00137078(void)
{
    return D_002C5DD4;
}

char *func_00137088(HHTask *t)
{
    return t->sp_saved;
}


/* Switch to the next runnable task (in priority order), counting down sleepers. */
void hhTaskTrans(void)
{
    u_long ra;

    __asm__ volatile("move %0, $31" : "=r"(ra));
    tasknow->ra = ra;
    func_00136FB8();
    if (func_0013C0D4(tasknow) != 0) {
        func_00136FB8();
#line 264
        HH_ASSERTMSG(tasknow->stktop == NULL || *(uint32 *)(tasknow->stktop) == STACK_CHK_DATA, ("スタックが破壊されました。"));
        if (tasknow->sleep == 0)
            return;
    }
    for (tasknow = tasknow->next; tasknow != NULL; tasknow = tasknow->next) {
        if (tasknow->sleep != 0xFFFF && tasknow->sleep != 0)
            tasknow->sleep--;
        if (tasknow->sleep == 0)
            break;
    }
    if (tasknow == NULL)
        tasknow = &D_002C5C70;
    func_00136FB8();
    func_0013C18C(tasknow, 1);
    do {
        func_00136FB8();
    } while (0);
}

void func_001371E8(HHTask *t)
{
    t->sleep = 0xFFFF;
}

void hhTaskSleep(unsigned short count)
{
#line 300
    HH_ASSERTMSG_STMT(count<=USHRT_MAX, (""));
    tasknow->sleep = count;
    hhTaskTrans();
}

void func_00137218(HHTask *t, int v)
{
    t->user = v;
}

void func_00137220(char *stacks)
{
    D_002C5C60 = stacks;
    D_002C5C64 = stacks + HHTASK_NUM * HHTASK_STACK;
    tasknow = NULL;
}

void func_00137248(HHTask *t)
{
    t->sleep = 0;
}

void func_00137250(void)
{
    func_001376E0();
    tasknow = &D_002C5C70;
    hhTaskTrans();
    tasknow = NULL;
}

HHTask *func_00137290(void (*func)(void), int prio)
{
    HHTask *t = hhTaskMake(func, prio);

    hh_task_set_stack(t, D_002C5C64, 0x10000);
    return t;
}

HHTask *hhTaskMake(void (*func)(void), int prio)
{
    HHTask *t;
    HHTask *prev, *n;

#line 427
    HH_ASSERTMSG(prio>=HHTASK_PRIO_HI, (""));
#line 429
    HH_ASSERTMSG(prio<=HHTASK_PRIO_LOW, (""));
    t = hh_task_free_get();
    func_0013C0D4(t);
    t->entry = func;
    hh_task_set_stack(t, D_002C5C60 + (t - D_002C3060) * HHTASK_STACK, HHTASK_STACK);
    t->prio = prio;
    t->name[0] = 0;
    t->sleep = 0;
    t->user = 0;
    prev = NULL;
    for (n = D_002C5C70.next; n != NULL && n->prio <= prio; n = n->next)
        prev = n;
    t->next = n;
    if (prev != NULL)
        prev->next = t;
    else
        D_002C5C70.next = t;
    D_002C5DD4++;
    return t;
}

void hhTaskKill(HHTask *t)
{
    HHTask *prev = NULL;
    HHTask *n;

    for (n = D_002C5C70.next; n != NULL; n = n->next) {
        if (n == t) {
            if (prev != NULL)
                prev->next = n->next;
            else
                D_002C5C70.next = n->next;
            n->next = D_002C5DD0;
            D_002C5DD0 = n;
            D_002C5DD4--;
            return;
        }
        prev = n;
    }
#line 524
    HH_ASSERTMSG_STMT(0, (""));
}

#ifdef NON_MATCHING /* same loop; the original swaps the free-list value and task pointer registers (v0/a0) */
void func_001375A0(void)
{
    HHTask *t;
    int i;

    D_002C5DA0 = NULL;
    tasknow = NULL;
    D_002C5DD4 = 0;
    D_002C5DD0 = NULL;
    for (t = D_002C3060, i = 0; i < HHTASK_NUM; i++, t++) {
        t->next = D_002C5DD0;
        D_002C5DD0 = t;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhtask", func_001375A0);
#endif

int func_00137600(HHTask *t)
{
    return t->user;
}

/* Reserve size bytes at the top of the task's stack. */
char *func_00137608(HHTask *t, int size)
{
    t->sp_saved = t->sp;
    t->sp = t->sp - ((size + 15) & ~15);
    return t->sp_saved;
}

void func_00137628(void) {
}

/* End the current task. */
void func_00137630(void)
{
    hhTaskKill(tasknow);
    hhTaskTrans();
}

void func_00137658(HHTask *t, const char *name)
{
    func_001BED68(t->name, name, 15);
}

u_long func_00137678(HHTask *t)
{
    return t->ra;
}

char *func_00137680(HHTask *t)
{
    return t->sp;
}

/* Stack bytes in use. */
long func_00137688(HHTask *t)
{
    int ofs = (t - D_002C3060 + 1) * HHTASK_STACK;
    char *top = D_002C5C60 + ofs;

    return (long)top - (long)func_00137680(t);
}

typedef struct HHTaskCount {
    char *name;
    int count;
} HHTaskCount;

/* Debug page: running tasks grouped by name. */
void func_001376E0(void)
{
    HHTaskCount ent[30];
    HHTaskCount *e;
    HHTask *t;
    int n = 0;
    int other = 0;
    int i, y;

    for (t = D_002C5DA0; t != NULL; t = t->next) {
        if (t->name[0] != 0) {
            e = ent;
            for (i = 0; i < n; i++, e++) {
                if (func_001BEBB0(e->name, t->name, 15) == 0)
                    goto found;
            }
            if (n < 30) {
                e->name = t->name;
                e->count = 1;
                n++;
            } else
                other++;
            continue;
        found:
            e->count++;
        } else
            other++;
    }
    hhDbgPrintBegin("TaskMan");
    func_001137C8(1, 2, "##+---Name-----------------");
    y = 3;
    for (i = 0, e = ent; i < n; i++, e++)
        func_001137C8(1, y++, "%2d %s", e->count, e->name);
    if (other)
        func_001137C8(1, y++, "%2d Other", other);
    func_001137C8(1, y++, "---------------------------");
    func_001137C8(1, y, "Total:%d", D_002C5DD4);
    func_00113620();
}
