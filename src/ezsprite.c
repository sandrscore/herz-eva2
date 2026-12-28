#include "common.h"


#include "hahig/hhobject.h"
#include "desktop_place.h"

#ifndef NULL
#define NULL 0
#endif

/* EzSprite: up to 512 2D sprites addressed by slot number (-1 = none), with an offset
 * added to the position and the size of the sprite's texture part. */
typedef struct SprSlot {
    HHObject *obj;                  /* +0x0 */
    short ox, oy;                   /* +0x4 offset added to positions */
    short w, h;                     /* +0x8 */
} SprSlot;

typedef struct SprRect {
    short x, y, w, h;
} SprRect;

typedef struct SprTex {
    int i0;
    void *bounds;                   /* +0x04 */
    char pad8[0x20];
    int i28;                        /* +0x28 */
} SprTex;

typedef struct SprMat {
    char pad0[0x134];
    SprTex *tex;                    /* +0x134 texture */
    int pad138;
    int cell;                       /* +0x13C texture cell */
} SprMat;

typedef struct SprWork {
    SprMat *mat;                    /* +0x0 material */
} SprWork;

#define SPRMAT(o) (((SprWork *)(o)->work)->mat)
#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : (v) < (hi) ? (v) : (hi))

extern SprSlot *D_002CAAD8[512];
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern void *func_0014A420(unsigned int n);                     /* malloc */
extern void func_0014A530(void *p);                             /* free */
extern int func_0014FBE8(int x, int w);                         /* align x */
extern int func_0014FC10(int y, int h);                         /* align y */
extern int func_0014FAA0(int from, int to, int t, int n);       /* interpolate */
extern void hhTaskTrans(void);
extern HHObject *func_0012FB68(int prio);                       /* sprite create */
extern void func_0012FB00(HHObject *self, SprTex *tex);           /* sprite texture set */
extern void func_0012FBB8(HHObject *self, int part);            /* sprite texture part select */
extern void func_0012FBE8(HHObject *self, const char *name, int b); /* sprite texture part set */
extern void func_0012FCE8(HHObject *self, int on);
extern void func_0012FD18(HHObject *self, int on);
extern int func_0012FE70(HHObject *self);                       /* width */
extern int func_0012FEB8(HHObject *self);                       /* height */
extern void func_0012FF00(HHObject *self, int u);
extern void func_0012FF20(HHObject *self, int v);
extern void func_0012FF40(HHObject *self, int x0, int y0, int x1, int y1);
extern int func_0012FF70(HHObject *self);
extern void func_0012F490(HHObject *self);
extern void func_00130FC0(SprTex *tex, SprRect *r, int i);        /* texture cell */
extern void func_00133E08(void *mat, int blend);
extern void func_00133E10(void *mat, int x, int y, int w, int h);
extern void func_00133FF8(void *mat, int v);
extern void func_00134020(void *mat, int v);                    /* material fade */
extern void func_00134038(void *mat, unsigned int col);
extern void func_00134048(void *mat, SprRect *r);
extern void hhObjectDestroy(HHObject *obj);
extern int hhObjectDrawPrioSet(HHObject *obj, int prio);
extern void hhObjectDrawChainRefresh(HHObject *obj, int prio);
extern void func_001213D8(HHObject *obj, int show);
void func_0014B4A0(int no, int x);
void func_0014B520(int no, int y);
void func_0014B5A0(int no, int x, int y);
void func_0014B668(int no, int prio);
void func_0014B6C8(int no, int v);
void func_0014B410(int no);
void func_0014B458(int no);
void func_0014B988(int no);
int func_0014B898(const char *name, int x, int y, int prio);

#define tbl D_002CAAD8

#ifdef EVA2_DESKTOP
extern int desktop_still_place(const char *name, int width, int height); /* native/desktop/stills.c */

void desktop_place_sprite(int no, int place)
{
    if (no != -1)
        desktop_place_object(tbl[no]->obj, place);
}

void desktop_piece_sprite(int no)
{
    if (no != -1)
        desktop_place_object(tbl[no]->obj, tbl[no]->obj->place | PLACE_PIECE);
}
#endif

int func_0014B218(void)
{
    int i;

    for (i = 0; i < 512; i++) {
        if (tbl[i] == NULL)
            return i;
    }
    return -1;
}

/* Apply attribute changes (mask: 1, 2 flips, 4/8 the offsets, 0x10 the texture cell,
 * 0x20 the default part) when `on`. */
