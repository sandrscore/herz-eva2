#include "common.h"
#include "battle.h"

void func_battle_01F57378(int a, int b)
{
    func_00153C10(a, b);
    func_00152ED8(a);
}

int func_battle_01F573A0(int a, int b, int c)
{
    return func_battle_01F573C0(a, (char *) b, c, 0x80808080);
}

HHObject *func_battle_01F573C0(int a, char *buf, int c, int d)
{
    HHObject *n;

    n = hhPrimCreate(a);
    func_001229B8(n, 2, 2);
    func_001340A8(*(void **) n->work, buf, 0);
    func_0012B7A0(n);
    func_battle_01F57558(n, c, D_battle_01F64428, (unsigned int) d);
    func_0012B4A8(n);
    return n;
}

int func_battle_01F57458(int a, int b, int c)
{
    return func_battle_01F57478(a, (char *) b, c, 0x80808080);
}

HHObject *func_battle_01F57478(int a, char *buf, int c, int d)
{
    short buf2[8];
    HHObject *n;

    n = hhPrimCreate(a);
    func_001229B8(n, 2, 2);
    func_001340A8(*(void **) n->work, buf, 0);
    buf2[0] = 0;
    buf2[1] = 0;
    func_0012B7A0(n);
    func_battle_01F575F8(n, c, buf2, (unsigned int) d);
    func_0012B4A8(n);
    return n;
}

int func_battle_01F57518(HHObject *obj)
{
    return func_001340F0(*(void **) obj->work);
}

int func_battle_01F57538(HHObject *obj)
{
    return func_001340F8(*(void **) obj->work);
}

void func_battle_01F57558(HHObject *obj, int b, short *p, unsigned int d)
{
    void *mat = *(void **) obj->work;
    short sz[4];
    func_00133F68(mat, b);
    func_00134048(mat, sz);
    p[2] = p[0] + sz[2];
    p[3] = p[1] + sz[3];
    hhPrimAddTRect(obj, b, p, d);
}

void func_battle_01F575F8(HHObject *obj, int b, BtPrimInfo2 *self, unsigned int d)
{
    short r[4];
    void *f = *(void **) obj->work;
    func_00133F68(f, b);
    func_00134048(f, r);
    self->x0 -= r[2] / 2;
    self->x2 -= r[3] / 2;
    self->x4 = self->x0 + r[2];
    self->x6 = self->x2 + r[3];
    func_0012D878(obj, b, (short *) self, d);
}

void func_battle_01F576D0(HHObject *obj, int b, int c2, int d)
{
    struct Pt { short x, y; } v[72];
    struct Pt *p;
    int a;
    float f;
    if (c2 > 0xFFFF) {
        func_001051D0("btprim.c", 0xB6, "ang<HHANGLE_360");
    }
    c2 >>= 1;
    if (c2 == 0) {
        c2 = 1;
    }
    p = &v[1];
    a = -c2;
    v[0].x = v[0].y = 0;
    while (1) {
        f = (((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f;
        p->x = (int) (b * cosf(f));
        p->y = (int) (b * func_001B51E8(f));
        p++;
        if (a == c2) {
            break;
        }
        a += 0x38E;
        if (a > c2) {
            a = c2;
        }
    }
    func_0012C318(obj, v, d, p - v);
}

typedef struct { short x, y; } EcPt;
#define EC_ANGLE(a) ((float)((((a) + 0x8000) & 0xFFFF) - 0x8000) * 3.1415926f / 32768.0f)
void func_battle_01F57818(HHObject *arg0, int r1, int col1, int r2, int col2)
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
        q[0].x = f1 * cosf(t);
        q[0].y = f1 * sinf(t);
        cq[0] = col1;
        q[1].x = f2 * cosf(t);
        q[1].y = f2 * sinf(t);
        cq[1] = col2;
        q += 2;
        cq += 2;
    }
    func_0012C528(arg0, (void *) pt, (void *) c, q - pt);
}

void func_battle_01F57990(HHObject *obj, int b, int c)
{
    short v[36][2];
    short (*p)[2] = v;
    int a;
    (*p)[1] = 0;
    (*p)[0] = 0;
    p++;
    for (a = 0; a <= 0x10000; a += 0x800) {
        float r = (((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f;
        (*p)[0] = (short) (int) (b * cosf(r));
        (*p)[1] = (short) (int) (b * func_001B51E8(r));
        p++;
    }
    func_0012C318(obj, (void *) v, c, p - v);
}

void func_battle_01F57AA0(HHObject *obj, int b, int c, int d)
{
    short v[66][2];
    short (*p)[2] = v;
    int a;
    (*p)[1] = 0;
    (*p)[0] = 0;
    p++;
    for (a = 0; a <= 0x10000; a += 0x400) {
        float r = (((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f;
        (*p)[0] = (short) (int) (b * cosf(r));
        (*p)[1] = (short) (int) (c * func_001B51E8(r));
        p++;
    }
    func_0012C318(obj, (void *) v, d, p - v);
}

void func_battle_01F57BC0(void)
{
    int i = 0;
loop:
    i = func_0015B4F8((GmMenuItem *) D_battle_01F64430, 4, 0x4000, 0x4000, i);
    if (i >= 0) {
        D_battle_01F64430[i].x4();
        goto loop;
    }
}

void func_battle_01F57C38(void)
{
    HHObject *obj;

    obj = hhPrimCreate(0xA);
    func_0012B7A0(obj);
    func_battle_01F57AA0(obj, 0x64, 0x32, 0x40404040);
    func_0012B4A8(obj);
    obj->pos[0] = 256.0f;
    obj->pos[1] = 224.0f;
    obj->flags |= 0x440000;
    func_001213D8(obj, 1);
    func_battle_01F3E7E8();
    hhObjectDestroy(obj);
}

void func_battle_01F57CC8(void)
{
    HHObject *obj;

    obj = hhPrimCreate(0xA);
    func_0012B7A0(obj);
    func_battle_01F576D0(obj, 0x64, 0x2000, 0x40404040);
    func_0012B4A8(obj);
    obj->pos[0] = 256.0f;
    obj->pos[1] = 224.0f;
    obj->flags |= 0x440000;
    func_001213D8(obj, 1);
    func_battle_01F3E7E8();
    hhObjectDestroy(obj);
}

void func_battle_01F57D58(void)
{
    HHObject *obj;

    obj = hhPrimCreate(0xA);
    func_0012B7A0(obj);
    func_battle_01F57990(obj, 0x64, 0x40404040);
    func_0012B4A8(obj);
    obj->pos[0] = 256.0f;
    obj->pos[1] = 224.0f;
    obj->flags |= 0x440000;
    func_001213D8(obj, 1);
    func_battle_01F3E7E8();
    hhObjectDestroy(obj);
}

void func_battle_01F57DE8(void)
{
    HHObject *obj;

    obj = hhPrimCreate(0xA);
    func_0012B7A0(obj);
    func_battle_01F57818(obj, 0x64, 0x80808080, 0x32, 0x20202020);
    func_0012B4A8(obj);
    obj->pos[0] = 256.0f;
    obj->pos[1] = 224.0f;
    obj->flags |= 0x440000;
    func_001213D8(obj, 1);
    func_battle_01F3E7E8();
    hhObjectDestroy(obj);
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btprim", D_battle_01F77EF0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btprim", D_battle_01F77F00);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btprim", D_battle_01F77F10);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btprim", D_battle_01F77F20);
