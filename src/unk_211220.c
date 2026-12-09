/* The battle eye-catch (three eyes opening over a picture, with a ring) and the
 * daily-routine step after it. */
#include "common.h"

INCLUDE_RODATA("asm/nonmatchings/unk_211220", D_002112D8);
INCLUDE_RODATA("asm/nonmatchings/unk_211220", D_002112E8);
INCLUDE_RODATA("asm/nonmatchings/unk_211220", D_002112F8);
INCLUDE_RODATA("asm/nonmatchings/unk_211220", D_00211308);

typedef struct HHTask HHTask;
typedef struct GmDate {
    int year, month, day, hour, min, wday;
} GmDate;

typedef struct EyeCatch {
    void *arc;                      /* +0x00 btl/eyecat.har */
    HHObject *back;                 /* +0x04 picture, master of the others */
    HHObject *eye[3];               /* +0x08 */
    HHObject *ring;                 /* +0x14 */
    HHTask *task[4];                /* +0x18 three eyes and the ring */
    int done;                       /* +0x28 tasks finished */
} EyeCatch;
extern EyeCatch D_0031F678;

typedef struct EcPt {
    short x, y;
} EcPt;

extern const char *D_001F1440[4];                               /* eye4..eye7 pictures */
extern short D_001F1450[4];
extern HHTask *D_001D838C;                                      /* current task */

extern void *hhFileArchiveLoad(const char *name);
extern void func_00114F88(void *har);                           /* archive free */
extern int func_0010CC00(int n);                                /* random below n */
extern void hhObjectGroupMasterSet(HHObject *self, HHObject *master);
extern void hhObjectDestroy(HHObject *self);
extern void func_001213D8(HHObject *obj, int show);
extern void func_001214E0(HHObject *self, HHObject *parent);    /* parent set */
extern void func_001229B8(void *obj, int a, int b);
extern HHObject *func_0012FB68(int prio);                       /* sprite create */
extern void func_0012FBE8(HHObject *self, const char *name, int b); /* sprite texture part set */
extern int func_0012FE70(HHObject *self);                       /* width */
extern int func_0012FEB8(HHObject *self);                       /* height */
extern void func_0012FF00(HHObject *self, int u);
extern void func_0012FF20(HHObject *self, int v);
extern HHObject *hhPrimCreate(int prio);
extern void func_0012B458(HHObject *prim);                      /* primitive reset */
extern void func_0012B7A0(HHObject *prim);                      /* primitive begin */
extern void func_0012B4A8(HHObject *prim);                      /* primitive end */
extern void hhPrimAddFRect(HHObject *prim, short *rect, unsigned int col);
extern void hhPrimAddTRect(HHObject *prim, int cell, short *rect, int col);
extern void func_0012C318(HHObject *prim, EcPt *p, int col, int n);         /* fan */
extern void func_0012C528(HHObject *prim, EcPt *p, int *col, int n);        /* strip */
extern void func_00133E08(void *mat, int mode);
extern void func_00133F68(void *mat, int n);
extern void func_00134038(void *mat, unsigned int col);
extern void func_00134048(void *mat, short *r);
extern void func_001340A8(void *mat, const char *name, int b);
extern void hhTaskTrans(void);
extern void hhTaskSleep(int n);
extern void hhTaskKill(HHTask *t);
extern HHTask *hhTaskMake(void (*func)(void), int prio);
extern void func_00137218(HHTask *t, int v);
extern int func_00137600(HHTask *t);
extern int func_0014FAA0(int from, int to, int t, int n);
extern int func_0014FAF8(int from, int to, int t, int n);
extern int func_0014FB68(int from, int to, int t, int n);
extern float func_001B5010(float x);                            /* cosf */
extern float func_001B51E8(float x);                            /* sinf */
extern int func_00152690(int n, int m);                         /* n dice of m */
extern int func_00159D20(void);
extern void func_0015AAB8(unsigned int t);
extern unsigned int func_0015ABD0(void);                        /* now */
extern void func_0015AE90(GmDate *d);
extern void func_0015AEC0(GmDate *d);
extern int func_0015D530(void);
extern int func_00166C40(int cid);
extern void func_00166D10(int cid);
extern int func_00166DF0(int cid);
extern void func_00166E10(int cid, int v);
extern int func_00166E88(int cid);
extern void func_00167EA0(void);
extern int func_001680F8(int cid);
extern void func_0016D7C8(void);
extern void func_001382D8(void);
extern void func_00182BB0(int id);
extern int func_00182C08(int id);
extern void func_00182C60(int id);
extern void func_00182CD8(int id);
extern int func_00182DB8(int id);
extern void func_00182DE0(int id);
extern void func_00182E00(int id);
extern void func_00182EB8(int id);
extern void func_00183298(int n, int b);

