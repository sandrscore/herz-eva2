#include "common.h"
#include "game_assert.h"

#define NULL 0

/* faceplt.c: battle face plates. Up to four character portraits (btface/pNN_EE.har, parts
 * pNN_EE_1..5.zpt) that zoom or fade in, play an expression animation, shake and fade out. */

/* The draw request for func_00163AF8 (face.c): texture area and screen rectangle. */
typedef struct PlateDraw {
    HHObject *obj;                  /* +0x00 */
    short u, v, u2, v2;             /* +0x04 0: the whole texture */
    short x, y, x2, y2;             /* +0x0C x2/y2 0: texture size */
    int blend;                      /* +0x14 */
    unsigned int color;             /* +0x18 alpha << 24 | rgb */
} PlateDraw;

enum FaceExp {
    eFACE_EXP_BEGIN = 31,
    eFACE_EXP_END = 42
};

enum FacePltState {
    FP_IDLE,                        /* 0 */
    FP_SHOWN,                       /* 1 still picture */
    FP_ZOOM_IN,                     /* 2 */
    FP_FADE_IN,                     /* 3 */
    FP_FADE_OUT,                    /* 4 */
    FP_TALK,                        /* 5 */
    FP_REACT                        /* 6 */
};

enum FacePltPos { FP_CENTRE, FP_LEFT, FP_RIGHT };

/* One animation key: the part to show and for how many frames. */
typedef struct FaceKey {
    short part;
    short time;
} FaceKey;

typedef struct FacePlt {
    int used;                       /* +0x00 */
    int cid;                        /* +0x04 character */
    int kao;                        /* +0x08 expression */
    int side;                       /* +0x0C 0 upper, 1 lower */
    enum FacePltPos pos;            /* +0x10 */
    unsigned int state;             /* +0x14 enum FacePltState */
    int timer;                      /* +0x18 */
    int animeindex;                 /* +0x1C */
    int dur;                        /* +0x20 fade length */
    int shake;                      /* +0x24 */
    int arc;                        /* +0x28 archive, -1: none */
    HHObject *obj[5];               /* +0x2C parts */
    int task;                       /* +0x40 */
} FacePlt;

typedef struct FacePltParam {
    int cid;                        /* +0x00 */
    enum FaceExp kao;               /* +0x04 */
    enum FacePltPos pos;            /* +0x08 */
    int noarc;                      /* +0x0C parts already loaded */
    int side;                       /* +0x10 */
} FacePltParam;

#define hhFileSizeGetByName func_00114A30

/* "faceplt.c" belongs to the per-frame task's assert; while that function is assembly the
 * later asserts use its symbol. */
#ifdef NON_MATCHING
#define FP_ASSERT ASSERT
#else
extern const char D_00209C10[];
#define FP_ASSERT(e) ((e) ? (void)0 : func_001051D0(D_00209C10, __LINE__, #e))
#endif

extern int func_00114A30(const char *name);                     /* file size */
extern void func_00114F88(int arc);                             /* archive free */
extern HHObject *func_0012FB68(int prio);                       /* sprite create */
extern void func_0012FBE8(HHObject *self, const char *name, int b); /* sprite texture part set */
extern int func_001171F8(void (*func)(int task, FacePlt *self), void *free_func, FacePlt *work);
extern void func_001172A0(int task);                            /* task delete */
extern void hhObjectDestroy(HHObject *obj);
extern void hhTaskSleep(int n);
extern void hhTaskTrans(void);
extern int hhFileArchiveLoad(const char *name);
extern float func_001B51E8(float x);                            /* sinf */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern int func_001433A8(const char *fmt, ...);                 /* debug print */
extern void func_001213D8(HHObject *obj, int show);
extern FacePlt *func_00163AC0(unsigned int i);                  /* plate by number */
extern void func_00163AF8(PlateDraw *d);

extern FacePlt D_0031BE00[4];
extern unsigned char D_00333A78[];                              /* game flags */

void func_00163CE0(int task, FacePlt *self);
void func_001643A0(FacePlt *self);
void func_001645C0(FacePlt *self);
void func_00164758(int i);
void func_00164828(int i, int n);
void func_00164910(int i, int n);
int func_00164B70(int i, int cid);
void func_00164C18(int id, int v);
int func_00164CA0(int id);

