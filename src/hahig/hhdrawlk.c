#define EVA2_NO_HHMODEL /* header block is the warning only */
#include "common.h"
#include "hahig/hhobject.h"

/* Draw link ("LD"): draws up to MAXOBJ other objects in its own place in the draw order,
 * optionally with a common alpha. The linked objects leave the draw chain while linked. */
#define MAXOBJ 32
#define HHMO_OBJTYPE 0x4f4d /* MO (include/hahig/hhmodel.h; this TU has the inline's strings in its draw) */
typedef struct HHDrawLink {
    void (*drawfunc[MAXOBJ])(HHObject *self, void *work);  /* +0x000 the objects' own draw callbacks */
    HHObject *obj[MAXOBJ];      /* +0x080 */
    int objcount;               /* +0x100 */
    int alpha;                  /* +0x104 0x80: opaque */
} HHDrawLink;

#ifndef NULL
#define NULL 0
#endif

typedef __builtin_va_list hh_va_list;
extern void *D_002C06CC;                                        /* work pool */
extern HHObject *hhObjectCreate(void);
extern void *hhMemPoolAlloc(void *pool);
extern void hhMemPoolFree(void *pool, void *p);
extern void hhObjectDrawPrioSet(HHObject *self, int prio);
extern void func_00122820(HHObject *obj, void *draw);           /* draw callback set */
extern void func_001213D8(HHObject *obj, int show);
extern void func_00120FF8(int type, void *msg, void *lookup);  /* register object class */
extern void *func_00119868(int a, int size);                    /* create work pool */
extern void func_00119C70(void *pool, const char *name);
extern void func_00119CB8(void *pool);
extern void hhModelAlphaSet(HHObject *obj, int slot, int alpha);
extern void hhModelAlphaDoubleDisable(HHObject *obj, int v);
extern float func_0011A390(HHObject *obj);                     /* model sort depth */
extern int func_001C0FC8(char *buf, const char *fmt, hh_va_list ap); /* vsprintf */
extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern void func_001341D8(HHObject *self);
extern void func_00134150();
extern void func_001341D0();
void func_00134288(HHObject *self, HHDrawLink *dld);
void func_001348A8(HHObject *self);

INCLUDE_ASM("asm/nonmatchings/hahig/hhdrawlk", func_00134288);

void func_00134668(HHObject *self, void *work)
{
    func_001348A8(self);
    hhMemPoolFree(D_002C06CC, work);
}

HHObject *func_00134698(int prio)
{
    HHObject *self = hhObjectCreate();
    HHDrawLink *dld;

    self->objtype = 0x4C44;
    dld = hhMemPoolAlloc(D_002C06CC);
    dld->alpha = 0x80;
    self->work = dld;
    dld->objcount = 0;
    hhObjectDrawPrioSet(self, prio);
    self->free_func = func_00134668;
    func_00122820(self, func_00134288);
    func_001213D8(self, 1);
    return self;
}

void hhDrawLinkAdd(HHObject *self, HHObject *obj)
{
    HHDrawLink *dld = self->work;

    dld->obj[dld->objcount] = obj;
    dld->drawfunc[dld->objcount] = obj->draw_func;
#line 278
    HH_ASSERTMSG(dld->drawfunc[ dld->objcount ] != NULL, ("非表示オブジェクトが登録されました。"));
    func_00122820(obj, NULL);
    dld->objcount++;
#line 281
    HH_ASSERTMSG(dld->objcount < MAXOBJ, ("DrawLinkオブジェクトの登録数制限をオーバーしました。"));
    func_001341D8(self);
}

void func_00134838(void)
{
    func_00120FF8(0x4C44, func_00134150, func_001341D0);
    D_002C06CC = func_00119868(0, sizeof(HHDrawLink));
    func_00119C70(D_002C06CC, "DrawLink");
}

void func_00134888(void)
{
    func_00119CB8(D_002C06CC);
}

/* Unlink everything: give each live object its draw callback back. */
void func_001348A8(HHObject *self)
{
    HHDrawLink *dld = self->work;
    int i;

    for (i = 0; i < dld->objcount; i++) {
        if (!((dld->obj[i]->flags >> 15) & 1))
            func_00122820(dld->obj[i], dld->drawfunc[i]);
    }
    dld->objcount = 0;
}

void func_00134920(HHObject *self, HHObject *obj)
{
    HHDrawLink *dld = self->work;
    int i;

    for (i = 0; i < dld->objcount; i++) {
        if (dld->obj[i] == obj) {
            func_00122820(dld->obj[i], dld->drawfunc[i]);
            dld->obj[i] = dld->obj[dld->objcount - 1];
            dld->drawfunc[i] = dld->drawfunc[dld->objcount - 1];
            dld->objcount--;
        }
    }
    func_001341D8(self);
}

void func_001349D0(HHObject *self, int alpha)
{
    HHDrawLink *dld = self->work;
    int i;

    dld->alpha = alpha;
    for (i = 0; i < dld->objcount; i++) {
        if (dld->obj[i]->objtype == HHMO_OBJTYPE) {
            hhModelAlphaSet(dld->obj[i], -1, alpha);
            hhModelAlphaDoubleDisable(dld->obj[i], 1);
        }
    }
    if (alpha != 0x80) {
        if (self->drawprio == 0x80)
            hhObjectDrawPrioSet(self, 0x7E);
    } else {
        if (self->drawprio == 0x7E)
            hhObjectDrawPrioSet(self, 0x80);
    }
}

float func_00134AF0(HHObject *self)
{
    HHDrawLink *dld = self->work;
    int i;

    for (i = 0; i < dld->objcount; i++) {
        if (dld->obj[i]->objtype == HHMO_OBJTYPE)
            return func_0011A390(dld->obj[i]);
    }
    return 0.0f;
}

/* Assert reporter: prints the expression, place and message, then faults on purpose. */
int func_00134B58(const char *fmt, ...)
{
    char buf[256];
    hh_va_list ap;

    __builtin_stdarg_start(ap, fmt);
    func_001C0FC8(buf, fmt, ap);
    func_001433A8("assertion: %s\n%s:(%d) %s:%s\n", D_00215848, D_0021583C, D_00215840, D_00215844, buf);
    *(int *)(*D_00215848 + 1) = 1;
    for (;;)
        ;
}

/* Debug printf (no symbol in the ELF). */
void func_00134C00(const char *fmt, ...)
{
    char buf[256];
    hh_va_list ap;

    __builtin_stdarg_start(ap, fmt);
    func_001C0FC8(buf, fmt, ap);
    func_001433A8("%s\n", buf);
}
