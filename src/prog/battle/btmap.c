#include "common.h"
#include "battle.h"

void func_battle_01F4BFF8(void)
{
    BtMapInfo15 *info;
    BtMapInfo15 *info2;
    int i;

    D_battle_01FE1808 = NULL;
    info2 = D_battle_01FDEEF8;
    info = D_battle_01FDEEF8;
    for (i = 0; i < 36; i += 1) {
        func_battle_01F4C4F0(info);
        info2 += 73;
        info = info2;
    }
}

void func_battle_01F4C048(void)
{

}

int func_battle_01F4C050(int a, int b, int c, float f)
{
    BtMapInfo2 *info;

    info = func_battle_01F4C4C8();
    if (info != NULL) {
        func_battle_01F4C0F8(info, a, b, c);
        func_battle_01F4C218((BtMapInfo4 *) info, f);
    }
    return (int) info;
}

void func_battle_01F4C0D0(int a)
{
    func_battle_01F4C1D8((BtMapInfo3 *) a);
    func_battle_01F4C4F0((void *) a);
}

void func_battle_01F4C0F8(BtMapInfo2 *self, int b, int c, int d)
{
    int *a = (int *) self;
    a[1] = 0;
    a[72] = 0;
    a[5] = (int) hhPrimCreate(b);
    func_001229B8((HHObject *) a[5], 2, 2);
    func_00122A40((HHObject *) a[5], 0);
    func_00133E08(*(void **) ((HHObject *) a[5])->work, 2);
    a[6] = (int) func_battle_01F4CBE8(b);
    func_battle_01F59368((HHObject *) a[6], (HHObject *) a[5]);
    func_00122880((HHObject *) a[6], (void (*)(HHObject *, void *)) func_battle_01F4C508);
    ((int *) a[6])[58] = (int) self;
    func_battle_01F4C6E0((void *) self);
    btFlagOn((char *) &a[1], 0);
    btFlagOn((char *) &a[1], 2);
    btFlagOff((char *) &a[1], 1);
    a[3] = c;
    a[4] = d;
    func_battle_01F4C290((void *) self);
}

void func_battle_01F4C1D8(BtMapInfo3 *self)
{
    BtMapInfo *info;

    info = self->x120;
    if (info != NULL) {
        func_battle_01F4CED8(info);
        self->x120 = NULL;
    }
    hhObjectDestroy((HHObject *) self->x14);
}

void func_battle_01F4C218(BtMapInfo4 *self, float f)
{
    float s = f / 100.0f;
    self->x8 = f;
    btObjScaleSet(self->x14, s, s, s);
}

void func_battle_01F4C290(BtMapInfo2 *self)
{
    int n;

    func_0012B458(self->x14);
    func_0012B7A0(self->x14);
    n = self->xC;
    func_battle_01F576D0(self->x14, 0x64, (n >= 0x16C) ? n : 0x16C, self->x10);
    func_0012B4A8(self->x14);
}

int func_battle_01F4C2E8(BtMapInfo5 *self)
{
    return self->x10;
}

void func_battle_01F4C2F0(BtMapInfo2 *self, int b)
{
    self->x10 = b;
    func_battle_01F4C290(self);
}

void func_battle_01F4C308(BtMapInfo6 *self, BtPos *pos2)
{
    HHObject *o = (HHObject *) self->x14;
    *(BtPos *) o->pos = *pos2;
    o->flags |= 0x440000;
}

void func_battle_01F4C340(BtMapInfo8 *self, int b)
{
    hhObjectEulerSet((HHObject *) self->x14, 0, b, 0);
}

void func_battle_01F4C368(BtMapInfo9 *self, int b)
{
    btFlagSet((char *) self + 4, 1, b);
    if (self->x120 != 0) {
        func_battle_01F4CF08((HHObject *) self->x120, b);
    } else {
        func_battle_01F4C3C0((BtMapInfo10 *) self);
    }
}

void func_battle_01F4C3C0(BtMapInfo10 *self)
{
    int n;
    char n2;

    n2 = self->x4;
    n = 0;
    if (n2 & 2) {
        n = (btBit(n2, 4)) != 0;
    }
    func_001213D8((HHObject *) self->x14, n);
}

void func_battle_01F4C3F0(BtMapInfo11 *self, int b)
{
    btFlagSet((char *) self + 4, 2, b);
    if (self->x120 != 0) {
        func_battle_01F4CF20((HHObject *) self->x120, b);
    } else {
        func_battle_01F4C3C0((BtMapInfo10 *) self);
    }
}

