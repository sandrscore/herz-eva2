#include "common.h"
#include "game_assert.h"
#include "game/viewer.h"

/* The EE FPU has no infinity: its largest float is 0x7FFFFFFF. */
#define EE_FLT_MAX 6.805647e38f

#ifndef NULL
#define NULL 0
#endif

/* The viewer's character: loads chara/NAME.har, plays its motions and fits the shadow
 * under the feet. */

extern int hhFileArchiveLoad(const char *name);
extern int hhFileArchiveSet(void *data, int size);
extern void func_00114F88(int arc);                             /* archive free */
extern unsigned short func_00115010(int arc);                   /* archive entry count */
extern int func_00115100(int arc, int *ids, int type);          /* archive IDs of a type */
extern void func_001151E0(int id, char *dst, int max);          /* archive entry name */
extern void *func_0014A420(int size);                           /* malloc */
extern void func_0014A530(void *p);                             /* free */
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern int func_001433A8(const char *fmt, ...);                 /* debug print */
extern HHObject *hhObjectCreate(void);
extern void hhObjectDestroy(HHObject *obj);
extern HHObject *hhObjectGetByID(int id);
extern HHObject *hhObjectNodeFindByName(HHObject *self, const char *name);
extern HHObject *func_0011DDA0();                               /* model create */
extern void func_001213D8(HHObject *obj, int show);
extern void func_001214E0(HHObject *self, HHObject *parent);    /* parent set */
extern void func_00122D00(HHObject *self, void (*fn)(), void *arg);
extern void func_001229B8(HHObject *self, int mask, int f);
extern HHObject *func_001234C8(HHObject *self);                 /* parent */
extern void func_001239C0(HHObject *self, sceVu0FMATRIX m);     /* world matrix */
extern int func_001272F0(HHObject *self);                       /* motion frame */
extern int func_00127490(HHObject *self, int id);               /* motion set */
extern void func_00127648(HHObject *self);                      /* motion play */
extern void func_00127710(HHObject *self);                      /* motion stop */
extern int func_001277C8(HHObject *self);
extern void func_00127828(HHObject *self, float speed);         /* motion speed */
extern void func_001892A0(Viewer *v);
extern void func_00189308(Viewer *v);
extern ViewVec D_001F1540;                                      /* shadow position */

void func_00185EE8(Viewer *c, const char *path);
void func_001860C0(void);
void func_00186168(Viewer *c);
void func_00186430(Viewer *c);
void func_00186480(HHObject *self, Viewer *c, int mask, short *key);

/* Loads chara/NAME.har, or the archive already in memory when name is NULL. */
void func_00185E90(Viewer *c, const char *name)
{
    char path[32];

    if (name) {
        func_001BE248(path, "chara/%s.har", name);
        func_00185EE8(c, path);
    } else {
        func_00185EE8(c, name);
    }
}

void func_00185EE8(Viewer *c, const char *path)
{
    int *ids;
    int size;
    int ret;
    int i;

    if (path)
        c->arc = hhFileArchiveLoad(path);
    else
        c->arc = hhFileArchiveSet(c->harData, c->harSize);
    size = func_00115010(c->arc) * 4;
    ids = func_0014A420(size);
    ret = func_00115100(c->arc, ids, 0x11000000);
#line 75
    ASSERT(ret>0);
    c->model = hhObjectGetByID(ids[0] & 0xFFFFFF);
    func_001433A8("-------------->>> %p %p\n", c->model->note_func, func_00186480);
    c->model->i100 = 0;
    func_0014A530(ids);
    c->motion = func_0014A420(size);
    c->motionNo = 0;
    c->motionCount = func_00115100(c->arc, c->motion, 0x12000000);
    c->speed = func_0014A420(size);
    for (i = 0; i < c->motionCount; i++)
        c->speed[i] = 1.0f;
    func_001213D8(c->model, 1);
    func_00186430(c);
    func_00186168(c);
    func_00122D00(c->model, func_001860C0, 0);
    c->shadow = hhObjectCreate();
    c->shadow->id = 0x22B8;
    func_001214E0(c->model, c->shadow);
    view_pos_set(c->shadow, &D_001F1540);
    func_001892A0(c);
    c->loaded = 1;
}

void func_001860C0(void) {
}

void func_001860C8(Viewer *c)
{
    if (c->loaded) {
        func_00189308(c);
        c->loaded = 0;
        hhObjectDestroy(c->shadow);
        func_001213D8(c->model, 0);
        hhObjectDestroy(c->model);
        func_00114F88(c->arc);
        func_0014A530(c->motion);
        c->model = func_0011DDA0();
        c->arc = -1;
        c->motionNo = 0;
        c->motionCount = 0;
        c->iAC = 0;
        c->motion = NULL;
        if (c->speed) {
            func_0014A530(c->speed);
            c->speed = NULL;
        }
    }
}

