#define EVA2_NO_HHMODEL /* header block is the warning only */
#include "common.h"
#include "hahig/hhobject.h"
#include "game_assert.h"

#ifndef NULL
#define NULL 0
#endif

/* Screen fades by id: a full-screen rect at the fade's level (0..255 in 20.12 fixed point),
 * drawn with one of three blend modes. A fade controller object ("FC") drives fades from
 * motion tracks. */
#define HHEFFLV_NONE 0
#define HHEFFLV_MAX 255

typedef struct HHFadeWork {
    struct HHFadeWork *next;    /* +0x00 */
    HHObject *self;             /* +0x04 */
    HHObject *prim;             /* +0x08 */
    void (*draw)(HHObject *prim, void *work); /* +0x0C the prim's own draw callback */
    unsigned int flags : 8;     /* +0x10 1: fading */
    int mode : 8;               /* +0x11 blend: 0 alpha, 1 additive, 2 subtractive */
    unsigned int pad12 : 16;
    int id;                     /* +0x14 (also the draw priority) */
    int level;                  /* +0x18 */
    int target;                 /* +0x1C */
    int step;                   /* +0x20 */
    unsigned int color;         /* +0x24 RGBA */
} HHFadeWork;

typedef struct HHFadeCtrl {
    unsigned int color;         /* +0x00 */
    int id;                     /* +0x04 */
    int kind;                   /* +0x08 0: additive, 1: subtractive, 2: alpha with colour */
    int curve;                  /* +0x0C 0: out, 1: in, 2: hold, 3: blink */
    int dur;                    /* +0x10 frames */
    int value;                  /* +0x14 */
    int period;                 /* +0x18 */
    int start;                  /* +0x1C frame the curve started */
} HHFadeCtrl;

extern HHFadeWork *D_001D8398;                                  /* fade list */
extern short D_001D8390[4];                                     /* full-screen rect */
extern void *D_002C5DD8;                                        /* fade work pool */
extern void *D_002C5DDC;                                        /* controller pool */
extern char D_00333870[];
extern char D_00333980[];
extern HHObject *hhObjectCreate(void);
extern void hhObjectDestroy(HHObject *obj);
extern void *hhMemPoolAlloc(void *pool);
extern void hhMemPoolFree(void *pool, void *p);
extern void hhObjectDrawPrioSet(HHObject *self, int prio);
extern void func_00122820(HHObject *obj, void *draw);           /* draw callback set */
extern void func_00122880(HHObject *self, void (*on)(HHObject *, void *)); /* update callback set */
extern void func_00122A40(HHObject *self, int layer);
extern void func_001213D8(HHObject *obj, int show);
extern void func_001214E0(HHObject *self, HHObject *parent);    /* parent set */
extern void func_001236D8(HHObject *self, const char *name);    /* object name */
extern void func_00120FF8(int type, void *msg, void *lookup);   /* register object class */
extern void *func_00119868(int a, int size);                    /* create work pool */
extern void func_00119C70(void *pool, const char *name);
extern void func_00119CB8(void *pool);
extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern void hhTaskTrans(void);
extern int func_001272F0(HHObject *self);                       /* current motion frame (16.16) */
extern HHObject *hhPrimCreate(int prio);
extern void hhPrimAddFRect(HHObject *prim, short *rect, unsigned int col);
extern void func_0012B458(HHObject *prim);                      /* primitive reset */
extern void func_0012B7A0(HHObject *prim);                      /* primitive begin */
extern void func_0012B4A8(HHObject *prim);                      /* primitive end */
extern void func_00109130(void);
extern void func_00109148(void);
extern void func_00109168(void);
extern void func_00109170(void);
extern void func_0013F9C8(void *gs, int a, int b, int c, int d, int e);
extern void func_0013FA00(void *gs, int a, int b, int c, int d, int e, int f);
extern void func_0013FAD8(void *gs, int a, int b, int c, int d, int e, int f, int g, int h);
extern void func_0013FD68(void *gs, int r, int g, int b);
extern unsigned int func_0013C848(void);                        /* clear colour */
extern void func_00142430(void);
extern void *func_00139148(void);
extern void func_00139178(void *scene, int v);
extern HHObject *func_00139180(void *scene);