HHObject *func_00181EA8(const char *name, int x, int y);
HHTask *func_00181F88(int i);
void func_00181FD8(void);
HHObject *func_00182330(void);
void func_001823D8(void);
float func_00182500(float from, float to, int t, int n);
HHObject *func_00182558(int prio, const char *name, int cell);
HHObject *func_00182578(int prio, const char *name, int cell, int col);
void func_00182610(HHObject *p, int cell, short *r, int col);
void func_001826B0(HHObject *p, int r, int col);
void func_001827C0(HHObject *p, int r1, int col1, int r2, int col2);
int func_00182958(int day);
int func_00182988(int n);
void func_00182A60(void);
void func_00182A90(int *n);
void func_00182B60(void);

static inline void ec_scale_flags(HHObject *o)
{
    o->flags |= 0x440000;
    o->flags = (o->flags & ~0x200000) |
               ((o->scale[0] != 1.0f || o->scale[1] != 1.0f || o->scale[2] != 1.0f) << 21);
}

static inline void ec_scale_x(HHObject *o, float s)
{
    o->scale[0] = s;
    ec_scale_flags(o);
}

static inline void ec_scale_y(HHObject *o, float s)
{
    o->scale[1] = s;
    ec_scale_flags(o);
}

/* Angle units: 0x10000 per turn. */
#define EC_ANGLE(a) ((float)((((a) + 0x8000) & 0xFFFF) - 0x8000) * 3.1415926f / 32768.0f)

void func_00181D38(EyeCatch *p, unsigned int n)
{
    p->arc = hhFileArchiveLoad("btl/eyecat.har");
    if (n >= 4)
        n = func_0010CC00(4);
    p->back = func_00182558(100, D_001F1440[n], 0);
    p->eye[0] = func_00181EA8("eye1.hpt", 40, 60);
    p->eye[1] = func_00181EA8("eye2.hpt", 40, 160);
    p->eye[2] = func_00181EA8("eye3.hpt", 40, 260);
    p->ring = func_00182330();
    hhObjectGroupMasterSet(p->eye[0], p->back);
    hhObjectGroupMasterSet(p->eye[1], p->back);
    hhObjectGroupMasterSet(p->eye[2], p->back);
    hhObjectGroupMasterSet(p->ring, p->back);
}

void func_00181E28(EyeCatch *p)
{
    int i;

    while (p->done < 4)
        hhTaskTrans();
    for (i = 0; i < 4; i++)
        hhTaskKill(p->task[i]);
    hhObjectDestroy(p->back);
    func_00114F88(p->arc);
}

/* An eye sprite centred on (x, y) plus half its size. */
HHObject *func_00181EA8(const char *name, int x, int y)
{
    HHObject *o = func_0012FB68(0x5A);
    int w, h;

    func_0012FBE8(o, name, 0);
    w = func_0012FE70(o);
    h = func_0012FEB8(o);
    func_0012FF00(o, w / 2);
    func_0012FF20(o, h / 2);
    o->pos[0] = x + w / 2;
    o->pos[1] = y + h / 2;
    o->flags |= 0x440000;
    return o;
}

HHTask *func_00181F88(int i)
{
    HHTask *t = hhTaskMake(func_00181FD8, 10);

    func_00137218(t, i);
    return t;
}

/* Task: a flash behind eye i, then the eye opens. */
void func_00181FD8(void)
{
    int no = func_00137600(D_001D838C);
    HHObject *eye = D_0031F678.eye[no];
    HHObject *prim;
    short r[4];
    int w, h, x, y, i;

    w = func_0012FE70(eye);
    h = func_0012FEB8(eye);
    x = -w / 2;
    y = -h / 2;
    r[0] = x;
    r[1] = y;
    r[2] = w - x;
    r[3] = h - y;
    prim = hhPrimCreate(0x58);
    func_0012B7A0(prim);
    hhPrimAddFRect(prim, r, 0x80FFFFFF);
    func_0012B4A8(prim);
    func_001214E0(prim, eye);
    ec_scale_x(eye, 0.01f);
    ec_scale_y(eye, 0.01f);
    for (i = 0; i < 11; i++) {
        hhTaskTrans();
        ec_scale_x(eye, func_00182500(0.01f, 1.0f, i, 10));
        func_001213D8(prim, 1);
    }
    func_001213D8(prim, 0);
    func_001213D8(eye, 1);
    for (i = 0; i < 11; i++) {
        hhTaskTrans();
        ec_scale_y(eye, func_00182500(0.01f, 1.1f, i, 10));
    }
    for (i = 0; i < 5; i++) {
        hhTaskTrans();
        ec_scale_y(eye, func_00182500(1.1f, 1.0f, i, 4));
    }
    hhObjectDestroy(prim);
    D_0031F678.done++;
    hhTaskSleep(0xFFFF);
}

HHObject *func_00182330(void)
{
    HHObject *p = hhPrimCreate(0x58);

    func_0012B7A0(p);
    func_001826B0(p, 10, 0x80FFFFFF);
    func_001827C0(p, 10, 0x80FFFFFF, 0x154, 0);
    func_0012B4A8(p);
    p->pos[0] = 256.0f;
    p->pos[1] = 224.0f;
    p->flags |= 0x440000;
    func_00133E08(*(void **)p->work, 2);
    return p;
}

