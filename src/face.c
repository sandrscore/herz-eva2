#include "common.h"
#include "game_assert.h"
#include "desktop_place.h"

#define NULL 0

/* face.c: character faces in the message window. A face is a picture (face/fNN_EE_1.har) with
 * eye and mouth parts from fNN_EE_2.zpt that blink and move while the character talks. */

/* A blinking or talking part: three sprites, one shown at a time. */
typedef struct FaceTrack {
    int state;                      /* +0x00 */
    int timer;                      /* +0x04 */
    int x, y;                       /* +0x08 offset in the picture */
    int spr[3];                     /* +0x10 */
} FaceTrack;

/* The animated parts and their per-frame task. */
typedef struct FaceParts {
    int task;                       /* +0x00 -1: no parts */
    int spr;                        /* +0x04 parts sheet */
    int flags;                      /* +0x08 1 blink, 2 talk, 4 animate */
    FaceTrack eyes;                 /* +0x0C */
    FaceTrack mouth;                /* +0x28 */
} FaceParts;

typedef struct Face {
    int arc;                        /* +0x00 archive */
    int pic;                        /* +0x04 picture sprite */
    int chara;                      /* +0x08 */
    int expr;                       /* +0x0C */
    FaceParts parts;                /* +0x10 */
} Face;

typedef struct FaceWork {
    int prio;                       /* +0x00 */
    int steps;                      /* +0x04 fade steps */
    int size;                       /* +0x08 1..3 */
    int x;                          /* +0x0C */
    float scale;                    /* +0x10 */
    Face face[4];                   /* +0x14 */
    Face *slot[4];                  /* +0x164 */
} FaceWork;

typedef struct PlateMat {
    char pad[0x134];
    void *tex;                      /* +0x134 */
} PlateMat;

typedef struct PlateObj {
    char pad0[0x80];
    float x, y;                     /* +0x80 */
    char pad88[0x5C];
    PlateMat **mat;                 /* +0xE4 */
    char padE8[0x1C];
    unsigned int flags;             /* +0x104 */
} PlateObj;

/* A draw request for func_00163AF8: texture area and screen rectangle (faceplt.c). */
typedef struct PlateDraw {
    PlateObj *obj;                  /* +0x00 */
    short u, v, u2, v2;             /* +0x04 0: the whole texture */
    short x, y, x2, y2;             /* +0x0C x2/y2 0: texture size */
    int blend;                      /* +0x14 */
    unsigned int color;             /* +0x18 alpha << 24 | rgb */
} PlateDraw;

/* A battle face plate (faceplt.c). */
typedef struct FacePlt {
    int used;                       /* +0x00 */
    char pad[0x40];
} FacePlt;

extern int func_0010CC00(int n);                                /* random below n */
extern int func_00130DE8(void *tex, int cell);                  /* cell width */
extern int func_00130E10(void *tex, int cell);                  /* cell height */
extern void func_00133E10(void *mat, int u, int v, int w, int h);
extern void func_00133E08(void *mat, int blend);
extern void func_00134038(void *mat, unsigned int col);
extern void func_0012F490(PlateObj *obj);
extern void func_0012FD48(PlateObj *obj, float w, float h);   /* size */
extern void func_001213D8(PlateObj *obj, int show);
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_001433A8(const char *fmt, ...);                 /* debug print */
extern void hhTaskTrans(void);
extern void func_0014B410(int spr);                             /* show */
extern void func_0014B458(int spr);                             /* hide */
extern void func_0014B988(int spr);                             /* delete */
extern void func_0014B5A0(int spr, int x, int y);
extern void func_0014B5D8(int spr, float x, float y);
extern void func_0014B668(int spr, int prio);
extern void func_0014B6C8(int spr, int v);
extern int func_0014B898(const char *name, int x, int y, int prio);
extern void func_0014BA90(int spr, float scale);
extern int func_0014BB88(int sheet, int part, int x, int y, int prio);
extern void func_0014BCF8(int spr);
extern void func_0014BE90(int sheet, int part, int *rect);
extern int func_00145498(void (*func)(FaceParts *p), FaceParts *p);  /* per-frame callback */
extern void func_00145530(int task);
extern int func_00146D40(const char *path);                     /* file size */
extern int func_001509E0(const char *path);                     /* archive open */
extern void func_00150A50(int arc);                             /* archive close */
extern int func_00150AA0(int arc, const char *name);            /* archive has */
extern int func_0014FAA0(int from, int to, int t, int n);       /* interpolate */
extern void func_0016D9C0(void);
extern void func_0016D9D8(void);
extern void func_0016D9F0(int n, int d);
extern int func_001625A0(void);                                 /* free slot */
extern int func_001625E8(int slot, int chara, int expr);
extern void func_00162640(int slot);