const int D_00209A88[2] = { 128, 146 };

/* Animations: talk (state 5) and react (state 6) for each expression. */
const FaceKey D_00209A90[] = {
    { 0, 240 }, { 3, 4 }, { 4, 4 }, { 3, 2 }, { 0, 120 }, { 3, 4 }, { 4, 4 }, { 3, 2 },
    { 0, 180 }, { 3, 4 }, { 4, 4 }, { 3, 2 }, { 0, 20 }, { 3, 4 }, { 4, 4 }, { 0, 300 },
    { 3, 4 }, { 4, 4 }, { 3, 2 },
};
const FaceKey D_00209AE0[] = {
    { 0, 8 }, { 1, 8 }, { 2, 8 }, { 0, 8 }, { 2, 8 }, { 1, 8 }, { 2, 8 }, { 1, 8 },
    { 0, 8 }, { 2, 8 }, { 1, 8 }, { 0, 8 }, { 3, 4 }, { 4, 4 },
};
const FaceKey D_00209B18[] = {
    { 0, 240 }, { 3, 4 }, { 4, 4 }, { 3, 2 }, { 0, 120 }, { 3, 4 }, { 4, 4 }, { 3, 2 },
    { 0, 180 }, { 3, 4 }, { 4, 4 }, { 3, 2 }, { 0, 20 }, { 3, 4 }, { 4, 4 }, { 0, 300 },
    { 3, 4 }, { 4, 4 }, { 3, 2 },
};
const FaceKey D_00209B68[] = {
    { 0, 8 }, { 1, 8 }, { 2, 8 }, { 0, 8 }, { 2, 8 }, { 1, 8 }, { 2, 8 }, { 1, 8 },
    { 0, 8 }, { 2, 8 }, { 1, 8 }, { 0, 8 }, { 3, 4 }, { 4, 4 },
};
const FaceKey D_00209BA0[] = { { 0, 1 } };
const FaceKey D_00209BA8[] = { { 0, 1 } };
const FaceKey D_00209BB0[] = { { 0, 1 } };
const FaceKey D_00209BB8[] = { { 0, 1 } };
const FaceKey D_00209BC0[] = { { 0, 1 } };
const FaceKey D_00209BC8[] = {
    { 0, 8 }, { 2, 6 }, { 1, 10 }, { 2, 6 }, { 0, 8 }, { 2, 10 }, { 1, 8 }, { 2, 6 }, { 1, 8 },
};
const FaceKey D_00209BF0[] = { { 0, 1 } };
const FaceKey D_00209BF8[] = { { 0, 1 } };
const FaceKey D_00209C00[] = { { 0, 1 } };
const FaceKey D_00209C08[] = { { 0, 1 } };

/* Per-frame task: advance the state and animation, then draw the plate. */
/* Move an object by v (engine inline). */
static inline void hhObjectTransAdd(HHObject *self, float *v)
{
    self->pos[0] += v[0];
    self->pos[1] += v[1];
    self->pos[2] += v[2];
    self->flags |= 0x440000;
}

