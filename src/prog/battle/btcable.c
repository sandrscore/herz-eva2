#include "common.h"
#include "battle.h"

void func_battle_01F507E8(void)
{
    D_battle_01FE5690 = 0;
    func_001339E0((float (*)[4]) D_battle_01FE56A0, (float (*)[4]) D_battle_01F63F90);
}

void func_battle_01F50818(void)
{

}

BtCable *func_battle_01F50820(BtUnit *unit)
{
    struct Cb { char flag[4]; BtUnit *x4; int x8; char pad[0x438]; HHObject *x444; void *x448; char pad2[0xD74]; } *c;
    HHObject *o;
    if (D_battle_01FE5690 >= 3) {
        func_001051D0("btcable.c", 0x93, "bt_cable_num<btCABLE_SIZE");
    }
    c = &((struct Cb *) D_battle_01FE2150)[D_battle_01FE5690++];
    c->x4 = unit;
    c->x8 = 0;
    o = hhPrimCreate(0x78);
    func_001229B8(o, 2, 2);
    func_00122A40(o, 0);
    hhObjectEulerSet(o, 0x4000, 0, 0);
    btObjScaleSet(o, 0.0050781246f, 0.0050781246f, 0.0050781246f);
    c->x448 = o->draw_func;
    func_00122820(o, (void (*)(HHObject *, void *)) func_battle_01F50E00);
    o->userparam = c;
    c->x444 = o;
    *(int *) c->flag = 0;
    btFlagOn(c->flag, 0);
    btFlagOff(c->flag, 1);
    btFlagOff(c->flag, 2);
    func_battle_01F50968(c);
    return (BtCable *) c;
}

void func_battle_01F50968(BtCable *cable)
{
    cable->x11A0 = 0;
    cable->x11A8 = 0;
}

void func_battle_01F50978(BtCable *cable)
{
    hhObjectDestroy((HHObject *) cable->x444);
}

void func_battle_01F50990(BtCable *cable, int b)
{
    char n;

    if (b != 0) {
        cable->x0 |= 2;
    } else {
        cable->x0 &= ~0x2;
    }
    func_battle_01F509C0(cable);
}

void func_battle_01F509C0(BtCable *cable)
{
    int n;
    char n2;

    n2 = cable->x0;
    n = (n2 & 1) && (n2 & 2);
    func_001213D8((HHObject *) cable->x444, n);
}

void func_battle_01F509F0(BtCable *cable, int b)
{
    char n;

    if (b != 0) {
        cable->x0 |= 1;
    } else {
        cable->x0 &= ~0x1;
    }
    func_battle_01F509C0(cable);
}

void func_battle_01F50A20(BtCable *cable, BtUnit *unit)
{
    HHObject *o;
    cable->x8 = unit;
    if (unit != NULL) {
        cable->x10 = 1;
        *(BtPos *) &cable->x20 = *(BtPos *) D_battle_01F63FD0;
        o = (HHObject *) cable->x444;
        *(float *) &cable->x370 = 0.0f;
        o->flags |= 0x440000;
        *(BtPos *) o->pos = unit->x60;
        func_battle_01F509C0(cable);
    }
    func_0012B458((HHObject *) cable->x444);
    cable->x454 = 0;
    func_battle_01F50968(cable);
}

