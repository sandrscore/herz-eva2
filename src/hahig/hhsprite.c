#define EVA2_NO_HEADER_STRINGS /* the warning string is in the included rodata below */
#include "common.h"
#include "hahig/hhobject.h"

/* Sprite object (objtype 'SP'): a primitive child drawn with one texture cell. Work block
 * from a 0x38-byte pool (fields from use). */
typedef struct HHSpriteWork {
    void *mat;                  /* +0x00 the primitive's material */
    short u, v;                 /* +0x04 */
    int arg;                    /* +0x08 create argument */
    int i0C;
    int cell;                   /* +0x10 texture cell */
    HHObject *prim;             /* +0x14 primitive child */
    void *prim_draw;            /* +0x18 its original draw callback */
    short x0, y0, x1, y1;       /* +0x1C draw rectangle */
    int flags;                  /* +0x24 1, 2: flip */
    int i28;                    /* +0x28 */
} HHSpriteWork;

typedef struct HHSpriteVec4 { float f[4]; } HHSpriteVec4;
typedef struct HHSpriteVec2 { float x, y; } __attribute__((aligned(8))) HHSpriteVec2;

extern void *D_002C0284;                                        /* work pool */
extern HHObject *hhObjectCreate(void);
extern void *hhMemPoolAlloc(void *pool);
extern void func_00122820(HHObject *obj, void *draw);           /* draw callback set */
extern void func_001214E0(HHObject *self, HHObject *parent);    /* parent set */
extern void func_00122A40(HHObject *self, int layer);
extern void func_001236D8(HHObject *self, const char *name);    /* object name */
extern HHObject *hhPrimCreate(int prio);
extern int hhObjectDrawPrioSet(HHObject *self, int prio);
extern void func_00133F08(void *mat, void *tex);                /* material texture set */
extern void func_00133F68(void *mat);
extern void func_00134108(void *mat);
extern int func_00134130(void *mat);
extern void *func_00130BF8(int a, int b);                       /* texture by name */
extern void *func_00130A98(int a, int b);                       /* texture by ID */
extern int func_00130728(void *tex);                            /* texture release */
extern int func_00130DE8(void *tex, int cell);                  /* cell width */
extern int func_00130E10(void *tex, int cell);                  /* cell height */
extern void func_00120FF8(int type, void *msg, void *lookup);  /* register object class */
extern void *func_00119868(int a, int size);                    /* create work pool */
extern void func_00119C70(void *pool, const char *name);
extern void func_00119CB8(void *pool);
extern void func_0012F490(HHObject *self);                      /* sprite refresh */
extern void func_0012F550(HHObject *self, void *work);          /* draw */
extern void func_0012F700();
extern void func_0012F7A0();
extern void func_0012F960(HHObject *self, void *work);          /* free */
void func_0012FAA0(HHObject *self, int flags);
void func_0012FB00(HHObject *self, void *tex);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhsprite", D_00201E90);

INCLUDE_ASM("asm/nonmatchings/hahig/hhsprite", func_0012F490);

INCLUDE_ASM("asm/nonmatchings/hahig/hhsprite", func_0012F550);

INCLUDE_ASM("asm/nonmatchings/hahig/hhsprite", func_0012F700);

INCLUDE_ASM("asm/nonmatchings/hahig/hhsprite", func_0012F7A0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhsprite", func_0012F7D8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhsprite", func_0012F888);

INCLUDE_ASM("asm/nonmatchings/hahig/hhsprite", func_0012F960);

HHObject *func_0012F998(int arg)
{
    HHObject *self = hhObjectCreate();
    HHSpriteWork *w;

    self->objtype = 0x5053;
    self->work = hhMemPoolAlloc(D_002C0284);
    self->free_func = func_0012F960;
    func_00122820(self, func_0012F550);
    w = self->work;
    w->arg = arg;
    w->prim = hhPrimCreate(self->drawprio);
    w->prim_draw = w->prim->draw_func;
    func_001214E0(w->prim, self);
    func_00122A40(w->prim, 0x80);
    w->u = 0;
    w->i28 = -1;
    w->v = 0;
    w->flags = 0;
    func_00122820(w->prim, 0);
    w->mat = *(void **)w->prim->work;
    func_001236D8(self, "SPRITE");
    return self;
}