extern FaceWork D_0031BC88;
extern FacePlt D_0031BE00[4];
extern int D_001DCCD8[10];              /* blink intervals */
extern int D_001D3910;                  /* debug flags */

#define my D_0031BC88

void func_001631F0(int sno);
void func_00163448(int slot);
void func_00163488(int slot);
void func_00163508(int slot, int t, int n);
void func_00163548(int slot, int t, int n);
void func_00163620(int slot, float scale);
void func_00163688(int slot, int x, int size);
int func_00163900(void);
int func_00163920(void);
void func_00163930(int size);
int func_00163940(void);
int func_00163960(void);
void func_00163980(int slot, int x, int y);

/* The jump table below starts on a 16-byte boundary. */
__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.balign 16\n# EVA2-ASM-END\n");

/* Blink: closed, half and open eyes in a random rhythm. */
void func_001626A0(FaceTrack *t)
{
    if (t->timer <= 0) {
        t->state = (t->state + func_0010CC00(9) + 1) % 10;
        t->timer = D_001DCCD8[t->state] + func_0010CC00(5);
    }
    t->timer--;
    if (t->state == 0) {
        switch (t->timer / 3) {
        case 0:
        case 2:
        case 4:
        case 6:
            func_0014B458(t->spr[0]);
            func_0014B410(t->spr[1]);
            func_0014B458(t->spr[2]);
            return;
        case 1:
        case 5:
            func_0014B458(t->spr[0]);
            func_0014B458(t->spr[1]);
            func_0014B410(t->spr[2]);
            return;
        default:
            func_0014B410(t->spr[0]);
            func_0014B458(t->spr[1]);
            func_0014B458(t->spr[2]);
            return;
        }
    } else {
        switch (t->timer / 5) {
        case 0:
        case 2:
            func_0014B458(t->spr[0]);
            func_0014B410(t->spr[1]);
            func_0014B458(t->spr[2]);
            return;
        case 1:
            func_0014B458(t->spr[0]);
            func_0014B458(t->spr[1]);
            func_0014B410(t->spr[2]);
            return;
        default:
            func_0014B410(t->spr[0]);
            func_0014B458(t->spr[1]);
            do {
                func_0014B458(t->spr[2]);
            } while (0);
            return;
        }
    }
}

/* Talk: the mouth moves between its three shapes. */
void func_00162880(FaceTrack *t)
{
    if (t->timer <= 0) {
        switch (t->state) {
        case 0:
            func_0014B410(t->spr[0]);
            func_0014B458(t->spr[1]);
            func_0014B458(t->spr[2]);
            t->state = func_0010CC00(3) ? 1 : 2;
            break;
        case 1:
            func_0014B458(t->spr[0]);
            func_0014B410(t->spr[1]);
            func_0014B458(t->spr[2]);
            t->state = func_0010CC00(3) != 0 ? 0 : 2;
            break;
        case 2:
            func_0014B458(t->spr[0]);
            func_0014B458(t->spr[1]);
            func_0014B410(t->spr[2]);
            t->state = 1;
            break;
        }
        t->timer = func_0010CC00(3) + func_0010CC00(3) + 4;
    }
    t->timer--;
}

void func_00162998(FaceParts *p)
{
    if (p->flags & 4) {
        if (p->flags & 1)
            func_001626A0(&p->eyes);
        if (p->flags & 2)
            func_00162880(&p->mouth);
    }
}