struct CableGeo { char pad[0x20]; BtPos pos[53]; float len[53]; };
static inline void unitVec(BtPos *p, BtUnit *a, BtUnit *b)
{
    p->x = a->x60.x - b->x60.x;
    p->z = a->x60.z - b->x60.z;
}
void func_battle_01F50AD0(BtCable *arg0)
{
    BtPos p;
    BtPos *q;
    float d, dx, dz, l;
    int i, n;
    unsigned int c;
    BtUnit *a = (BtUnit *) arg0->x4;
    BtUnit *b = arg0->x8;
    if (b == NULL) {
        return;
    }
    unitVec(&p, a, b);
    for (i = 2; i < 6 && i <= arg0->x10; i++) {
        q = &arg0->x20[arg0->x10 - i];
        dx = p.x - q->x;
        dz = p.z - q->z;
        l = sqrtf(dx * dx + dz * dz);
        if (l < 0.2f) {

            arg0->x10 = arg0->x10 - i + 1;
            break;
        }
    }
    q = &arg0->x20[arg0->x10 - 1];
    dx = p.x - q->x;
    dz = p.z - q->z;
    l = sqrtf(dx * dx + dz * dz);
    d = l;
    arg0->xC = ((struct CableGeo *) arg0)->len[arg0->x10 - 1] + d;
    if (d >= 0.2f && arg0->x10 < 0x34) {
        arg0->x20[arg0->x10] = p;
        ((struct CableGeo *) arg0)->len[arg0->x10] = arg0->xC;
        arg0->x10++;
        n = arg0->x10;
    } else {
        arg0->x20[arg0->x10] = p;
        n = arg0->x10 + 1;
    }
    arg0->x454 = func_battle_01F51090((BtCableInfo2 *) arg0->x20, n, (BtCableInfo3 *) &arg0->x458);
    if (arg0->x454 >= 0xD4) {
        func_001051D0("btcable.c", 0x151, "cable->curve_num<btCABLE_CURVE_SIZE");
    }
    func_battle_01F51370((BtCableInfo3 *) &arg0->x458, arg0->x454, (void *) &arg0->xAF8, 2);
    if (btFlagGet((char *) arg0, 2)) {
        arg0->x44C = 0;
        c = arg0->x450;
    } else if (arg0->xC < 5.1999996f) {
        arg0->x44C = 0;
        c = 0x800080FF;
    } else if (arg0->xC < 8.319998f) {
        arg0->x44C = 1;
        c = 0x800080FF;
    } else if (arg0->xC < 9.879999f) {
        arg0->x44C = 2;
        c = 0x800040FF;
    } else {
        arg0->x44C = 3;
        c = 0x802040FF;
    }
    func_0012B458((HHObject *) arg0->x444);
    func_0012B7A0((HHObject *) arg0->x444);
    func_0012C7E8((HHObject *) arg0->x444, (void *) &arg0->xAF8, c, arg0->x454 * 2);
    func_0012B4A8((HHObject *) arg0->x444);
}

void func_battle_01F50E00(HHObject *obj, int b)
{
    BtCable *c = (BtCable *) obj->userparam;
    struct Cc { char pad[0x444]; HHObject *o; void (*f)(HHObject *, int); int st; int x450; int n; } *s = (struct Cc *) c;
    int col = 0, on;
    switch (s->st) {
    case 1:
        on = 1;
        col = (D_001D3A38 & 0xF) >= 8 ? 0x800080FF : 0x80808080;
        break;
    case 2:
        on = 1;
        col = (D_001D3A38 & 7) >= 4 ? 0x800040FF : 0x80FF4000;
        break;
    case 3:
        on = 1;
        col = (D_001D3A38 & 3) >= 2 ? 0x802040FF : 0x80FF4020;
        break;
    default:
        on = 0;
        break;
    }
    if (on && s->n != 0) {
        func_0012B458(s->o);
        func_0012B7A0(s->o);
        func_0012C7E8(s->o, (char *) s + 0xAF8, col, s->n * 2);
        func_0012B4A8(s->o);
    }
    s->f(obj, b);
}

struct CbL { char pad[0x370]; float len[4]; };
static inline float lenF(float x, float z)
{
    return sqrtf(x * x + z * z);
}
int func_battle_01F50F58(BtCable *arg0, float f1, float f2)
{
    BtPos v;
    float d;
    if (arg0->x8 == NULL) {
        return 0;
    }
    v.x = f1 - arg0->x8->x60.x;
    v.z = f2 - arg0->x8->x60.z;
    d = lenF(v.x - arg0->x20[arg0->x10 - 1].x, v.z - arg0->x20[arg0->x10 - 1].z);
    return ((struct CbL *) arg0)->len[arg0->x10 - 1] + d > 10.399999f;
}