/* Starts the current motion. */
void func_00186168(Viewer *c)
{
    if (c->motionCount > 0) {
        func_001433A8("%08x\n", c->motion[c->motionNo]);
        c->i30 = 0;
        c->ended = 0;
        func_00127710(c->model);
        func_00127490(c->model, c->motion[c->motionNo] & 0xFFFFFF);
        func_001151E0(c->motion[c->motionNo], c->motionName, 0x100);
        func_00127648(c->model);
        func_00127828(c->model, c->speed[c->motionNo]);
        do {
            func_001229B8(c->model, 8, 0);
        } while (0);
    }
}

void func_00186240(Viewer *c, int no)
{
    if (no >= 0 && no < c->motionCount)
        c->motionNo = no;
}

/* Steps back to the previous motion, skipping those flagged 0x300000. */
void func_00186260(Viewer *c)
{
    int start;

    if (c->motionCount > 0) {
        start = c->motionNo;
        do {
            c->motionNo--;
            if (c->motionNo < 0)
                c->motionNo = c->motionCount - 1;
            if (c->motionNo == start)
                break;
            func_001433A8(">> %08x\n", c->motion[c->motionNo]);
        } while ((c->motion[c->motionNo] & 0x300000) == 0x300000);
    }
}

/* Steps to the next motion, skipping those flagged 0x300000. */
void func_00186318(Viewer *c)
{
    int start;

    if (c->motionCount > 0) {
        start = c->motionNo;
        do {
            c->motionNo++;
            if (c->motionNo >= c->motionCount)
                c->motionNo = 0;
            if (c->motionNo == start)
                break;
            func_001433A8(">> %08x\n", c->motion[c->motionNo]);
        } while ((c->motion[c->motionNo] & 0x300000) == 0x300000);
    }
}

int func_001863B8(Viewer *c)
{
    return func_001277C8(c->model);
}

int func_001863D0(Viewer *c)
{
    int last = c->frame;
    int frame = func_001272F0(c->model);

    if (frame < last)
        c->ended = 0;
    c->frame = frame;
    return c->ended;
}

int func_00186418(Viewer *c)
{
    return *(unsigned char *)&c->motion[c->motionNo];
}

void func_00186430(Viewer *c)
{
    c->iB4 = 0;
    c->iB8 = 0;
    c->iBC = 0;
}

void func_00186440(Viewer *c)
{
    view_pos_set(c->shadow, &D_001F1540);
}

/* Motion note track callback. */
void func_00186480(HHObject *self, Viewer *c, int mask, short *key)
{
    int id = *key;
    HHObject *model = c->model;

    func_001433A8("ノートトラック %08x が呼ばれました。\n", id);
    switch (id) {
    case 0x10A:
        func_001229B8(model, 4, 0);
        return;
    case 0x10B:
        func_001229B8(model, 4, 4);
        break;
    }
}

/* Fits the shadow (node SHDW) under the feet, calves, spine and head. */
void func_00186508(Viewer *c)
{
    char *names[6] = { "RFOT", "LFOT", "LCAL", "RCAL", "SPIN", "HEAD" };
    sceVu0FVECTOR min, max;
    sceVu0FMATRIX m, base;
    HHObject *shdw, *parent;
    float sx, sz;
    int i;

    shdw = hhObjectNodeFindByName(c->model, "SHDW");
    if (shdw == NULL)
        return;
    parent = func_001234C8(c->model);
    func_001214E0(c->model, NULL);
    func_001239C0(c->model, base);
    min[0] = EE_FLT_MAX;
    min[2] = EE_FLT_MAX;
    max[0] = -EE_FLT_MAX;
    max[2] = -EE_FLT_MAX;
    for (i = 0; i < 6; i++) {
        func_001239C0(hhObjectNodeFindByName(c->model, names[i]), m);
        m[3][0] -= base[3][0];
        m[3][2] -= base[3][2];
        if (m[3][0] < min[0])
            min[0] = m[3][0];
        if (m[3][2] < min[2])
            min[2] = m[3][2];
        if (max[0] < m[3][0])
            max[0] = m[3][0];
        if (max[2] < m[3][2])
            max[2] = m[3][2];
    }
    shdw->flags |= 0x440000;
    shdw->pos[0] = (max[0] + min[0]) * 0.5f;
    shdw->pos[2] = (max[2] + min[2]) * 0.5f;
    sx = (max[0] - min[0]) * 4.0f;
    sz = (max[2] - min[2]) * 4.0f;
    if (sx < 1.0f)
        sx = 1.0f;
    if (sz < 1.0f)
        sz = 1.0f;
    shdw->scale[0] = sx;
    shdw->scale[1] = 1.0f;
    shdw->scale[2] = sz;
    shdw->flags |= 0x440000;
    shdw->flags = (shdw->flags & ~0x200000) | ((sx != 1.0f || sz != 1.0f) << 21);
    func_001214E0(c->model, parent);
}