/* Load the eye and mouth parts. */
void func_001629F8(int slot, int chara, int expr, int prio)
{
    char name[32];
    int rect[4];
    Face *f;
    FaceParts *p;

    func_00162640(slot);
    func_001BE248(name, "f%02d_%02d_2.zpt", chara, expr);
    if (func_00150AA0(my.slot[slot]->arc, name)) {
        f = my.slot[slot];
        p = &f->parts;
        p->spr = func_0014B898(name, 0, 0, prio);
        p->mouth.spr[0] = func_0014BB88(p->spr, 1, 0, 0, prio);
        p->mouth.spr[1] = func_0014BB88(p->spr, 2, 0, 0, prio);
        p->mouth.spr[2] = func_0014BB88(p->spr, 3, 0, 0, prio);
        p->eyes.spr[0] = func_0014BB88(p->spr, 4, 0, 0, prio);
        p->eyes.spr[1] = func_0014BB88(p->spr, 5, 0, 0, prio);
        p->eyes.spr[2] = func_0014BB88(p->spr, 6, 0, 0, prio);
#ifdef EVA2_DESKTOP
        {
            int i;

            for (i = 0; i < 3; i++) {
                desktop_piece_sprite(p->mouth.spr[i]);
                desktop_piece_sprite(p->eyes.spr[i]);
            }
        }
#endif
        func_0014BE90(p->spr, 7, rect);
        p->mouth.x = rect[0];
        p->mouth.y = rect[1];
        p->eyes.x = rect[2];
        p->eyes.y = rect[3];
        f->parts.task = func_00145498(func_00162998, p);
    }
}

void func_00162B88(int slot, int px, int py)
{
    Face *f = my.slot[slot];
    FaceTrack *t = &f->parts.mouth;
    float sc, x, y, fx, fy;

    if (f->parts.task == -1)
        return;
    sc = my.scale;
    x = px;
    y = py;
    fx = x + t->x * sc;
    fy = y + t->y * sc;
    func_0014B5D8(t->spr[0], fx, fy);
    func_0014B5D8(t->spr[1], fx, fy);
    func_0014B5D8(t->spr[2], fx, fy);
    t = &f->parts.eyes;
    fx = x + t->x * sc;
    fy = y + t->y * sc;
    func_0014B5D8(t->spr[0], fx, fy);
    func_0014B5D8(t->spr[1], fx, fy);
    func_0014B5D8(t->spr[2], fx, fy);
}

void func_00162CD8(int slot, float scale)
{
    Face *f = my.slot[slot];
    FaceTrack *t = &f->parts.mouth;

    if (f->parts.task == -1)
        return;
    func_0014BA90(t->spr[0], scale);
    func_0014BA90(t->spr[1], scale);
    func_0014BA90(t->spr[2], scale);
    t = &f->parts.eyes;
    func_0014BA90(t->spr[0], scale);
    func_0014BA90(t->spr[1], scale);
    func_0014BA90(t->spr[2], scale);
}

void func_00162D88(int slot)
{
    Face *f = my.slot[slot];
    FaceTrack *t = &f->parts.mouth;
    FaceParts *p = &f->parts;

    if (p->task == -1)
        return;
    func_00145530(p->task);
    func_0014BCF8(t->spr[0]);
    func_0014BCF8(t->spr[1]);
    func_0014BCF8(t->spr[2]);
    t = &f->parts.eyes;
    func_0014BCF8(t->spr[0]);
    func_0014BCF8(t->spr[1]);
    func_0014BCF8(t->spr[2]);
    func_0014B988(p->spr);
}

void func_00162E38(int slot)
{
    if (slot != -1)
        my.slot[slot]->parts.flags |= 4;
}

void func_00162E68(int slot)
{
    if (slot != -1)
        my.slot[slot]->parts.flags &= ~4;
}

void func_00162E98(int slot)
{
    if (slot != -1)
        my.slot[slot]->parts.flags |= 1;
}

/* Stop blinking (eyes hidden). */
void func_00162EC8(int slot)
{
    Face *f;
    FaceTrack *t;
    FaceParts *p;

    if (slot != -1) {
        f = my.slot[slot];
        t = &f->parts.eyes;
        p = &f->parts;
        func_0014B458(t->spr[0]);
        func_0014B458(t->spr[1]);
        func_0014B458(t->spr[2]);
        p->flags &= ~1;
    }
}

/* Message window callbacks: start and stop talking. */
void func_00162F38(int slot)
{
    if (slot != -1)
        my.slot[slot]->parts.flags |= 2;
}

