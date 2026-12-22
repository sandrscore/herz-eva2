#include "common.h"
#include "battle.h"

void func_battle_01F3B598(BtUnit *unit, BtUnit *unit2, int c, int d2)
{
    int d[16];
    int n;
    if (func_battle_01F3B6B8((void *) d, unit, unit2, d2) == 0) {
        return;
    }
    switch (d[0]) {
    case 0x1A:
        n = 0x7E;
        break;
    case 0x1B:
        n = 0x7F;
        break;
    case 0x1C:
        n = 0x80;
        break;
    case 0x1D:
        n = 0x81;
        break;
    default:
        goto end;
    }
    if (func_battle_01F381F0(unit, unit2, c) != 0) {
        d[0] = n;
    }
end:
    func_battle_01F28BF8((BtDemotInfo *) d, unit->xAC);
}

void func_battle_01F3B668(BtUnit *unit, BtEnv *env, int c, BtUnit *unit2)
{
    BtDemoskInfo2 local[1];
    if (func_battle_01F3B6B8(local, unit, unit2, c) != 0) {
        func_battle_01F28BF8((BtDemotInfo *) local, env);
    }
}

int func_battle_01F3B6B8(BtDemoskInfo2 *self, BtUnit *unit, BtUnit *unit2, int d)
{
    int n;

    if (func_battle_01F28AA0(d, unit, (BtPos *) unit2) != 0) {
        return 0;
    }
    self->x0 = d;
    if ((unsigned int) (func_battle_01F40440(&unit->x60, &unit2->x60) - 0x4000) <= 0x7FFFU) {
        self->x4 = 1;
    } else {
        self->x4 = 0;
    }
    self->x8 = -1;
    self->xC = unit->x4;
    self->x10 = 0;
    self->x14 = unit2->x4;
    if (self->x0 == 0x4B) {
        self->x14 = 0;
    }
    self->x1C = func_battle_01F408E0(unit->x60.x);
    self->x20 = func_battle_01F40918(unit->x60.z);
    self->x18 = func_battle_01F29128(unit);
    n = func_battle_01F3BF18(unit);
    self->x28 = 0;
    self->x30 = 0;
    self->x24 = n != 0;
    if (func_battle_01F29358(self, unit->xAC) != 0) {
        return 0;
    }
    if (func_battle_01F292A0(self, unit) != 0) {
        return 0;
    }
    return func_battle_01F291F0(self, unit) == 0;
}

void func_battle_01F3B7D8(BtUnit *unit, int b, int c)
{
    BtDemoskInfo2 local;

    if (!btFlagGet(unit->flag, 12) && (func_battle_01F449A0() != 9)) {
        local.xC = unit->x4;
        local.x0 = c;
        local.x4 = (unsigned int) ((unsigned short) unit->x70 - 0x4000) > 0x7FFFU;
        local.x8 = -1;
        local.x10 = 0;
        local.x14 = 0;
        local.x1C = func_battle_01F408E0(unit->x60.x);
        local.x20 = func_battle_01F40918(unit->x60.z);
        local.x18 = func_battle_01F29128(unit);
        local.x24 = func_battle_01F3BF18(unit) != 0;
        local.x28 = 0;
        local.x30 = 0;
        if ((func_battle_01F291F0(&local, unit) == 0) && (func_battle_01F292A0(&local, unit) == 0)) {
            func_battle_01F28BF8((BtDemotInfo *) &local, (BtEnv *) b);
        }
    }
}