HHObject *func_00138248(void);
void func_001378F8(HHObject *self, int track, short **cursor);
void func_001379F8(HHObject *self, int track, short **cursor);
void func_00137B88(HHObject *self, HHFadeCtrl *fc);
void func_00138870(HHObject *self, int v);
void func_00138880(HHObject *self, int v);
void func_00138890(HHObject *self, unsigned int v);
void func_001388A0(HHObject *self, int v);
void func_001388B0(HHObject *self, int v);
void func_001388C0(HHObject *self, int v);
void func_001388D0(HHObject *self, int v);
void func_00137DB8(HHObject *self, void *work);
void hh_fade_draw_func(HHObject *self, HHFadeWork *fwk);
void func_001380D0(HHObject *self, HHFadeWork *fwk);
HHObject *func_00137FF0(int prio);
HHFadeWork *hh_fade_work_gen(int id);
void func_001381B8(int id);
HHFadeWork *func_00138220(int id);
void func_001382D8(void);
void hhFadeStart(int id, int lev, int time);
void func_001386E0(int id);
int func_00138720(int id);
void func_00137D80(int id, int mode, unsigned int color);
void func_00138318(int id, int lev);
void func_00138528(int id, int lev);
void func_00138758(int id, int lev, unsigned int color);
void func_00138A18(HHObject *self, int track, short **cursor);

/* Controller class messages: 0x10001 creates one. */
HHObject *func_00137888(HHObject *self, int msg)
{
    HHObject *ret = NULL;

    if (msg == 0x10001)
        ret = func_00138248();
    return ret;
}

void *func_001378C0(int type)
{
    if (type == 'E')
        return func_001378F8;
    if (type == 'F')
        return func_001379F8;
    return NULL;
}

/* 'E' track (8-byte keys): fade kind, id and colour. */
void func_001378F8(HHObject *self, int track, short **cursor)
{
    short *key = *cursor;
    HHMotionData *motion = self->motion;
    int frame = motion->frame.part.whole;
    short *p, *q;
    int next, f;
    short nx;

    q = key;
    if (frame < key[0]) {
        do {
            p = q - 4;
            q = p;
        } while (motion->frame.part.whole < p[0]);
        key = p;
        *cursor = key;
    }
    {
        short *s = key, *t;        /* the forward loop's own key copy, made before the tests */

    next = key[4];
    f = ((short *)&motion->frame)[1];
    if (f >= next) {
        if (next != motion->clip->end) {
            do {
                nx = s[8];
                do {                /* permuter: the empty loop orders the key copy before the store */
                    next = nx;
                    t = s + 4;
                } while (0);
                s = t;
                *cursor = t;
            } while (((short *)&motion->frame)[1] >= next && next != motion->clip->end);
            key = t;
        }
    }
    }
    {
        signed char *b = (signed char *)key + 2;
        unsigned int v;

        func_00138870(self, b[0]);
        func_00138880(self, b[1]);
        __builtin_memcpy(&v, *cursor + 2, 4);
        func_00138890(self, v);
    }
}

/* 'F' track (10-byte keys): curve, duration, value and period; each key passed restarts the curve. */
void func_001379F8(HHObject *self, int track, short **cursor)
{
#ifdef __R5900__
    register HHFadeCtrl *w __asm__("$16");
    register char *cur __asm__("$4");
#else
    HHFadeCtrl *w;
    char *cur;
#endif
    HHMotionData *m;
    short **keys = cursor;
    short *k;
    int next, whole;
    long step = 10;             /* byte stride kept in a register across the frame calls */

    k = *keys;
    m = self->motion;
    cur = (char *)*cursor;
    if (m->frame.part.whole < k[0]) {
        do {
#ifdef __R5900__
            register int frame __asm__("$2");
#else
            int frame;
#endif

            *cursor = (short *)(cur - (int)step);
            w = self->work;
            frame = func_001272F0(self);
            m = self->motion;
            k = *keys;
            frame /= 0x10000;
            whole = m->frame.part.whole;
#ifdef __R5900__
            /* Keep the two frame reads and cursor copy ahead of the store. */
            __asm__("" : "+r"(whole));
#endif
            next = k[0];
            cur = (char *)*cursor;
#ifdef __R5900__
            __asm__("" : "+r"(frame) : "r"(cur));
#endif
            w->start = frame;
        } while (whole < next);
    }
    {
        int look = k[5];
#ifdef __R5900__
        register char *forward __asm__("$4") = (char *)k;
        register int stride __asm__("$19") = 10;
#else
        char *forward = (char *)k;
        int stride = 10;
#endif

        if (((short *)&m->frame)[1] >= look && look != m->clip->end) {
            do {
                *cursor = (short *)(forward + stride);
                w = self->work;
                w->start = func_001272F0(self) / 0x10000;
                k = *keys;
                m = self->motion;
#ifdef __R5900__
                next = *(short *)(stride + (unsigned int)k);
#else
                next = *(short *)((char *)k + stride);
#endif
                forward = (char *)*keys;
            } while (((short *)&m->frame)[1] >= next && next != m->clip->end);
        }
    }
    func_001388A0(self, k[1]);
    func_001388B0(self, (*cursor)[2]);
    func_001388C0(self, (*cursor)[3]);
    func_001388D0(self, (*cursor)[4]);
    func_00137B88(self, self->work);
}