void func_00162F68(int slot)
{
    Face *f;
    FaceTrack *t;
    FaceParts *p;

    if (slot != -1) {
        f = my.slot[slot];
        t = &f->parts.mouth;
        p = &f->parts;
        func_0014B458(t->spr[0]);
        func_0014B458(t->spr[1]);
        func_0014B458(t->spr[2]);
        p->flags &= ~2;
    }
}

void func_00162FD8(void)
{
    func_001BD148(&my, 0, sizeof(FaceWork));
    my.prio = 72;
    my.steps = 16;
    my.size = 2;
}

void func_00163028(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (my.slot[i] != NULL)
            func_001631F0(i);
    }
    func_001BD148(&my, 0, sizeof(FaceWork));
}

/* Load a face into a free slot; returns the slot or -1. */
int func_00163098(int chara, int expr)
{
    char path[32];
    char name[32];
    int sno, prio;

    if (D_001D3910 & 0x40)
        return -1;
    sno = func_001625A0();
    if (sno != -1) {
        func_001BE248(name, "f%02d_%02d_1", chara, expr);
        func_001BE248(path, "face/f%02d_%02d_1.har", chara, expr);
        if (func_00146D40(path) < 0) {
            func_001433A8("☆ 顔グラが見つかりません。(%s)\n", path);
            return -1;
        }
        prio = func_00163940();
        my.slot[sno] = &my.face[sno];
        (&my.face[sno])->chara = chara;
        (&my.face[sno])->expr = expr;
        my.slot[sno]->arc = func_001509E0(path);
        my.slot[sno]->pic = func_0014B898(name, 0x4000, 0, prio);
        func_001629F8(sno, chara, expr, prio - 1);
    }
    return sno;
}

void func_001631F0(int sno)
{
    if (sno != -1) {
#line 789 "face.c"
        ASSERT(my.slot[sno]!=NULL);
        func_00162D88(sno);
        func_0014B988(my.slot[sno]->pic);
        func_00150A50(my.slot[sno]->arc);
        my.slot[sno] = NULL;
    }
}

/* Open a face and fade it in. */
int func_00163278(int chara, int expr)
{
    int slot, n, i;

    slot = func_00163098(chara, expr);
    if (slot != -1) {
        n = func_00163900();
        func_00163688(slot, func_00163960(), func_00163920());
        func_00163448(slot);
        func_0016D9C0();
        if (n > 0) {
            for (i = 1; i <= n; i++) {
                func_00163508(slot, i, n);
                func_0016D9F0(i, n);
                hhTaskTrans();
            }
            hhTaskTrans();
        } else {
            func_0016D9F0(1, 1);
        }
        func_00162E38(slot);
        func_00162E98(slot);
    }
    return slot;
}

/* Fade a face out and free it. */
void func_00163368(int slot)
{
    int n, i;

    if (slot == -1)
        return;
    func_00162EC8(slot);
    func_00162E68(slot);
    n = func_00163900();
    if (n > 0) {
        for (i = 1; i <= n; i++) {
            func_00163548(slot, i, n);
            func_0016D9F0(n - i, n);
            hhTaskTrans();
        }
        hhTaskTrans();
    } else {
        func_0016D9F0(0, 1);
    }
    func_0016D9D8();
    func_00163488(slot);
    func_001631F0(slot);
}

void func_00163448(int slot)
{
    if (slot != -1)
        func_0014B410(my.slot[slot]->pic);
}

void func_00163488(int slot)
{
    if (slot != -1)
        func_0014B458(my.slot[slot]->pic);
}

void func_001634C8(int slot, int v)
{
    if (slot != -1)
        func_0014B6C8(my.slot[slot]->pic, v);
}

void func_00163508(int slot, int t, int n)
{
    func_001634C8(slot, func_0014FAA0(0, 128, t, n));
}

void func_00163548(int slot, int t, int n)
{
    func_001634C8(slot, func_0014FAA0(128, 0, t, n));
}

void func_00163588(int slot, int prio)
{
    if (slot != -1)
        func_0014B668(my.slot[slot]->pic, prio);
}

int func_001635C8(int chara, int expr)
{
    int i;
    Face *f;

    for (i = 0; i < 4; i++) {
        f = my.slot[i];
        if (f != NULL && chara == f->chara && expr == f->expr)
            return i;
    }
    return -1;
}

void func_00163620(int slot, float scale)
{
    if (slot != -1) {
        func_0014BA90(my.slot[slot]->pic, scale);
        func_00162CD8(slot, scale);
        my.scale = scale;
    }
}