void func_0014B258(int no, int mask, int on)
{
    HHObject *obj;
    SprRect r;
    int d;

    if (no != -1) {
        obj = tbl[no]->obj;
        if (mask & 1)
            func_0012FCE8(obj, on);
        if (mask & 2)
            func_0012FD18(obj, on);
        if (mask & 4) {
            d = on ? tbl[no]->ox : 0;
            func_0012FF00(obj, d);
            {
                float f = obj->pos[0];

                obj->flags |= 0x440000;
                obj->pos[0] = f + d;
            }
        }
        if (mask & 8) {
            d = on ? tbl[no]->oy : 0;
            func_0012FF20(obj, d);
            {
                float f = obj->pos[1];

                obj->flags |= 0x440000;
                obj->pos[1] = f + d;
            }
        }
        if (mask & 0x10) {
            SprMat *mat = SPRMAT(obj);

            func_00130FC0(mat->tex, &r, mat->cell);
            func_0012FF40(obj, r.x, r.y, r.w - 1, r.h - 1);
        }
        if ((mask & 0x20) && on == 1)
            func_0012FF70(obj);
    }
}

void func_0014B3E8(void)
{
    func_001BD148(tbl, 0, sizeof(tbl));
}

void func_0014B410(int no)
{
    if (no != -1)
        func_001213D8(tbl[no]->obj, 1);
}

void func_0014B458(int no)
{
    if (no != -1)
        func_001213D8(tbl[no]->obj, 0);
}

void func_0014B4A0(int no, int x)
{
    if (no != -1 && x != 0x8000) {
        x = func_0014FBE8(x, tbl[no]->w);
        tbl[no]->obj->flags |= 0x440000;
        tbl[no]->obj->pos[0] = x + tbl[no]->ox;
    }
}

void func_0014B520(int no, int y)
{
    if (no != -1 && y != 0x8000) {
        y = func_0014FC10(y, tbl[no]->h);
        tbl[no]->obj->flags |= 0x440000;
        tbl[no]->obj->pos[1] = y + tbl[no]->oy;
    }
}

void func_0014B5A0(int no, int x, int y)
{
    func_0014B4A0(no, x);
    func_0014B520(no, y);
}

void func_0014B5D8(int no, float x, float y)
{
    SprSlot *s = tbl[no];

    s->obj->flags |= 0x440000;
    s->obj->pos[0] = x + s->ox;
    s->obj->pos[1] = y + s->oy;
}

void func_0014B628(int no, float y)
{
    SprSlot *s = tbl[no];

    s->obj->flags |= 0x440000;
    s->obj->pos[1] = y + s->oy;
}

void func_0014B668(int no, int prio)
{
    HHObject *obj;

    if (no != -1) {
        obj = tbl[no]->obj;
        if (prio == obj->drawprio)
            hhObjectDrawChainRefresh(obj, prio);
        else
            hhObjectDrawPrioSet(obj, prio);
    }
}

/* Fade: 0 opaque .. 0x80 transparent. */
void func_0014B6C8(int no, int v)
{
    if (no != -1) {
        v = 0x100 - v * 2;
        if (v < 0)
            v = 0;
        func_00134020(SPRMAT(tbl[no]->obj), v < 0x100 ? v : 0xFF);
    }
}

void func_0014B738(int no, int frames)
{
    int i;

    func_0014B410(no);
    for (i = 1; i <= frames; i++) {
        func_0014B6C8(no, func_0014FAA0(0, 0x80, i, frames));
        hhTaskTrans();
    }
    hhTaskTrans();
}

void func_0014B7B8(int no, int frames)
{
    int i;

    for (i = 1; i <= frames; i++) {
        func_0014B6C8(no, func_0014FAA0(0x80, 0, i, frames));
        hhTaskTrans();
    }
    hhTaskTrans();
    func_0014B458(no);
}

void func_0014B838(int no, int v)
{
    if (no != -1) {
        if (v < 0)
            v = 0;
        func_00133FF8(SPRMAT(tbl[no]->obj), v < 0x100 ? v : 0xFF);
    }
}

/* Create a sprite from a texture part name. */
int func_0014B898(const char *name, int x, int y, int prio)
{
    int no;

    no = func_0014B218();
    if (no != -1) {
        tbl[no] = func_0014A420(sizeof(SprSlot));
        tbl[no]->obj = func_0012FB68(prio);
        func_0012FBE8(tbl[no]->obj, name, 0);
        tbl[no]->oy = 0;
        tbl[no]->ox = 0;
        tbl[no]->w = func_0012FE70(tbl[no]->obj);
        tbl[no]->h = func_0012FEB8(tbl[no]->obj);
#ifdef EVA2_DESKTOP
        /* pictures of the story */
        if (tbl[no]->obj->place == PLACE_MIDDLE)
            desktop_place_object(tbl[no]->obj, desktop_still_place(name, tbl[no]->w, tbl[no]->h));
#endif
        func_0014B5A0(no, x, y);
        func_0014B668(no, prio);
    }
    return no;
}