#ifdef NON_MATCHING /* the zoom-in's 146.0f and 255.0f constants get f2/f3 swapped (register allocation) */
void func_00163CE0(int task, FacePlt *self)
{
    /* x, y pairs: the plate shakes left and right, less each time. */
    static const signed char shake[48] = {
        -16, 0, 16, 0, -14, 0, 14, 0, -12, 0, 12, 0, -10, 0, 10, 0,
        -8, 0, 8, 0, -6, 0, 6, 0, -4, 0, 4, 0, -2, 0, 2, 0,
    };
    const FaceKey *table = NULL;
    int table_count = 0;
    int x, y, i, part;
    HHObject **o;
    float t;

    self->timer++;
    switch (self->state) {
    case 0:
    case 1:
    case 5:
    case 6:
        break;
    case 2:
    case 3:
        if (self->timer >= self->dur) {
            self->timer = 0;
            self->state = 5;
            self->animeindex = 0;
        }
        break;
    case 4:
        if (self->timer >= self->dur) {
            self->state = 0;
            self->timer = 0;
        }
        break;
    }
    if (self->state == 5) {
        switch (self->kao) {
        case 31:
        default:
            table = D_00209A90;
            table_count = 19;
            break;
        case 32:
            table = D_00209B18;
            table_count = 19;
            break;
        case 33:
            table = D_00209BA0;
            table_count = 1;
            break;
        case 34:
            table = D_00209BB0;
            table_count = 1;
            break;
        case 35:
            table = D_00209BC0;
            table_count = 1;
            break;
        case 36:
            table = D_00209BF0;
            table_count = 1;
            break;
        case 37:
            table = D_00209C00;
            table_count = 1;
            break;
        }
    } else if (self->state == 6) {
        switch (self->kao) {
        default:
            table = D_00209AE0;
            table_count = 14;
            break;
        case 32:
            table = D_00209B68;
            table_count = 14;
            break;
        case 33:
            table = D_00209BA8;
            table_count = 1;
            break;
        case 34:
            table = D_00209BB8;
            table_count = 1;
            break;
        case 35:
            table = D_00209BC8;
            table_count = 9;
            break;
        case 36:
            table = D_00209BF8;
            table_count = 1;
            break;
        case 37:
            table = D_00209C08;
            table_count = 1;
            break;
        }
    }
    if (table != NULL) {
#line 358
        ASSERT(self->animeindex<table_count);
        if (self->timer >= table[self->animeindex].time) {
            self->timer = 0;
            if (++self->animeindex >= table_count)
                self->animeindex = 0;
        }
    }
    switch (self->pos) {
    case 0:
    default:
        x = 0;
        break;
    case 1:
        x = self->side ? -180 : -160;
        break;
    case 2:
        x = self->side ? 180 : 160;
        break;
    }
    y = self->side ? 130 : -32;
    for (i = 0; i < 5; i++) {
        if (self->obj[i] != NULL)
            func_001213D8(self->obj[i], 0);
    }
    switch (self->state) {
    case 0:
        break;
    case 2: {
        PlateDraw d;
        int w, a;
        float s;

        t = self->timer;
        t /= self->dur;
        s = t * 1.5707963f;
        t = t * t;
        s = func_001B51E8(s);
        a = (1.0f - t) * 255.0f;
        w = s * 146.0f;
        func_001BD148(&d, 0, sizeof(d));
        d.obj = self->obj[0];
        d.x = x + 192;
        d.y = (448 - w) / 2 + y;
        d.x2 = x + 320;
        d.y2 = (448 + w) / 2 + y;
        d.blend = 1;
        d.color = a << 24 | 0x808080;
        func_00163AF8(&d);
        break;
    }
    case 3: {
        PlateDraw d;

        t = self->timer;
        t /= self->dur;
        func_001BD148(&d, 0, sizeof(d));
        d.obj = self->obj[0];
        d.x = x + 192;
        d.y = y + 151;
        d.blend = 0;
        t *= 255.0f;
        d.color = (int)t << 24 | 0x808080;
        func_00163AF8(&d);
        break;
    }
    case 4: {
        PlateDraw d;

        t = self->timer;
        t /= self->dur;
        func_001BD148(&d, 0, sizeof(d));
        d.obj = self->obj[0];
        d.x = x + 192;
        d.y = y + 151;
        d.blend = 0;
        d.color = (int)((1.0f - t) * 255.0f) << 24 | 0x808080;
        func_00163AF8(&d);
        break;
    }
    case 1:
    case 5:
    case 6: {
        PlateDraw d;

        part = 0;
        if (self->state != 1)
            part = table[self->animeindex].part;
        func_001BD148(&d, 0, sizeof(d));
        d.obj = self->obj[part];
        d.x = x + 192;
        d.y = y + 151;
        d.color = 0x80808080;
        d.blend = 0;
        func_00163AF8(&d);
        break;
    }
    }
    if (self->kao == 33 || self->kao == 36) {
        switch (self->state) {
        case 1:
        case 2:
        case 3:
        case 5:
        case 6:
            if (++self->shake < 34) {
                for (i = 0; i < 5; i++) {
                    HHObject *ob = self->obj[i];
                    if (ob != NULL) {
                        union { float f[4]; int i[4]; } v;

                        v.f[2] = 0.0f;
                        v.f[3] = 1.0f;
                        v.f[0] = shake[self->shake / 2 * 2];
                        v.f[1] = (shake + 1)[self->shake / 2 * 2];
                        hhObjectTransAdd(ob, v.f);
                    }
                }
            }
            break;
        }
    }
}
#else
INCLUDE_RODATA("asm/nonmatchings/faceplt", D_00209C10);
INCLUDE_ASM("asm/nonmatchings/faceplt", func_00163CE0);
INCLUDE_RODATA("asm/nonmatchings/faceplt", D_00209C40);
INCLUDE_RODATA("asm/nonmatchings/faceplt", jtbl_00209C70);
INCLUDE_RODATA("asm/nonmatchings/faceplt", jtbl_00209C90);
INCLUDE_RODATA("asm/nonmatchings/faceplt", jtbl_00209CB0);
INCLUDE_RODATA("asm/nonmatchings/faceplt", jtbl_00209CD0);
#endif