void func_00137B68(HHObject *self, void *work)
{
    hhMemPoolFree(D_002C5DDC, work);
}

/* Controller: work out the level for the current frame and apply it to the fade. */
void func_00137B88(HHObject *self, HHFadeCtrl *unused)
{
    HHFadeCtrl *fc = self->work;
    int frame = func_001272F0(self) / 0x10000;
    int v = 0;

    switch (fc->curve) {
    case 0:
        if (frame - fc->start < fc->dur)
            v = (fc->dur - frame - fc->start) * 255.0f / fc->dur;
        break;
    case 1:
        v = 0xFF;
        if (frame - fc->start < fc->dur)
            v = (frame - fc->start) * 255.0f / fc->dur;
        break;
    case 2:
        if (frame - fc->start < fc->dur)
            v = fc->value;
        break;
    case 3:
        if (frame - fc->start < fc->dur && fc->period != 0 && (frame - fc->start) % fc->period == 0)
            v = fc->value;
        break;
    }
    switch (fc->kind) {
    case 0:
        func_00138528(fc->id, v);
        break;
    case 1:
        func_00138318(fc->id, v);
        break;
    case 2:
        do {
            func_00138758(fc->id, v, fc->color);
        } while (0);
        break;
    }
}

void func_00137D80(int id, int mode, unsigned int color)
{
    HHFadeWork *fwk = hh_fade_work_gen(id);

    fwk->color = color;
    fwk->mode = mode;
}

void func_00137DB8(HHObject *self, void *work)
{
    HHFadeWork *fwk = self->work;
    unsigned int f = fwk->flags;

    if (f & 1) {
        int busy;

        fwk->level += fwk->step;
        if (fwk->step < 0)
            busy = fwk->target < fwk->level;
        else
            busy = fwk->level < fwk->target;
        if (!busy) {
            fwk->level = fwk->target;
            fwk->flags = f & ~1;
        }
    }
    if ((fwk->level >> 12) == 0)
        func_001381B8(fwk->id);
}

void hh_fade_draw_func(HHObject *self, HHFadeWork *fwk)
{
    switch (fwk->mode) {
    default:
#line 352
        HH_ASSERTMSG(0, (""));
    case 0:
        fwk->color = (fwk->color & 0xFFFFFF) | (((fwk->level + 0x800) >> 13) << 24);
        func_0013F9C8(D_00333870, 0, 1, 0, 1, 0);
        break;
    case 1:
        fwk->color = (fwk->color & 0xFFFFFF) | ((fwk->level >> 12) << 24);
        func_0013F9C8(D_00333870, 2, 0, 0, 1, 0);
        break;
    case 2:
        fwk->color = (fwk->color & 0xFFFFFF) | ((fwk->level >> 12) << 24);
        func_0013F9C8(D_00333870, 0, 2, 0, 1, 0);
        break;
    }
    func_00109130();
    func_0012B458(fwk->prim);
    func_0012B7A0(fwk->prim);
    hhPrimAddFRect(fwk->prim, D_001D8390, fwk->color);
    func_0012B4A8(fwk->prim);
    fwk->draw(fwk->prim, fwk->prim->work);
    func_00109148();
}

HHObject *func_00137FF0(int prio)
{
    HHObject *self = hhObjectCreate();
    HHFadeWork *fwk;
    HHObject *prim;

    self->objtype = 0x5746;
    self->work = hhMemPoolAlloc(D_002C5DD8);
    self->free_func = func_001380D0;
    func_00122820(self, hh_fade_draw_func);
    func_00122880(self, func_00137DB8);
    hhObjectDrawPrioSet(self, prio);
    func_00122A40(self, 0x700);
    fwk = self->work;
    prim = hhPrimCreate(self->drawprio);
    fwk->self = self;
    fwk->prim = prim;
    fwk->draw = prim->draw_func;
    func_001214E0(prim, self);
    func_00122A40(fwk->prim, 0x80);
    func_00122820(fwk->prim, NULL);
    func_001213D8(self, 1);
    return self;
}

void func_001380D0(HHObject *self, HHFadeWork *fwk)
{
    hhObjectDestroy(fwk->prim);
    hhMemPoolFree(D_002C5DD8, fwk);
}