void func_battle_01F3B8D0(BtUnit *unit, BtEnv *env, int c)
{
    BtUnitWork *w = unit->xA8;
    struct At { int x0, x4, x8, xC; short x10, x12, x14, x16; } *d;
    int k;
    if (c == 0) {
        return;
    }
    btFlagOn(unit->flag, 43);
    d = (struct At *) func_battle_01F40A50(c);
    if (c != 0x2C) {
        if (d->x16 > 0) {
            if (unit->x2C <= 0) {
                if (btFlagGet(unit->flag, 4)) {
                    func_battle_01F1B840(c, (int) env);
                }
                return;
            }
            unit->x2C--;
        }
    } else {
        if (btFlagGet(unit->flag, 40)) {
            if (btFlagGet(unit->flag, 4)) {
                func_battle_01F1B840(0x2C, (int) env);
            }
            return;
        }
        btFlagOn(unit->flag, 40);
    }
    func_battle_01F372C8(unit, d->x10);
    func_battle_01F30330(w->x38, d->x14);
    if (btFlagGet(unit->flag, 4)) {
        func_battle_01F3BBE8(unit, w->x38, c);
    } else {
        k = func_battle_01F40AF0(c);
        if (func_battle_01F3CAA8(k, unit, (int) w->x38) != 0) {
            func_battle_01F3B598(unit, w->x38, d->x4, k);
        }
        func_battle_01F3BB00(unit, w->x38, d->x4, c);
    }
    if (env->x1 == 0) {
        if (d->x16 > 0) {
            func_battle_01F1C740((int) unit, (int) env);
        } else {
            func_battle_01F1C758(unit, env);
        }
        if (c == 0x11) {
            func_battle_01F1CC28((BtCounterInfo8 *) unit);
        }
        if (unit->x2C == 0 && unit->x40 != 0) {
            func_battle_01F3CF40((BtEvaInfo2 *) unit);
        }
    }
}

int func_battle_01F3BB00(BtUnit *unit2, BtUnit *unit3, int c2, int d)
{
    int n;
    int n3;

    switch (d) {
    case 0xb:
        btFlagOff(unit3->flag, 30);
        n3 = func_battle_01F38648((int) unit2, (int) unit3, c2);
        btFlagOn(unit3->flag, 30);
        break;
    case 0x2c:
        if (!btFlagGet(unit2->flag, 4)) {
            func_001051D0("bteva.c", 0x13A, "btUnitIsPcEva(unit)");
        }
        func_battle_01F3CB58(unit3);
        n = func_battle_01F38660(unit2, unit3, c2, 0);
        n3 = n;
        break;
    default:
        n = func_battle_01F38648((int) unit2, (int) unit3, c2);
        n3 = n;
        break;
    }
    return n3;
}

void func_battle_01F3BBE8(BtUnit *unit, BtUnit *unit2, int c)
{
    BtInfoInfo6 *info;
    int n;

    info = func_battle_01F40A50(c);
    func_battle_01F40F18(unit, unit2, c, 0);
    n = func_battle_01F40AF0(c);
    if ((n != -1) && (func_battle_01F40250((int) unit->x7C, n) != 0)) {
        func_battle_01F3B598(unit, unit2, info->x4, n);
    }
    func_battle_01F3BB00(unit, unit2, info->x4, c);
    func_battle_01F41220(unit, unit2);
}

BtUnit *func_battle_01F3BCA8(BtUnit *unit)
{
    BtUnit *t;
    BtEnv *e = unit->xAC;
    if (btFlagGet(unit->flag, 11)) {
        return NULL;
    }
    t = (BtUnit *) func_battle_01F3A688(e->x118, unit, 0x15);
    if (t != NULL && func_battle_01F3DF90(t) != 0) {
        t = NULL;
    }
    return t;
}

BtUnit *func_battle_01F3BD08(BtUnit *unit, int b)
{
    int n;

    n = func_battle_01F3A688(unit->xAC->x118, unit, 0x16);
    if ((n != 0) && (b != 0)) {
        n = (func_battle_01F3DFA8((BtUnit *) n) != 0) ? 0 : n;
    }
    return (BtUnit *) n;
}

void func_battle_01F3BD68(BtUnit *unit, int b)
{
    BtEnv *env;

    env = unit->xAC;
    func_battle_01F3BDC0(unit, (BtUnit *) b);
    if (env->x210 == unit->xA0) {
        func_battle_01F10540(env);
    }
}

void func_battle_01F3BDC0(BtUnit *unit, BtUnit *unit2)
{
    BtCable *cable;

    cable = unit->x9C;
    func_battle_01F3DF80(unit2, unit);
    func_battle_01F50A20(cable, unit2);
    func_battle_01F3D030(unit);
}

void func_battle_01F3BE18(BtUnit *unit)
{
    BtEnv *env = unit->xAC;
    func_battle_01F3BE98(unit);
    if (!btFlagGet(unit->flag, 11) && (btFlagGet(unit->flag, 4) || func_battle_01F102D8(unit->xAC) == unit)) {
        func_battle_01F104B8(env, unit->xA0);
    }
}