/* Picture sizes: 1 large, 2 normal, 3 small (moved right to stay centred). */
void func_00163688(int slot, int x, int size)
{
    if (slot == -1)
        return;
    switch (size) {
    case 1:
        func_00163620(slot, 1.3333333f);
        func_00163980(slot, x, 0);
        func_00163930(1);
        return;
    case 2:
        func_00163620(slot, 1.0f);
        func_00163980(slot, x + 64, 0);
        func_00163930(2);
        return;
    case 3:
        func_00163620(slot, 0.66666666f);
        func_00163980(slot, x + 128, 0);
        func_00163930(3);
        break;
    }
}

/* Change the face in `slot` (cross-fade); returns the new slot. */
int func_00163798(int slot, int chara, int expr)
{
    int nslot, n, i;

    if (func_001625E8(slot, chara, expr))
        return slot;
    if (slot == -1)
        return func_00163278(chara, expr);
    nslot = func_00163098(chara, expr);
    if (nslot == -1) {
        func_00163368(slot);
        return -1;
    }
    n = func_00163900();
    func_00163688(nslot, func_00163960(), func_00163920());
    func_00163448(nslot);
    func_00162EC8(slot);
    func_00162E68(slot);
    if (n > 0) {
        for (i = 1; i <= n; i++) {
            func_00163508(nslot, i, n);
            func_00163548(slot, i, n);
            hhTaskTrans();
        }
        hhTaskTrans();
    }
    func_00162E38(nslot);
    func_00162E98(nslot);
    func_00163488(slot);
    func_001631F0(slot);
    return nslot;
}

int func_00163900(void)
{
    return my.steps;
}

void func_00163910(int n)
{
    my.steps = n;
}

int func_00163920(void)
{
    return my.size;
}

void func_00163930(int size)
{
    my.size = size;
}

int func_00163940(void)
{
    return my.prio;
}

void func_00163950(int prio)
{
    my.prio = prio;
}

int func_00163960(void)
{
    return my.x;
}

void func_00163970(int x)
{
    my.x = x;
}

void func_00163980(int slot, int x, int y)
{
    if (slot != -1) {
        func_0014B5A0(my.slot[slot]->pic, x, y);
        func_00162B88(slot, x, y);
    }
}

/* Replace the face in `slot` at once (no fade). */
int func_00163A00(int slot, int chara, int expr)
{
    int size;

    if (slot != -1 && !func_001625E8(slot, chara, expr)) {
        func_001631F0(slot);
        slot = func_00163098(chara, expr);
        size = func_00163920();
        func_00163688(slot, func_00163960(), size);
        func_00163448(slot);
    }
    return slot;
}

int func_00163A90(int slot, int chara)
{
    if (slot == -1 || my.slot[slot]->chara != chara)
        return 0;
    return 1;
}

FacePlt *func_00163AC0(unsigned int i)
{
    if (i >= 4 || D_0031BE00[i].used == 0)
        return NULL;
    return &D_0031BE00[i];
}

/* Set up and show a plate. */
void func_00163AF8(PlateDraw *p)
{
    PlateObj *obj = p->obj;
    void *tex = (*obj->mat)->tex;
    int tw = func_00130DE8(tex, 0);
    int th = func_00130E10(tex, 0);
    int w = p->u2 - p->u;
    int h = p->v2 - p->v;
    int dw = p->x2 - p->x;
    int dh = p->y2 - p->y;

    if (w > 0 || h > 0) {
        func_00133E10(*obj->mat, p->u, p->v, w, h);
        func_0012F490(obj);
    } else {
        func_00133E10(*obj->mat, 0, 0, tw, th);
        func_0012F490(obj);
    }
    obj->flags |= 0x440000;
    obj->x = p->x;
    obj->y = p->y;
    if (dw > 0 || dh > 0)
        func_0012FD48(obj, dw, dh);
    else if (w > 0 || h > 0)
        func_0012FD48(obj, w, h);
    else
        func_0012FD48(obj, tw, th);
    func_00133E08(*obj->mat, p->blend);
    func_00134038(*obj->mat, p->color);
    func_001213D8(obj, 1);
}

__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.balign 16\n# EVA2-ASM-END\n");
