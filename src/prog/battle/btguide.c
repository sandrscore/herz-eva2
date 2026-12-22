#include "common.h"
#include "battle.h"

BtUobj *func_battle_01F53A20(void)
{
    func_battle_01F53A68(D_battle_01FE5AB0);
    return D_battle_01FE5AB0;
}

void func_battle_01F53A50(int a)
{
    func_battle_01F53BE8((BtGuideInfo2 *) a);
}

void func_battle_01F53A68(BtUobj *uobj)
{
    HHObject *obj;
    HHObject *obj2;

    uobj->x0 = 0;
    uobj->x4 = NULL;
    obj = hhObjectCreate();
    uobj->xC = obj;
    hhObjectEulerSet(obj, 0x4000, 0, 0);
    func_00122880(uobj->xC, (void (*)(HHObject *, void *)) func_battle_01F53AD8);
    uobj->xC->userparam = uobj;
    obj2 = func_battle_01F53C60();
    uobj->x10 = obj2;
    func_001214E0(obj2, uobj->xC);
}

static inline float btCos2(int a)
{
    return cosf((((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f);
}
static inline void objX(HHObject *o, float x)
{
    o->pos[0] = x;
    o->flags |= 0x440000;
}
void func_battle_01F53AD8(int arg0, BtGuideInfo *arg1)
{
    float f, g;
    if (arg1->x0 != NULL) {
        btObjPosVec((HHObject *) arg1->xC, (void *) arg1->x0);
        if (arg1->x4 != NULL) {
            hhObjectEulerSet((HHObject *) arg1->xC, 0x4000, -func_battle_01F40440(arg1->x0, arg1->x4), 0);
        }
    }
    {
        HHObject *o = arg1->x10;
        f = btCos2((D_001D3A38 & 0x1F) << 9) * 0.15f;
        g = f + 1.0f;
        f = arg1->x8 * g;
        objX(o, f);
    }
}

void func_battle_01F53BE8(BtGuideInfo2 *self)
{
    hhObjectDestroy((HHObject *) self->x10);
    hhObjectDestroy((HHObject *) self->xC);
}

void func_battle_01F53C18(BtUobj *uobj, BtPos *pos)
{
    uobj->x0 = (int) pos;
}

void func_battle_01F53C20(BtUobj *uobj, BtPos *pos)
{
    uobj->x4 = (int) pos;
}

void func_battle_01F53C28(BtUobj *uobj, float f)
{
    *(float *) &uobj->x8 = f;
}

void func_battle_01F53C30(BtUobj *uobj, int b)
{
    func_001213D8((HHObject *) uobj->x10, b);
}

void func_battle_01F53C48(BtUobj *uobj, int b)
{
    func_00123280((HHObject *) uobj->x10, b);
}

HHObject *func_battle_01F53C60(void)
{
    short r[4];
    HHObject *o = (HHObject *) func_0012FB68(0x6A);
    func_001229B8(o, 2, 2);
    func_0012FBE8(o, (int) "guide.hpt", 0);
    func_00134048(*(void **) o->work, r);
    func_0012FA80(o, r[2] / 2, r[3] / 2);
    hhObjectRotVecSet(o, (float *) D_battle_01F640E0);
    func_00122A40(o, 0);
    btObjScaleSet(o, 0.00625f, 0.00625f, 0.00625f);
    return o;
}

static inline float btCos(int a)
{
    return cosf((((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f);
}
static inline float btSin(int a)
{
    return func_001B51E8((((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f);
}
static inline int btDeg(int a)
{
    a *= 360;
    return a / 65536;
}
void func_battle_01F53D50(void)
{
    int ang = 0;
    float r = 0.99999997f;
    BtUobj *g;
    int key;

    func_battle_01F428C8();
    g = func_battle_01F53A20();
    func_battle_01F53C18(g, D_battle_01F640F0);
    func_battle_01F53C20(g, D_battle_01F64100);
    func_battle_01F53C28(g, r);
    func_battle_01F53C30(g, 1);
    while (1) {
        hhTaskTrans();
        func_001137C8(2, 2, "Right,Left:Rotate");
        func_001137C8(2, 3, "up,down:radius");
        func_001137C8(2, 4, "dir =%d", btDeg(ang));
        func_001137C8(2, 5, "radius=%g", r);
        func_001137C8(2, 6, "source(%g,%g,%g)", D_battle_01F640F0->x, D_battle_01F640F0->y, D_battle_01F640F0->z);
        func_001137C8(2, 7, "target(%g,%g,%g)", D_battle_01F64100->x, D_battle_01F64100->y, D_battle_01F64100->z);
        if (func_battle_01F3E848()) {
            break;
        }
        key = func_battle_01F3E7A0(0xF000);
        if (key & 0x2000) {
            ang += 910;
        }
        if (key & 0x8000) {
            ang -= 910;
        }
        if (key & 0x1000) {
            r += 0.019999998f;
        }
        if (key & 0x4000) {
            r -= 0.019999998f;
        }
        ang &= 0xFFFF;
        D_battle_01F64100->x = D_battle_01F640F0->x + btCos(ang) * 0.99999997f;
        D_battle_01F64100->z = D_battle_01F640F0->z + btSin(ang) * 0.99999997f;
        func_battle_01F53C28(g, r);
    }
    func_battle_01F53A50((int) g);
}