void func_battle_01F3BE98(BtUnit *unit)
{
    BtCable *cable2;
    BtUnit *unit2;

    cable2 = unit->x9C;
    if (cable2 == NULL) {
        func_001051D0("bteva.c", 0x1DB, "cable!=NULL");
    }
    unit2 = cable2->x8;
    if (unit2 == NULL) {
        return;
    }
    func_battle_01F3DF88(unit2);
    func_battle_01F50A20(cable2, NULL);
    func_battle_01F3D030(unit);
}

int func_battle_01F3BF18(BtUnit *unit)
{
    return unit->x9C->x8 != NULL;
}

int func_battle_01F3BF28(BtUnit *unit, BtUnit *unit2)
{
    int r;
    if (btFlagGet(unit->flag, 12)) {
        return 0;
    }
    if (unit2->x4 == 0xF) {
        r = 3;
        btFlagOn(unit2->flag, 35);
    } else if (unit2->x4 == 0x16) {
        r = unit2->x40;
        func_battle_01F3DFA0(unit2);
    } else {
        func_00105160("%s:%d\n", "bteva.c", 0x20E);
        return 0;
    }
    func_battle_01F3C008(unit, r);
    return 1;
}

void func_battle_01F3BFE0(BtUnit *unit)
{
    if (unit->x40 != 0) {
        func_battle_01F3C008(unit, 0);
    }
}

void func_battle_01F3C008(BtUnit *unit, int b)
{
    int k;
    float f;
    BtDataInfo *d;
    if (!btFlagGet(unit->flag, 3)) {
        func_001051D0("bteva.c", 0x230, "btUnitIsEva(eva)");
    }
    if (btFlagGet(unit->flag, 12)) {
        b = 0;
    }
    unit->x40 = b;
    if (b != 0) {
        d = (void *) func_battle_01F415A0(b);
        unit->x2C = ((int *) d)[3];
        func_battle_01F3C130(unit, ((int *) d)[6]);
        func_battle_01F375C0(unit, (BtUnitInfo2 *) &((int *) d)[1]);
        k = ((int *) d)[7];
    } else {
        unit->x2C = -1;
        func_battle_01F3C130(unit, 0);
        func_battle_01F375C0(unit, NULL);
        k = 1;
    }
    f = func_battle_01F0CFE0(k);
    *(float *) &unit->xA8->x2C = f;
    *(float *) &unit->xA8->x30 = f * 0.9f;
    func_battle_01F3D030(unit);
    if (btFlagGet(unit->flag, 4)) {
        func_battle_01F0EBA8(unit->xAC, k, 0x5A);
    }
}

void func_battle_01F3C130(BtUnit *unit, int b)
{
    if (!btFlagGet(unit->flag, 3)) {
        func_001051D0("bteva.c", 0x25C, "btUnitIsEva(eva)");
    }
    unit->x2A = b;
    func_battle_01F4B0B8(unit->x98);
}

int func_battle_01F3C188(BtUnit *unit, int b)
{
    int a, old;
    if (btFlagGet(unit->flag, 8) || btFlagGet(unit->flag, 9) || (func_battle_01F3C240(unit, b) != 0 && func_battle_01F3C348(unit) != 0 && func_battle_01F3C338(unit) != 0)) {
        btFlagOff(unit->flag, 33);
        return 1;
    }
    old = btFlagGet(unit->flag, 33);
    btFlagOn(unit->flag, 33);
    if (!old) {
        func_battle_01F3C770(unit);
    }
    return (btBit(D_001DC368, 0x20)) != 0;
}

static inline void act(BtUnit *unit, int b)
{
    func_battle_01F0E560(unit->xAC);
    func_battle_01F3B7D8(unit, b, 0xC);
    func_battle_01F1C8F0(unit, (void *) b);
    func_battle_01F29AD8(unit);
    if (func_battle_01F44B80() != 0) {
        func_battle_01F1CBA0((BtEnv *) b);
    }
}
static inline void quiet(BtUnit *unit)
{
    func_battle_01F1EFF0(unit);
    func_battle_01F29AD8(unit);
}
static inline int body(BtUnit *unit, int b)
{
if (func_battle_01F3BF18(unit) || btFlagGet(unit->flag, 11)) {
return 1;
}
if (unit->xA0->x10 != 0) {
if (--unit->xA0->x10 == 0) {
if (!btFlagGet(unit->flag, 5) && func_battle_01F44B80() == 0) {
quiet(unit);
return 0;
}
act(unit, b);
return 0;
}
return 1;
}
return 0;

}
int func_battle_01F3C240(BtUnit *unit, int b)
{
return body(unit, b);

}