float func_battle_01F51028(int a)
{
    return func_battle_01F51060((void *) a) / 10.399999f;
}

float func_battle_01F51060(BtPos *pos)
{
    float n;

    n = 10.399999f - pos->w;
    if (n < 0.0f) {
        n = 0.0f;
    }
    return n;
}

struct Cp { short x, z; float a; };
static inline void setW(float *v, float w)
{
    v[3] = w;
}
int func_battle_01F51090(BtPos *arg0, int arg1, struct Cp *arg2)
{
    struct { float a[4]; float b[4]; float c[8]; void *d; } v;
    float f;
    int i;
    if (!(arg1 >= 2)) {
        func_001051D0("btcable.c", 0x208, "pos_num>=2");
    }
    if (arg1 == 2) {
        f = atan2f(arg0[1].z - arg0[0].z, arg0[1].x - arg0[0].x);
        for (i = 0; i < 2; i++) {
            arg2->x = arg0->x * 196.9231f;
            arg2->z = arg0->z * 196.9231f;
            arg2->a = f;
            arg0++;
            arg2++;
        }
        return 2;
    }
    v.d = &arg2[arg1 * 4 - 12];
    v.a[3] = v.b[3] = 0.0f;
    func_battle_01F511A8((int) &arg0[arg1 - 3], (int) &v, 8);
    return (arg1 - 1) * 4;
}

void func_battle_01F511A8(int a, int b, int c)
{
    BtPos *p = (BtPos *) a;
    struct Sp { float x[4], y[4], cx[4], cy[4]; struct So { short x, y; float ang; } *out; } *s = (struct Sp *) b;
    int i;
    float t;
    s->x[0] = p[0].x;
    s->y[0] = p[0].z;
    s->x[1] = p[1].x;
    s->y[1] = p[1].z;
    s->x[2] = p[2].x;
    s->y[2] = p[2].z;
    sceVu0ApplyMatrix(s->cx, (float (*)[4]) D_battle_01FE56A0, s->x);
    sceVu0ApplyMatrix(s->cy, (float (*)[4]) D_battle_01FE56A0, s->y);
    s->out->x = s->x[0] * 196.9231f;
    s->out->y = s->y[0] * 196.9231f;
    s->out->ang = atan2f(s->cy[1], s->cx[1]);
    s->out++;
    for (i = 1; i < c; i++) {
        t = i * 0.25f;
        s->out->x = (s->cx[0] + s->cx[1] * t + s->cx[2] * t * t) * 196.9231f;
        s->out->y = (s->cy[0] + s->cy[1] * t + s->cy[2] * t * t) * 196.9231f;
        s->out->ang = atan2f(s->cy[1] + 2.0f * s->cy[2] * t, s->cx[1] + 2.0f * s->cx[2] * t);
        s->out++;
    }
}

struct Cn { short x, y; float a; };
struct Pt { short x, y; };
void func_battle_01F51370(struct Cn *arg0, int arg1, struct Pt *arg2, int arg3)
{
    int i = 0;
    float a;
    if (arg1 >= 8) {
        i = arg1 - 8;
        arg0 += i;
        arg2 += i * 2;
    }
    for (; i < arg1; i++) {
        a = arg0->a + 1.5707963f;
        arg2->x = arg0->x + arg3 * cosf(a);
        arg2->y = arg0->y + arg3 * sinf(a);
        arg2++;
        a = arg0->a - 1.5707963f;
        arg2->x = arg0->x + arg3 * cosf(a);
        arg2->y = arg0->y + arg3 * sinf(a);
        arg2++;
        arg0++;
    }
}

