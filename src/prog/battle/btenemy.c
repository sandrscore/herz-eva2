#include "common.h"
#include "desktop_place.h"
#include "battle.h"

void func_battle_01F4E110(BtWork *work)
{
    int n;

    n = func_battle_01F449A0();
    if (n == 0xF) {
        func_battle_01F10A70(work);
        return;
    }
    work->x6 = 1;
    work->x40 = n;
    func_battle_01F4E170((BtEnemyInfo *) &work->x64, work->xDC);
}

void func_battle_01F4E170(BtEnemyInfo *self, BtCity *city)
{
    int h = city->xE / 9;
    char *t;
    int r;
    if (func_battle_01F44AB0() != 0 || func_battle_01F44BA8() != 0) {
        self->x0 = 0xA0;
        self->x2 = 0;
        return;
    }
    t = (char *) D_battle_01F63F00;
    do {
        self->x0 = func_0010CC00(city->xC);
        r = func_0010CC00(10);
        self->x2 = *(char *) (r + (int) t) * h + func_0010CC00(h);
    } while (func_battle_01F439E8(city, self->x0, self->x2) != 0);
}

BtEnemyInfo2 *func_battle_01F4E250(BtWork *work)
{
    func_battle_01F4E2A0(D_battle_01FE1810, work);
    return D_battle_01FE1810;
}

void func_battle_01F4E288(int a)
{
    func_battle_01F4E480((BtEnemyInfo3 *) a);
}

void func_battle_01F4E2A0(BtEnemyInfo2 *self, BtWork *work)
{
    BtPos p;
    self->x0 = hhObjectCreate();
    hhObjectEulerSet(self->x0, 0x4000, 0, 0);
    self->x4 = (int) func_battle_01F4E530(0x78);
    func_00122A40((HHObject *) self->x4, 0);
    func_battle_01F59368((HHObject *) self->x4, self->x0);
    p.x = func_battle_01F4E370(work);
    p.z = func_battle_01F4E3A0(work);
    p.y = 0.0f;
    btObjPosVec(self->x0, &p);
    self->x8 = func_battle_01F4E600();
    self->xC = 1;
}

float func_battle_01F4E370(BtWork *work)
{
    return func_battle_01F4E3D0((float) work->x64 * 0.1f);
}

float func_battle_01F4E3A0(BtWork *work)
{
    return func_battle_01F4E410((float) work->x66 * 0.1f);
}

float func_battle_01F4E3D0(float f)
{
    return ((float) (int) (f / 7.4666665f) * 7.4666665f) + 3.7333332f;
}

float func_battle_01F4E410(float f)
{
    return ((float) (int) (f / 6.5333326f) * 6.5333326f) + 3.2666662f;
}

float func_battle_01F4E450(int a)
{
    return func_battle_01F4E3A0((BtWork *) a) + 7.466666f;
}

void func_battle_01F4E480(BtEnemyInfo3 *self)
{
    hhObjectDestroy((HHObject *) self->x0);
    hhObjectDestroy((HHObject *) self->x8);
}

void func_battle_01F4E4B0(BtEnemyInfo2 *self, int b)
{
    func_001213D8(self->x0, b);
    func_001213D8(self->x8, b);
}

void func_battle_01F4E4F0(BtEnemyInfo2 *self, int b)
{
    func_00123280(self->x0, b);
    func_00123280(self->x8, b);
}

HHObject *func_battle_01F4E530(int a)
{
    HHObject *n2;

    n2 = hhPrimCreate(a);
    func_001229B8(n2, 2, 2);
    n2->scale[2] = 0.01f;
    n2->scale[1] = 0.01f;
    n2->scale[0] = 0.01f;
    n2->flags = ((n2->flags | 0x440000) & 0xFFDFFFFF) | 0x200000;
    func_0012B7A0(n2);
    func_battle_01F57AA0(n2, 0x355, 0x2EA, 0x400365EB);
    func_0012B4A8(n2);
    func_001433A8("btENEMY_PRIM_RX:%d,RY:%d\n", 0x355, 0x2EA);
    return n2;
}

int func_battle_01F4E5E8(int a)
{
    return func_battle_01F4E530(a);
}

HHObject *func_battle_01F4E600(void)
{
    HHObject *n;

    PLACE(HUD_RIGHT);
    n = func_battle_01F573A0(0x78, (int) "yosou.hpt", 0);
    PLACE(MIDDLE);
    func_001229B8(n, 2, 2);
    n->pos[0] = 514.0f;
    n->pos[1] = 384.0f;
    n->flags |= 0x440000;
    return n;
}

int func_battle_01F4E678(BtWork *work, BtEnemyInfo4 *self)
{
    float val;
    float val2;
    float val3;

    val = (float) self->x0 * 0.1f;
    val3 = (float) self->x2 * 0.1f;
    val2 = val - func_battle_01F4E370(work);
    if (!((unsigned int) (((int) ((atan2f(val3 - func_battle_01F4E3A0(work), val2) * 32768.0f) / PI) & 0xFFFF) - 0x1556) < 0x5554U)) {
        return 0;
    }
    if (val3 < func_battle_01F4E450((int) work)) {
        return 0;
    }
    return 1;
}

typedef union { long l[2]; float f[4]; } Qw;
void func_battle_01F4E750(BtEnemyInfo2 *arg0, BtUnit *arg1)
{
    Qw p;
    float dx, dz;
    p = *(Qw *) ((char *) arg0->x0 + 0x80);
    dx = (arg1->x60.x - p.f[0]) / 8.533333f;
    dz = (arg1->x60.z - p.f[2]) / 7.466666f;
    if (dx * dx + dz * dz <= 1.0f) {
        arg0->xC = 0;
    } else {
        arg0->xC = 1;
    }
    func_battle_01F4E7F8(arg0);
}

void func_battle_01F4E7F8(BtEnemyInfo2 *self)
{
    int x = self->x8->pos[0];
    int t;
    int d;
    switch (self->xC) {
    default:
        func_001051D0("btenemy.c", 0x182, "0");
    case 0:
        t = 0x160;
        break;
    case 1:
        t = 0x202;
        break;
    }
    d = (t - x) >> 2;
    if (d != 0) {
        t = x + d;
    }
    self->x8->pos[0] = t;
    self->x8->flags |= 0x440000;
}
