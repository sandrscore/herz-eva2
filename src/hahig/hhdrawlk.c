#include "common.h"

/* Draw link ("LD"): draws up to MAXOBJ other objects in its own place in the draw order,
 * optionally with a common alpha. The linked objects leave the draw chain while linked. */
#define MAXOBJ 32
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
extern HHObject *func_001214A8(HHObject *self, int id);        /* object by ID */
void func_001341D8(HHObject *self);
HHObject *func_00134698(int prio);
void hhDrawLinkAdd(HHObject *self, HHObject *obj);
void func_00134288(HHObject *self, HHDrawLink *dld);
extern void func_00109148(void);
extern void func_00109130(void);
extern void func_0013FAD8(void *gs, int a, int b, int c, int d, int e, int f, int g, int h);
extern void func_00142668(int v);
extern char D_00333870[];


static inline int hh_object_can_draw(HHObject *obj)
{
    unsigned long long flags = *(unsigned long long *)&obj->i100;

    return (flags & (0x30ULL << 32)) == (0x10ULL << 32);
}
void func_001348A8(HHObject *self);

/* Class messages: 0x2E links the object with the given ID, 0x10001 creates a draw link. */
int func_00134150(HHObject *self, int msg, short *param)
{
    int ret = 0;
    HHObject *obj;

    switch (msg) {
    case 0x10001:
        ret = (int)func_00134698(0x80);
        break;
    case 0x2E:
        obj = func_001214A8(self, param[0] | (param[1] << 16));
        if (obj != NULL)
            hhDrawLinkAdd(self, obj);
        break;
    }
    return ret;
}

void *func_001341D0(int msg)
{
    return NULL;
}

/* Sort the linked objects by draw priority, highest first. */
void func_001341D8(HHObject *self)
{
    HHDrawLink *dld = self->work;
    int i, j;

    for (i = 0; i < dld->objcount - 1; i++) {
        for (j = i + 1; j < dld->objcount; j++) {
            int pi = dld->obj[i]->drawprio;
            int pj = dld->obj[j]->drawprio;

            if (pi < pj) {
                HHObject *o = dld->obj[i];
                void *f = dld->drawfunc[i];

                dld->obj[i] = dld->obj[j];
                dld->drawfunc[i] = dld->drawfunc[j];
                dld->obj[j] = o;
                dld->drawfunc[j] = f;
            }
        }
    }
}

void func_00134288(HHObject *self, HHDrawLink *dld)
{
    HHDrawLink *w = self->work;
    int i;

    if (w->alpha != 0x80) {
        /* Translucent: lay down depth with the models opaque, then draw at the link's alpha. */
        func_00109148();
        func_0013FAD8(D_00333870, 1, 6, 0x78, 0, 0, 0, 1, 3);
        func_00142668(-1);
        func_00109130();
        for (i = 0; i < dld->objcount; i++) {
            if (hh_object_can_draw(dld->obj[i]) && dld->obj[i]->objtype == HHMO_OBJTYPE) {
                hhModelAlphaSet(dld->obj[i], -1, 0x80);
                dld->drawfunc[i](dld->obj[i], dld->obj[i]->work);
            }
        }
        func_00142668(0);
        func_00109130();
        func_0013FAD8(D_00333870, 1, 6, 0, 0, 0, 0, 1, 2);
        func_00109130();
        for (i = 0; i < dld->objcount; i++) {
            if (hh_object_can_draw(dld->obj[i])) {
                if (dld->obj[i]->objtype == HHMO_OBJTYPE) {
                    hhModelAlphaSet(w->obj[i], -1, w->alpha);
                    hhModelUseTexWaitSet(dld->obj[i], 0);
                    dld->drawfunc[i](dld->obj[i], dld->obj[i]->work);
                    hhModelUseTexWaitSet(dld->obj[i], 1);
                } else {
                    dld->drawfunc[i](dld->obj[i], dld->obj[i]->work);
                }
            }
        }
    } else {
        for (i = 0; i < dld->objcount; i++) {
            if (hh_object_can_draw(dld->obj[i])) {
                if (dld->obj[i]->objtype == HHMO_OBJTYPE) {
                    hhModelAlphaSet(w->obj[i], -1, w->alpha);
                    hhModelUseTexWaitSet(dld->obj[i], 1);
                }
                dld->drawfunc[i](dld->obj[i], dld->obj[i]->work);
            }
        }
    }
}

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