void func_001643A0(FacePlt *self)
{
    func_001BD148(self, 0, sizeof(FacePlt));
    self->arc = -1;
}

/* Load a plate's parts and start its task. */
int func_001643D8(FacePlt *self, FacePltParam *lpparam)
{
    char archivename[32];
    char name[32];
    int i;

    func_001433A8("lpparam->cid:%d lpparam->kao:%d\n", lpparam->cid, lpparam->kao);
#line 620
    FP_ASSERT(lpparam->kao>=eFACE_EXP_BEGIN);
    FP_ASSERT(lpparam->kao<eFACE_EXP_END);
    self->used = 1;
    self->pos = lpparam->pos;
    self->cid = lpparam->cid;
    self->kao = lpparam->kao;
    self->state = 0;
    self->side = lpparam->side;
    self->timer = 0;
    self->animeindex = 0;
    if (lpparam->noarc == 0) {
        func_001BE248(archivename, "btface/p%2.2d_%2.2d.har", self->cid, self->kao);
#line 640
        FP_ASSERT(hhFileSizeGetByName(archivename)>0 && "アーカイブが存在しません");
        self->arc = hhFileArchiveLoad(archivename);
    }
    for (i = 0; i < 5; i++) {
        func_001BE248(name, "p%2.2d_%2.2d_%1.1d.zpt", self->cid, self->kao, i + 1);
        if (hhFileSizeGetByName(name) > 0) {
            self->obj[i] = func_0012FB68(72);
            func_0012FBE8(self->obj[i], name, 0);
        }
    }
    if (self->arc != -1) {
        func_00114F88(self->arc);
        self->arc = -1;
    }
    self->task = func_001171F8(func_00163CE0, NULL, self);
    return 1;
}

void func_001645C0(FacePlt *self)
{
    int i;

    if (self->task != 0) {
        func_001172A0(self->task);
        hhTaskSleep(2);
    }
    for (i = 0; i < 5; i++) {
        if (self->obj[i] != NULL)
            hhObjectDestroy(self->obj[i]);
    }
    if (self->arc >= 0)
        func_00114F88(self->arc);
    func_001643A0(self);
}

void func_00164650(void)
{
    int i;

    for (i = 0; i < 4; i++)
        func_001643A0(&D_0031BE00[i]);
}

void func_00164698(void)
{
    int i;

    for (i = 0; i < 4; i++)
        func_001645C0(&D_0031BE00[i]);
}

/* Open a plate in a free slot (searched from the last); returns its number or -1. */
int func_001646E0(FacePltParam *param)
{
    int i;
    int r = -1;

    for (i = 3; i >= 0; i--) {
        if (D_0031BE00[i].used == 0) {
            if (func_001643D8(&D_0031BE00[i], param))
                r = i;
            break;
        }
    }
    return r;
}

void func_00164758(int i)
{
    FacePlt *p = func_00163AC0(i);

    if (p != NULL)
        func_001645C0(p);
}

/* Start zooming plate i in over n frames. */
void func_00164790(int i, int n)
{
    FacePlt *p = func_00163AC0(i);

    if (p != NULL) {
        p->timer = 0;
        p->state = 2;
        p->dur = n;
        p->shake = 0;
        if (n <= 0) {
            do {
                func_00163CE0(p->task, p);
            } while (0);
        }
    }
}