int func_battle_01F3C338(BtUnit *unit)
{
    return (btFlagGet(unit->flag, 7)) != 0;
}

int func_battle_01F3C348(BtUnit *unit)
{
    return unit->x1C >= 0x1E;
}

int func_battle_01F3C358(BtUnit *unit)
{
    int v;
    v = func_battle_01F37B48(unit) * 100.0f;
    return func_0015D0F0(unit->x4, v);
}

int func_battle_01F3C398(BtUnit *unit, BtEvaInfo *self, int *p)
{
    BtInfoInfo6 *info;

    if (unit->x74 == NULL) {
        return -1;
    }
    if (unit->x2C <= 0) {
        return -1;
    }
    info = func_battle_01F40A50(func_battle_01F41628(unit->x40));
    *p = (int) info->x10;
    return func_battle_01F38468(unit, self, info->x4, 0);
}

int func_battle_01F3C428(BtUnit *unit, BtEvaInfo *self, int *p)
{
    int t = 0;
    int n = 3, r;
    r = func_battle_01F3C578(unit, self, 4, &t);
    r += func_battle_01F3C578(unit, self, 1, &t);
    r += func_battle_01F3C578(unit, self, 7, &t);
    if (func_00164CA0(0xA1F) != 0) {
        r += func_battle_01F3C578(unit, self, 0xA, &t);
        n++;
    }
    r += func_battle_01F3C578(unit, self, 2, &t);
    r += func_battle_01F3C578(unit, self, 5, &t);
    n += 2;
    switch (unit->x40) {
    case 3:
        r += func_battle_01F3C578(unit, self, 9, &t);
        n++;
        break;
    case 0xC:
        r += func_battle_01F3C578(unit, self, 0x2B, &t);
        n++;
        break;
    }
    *p = t / n;
    return r / n;
}

int func_battle_01F3C578(BtUnit *unit, BtEvaInfo *self, int c, int *p)
{
    BtInfoInfo6 *info;

    info = func_battle_01F40A50(c);
    *p += info->x10;
    return func_battle_01F38468(unit, self, info->x4, 1);
}

void func_battle_01F3C5D8(BtUnit *unit)
{
    int n;
    int n2;
    int n3;
    int n4;

    n2 = func_battle_01F372D8(unit);
    switch (n2) {
    case 0:
        break;
    default:
        func_001051D0("bteva.c", 0x36A, "0");
        break;
    case 1:
        func_battle_01F37318(unit);
        break;
    case 2:
        if (btFlagGet(unit->flag, 4)) {
            func_0010FBB0(0x105F);
        }
        func_battle_01F49020((BtUobj *) &unit->x80->x30, 0);
        break;
    }
    if (!btFlagGet(unit->flag, 33)) {
        n4 = unit->x38;
        n = unit->x30;
        if (n4 < n) {
            n3 = n4 + unit->x34;
            unit->x38 = n3;
            if (n < n3) {
                unit->x38 = n;
            }
        }
    }
}

void func_battle_01F3C6C8(BtUnit *unit)
{
    switch (func_battle_01F373A0(unit)) {
    default:
        func_001051D0("bteva.c", 0x38B, "0");
        return;
    case 1:
        func_battle_01F373E0((BtUnitInfo *) unit);
        return;
    case 2:
        func_battle_01F3CE30(unit);
        func_battle_01F49058((BtUobj *) &unit->x80->x30, 0);
    case 0:
        break;
    }
}

void func_battle_01F3C770(BtUnit *unit)
{
    short n;

    n = unit->x22;
    func_battle_01F3C7C0(unit);
    if (n != unit->x22) {
        func_battle_01F0F088(unit->xAC);
    }
}