HHFadeWork *hh_fade_work_gen(int id)
{
    HHFadeWork *fwk = func_00138220(id);

    if (fwk == NULL) {
        fwk = func_00137FF0(id)->work;
#line 461
        HH_ASSERTMSG(fwk!=NULL, ("メモリ不足"));
        fwk->id = id;
        fwk->level = 0;
        fwk->next = D_001D8398;
        D_001D8398 = fwk;
    }
    return fwk;
}

void func_001381B8(int id)
{
    HHFadeWork *prev = NULL;
    HHFadeWork *fwk;

    for (fwk = D_001D8398; fwk != NULL; fwk = fwk->next) {
        if (fwk->id == id) {
            if (prev != NULL)
                prev->next = fwk->next;
            else
                D_001D8398 = fwk->next;
            hhObjectDestroy(fwk->self);
            return;
        }
        prev = fwk;
    }
}

HHFadeWork *func_00138220(int id)
{
    HHFadeWork *fwk;

    for (fwk = D_001D8398; fwk != NULL && fwk->id != id; fwk = fwk->next)
        ;
    return fwk;
}

HHObject *func_00138248(void)
{
    HHObject *self = hhObjectCreate();
    HHFadeCtrl *fc;

    self->objtype = 0x4346;
    fc = hhMemPoolAlloc(D_002C5DDC);
    fc->color = 0x80808080;
    fc->curve = 0;
    fc->value = 0;
    self->work = fc;
    fc->period = 1;
    fc->dur = 1;
    fc->kind = 0;
    fc->id = 1;
    fc->start = 0;
    self->free_func = func_00137B68;
    func_001236D8(self, "FADECONTROLLER");
    return self;
}

void func_001382D8(void)
{
    HHFadeWork *fwk = D_001D8398;

    while (fwk != NULL) {
        int id = fwk->id;

        fwk = fwk->next;
        func_001381B8(id);
    }
}

void func_00138318(int id, int lev)
{
    HHFadeWork *fwk;

    func_00137D80(id, 2, 0x80808080);
    fwk = hh_fade_work_gen(id);
    fwk->level = lev << 12;
    fwk->flags &= ~1;
}

void func_00138370(int id, int time)
{
    func_00137D80(id, 2, 0x80808080);
    hhFadeStart(id, 0xFF, time);
    func_001386E0(id);
}

void func_001383C0(int id, int time)
{
    func_00137D80(id, 2, 0x80808080);
    hhFadeStart(id, 0, time);
    func_001386E0(id);
}

void hhFadeStart(int id, int lev, int time)
{
    HHFadeWork *fwk;

#line 610
    HH_ASSERTMSG(lev>=HHEFFLV_NONE, ("フェードレベルが範囲を超えています。lev=%d", lev));
    HH_ASSERTMSG(lev<=HHEFFLV_MAX, ("フェードレベルが範囲を超えています。lev=%d", lev));
    fwk = hh_fade_work_gen(id);
    fwk->flags = 1;
    fwk->target = lev << 12;
    fwk->step = (fwk->target - fwk->level) / time;
    if (fwk->step == 0)
        fwk->flags = 0;
}

void func_00138528(int id, int lev)
{
    HHFadeWork *fwk;

    func_00137D80(id, 1, 0x80808080);
    fwk = hh_fade_work_gen(id);
    fwk->level = lev << 12;
    fwk->flags &= ~1;
}

void func_00138580(int id, int time)
{
    func_00137D80(id, 1, 0x80808080);
    hhFadeStart(id, 0xFF, time);
    func_001386E0(id);
}

void func_001385D0(void)
{
    D_001D8398 = NULL;
    func_00120FF8(0x4346, func_00137888, func_001378C0);
    D_002C5DD8 = func_00119868(0, sizeof(HHFadeWork));
    func_00119C70(D_002C5DD8, "Fade");
    D_002C5DDC = func_00119868(0, sizeof(HHFadeCtrl));
    func_00119C70(D_002C5DDC, "FadeController");
}

void func_00138648(int id, int time)
{
    func_00137D80(id, 1, 0x80808080);
    hhFadeStart(id, 0, time);
    func_001386E0(id);
}

void func_00138698(void)
{
    if (D_001D8398 != NULL) {
        func_001433A8("WARNING:Fadeが残っています\n");
        func_001382D8();
    }
    func_00119CB8(D_002C5DD8);
    func_00119CB8(D_002C5DDC);
}

/* Wait (task switch) until the fade has finished. */
void func_001386E0(int id)
{
    while (!func_00138720(id))
        hhTaskTrans();
}

int func_00138720(int id)
{
    HHFadeWork *fwk = func_00138220(id);

    if (fwk == NULL)
        return 1;
    return !(fwk->flags & 1);
}