int func_001647E0(int i)
{
    FacePlt *p = func_00163AC0(i);

    if (p != NULL) {
        switch (p->state) {
        case 2:
        case 3:
            return 1;
        }
        return 0;
    }
    return 0;
}

void func_00164828(int i, int n)
{
    if (func_00163AC0(i) != NULL) {
        func_00164790(i, n);
        while (func_001647E0(i))
            hhTaskTrans();
    }
}

/* Start fading plate i out over n frames. */
void func_00164890(int i, int n)
{
    FacePlt *p = func_00163AC0(i);

    if (p != NULL) {
        p->timer = 0;
        p->state = 4;
        p->dur = n;
        p->shake = 0;
        if (n <= 0) {
            do {
                func_00163CE0(p->task, p);
            } while (0);
        }
    }
}

int func_001648E0(int i)
{
    FacePlt *p = func_00163AC0(i);

    if (p != NULL)
        return p->state == 4;
    return 0;
}

void func_00164910(int i, int n)
{
    if (func_00163AC0(i) != NULL) {
        func_00164890(i, n);
        while (func_001648E0(i))
            hhTaskTrans();
    }
}

#ifdef NON_MATCHING /* the old plate's dur/shake stores and its state store are emitted in another order */
/* Replace plate i with a new one (cross-fade); returns the new plate's number. */
int func_00164978(int i, FacePltParam *param, int n)
{
    FacePlt *old = func_00163AC0(i);
    int ni;
    FacePlt *new;
    int st;

    if (n <= 0)
        n = 1;
    ni = func_001646E0(param);
    new = func_00163AC0(ni);

    if (old == NULL) {
        if (new == NULL)
            return ni;
    } else if (new == NULL) {
        func_00164910(i, n);
        func_00164758(i);
        return ni;
    }
    if (old == NULL) {
        func_00164828(ni, n);
    } else {
        st = func_00164B70(i, param->cid) ? 3 : 2;
        old->timer = 0;
        old->shake = 0;
        old->dur = n;
        old->state = 4;
        new->timer = 0;
        new->state = st;
        new->dur = n;
        new->shake = 0;
        if (n < 2) {
            func_00163CE0(old->task, old);
            func_00163CE0(new->task, new);
        } else {
            do {
                hhTaskTrans();
            } while (old->state == 4 || new->state == st);
        }
        func_001645C0(old);
    }
    return ni;
}
#else
INCLUDE_ASM("asm/nonmatchings/faceplt", func_00164978);
#endif

void func_00164AE0(int i)
{
    FacePlt *p = func_00163AC0(i);

    if (p != NULL) {
        p->state = 6;
        p->timer = 0;
        p->animeindex = 0;
    }
}

void func_00164B18(int i)
{
    FacePlt *p = func_00163AC0(i);

    if (p != NULL) {
        p->state = 5;
        p->timer = 0;
        p->animeindex = 0;
    }
}

int func_00164B50(int i)
{
    return func_00163AC0(i) != NULL;
}

int func_00164B70(int i, int cid)
{
    FacePlt *p = func_00163AC0(i);
    int r = 0;

    if (p != NULL)
        r = p->cid == cid;
    return r;
}

int func_00164BB0(int i, int cid, int kao)
{
    FacePlt *p = func_00163AC0(i);
    int r = 0;

    if (p != NULL && p->cid == cid)
        r = p->kao == kao;
    return r;
}

void func_00164C08(void) {
}

void func_00164C10(void) {
}

/* Game flags: ids below 256 are byte counters, higher ids are bits. */
void func_00164C18(int id, int v)
{
    if (id < 256) {
        D_00333A78[id] = v;
        return;
    }
    if (v)
        D_00333A78[id >> 3] |= 1 << (id & 7);
    else
        D_00333A78[id >> 3] &= ~(1 << (id & 7));
}

int func_00164CA0(int id)
{
    if (id < 256)
        return D_00333A78[id];
    {
        int m = 1 << (id & 7);
        return (D_00333A78[id >> 3] & m) != 0;
    }
}

void func_00164CE8(int id)
{
    func_00164C18(id, func_00164CA0(id) + 1);
    do {
    } while (0);
}

void func_00164D18(int id)
{
    int n = func_00164CA0(id) - 1;

    func_00164C18(id, n >= 0 ? n : 0);
    do {
    } while (0);
}