void func_0012FA80(HHObject *self, int u, int v)
{
    HHSpriteWork *w = self->work;

    w->u = u;
    w->v = v;
    func_0012F490(self);
}

void func_0012FAA0(HHObject *self, int flags)
{
    ((HHSpriteWork *)self->work)->flags = flags;
    func_0012F490(self);
}

void func_0012FAC0(HHObject *self, int a, int b)
{
    int f = ((HHSpriteWork *)self->work)->flags;

    f = (f & ~1) | (a & 1);
    f = (f & ~2) | ((b & 1) << 1);
    func_0012FAA0(self, f);
}

void func_0012FB00(HHObject *self, void *tex)
{
    func_00133F08(((HHSpriteWork *)self->work)->mat, tex);
    func_0012F490(self);
}

HHObject *func_0012FB30(void)
{
    HHObject *o = func_0012F998(1);

    func_00122A40(o, 0);
    return o;
}

HHObject *func_0012FB68(int prio)
{
    HHObject *o = func_0012F998(0);

    hhObjectDrawPrioSet(o, prio);
    func_00122A40(o, 0x700);
    return o;
}

void func_0012FBB8(HHObject *self)
{
    func_00133F68(((HHSpriteWork *)self->work)->mat);
    func_0012F490(self);
}

void func_0012FBE8(HHObject *self, int a, int b)
{
    void *tex = func_00130BF8(a, b);

    func_0012FB00(self, tex);
    func_00130728(tex);
}

void func_0012FC30(HHObject *self, int a, int b)
{
    void *tex = func_00130A98(a, b);

    func_0012FB00(self, tex);
    func_00130728(tex);
}

void func_0012FC78(void)
{
    func_00120FF8(0x5053, func_0012F700, func_0012F7A0);
    D_002C0284 = func_00119868(0, 0x38);
    func_00119C70(D_002C0284, "Sprite");
}

void func_0012FCC8(void)
{
    func_00119CB8(D_002C0284);
}

void func_0012FCE8(HHObject *self, int a)
{
    func_0012FAA0(self, (((HHSpriteWork *)self->work)->flags & ~1) | (a & 1));
}

void func_0012FD18(HHObject *self, int a)
{
    func_0012FAA0(self, (((HHSpriteWork *)self->work)->flags & ~2) | ((a & 1) << 1));
}

static inline void hhSpriteScaleSet(HHObject *obj, HHSpriteVec4 *v)
{
    obj->flags |= 0x440000;
    *(HHSpriteVec4 *)obj->scale = *v;
    obj->flags = (obj->flags & ~0x200000) |
        ((obj->scale[0] != 1.0f || obj->scale[1] != 1.0f || obj->scale[2] != 1.0f) << 21);
}

/* Scale the sprite to sx by sy pixels. */
void func_0012FD48(HHObject *self, float sx, float sy)
{
    HHSpriteWork *w = self->work;
    void *tex = *(void **)((char *)w->mat + 0x134);
    HHSpriteVec4 v;

    v.f[0] = sx / func_00130DE8(tex, w->cell);
    v.f[1] = sy / func_00130E10(tex, w->cell);
    hhSpriteScaleSet(self, &v);
}

int func_0012FE70(HHObject *self)
{
    HHSpriteWork *w = self->work;
    float s[2] __attribute__((aligned(8)));

    *(HHSpriteVec2 *)s = *(HHSpriteVec2 *)self->scale;
    return s[0] * __builtin_abs(w->x0 - w->x1);
}


int func_0012FEB8(HHObject *self)
{
    HHSpriteWork *w = self->work;
    float s[2] __attribute__((aligned(8)));

    *(HHSpriteVec2 *)s = *(HHSpriteVec2 *)self->scale;
    return s[1] * __builtin_abs(w->y0 - w->y1);
}


void func_0012FF00(HHObject *self, int u)
{
    ((HHSpriteWork *)self->work)->u = u;
    func_0012F490(self);
}

void func_0012FF20(HHObject *self, int v)
{
    ((HHSpriteWork *)self->work)->v = v;
    func_0012F490(self);
}

void func_0012FF40(HHObject *self)
{
    func_00134108(((HHSpriteWork *)self->work)->mat);
    func_0012F490(self);
}

int func_0012FF70(HHObject *self)
{
    return func_00134130(((HHSpriteWork *)self->work)->mat);
}