void func_00138758(int id, int lev, unsigned int color)
{
    HHFadeWork *fwk;

    func_00137D80(id, 0, color);
    fwk = hh_fade_work_gen(id);
    fwk->level = lev << 12;
    fwk->flags &= ~1;
}

void func_001387A8(int id, int time, unsigned int color)
{
    func_00137D80(id, 0, color);
    hhFadeStart(id, 0xFF, time);
    func_001386E0(id);
}

void func_001387F0(int id, int time, unsigned int color)
{
    func_00137D80(id, 0, color);
    hhFadeStart(id, 0, time);
    func_001386E0(id);
}

void func_00138838(int id)
{
    func_001381B8(id);
}

int func_00138850(int id)
{
    return func_00138220(id) != NULL;
}

void func_00138870(HHObject *self, int v)
{
    ((HHFadeCtrl *)self->work)->kind = v;
}

void func_00138880(HHObject *self, int v)
{
    ((HHFadeCtrl *)self->work)->id = v;
}

void func_00138890(HHObject *self, unsigned int v)
{
    ((HHFadeCtrl *)self->work)->color = v;
}

void func_001388A0(HHObject *self, int v)
{
    ((HHFadeCtrl *)self->work)->curve = v;
}

void func_001388B0(HHObject *self, int v)
{
    ((HHFadeCtrl *)self->work)->dur = v;
}

void func_001388C0(HHObject *self, int v)
{
    ((HHFadeCtrl *)self->work)->value = v;
}

void func_001388D0(HHObject *self, int v)
{
    ((HHFadeCtrl *)self->work)->period = v;
}

/* 0x1388E0..: a 'C' class built on hhscene (screen clear); probably the start of that unit. */
void func_001388E0(HHObject *self, void *work)
{
    func_00142430();
}

typedef struct HHClearWork {
    char pad0[0x18];
    float cur;                  /* +0x18 */
    float req;                  /* +0x1C */
    HHObject *obj;              /* +0x20 */
    int prio;                   /* +0x24 */
} HHClearWork;

void func_001388F8(HHObject *self, HHClearWork *w)
{
    w->cur = w->req;
    if (w->req == 0.0f) {
        if (w->obj != NULL) {
            hhObjectDestroy(w->obj);
            w->obj = NULL;
        }
    } else if (w->obj == NULL) {
        w->obj = hhObjectCreate();
        func_00122820(w->obj, func_001388E0);
        hhObjectDrawPrioSet(w->obj, w->prio);
        func_001213D8(w->obj, 1);
    }
    hhObjectDestroy(self);
}

HHObject *func_00138998(HHObject *self, int msg, short *param)
{
    HHObject *ret = NULL;

    switch (msg) {
    case 0x10001:
        ret = func_00139180(func_00139148());
        break;
    case 'C':
        func_00139178(self->work, param[0]);
        break;
    }
    return ret;
}

void *func_001389F8(int type)
{
    if (type == 'C')
        return func_00138A18;
    return NULL;
}

void func_00138A18(HHObject *self, int track, short **cursor)
{
    short *key = *cursor;
    HHMotionData *motion = self->motion;
    int frame = motion->frame.part.whole;
    short *p, *q;
    int next, f;
    short nx;

    q = key;
    if (frame < key[0]) {
        do {
            p = q - 2;
            q = p;
        } while (motion->frame.part.whole < p[0]);
        key = p;
        *cursor = key;
    }
    {
        short *s = key, *t;        /* the forward loop's own key copy, made before the tests */

    next = key[2];
    f = ((short *)&motion->frame)[1];
    if (f >= next) {
        if (next != motion->clip->end) {
            do {
                nx = s[4];
                do {                /* permuter: the empty loop orders the key copy before the store */
                    next = nx;
                    t = s + 2;
                } while (0);
                s = t;
                *cursor = t;
            } while (((short *)&motion->frame)[1] >= next && next != motion->clip->end);
            key = t;
        }
    }
    }
    func_00139178(self->work, key[1]);
}

void func_00138AC8(void) {
}

void func_00138AD0(void)
{
    int r, g;

    func_0013FA00(D_00333870, 0, 0, 0, 0, 0, 0);
    func_0013FAD8(D_00333870, 1, 6, 0, 0, 0, 0, 1, 2);
    r = func_0013C848() & 0xFF;
    g = (func_0013C848() & 0xFF00) >> 8;
    func_0013FD68(D_00333980, r, g, (func_0013C848() >> 16) & 0xFF);
    func_00109130();
    func_00109170();
    func_00109168();
}

void func_00138B90(void)
{
    func_00109148();
}