void func_battle_01F3C7C0(BtUnit *unit)
{
    unit->x1C = func_00152BC8(unit->xC);
    if (unit->x10 != PID_NONE) {
        unit->x1C += func_00152BC8(unit->x10);
        unit->x1C /= 2;
    }
    if (unit->x4 == 2 && func_battle_01F44BA8() != 0 && unit->x1C < 0x1E) {
        unit->x1C = 0x1E;
    }
    unit->x28 = unit->x1C;
    unit->x22 = func_battle_01F40A10(unit->x1C);
    if (btFlagGet(unit->flag, 10)) {
        unit->x22 = 0x64;
        unit->x28 = 0x190;
    } else if (btFlagGet(unit->flag, 9)) {
        unit->x22 = 0x64;
        unit->x28 = 0x64;
    } else if (btFlagGet(unit->flag, 8)) {
        unit->x22 = 0x64;
        unit->x28 = 0x64;
    } else if (btFlagGet(unit->flag, 33)) {
        unit->x22 = 0;
        if (!btFlagGet(unit->flag, 7)) {
            unit->x28 = 0;
        }
    }
}

void func_battle_01F3C8E0(BtUnit *unit)
{
    char n;

    if (!btFlagGet(unit->flag, 3)) {
        return;
    }
    n = unit->flag[1];
    if (!(n & 2)) {
        if ((!(n & 1)) && !btFlagGet(unit->flag, 33) && !btFlagGet(unit->flag, 31) && (func_battle_01F3C990(unit, (int) unit->xAC) != 0)) {
            btFlagOn(unit->flag, 31);
            func_battle_01F29A78(unit);
            if (func_battle_01F44B80() != 0) {
                func_battle_01F1CBA0(unit->xAC);
            }
        }
    }
}

int func_battle_01F3C990(BtUnit *unit, int b)
{
    if (unit->x28 < 0x1E) {
        if (btFlagGet(unit->flag, 4) || (func_battle_01F44B80() != 0)) {
            func_battle_01F0E560((BtEnv *) b);
            func_battle_01F3B7D8(unit, b, 0xD);
            func_battle_01F1C960(unit, b);
        } else {
            func_battle_01F1EFB8(unit);
        }
        btFlagOn(unit->flag, 33);
        return 1;
    }
    return 0;
}

void func_battle_01F3CA38(BtUnit *unit)
{
    BtEnv *env;

    env = unit->xAC;
    btFlagOn(env->flag, 8);
    btFlagOn(unit->flag, 8);
    btFlagOff(unit->flag, 5);
    func_battle_01F3C770(unit);
    unit->x84 = (void (*)(BtUnit *, BtEnv *)) func_battle_01F33068;
    func_battle_01F3BE98(unit);
    func_battle_01F3BFE0(unit);
}