void func_0014B988(int no)
{
    if (no != -1) {
        hhObjectDestroy(tbl[no]->obj);
        func_0014A530(tbl[no]);
        tbl[no] = NULL;
    }
}

int func_0014B9D8(int no)
{
    if (no != -1)
        return func_0012FE70(tbl[no]->obj);
    return 0;
}

int func_0014BA18(int no)
{
    if (no != -1)
        return func_0012FEB8(tbl[no]->obj);
    return 0;
}

float func_0014BA58(int no)
{
    if (no != -1)
        return tbl[no]->obj->scale[0];
    return 0.0f;
}

void func_0014BA90(int no, float s)
{
    HHObject *obj;

    if (no != -1) {
        obj = tbl[no]->obj;
        obj->scale[2] = s;
        obj->flags |= 0x440000;
        obj->scale[1] = s;
        obj->scale[0] = s;
        obj->flags = (obj->flags & ~0x200000) | ((obj->scale[0] != 1.0f || obj->scale[1] != 1.0f || obj->scale[2] != 1.0f) << 21);
    }
}

void func_0014BB08(int no, float sx, float sy)
{
    HHObject *obj;

    if (no != -1) {
        obj = tbl[no]->obj;
        obj->scale[0] = sx;
        obj->flags |= 0x440000;
        obj->scale[1] = sy;
        obj->scale[2] = 1.0f;
        obj->flags = (obj->flags & ~0x200000) | ((sx != 1.0f || sy != 1.0f) << 21);
    }
}

/* Create a sprite on the texture of slot `src`, showing part `part`. */
int func_0014BB88(int src, int part, int x, int y, int prio)
{
    int no;

    if (src == -1)
        return -1;
    no = func_0014B218();
    if (no != -1) {
        tbl[no] = func_0014A420(sizeof(SprSlot));
        tbl[no]->obj = func_0012FB68(prio);
        func_0012FB00(tbl[no]->obj, SPRMAT(tbl[src]->obj)->tex);
        func_0012FBB8(tbl[no]->obj, part);
        tbl[no]->ox = 0;
        tbl[no]->oy = 0;
        tbl[no]->w = func_0012FE70(tbl[no]->obj);
        tbl[no]->h = func_0012FEB8(tbl[no]->obj);
        func_0014B5A0(no, x, y);
        func_0014B668(no, prio);
    }
    return no;
}

void func_0014BCB8(int no, int part)
{
    if (no != -1)
        func_0012FBB8(tbl[no]->obj, part);
}

void func_0014BCF8(int no)
{
    func_0014B988(no);
}

void func_0014BD10(int no, int *rect)
{
    SprRect r;

    if (no != -1) {
        func_00134048(SPRMAT(tbl[no]->obj), &r);
        rect[0] = r.x;
        rect[1] = r.y;
        rect[2] = r.w;
        rect[3] = r.h;
    }
}

void func_0014BD80(int no, int *rect)
{
    HHObject *obj;

    if (no != -1) {
        obj = tbl[no]->obj;
        func_00133E10(SPRMAT(obj), rect[0], rect[1], rect[2], rect[3]);
        func_0012F490(obj);
    }
}

void func_0014BDF0(int no, unsigned char *c)
{
    if (no != -1)
        do {
            func_00134038(SPRMAT(tbl[no]->obj), c[3] << 24 | c[2] << 16 | c[1] << 8 | c[0]);
        } while (0);
}

SprTex *func_0014BE58(int no)
{
    if (no != -1)
        return SPRMAT(tbl[no]->obj)->tex;
    return NULL;
}

/* The rectangle of texture cell `cell` of a sprite's texture. */
void func_0014BE90(int no, int cell, int *rect)
{
    SprTex *tex;
    SprRect r;

    if (no != -1) {
        tex = SPRMAT(tbl[no]->obj)->tex;
        func_00130FC0(tex, &r, cell);
        rect[0] = r.x;
        rect[1] = r.y;
        rect[2] = r.w;
        rect[3] = r.h;
        func_001433A8("EzSpriteChildRectGet. bounds:[%p] rect:[%3d,%3d,%3d,%3d]\n", tex->bounds, r.x, r.y, r.w, r.h);
    }
}

int func_0014BF30(const char *name)
{
    return func_0014B898(name, 0, 0, 1);
}

void func_0014BF50(int no)
{
    func_0014B988(no);
}

int func_0014BF68(int no)
{
    if (no != -1)
        return tbl[no]->obj->drawprio;
    return -1;
}

void func_0014BF98(int no, int blend)
{
    if (no != -1)
        func_00133E08(SPRMAT(tbl[no]->obj), blend);
}

int func_0014BFE0(int no)
{
    return SPRMAT(tbl[no]->obj)->tex->i28;
}