/* Task: the ring widens and fades in. */
void func_001823D8(void)
{
    HHObject *p = D_0031F678.ring;
    int i, a, r;
    int first = 1;

    for (i = 0; i < 31; i++) {
        hhTaskTrans();
        a = func_0014FAA0(0, 0x80, i, 30);
        func_00134038(*(void **)p->work, a | a << 8 | a << 16 | a << 24);
        r = func_0014FB68(10, 0x154, i, 30);
        func_0012B458(p);
        func_0012B7A0(p);
        func_001826B0(p, r, 0x80FFFFFF);
        func_001827C0(p, r, 0x80FFFFFF, 0x15E, 0);
        func_0012B4A8(p);
        if (first) {
            func_001213D8(p, 1);
            first = 0;
        }
    }
    D_0031F678.done++;
    hhTaskSleep(0xFFFF);
}

float func_00182500(float from, float to, int t, int n)
{
    return func_0014FAF8(from * 128.0f, to * 128.0f, t, n) * (1.0f / 128.0f);
}

HHObject *func_00182558(int prio, const char *name, int cell)
{
    return func_00182578(prio, name, cell, 0x80808080);
}

HHObject *func_00182578(int prio, const char *name, int cell, int col)
{
    HHObject *p = hhPrimCreate(prio);

    func_001229B8(p, 2, 2);
    func_001340A8(*(void **)p->work, name, 0);
    func_0012B7A0(p);
    func_00182610(p, cell, D_001F1450, col);
    func_0012B4A8(p);
    return p;
}

void func_00182610(HHObject *p, int cell, short *r, int col)
{
    void *mat = *(void **)p->work;
    short sz[4];

    func_00133F68(mat, cell);
    func_00134048(mat, sz);
    r[2] = r[0] + sz[2];
    r[3] = r[1] + sz[3];
    hhPrimAddTRect(p, cell, r, col);
}

/* A filled disc of radius r. */
void func_001826B0(HHObject *p, int r, int col)
{
    EcPt pt[34];
    EcPt *q = &pt[1];
    float fr = r;
    float t;
    int a;

    pt[0].y = 0;
    pt[0].x = 0;
    for (a = 0; a <= 0x10000; a += 0x800) {
        t = EC_ANGLE(a);
        q->x = fr * func_001B5010(t);
        q->y = fr * func_001B51E8(t);
        q++;
    }
    func_0012C318(p, pt, col, q - pt);
}

/* A ring between radii r1 and r2, coloured col1 inside and col2 outside. */
void func_001827C0(HHObject *p, int r1, int col1, int r2, int col2)
{
    EcPt pt[68];
    int c[68];
    EcPt *q = pt;
    int *cq = c;
    float f1 = r1;
    float f2 = r2;
    float t;
    int a;

    for (a = 0; a <= 0x10000; a += 0x800) {
        t = EC_ANGLE(a);
        q[0].x = f1 * func_001B5010(t);
        q[0].y = f1 * func_001B51E8(t);
        cq[0] = col1;
        q[1].x = f2 * func_001B5010(t);
        q[1].y = f2 * func_001B51E8(t);
        cq[1] = col2;
        q += 2;
        cq += 2;
    }
    func_0012C528(p, pt, c, q - pt);
}

int func_00182938(int day)
{
    return func_00182988(func_00182958(day));
}

int func_00182958(int day)
{
    int n = 12 - day;

    if (n < 1)
        n = 1;
    return func_00152690(n, 6);
}

/* Passes n days; returns how many passed since the last stop. */
int func_00182988(int n)
{
    int cnt;

    func_00182B60();
    if (!func_00182DB8(3)) {
        if (func_00159D20() == 3 || func_00166E88(3) < 3)
            goto skip;
        func_00166D10(3);
    }
    func_00182CD8(3);
skip:
    cnt = 0;
    for (; n != 0; n--)
        func_00182A90(&cnt);
    func_00182A60();
    if (func_0015D530() >= 4) {
        func_00182EB8(16);
        func_00182EB8(12);
        func_00182EB8(14);
        if (!func_001680F8(13))
            func_00182EB8(13);
    }
    return cnt;
}

void func_00182A60(void)
{
    GmDate d;

    func_0015AE90(&d);
    d.hour = 8;
    func_0015AEC0(&d);
}

void func_00182A90(int *n)
{
    int i, v;

    func_0015AAB8(func_0015ABD0() + 0x5A0);
    (*n)++;
    for (i = 1; i < 17; i++) {
        if (func_00166C40(i)) {
            v = func_00166DF0(i);
            v -= v > 0;
            func_00166E10(i, v);
            if (v <= 0) {
                if (*n) {
                    func_00183298(*n, 0);
                    func_001382D8();
                    *n = 0;
                }
                func_00182C60(i);
                func_00182DE0(i);
            }
        }
    }
    func_0016D7C8();
    func_00167EA0();
}

void func_00182B60(void)
{
    if (func_00182C08(func_00159D20())) {
        func_00182E00(func_00159D20());
        func_00182BB0(func_00159D20());
    }
}