int func_battle_01F3CAA8(int a, BtUnit *unit, BtUnit *unit2)
{
    BtEnv *e = unit->xAC;
    if (a != -1) {
        if (e->x0 == 1) {
            if (!btFlagGet(e->flag, 3)) {
                if (btFlagGet(unit->flag, 4) || func_battle_01F37600(unit2) != 0) {
                    if (func_battle_01F40250((int) unit->x7C, a) != 0) {
                        return 1;
                    }
                }
            }
        } else if (e->x0 == 2) {
            if (func_battle_01F37B80(unit) != 0) {
                if (func_battle_01F40250((int) unit->x7C, a) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

static inline void btObjScaleVec(HHObject *o, BtPos *p)
{
    *(BtPos *) o->scale = *p;
    o->flags |= 0x440000;
    o->flags = (o->flags & ~0x200000) | ((o->scale[0] != 1.0f || o->scale[1] != 1.0f || o->scale[2] != 1.0f) << 21);
}
static inline int btGray(int n)
{
    return n | (n << 8) | (n << 16) | (n << 24);
}
void func_battle_01F3CB58(BtUnit *arg0)
{
    BtEnv *env = arg0->xAC;
    HHObject *o;
    int i, n;
    func_battle_01F0E910(env, 1, 0x3C);
    o = func_battle_01F52620(&arg0->x60);
    btObjScaleVec(o, (BtPos *) &D_battle_01F61900);
    func_battle_01F52740(o);
    func_001213D8(o, 1);
    func_0010FBB0(0x105C);
    for (i = 0; i <= 60; i++) {
        hhTaskTrans();
        n = func_0014FAA0(0x80, 0, i, 60);
        func_battle_01F36D90(arg0, n | (n << 8) | (n << 16) | (n << 24));
    }
    func_battle_01F3CD28(arg0);
    for (i = 0; i <= 60; i++) {
        hhTaskTrans();
        n = func_0014FAA0(0, 0x80, i, 60);
        func_battle_01F36D90(arg0, n | (n << 8) | (n << 16) | (n << 24));
    }
    hhObjectDestroy(o);
    func_battle_01F0E910(env, 0, 0x3C);
}

void func_battle_01F3CD28(BtUnit *unit)
{
    func_battle_01F0D4C0(unit->xAC, &unit->x60, 6.4f);
}

void func_battle_01F3CD58(BtUnit *unit)
{
    int n;

    n = func_battle_01F3CDD8();
    func_battle_01F37390(unit, n);
    btFlagOff(unit->flag, 7);
    func_battle_01F3C188(unit, (int) unit->xAC);
    func_battle_01F3C770(unit);
    func_battle_01F1D638(unit, (int) (n + 0x1E) / 60);
}

int func_battle_01F3CDD8(void)
{
    int n;

    n = func_00165A38(8, 2);
    if (n >= 0x14) {
        if (n >= 0x28) {
            if (n < 0x3C) {
                return 0xB4;
            }
            return (n < 0x50) ? 0x78 : 0x3C;
        }
        return 0xF0;
    }
    return 0x12C;
}

void func_battle_01F3CE30(BtUnit *unit)
{
    btFlagOn(unit->flag, 7);
    func_battle_01F3C188(unit, (int) unit->xAC);
    func_battle_01F3C770(unit);
    func_battle_01F1F338(unit);
}

static inline void btDirLen(BtPos *a, BtPos *b, int *dir, float *len)
{
    func_battle_01F40518(a, b, dir, len);
}
void func_battle_01F3CE78(BtUnit *arg0)
{
    BtEnv *e = arg0->xAC;
    int i;
    BtUnit *u;
    int dir;
    float len;
    for (i = 0; i < e->xBC; i++) {
        u = ((BtUnit **) &e->xC0)[i];
        btDirLen(&arg0->x60, &u->x60, &dir, &len);
        if (len < 0.064f) {
            func_battle_01F35E60((BtUnitWork *) &u->xA8->x4, dir);
        }
    }
}

void func_battle_01F3CF40(BtUnit *unit)
{
    BtEnv *e = unit->xAC;
    if (unit->x2C == 0 && unit->x40 != 0xC) {
        if (btFlagGet(unit->flag, 4)) {
            func_battle_01F0FBD0(e);
            func_battle_01F582F0(0, D_battle_01F62F40, func_battle_01F41710(unit->x40));
            func_0010FBB0(0x1049);
            func_battle_01F3BFE0(unit);
        } else {
            func_battle_01F3BFE0(unit);
        }
    }
    GM_NO_SIBCALL(unit);
}

int func_battle_01F3CFD0(BtEvaInfo3 *self)
{
    int n = func_0015D150(self->x4);
    if (self->x8 != 0) {
        n += func_0015D150(self->x8);
        n /= 2;
    }
    return n;
}

static inline int btDeg(int a)
{
    return a * 65536 / 360;
}
void func_battle_01F3D030(BtUnit *arg0)
{
    struct Us { char pad[0x44]; float x44, x48; int x4C, x50; } *s = (struct Us *) arg0;
    BtRefInfo36 *t;
    s->x48 = s->x44;
    s->x50 = s->x4C;
    if (func_battle_01F3BF18(arg0) == 0) {
        if (btFlagGet(arg0->flag, 11)) {
            s->x48 += 0.0006666666f;
            s->x50 += btDeg(5) / 60;
        } else {
            s->x48 *= 1.5f;
            s->x50 *= 1.5f;
        }
    }
    if (arg0->x40 != 0) {
        t = func_battle_01F415A0(arg0->x40);
        s->x48 *= ((float *) t)[4];
        s->x50 *= ((float *) t)[5];
    }
    func_001433A8("btEvaSpeedReset(%s)\n", func_battle_01F566B0(arg0->x4));
    func_001433A8("speed:%g,n_speed:%g\n", (double) s->x44, (double) s->x48);
    func_001433A8("rotate:$%x,n_rotate:$%x\n", s->x4C, s->x50);
}