static inline float btSlope(float x1, float x0, float y1, float y0)
{
    return atan2f(y1 - y0, x1 - x0);
}
void func_battle_01F514D0(BtCableInfo4 *arg0)
{
    struct C3 { short x, y; float a; } *p = (struct C3 *) ((char *) arg0 + 0x458);
    struct Cq { short a, b, c, d; } *q = (struct Cq *) ((char *) arg0 + 0xAF8);
    int i;
    float a;
    if (D_0021580A & 0x10) {
        func_001433A8("----------cable(%p)\n", arg0);
        for (i = 0; i < arg0->x454; i++) {
            a = btSlope(p[1].x, p[0].x, p[1].y, p[0].y);
            func_001433A8("%d:(%d,%d) %g(%g),(%d,%d),(%d,%d)\n", i, p->x, p->y, (double) p->a, (double) a, q->a, q->b, q->c, q->d);
            p++;
            q++;
        }
    }
}

struct Cab1 { short x, z, a, b; };
struct Cab { char pad[0x440]; int x440; HHObject *o; struct Cab1 v[1]; };
typedef union { long l[2]; float f[4]; } Qwz;
static inline void addXZ(Qwz *p, float x, float z)
{
    p->f[0] += x;
    p->f[2] += z;
}
int func_battle_01F51618(int *arg0, int arg1, void *arg2)
{
    int n = arg0[0x115];
    if (arg1 >= n) {
        return 0;
    }
    {
    int k = (n - arg1) * 8 + 0x448;
    struct Cab1 *p = (struct Cab1 *) ((char *) arg0 + k);
    *(Qwz *) arg2 = *(Qwz *) ((struct Cab *) arg0)->o->pos;
    addXZ((Qwz *) arg2, p[1].x / 196.9231f, p[1].z / 196.9231f);
    }
    return 1;
}

struct Cb { int x0; BtUnit *x4, *x8; int xC; int n; int x14[3]; BtPos q[280]; BtPos p; float best; int idx; };
static inline float distSq(BtPos *a, BtPos *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;
    return x * x + z * z;
}
static inline float distXz(float ax, float az, float bx, float bz)
{
    float x = ax - bx;
    float z = az - bz;
    return x * x + z * z;
}
static inline float dist3(struct Cb *c, int i, BtPos *v)
{
    float x = c->q[i].x - v->x;
    float z = c->q[i].z - v->z;
    return x * x + z * z;
}
int func_battle_01F516B8(BtCable *arg0, BtPos *arg1)
{
    struct Cb *c = (struct Cb *) arg0;
    BtUnit *t = c->x4;
    BtPos v;
    int i;
    int r;
    float x, z, d;
    if (c->x8 == NULL) {
        return 0;
    }
    if (c->n < 2) {
        return 0;
    }
    if (func_battle_01F40318(&c->p, arg1) >= 0.1f) {
        c->p.x = arg1->x;
        c->p.z = arg1->z;
        v.x = arg1->x - c->x8->x60.x;
        v.z = arg1->z - c->x8->x60.z;
        c->best = 6.8056469327705772e+38f;
        for (i = 1; i < c->n; i++) {
            x = c->q[i].x - v.x;
            z = c->q[i].z - v.z;
            d = x * x + z * z;
            if (d < c->best) {
                c->best = d;
                c->idx = i;
            }
        }
    }
    if (c->idx >= c->n) {
        return 0;
    }
    x = t->x60.x - c->p.x;
    z = t->x60.z - c->p.z;
    d = x * x + z * z;
    if (d > c->best + 0.1f) {
        return 1;
    }
    return 0;
}

BtPos *func_battle_01F51850(BtCable *cable, BtPos *pos, int c)
{
    BtUnit *u = cable->x8;
    int i = cable->x10 - c - 1;
    if (i < 0) {
        i = 0;
    }
    *pos = cable->x20[i];
    pos->x += u->x60.x;
    pos->z += u->x60.z;
    return pos;
}

void func_battle_01F518C0(BtCable *cable, int b)
{
    cable->x450 = b;
    cable->x0 = (unsigned char) cable->x0 | 4;
    func_battle_01F50AD0(cable);
}

void func_battle_01F518E8(BtCable *cable)
{
    cable->x0 = (unsigned char) cable->x0 & 0xFB;
    func_battle_01F50AD0(cable);
}