void func_battle_01F4C448(BtMapInfo12 *self, HHObject *obj)
{
    func_001214E0((HHObject *) self->x14, obj);
}

void func_battle_01F4C460(BtMapInfo13 *self, int b)
{
    hhObjectDrawPrioSet((HHObject *) self->x14, b);
}

void func_battle_01F4C478(BtMapInfo14 *self, HHObject *obj)
{
    func_00134038(*(void **) self->x14->work, (unsigned int) obj);
    func_00134038(*(void **) self->x18->work, (unsigned int) obj);
}

void *func_battle_01F4C4C8(void)
{
    void *p;

    p = D_battle_01FE1808;
    if (p != NULL) {
        D_battle_01FE1808 = *(void **) p;
    }
    return p;
}

void func_battle_01F4C4F0(BtMapInfo15 *self)
{
    self->x0 = D_battle_01FE1808;
    D_battle_01FE1808 = self;
}

static inline float btCos(int a)
{
    return cosf((((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f);
}
static inline float btSin(int a)
{
    return func_001B51E8((((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f);
}
void func_battle_01F4C508(int arg0, BtMapInfo16 *arg1)
{
    struct Tr { int x0; char flag[8]; int len; int x10, x14; HHObject *o; int t; struct Tp { short x, y; } p[32]; int col[32]; } *s = (struct Tr *) arg1;
    struct Tp *p;
    int i, a;
    float r;
    if (btFlagGet(s->flag, 1) && btFlagGet(s->flag, 2)) {
        p = s->p;
        for (i = 30; i > 0; i--) {
            struct Tp *q = &p[i];
            q[1] = q[0];
        }
        if (s->len < 0x2000) {
            a = s->len / 120;
        } else {
            a = 182;
        }
        s->t += a;
        if (s->t >= s->len) {
            s->t = 0;
        }
        r = (s->len / 2) * cosf(s->t * 6.2831852f / s->len);
        s->p[1].x = btCos(r) * 100.0f;
        s->p[1].y = btSin(r) * 100.0f;
        func_0012B458(s->o);
        func_0012B7A0(s->o);
        hhPrimAddGTrifan(s->o, p, s->col, 0x20);
        func_0012B4A8(s->o);
    }
}

struct Se { int a[8]; BtCell c[32]; HHObject *o[32]; };
void func_battle_01F4C6E0(struct Se *arg0)
{
    int i, n;
    for (i = 0; i < 0x20; i++) {
        n = (0x1F - i) * 0x80 / 30;
        arg0->o[i] = func_battle_01F57E80((HHObject *) 0x80FC1203, (HHObject *) (n | (n << 8) | (n << 16) | (n << 24)));
        arg0->c[i].x0 = 0;
        arg0->c[i].x2 = 0;
    }
    ((int *) arg0)[40] = 0;
}

void func_battle_01F4C798(BtMapInfo17 *self, int b, int c)
{
    int n;
    int n2;

    n2 = 0;
    func_battle_01F4C810(self, b);
    if (c >= 0) {
        do {
            hhTaskTrans();
            n = n2;
            func_battle_01F4C868(self, n, c);
            n2 += 1;
        } while (c >= n2);
    }
    func_battle_01F4CBB8(self);
    hhTaskTrans();
}

void func_battle_01F4C810(BtMapInfo17 *self, int b)
{
    func_001213D8((HHObject *) self->x14, 0);
    func_001213D8((HHObject *) self->x18, 0);
    self->x120 = func_battle_01F4CC40(self, b);
}

struct Pq { short x, y; };
struct Fan { HHObject *o; int x4; struct Pq a[16]; struct Pq b[16]; int c[16]; };
static inline float btRad(int a)
{
    return (((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f;
}
static inline void ptSet(struct Pq *p, int a)
{
    float r = btRad(a);
    p->x = cosf(r) * 100.0f;
    p->y = sinf(r) * 100.0f;
}
void func_battle_01F4C868(BtMapInfo17 *arg0, int arg1, int arg2)
{
    struct Pq p[18];
    int h = arg2 * 5 / 6;
    struct Fan *f = (struct Fan *) arg0->x120;
    int a, b, i, j;
    struct Pq *pa = f->a;
    struct Pq *pb;
    a = func_0014FAA0(-arg0->xC / 2, f->x4, arg1, h);
    for (i = 14; i > 0; i--) {
        pa[i + 1] = pa[i];
    }
    pb = f->b;
    {
        float r = btRad(a);
        f->a[1].x = cosf(r) * 100.0f;
        f->a[1].y = sinf(r) * 100.0f;
    }
    for (j = 14; j > 0; j--) {
        pb[j + 1] = pb[j];
    }
    b = func_0014FAA0(arg0->xC / 2, f->x4, arg1, h);
    {
        float r = btRad(b);
        f->b[1].x = cosf(r) * 100.0f;
        f->b[1].y = sinf(r) * 100.0f;
    }
    func_0012B458(f->o);
    func_0012B7A0(f->o);
    hhPrimAddGTrifan(f->o, (void *) pa, (void *) f->c, 16);
    hhPrimAddGTrifan(f->o, (void *) pb, (void *) f->c, 16);
    p[0].x = 0;
    p[0].y = 0;
    for (arg1 = 0; arg1 < 17; arg1++) {
        ptSet(&p[arg1 + 1], a + arg1 * (b - a) / 16);
    }
    func_0012C318(f->o, (void *) p, arg0->x10, 18);
    func_0012B4A8(f->o);
    func_001213D8(f->o, 1);
}

void func_battle_01F4CBB8(BtMapInfo9 *self)
{
    func_battle_01F4CED8(self->x120);
    self->x120 = NULL;
}

HHObject *func_battle_01F4CBE8(int a)
{
    HHObject *n;

    n = hhPrimCreate(a);
    func_001229B8(n, 2, 2);
    func_00122A40(n, 0);
    func_00133E08(*(void **) n->work, 2);
    return n;
}

struct Sp3 { short x, y; };
struct Fan2 { HHObject *o; int x4; short x8, xA; struct Sp3 a[15]; short x48, x4A; struct Sp3 b[15]; char pad[0x40]; };
BtMapInfo *func_battle_01F4CC40(BtMapInfo17 *arg0, int arg1)
{
    struct Fan2 *f = func_0014A420(0xC8);
    int i;
    f->o = func_battle_01F4CBE8(0x6A);
    func_001214E0(f->o, *(HHObject **) &arg0->x14);
    f->x4 = arg1;
    f->x8 = f->xA = 0;
    f->x48 = f->x4A = 0;
    f->a[0].x = btCos(-arg0->xC / 2) * 100.0f;
    f->a[0].y = btSin(-arg0->xC / 2) * 100.0f;
    f->b[0].x = btCos(arg0->xC / 2) * 100.0f;
    f->b[0].y = btSin(arg0->xC / 2) * 100.0f;
    for (i = 1; i < 15; i++) {
        f->a[i] = f->a[0];
        f->b[i] = f->b[0];
    }
    func_battle_01F4CE50((BtMapInfo *) f, (HHObject *) 0x802020FF);
    return (BtMapInfo *) f;
}

void func_battle_01F4CE50(BtMapInfo *self, HHObject *obj)
{
    int i;
    int a;
    self->x88 = 0;
    for (i = 1; i < 0x10; i++) {
        a = func_0014FAA0(0x80, 0, i, 0xF);
        ((HHObject **) self)[i + 34] = func_battle_01F57E80(obj, (HHObject *) (a | (a << 8) | (a << 16) | (a << 24)));
    }
}

void func_battle_01F4CED8(BtMapInfo *self)
{
    hhObjectDestroy((HHObject *) self->x0);
    func_0014A530(self);
}

void func_battle_01F4CF08(HHObject *obj, int b)
{
    func_001213D8(*(HHObject **) obj, b);
}

void func_battle_01F4CF20(HHObject *obj, int b)
{
    func_00123280(*(HHObject **) obj, b);
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmap", D_battle_01F753B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmap", D_battle_01F753D0);

void func_battle_01F4CF38(int a)
{
    void *ptr;

    if ((unsigned int) a >= 2U) {
        func_001051D0("btmap.c", 0x38, "id>=0 && id<Arraysize(maphar)");
    }
    func_battle_01F4CFA8();
    ptr = &D_battle_01F63EB0[a * 2];
    D_battle_01F63EC0 = hhFileArchiveLoad(*(int *) ((char *) ptr + 0x0));
    D_battle_01FE180C = *(int *) ((char *) ptr + 0x4);
}

void func_battle_01F4CFA8(void)
{
    if (D_battle_01F63EC0 >= 0) {
        func_00114F88(D_battle_01F63EC0);
        D_battle_01F63EC0 = -1;
    }
}

int func_battle_01F4CFE8(void)
{
    return hhObjectGetByID(D_battle_01FE180C);
}

void func_battle_01F4D008(HHObject *obj)
{
    if (obj != NULL) {
        hhObjectDestroy(obj);
    }
}

void func_battle_01F4D030(void)
{

}

void func_battle_01F4D038(void)
{

}

typedef struct { long l[2]; } Qv;
static inline void copyQ(Qv *a, Qv *b)
{
    *a = *b;
}
static inline void mapView(BtMapView *m, int a, int b, Qv *q)
{
    m->x34 = a;
    m->x30 = b;
    *(Qv *) &m->x20 = *q;
}
typedef union { long l[2]; float f[4]; } Qu;
static inline void copyU(Qu *a, Qu *b)
{
    a->l[0] = b->l[0];
    a->l[1] = b->l[1];
}
static inline void copyL(long *a, long *b)
{
    a[0] = b[0];
    a[1] = b[1];
}
void func_battle_01F4D040(BtMapView *arg0, BtDataInfo *arg1)
{
    typedef union { long l[2]; float f[4]; } Qw;
    HHObject *o;
    func_001433A8("btMapSetup(map:%p,mdef:%p)\n", arg0, arg1);
    arg0->x3C = (void *) arg1;
    func_001BD148(&arg0->x1, 0, 3);
    arg0->x40 = arg1->x20 * 3.2f;
    arg0->x44 = arg1->x22 * 2.7999998f;
    o = (void *) func_battle_01F4CFE8();
    arg0->x4 = (void *) o;
    btObjPosVec(o, (void *) &arg1->x10);
    arg0->x8 = (void *) func_00112B20();
    arg0->x38 = (void *) func_00117E70();
    func_0011E130((void *) arg0->x4, 3, (void *) arg0->x38);
    func_battle_01F4D378(arg0, 0.8f);
    func_0011E130((void *) arg0->x4, 0, NULL);
    func_0011E130((void *) arg0->x4, 1, NULL);
    func_0011E130((void *) arg0->x4, 2, NULL);
    arg0->x34 = 0x3C6E;
    arg0->x30 = 0x238C;
    ((Qw *) &arg0->x20)->l[0] = ((Qw *) &D_battle_01F63EA0)->l[0];
    ((Qw *) &arg0->x20)->l[1] = ((Qw *) &D_battle_01F63EA0)->l[1];
    func_battle_01F4D5F0(arg0);
    func_battle_01F4D5C8(arg0);
    func_battle_01F4D4B8(arg0, 1);
    btFlagOn((char *) &arg0->x1, 0);
    btFlagOff((char *) &arg0->x1, 1);
}

void func_battle_01F4D1D0(BtMapView *view)
{
    hhObjectDestroy((HHObject *) view->x38);
    hhObjectDestroy((HHObject *) view->x8);
    func_battle_01F4D008((HHObject *) view->x4);
    view->x4 = NULL;
}

void func_battle_01F4D210(BtMapView *view, int b)
{
    btFlagSet((char *) view + 1, 1, b);
    func_battle_01F4D248(view);
}

void func_battle_01F4D248(BtMapView *view)
{
    int n;
    char n2;

    n2 = view->x1;
    n = (n2 & 1) && (n2 & 2);
    func_001213D8((HHObject *) view->x4, n);
    if (n != 0) {
        func_battle_01F4D720(view);
    }
}

void func_battle_01F4D2B8(BtMapView *view, int b)
{
    btFlagSet((char *) view + 1, 0, b);
    if (b != 0) {
        BtWork *o = view->x3C;
        BtUobj *p = func_battle_01F4CFE8();
        view->x4 = p;
        btObjPosVec((HHObject *) p, (BtPos *) &o->x8[2]);
        func_0011E130((HHModel *) p, 3, view->x38);
        func_battle_01F4D248(view);
    } else {
        func_battle_01F4D008((HHObject *) view->x4);
        view->x4 = NULL;
    }
}

void func_battle_01F4D378(BtMapView *view, float f)
{
    float buf[4];

    buf[0] = f;
    buf[1] = f;
    buf[2] = f;
    buf[3] = 1.0f;
    hhLightColorSet((HHLight *) view->x38, buf);
}

float func_battle_01F4D3B0(BtMapView *view)
{
    BtPos pos;

    pos = view->x38->xE4->x10;
    return *(float *)&pos;
}

void func_battle_01F4D3E8(BtMapView *view, int b)
{
    view->x30 = b;
    func_battle_01F4D5F0(view);
    func_battle_01F4D720(view);
}

void func_battle_01F4D418(BtMapView *view, int b)
{
    view->x34 = b;
    func_battle_01F4D5C8(view);
    func_battle_01F4D4E8(view);
    func_battle_01F4D720(view);
}

void func_battle_01F4D450(BtMapView *view, float f)
{
    view->x10.y = f;
    func_battle_01F4D4E8(view);
}

void func_battle_01F4D468(BtMapView *view, int b)
{
    *(BtPos *) &view->x20 = *(BtPos *) b;
    func_battle_01F4D4E8(view);
    func_battle_01F4D720(view);
}

void func_battle_01F4D4B8(BtMapView *view, int b)
{
    view->x0 = b;
    func_battle_01F4D610(view);
    func_battle_01F4D720(view);
}

static inline float btTan(int a)
{
    float r = (((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f;
    return sinf(r) / cosf(r);
}
static inline void btObjPosVec2(HHObject *o, BtPos *p)
{
    *(BtPos *) o->pos = *p;
    o->flags |= 0x440000;
}
void func_battle_01F4D4E8(BtMapView *arg0)
{
    arg0->x10.x = arg0->x20.x;
    arg0->x10.z = arg0->x20.z + arg0->x10.y / btTan(arg0->x34);
    btObjPosVec((HHObject *) arg0->x8, &arg0->x10);
}

void func_battle_01F4D5C8(BtMapView *view)
{
    hhObjectEulerSet((HHObject *) view->x8, view->x34, 0x8000, 0);
}

void func_battle_01F4D5F0(BtMapView *view)
{
    func_00112CB8((HHCamera *) view->x8, view->x30);
}

static inline float btTan2(int a)
{
    float f = (((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f;
    return func_001B51E8(f) / cosf(f);
}
struct Vpz { float a, b; };
void func_battle_01F4D610(BtMapView *arg0)
{
    int m = arg0->x0;
    struct Vpz *vp;
    if (!(m >= 0 && m < 4)) {
        func_001051D0("btmap.c", 0x1A0, "vmode>=0 && vmode<Arraysize(viewparam)");
    }
    ((float *) arg0)[5] = ((float (*)[2]) D_battle_01F63E80)[m][0] / btTan2(arg0->x30 / 2);
    ((void (*)(BtMapView *)) func_battle_01F4D4E8)(arg0);
    func_battle_01F3FF48((HHObject *) arg0->x4, 2, ((float (*)[2]) D_battle_01F63E80)[arg0->x0][1]);
}

void func_battle_01F4D720(BtMapView *view)
{
    int n;

    n = view->x8;
    func_00139158(func_00139138(), (void *) n);
}

struct Vp { float d; float x4; };
void func_battle_01F4D750(BtMapView *arg0, int arg1, int arg2)
{
    int i, a, b;
    a = *(float *) ((char *) arg0 + 0x14) * 100.0f;
    if ((unsigned int) arg1 >= 4U) {
        func_001051D0("btmap.c", 0x1A0, "vmode>=0 && vmode<Arraysize(viewparam)");
    }
    b = ((struct Vp *) &D_battle_01F63E80)[arg1].d / btTan((int) arg0->x30 / 2) * 100.0f;
    for (i = 1; i <= arg2; i++) {
        hhTaskTrans();
        *(float *) ((char *) arg0 + 0x14) = func_0014FAA0(a, b, i, arg2) / 100.0f;
        ((void (*)(BtMapView *)) func_battle_01F4D4E8)(arg0);
    }
}

__asm__(".align 3");

float func_battle_01F4D8D0(BtMapView *arg0, int arg1)
{
    if (!(arg1 >= 0 && arg1 < 4)) {
        func_001051D0("btmap.c", 0x1A0, "vmode>=0 && vmode<Arraysize(viewparam)");
    }
    return D_battle_01F63E80[arg1 * 2] / btTan(arg0->x30 / 2);
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmap", D_battle_01F75458);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmap", D_battle_01F75460);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmap", D_battle_01F75470);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmap", D_battle_01F75480);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmap", D_battle_01F75490);

__asm__(".align 3");

void func_battle_01F4D9B0(BtMapView *view)
{
    int n;

    n = 0;
loop_1:
    n = func_0015B628((char **) D_battle_01F63EC8, 0x4000, 0x4000, n);
    switch ((unsigned int) n) {
    case 0:
        func_battle_01F4DCB0(view);
        goto loop_1;
    case 1:
        func_battle_01F4DD08(view);
        goto loop_1;
    case 2:
        func_battle_01F4DDF8(view);
        goto loop_1;
    case 3:
        func_battle_01F4DB70(view);
        goto loop_1;
    case 4:
        func_battle_01F4DA78(view);
        goto loop_1;
    }
}

void func_battle_01F4DA78(BtMapView *view)
{
    float f = func_battle_01F4D3B0(view);
    int k;
    while (1) {
        func_001137C8(2, 2, "light:%g", f);
        hhTaskTrans();
        if (func_battle_01F3E770(0x60) != 0) {
            break;
        }
        k = func_battle_01F3E7A0(0x5000);
        if (k != 0) {
            if (k & 0x1000) {
                f -= 0.01f;
                if (f < 0.0f) {
                    f = 0.0f;
                }
            }
            if (k & 0x4000) {
                f += 0.01f;
                if (f > 1.0f) {
                    f = 1.0f;
                }
            }
            func_battle_01F4D378(view, f);
        }
    }
}

void func_battle_01F4DB70(BtMapView *arg0)
{
    BtPos p;
    int dir;
    float len;
    p = arg0->x20;
    while (1) {
        hhTaskTrans();
        if (func_battle_01F3E650() != 0) {
            break;
        }
        if (func_battle_01F3E670(&dir, &len) != 0) {
            len *= 0.025f;
            p.x += btCos(dir) * len;
            p.z += btSin(dir) * len;
            func_battle_01F4D468(arg0, &p);
        }
    }
}

void func_battle_01F4DCB0(BtMapView *view)
{
    int n;

    n = func_0015B628((char **) D_battle_01F63EE0, 0x4000, 0x4000, (int) view->x0);
    if (n >= 0) {
        func_battle_01F4D4B8(view, n);
    }
}

static inline int btDegree(int a)
{
    return a * 360 / 65536;
}
void func_battle_01F4DD08(BtMapView *arg0)
{
    int n = btDegree(arg0->x30);
    int f = func_0014F398(0x4000, 0x4000);
    func_0014F638(f, n);
    func_0014F5E8(f, 1);
    func_0014F610(f, 0xB4);
    func_0014F730(f, (void (*)(int, void *)) func_battle_01F4DDC0, arg0);
    func_0014F758(f);
    func_0014F500(f);
}

void func_battle_01F4DDC0(int a, BtMapView *view)
{
    func_battle_01F4D3E8(view, (int) (a << 0x10) / 360);
}

void func_battle_01F4DDF8(BtMapView *arg0)
{
    int n = btDegree(arg0->x34);
    int f = func_0014F398(0x4000, 0x4000);
    func_0014F638(f, n);
    func_0014F5E8(f, 0x2D);
    func_0014F610(f, 0x5A);
    func_0014F730(f, (void (*)(int, void *)) func_battle_01F4DEB0, arg0);
    func_0014F758(f);
    func_0014F500(f);
}

void func_battle_01F4DEB0(int a, BtMapView *view)
{
    func_battle_01F4D418(view, (int) (a << 0x10) / 360);
}

void func_battle_01F4DEE8(BtMapInfo19 *self)
{
    short r[4];
    int i;
    struct Md { char p[0x24]; short x, z; } *d = (struct Md *) self->x3C;
    HHObject *g = hhObjectCreate(), *o;
    hhObjectEulerSet(g, 0x4000, 0, 0);
    hhObjectGroupMasterSet(g, (HHObject *) self->x4);
    r[0] = -d->x;
    r[1] = -d->z;
    r[2] = r[0] + self->x40 * 10.0f;
    r[3] = r[1] + self->x44 * 10.0f;
    o = hhPrimCreate(0x64);
    func_00122A40(o, 0);
    btObjScaleSet(o, 0.1f, 0.1f, 0.1f);
    func_001214E0(o, g);
    func_0012B7A0(o);
    for (i = 0; i < 10; i++) {
        func_battle_01F4E088(o, r[0] + i, r[1] + i, 0x80FFFFFF);
    }
    func_battle_01F4E088(o, 0, 0, 0x8000FFFF);
    func_0012B4A8(o);
    hhObjectGroupMasterSet(o, (HHObject *) self->x4);
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmap", D_battle_01F754C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmap", D_battle_01F754D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmap", D_battle_01F754D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmap", D_battle_01F754E0);

void func_battle_01F4E088(HHObject *obj, int b, int c, int d2)
{
    func_001433A8("Indicator(x:%d,z:%d)\n");
    hhPrimAddFLine(obj, b, c, b + 0x1E, c, d2);
    hhPrimAddFLine(obj, b, c, b, c + 0x1E, d2);
}
