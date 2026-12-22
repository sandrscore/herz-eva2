#include "common.h"
#include "battle.h"

int func_battle_01F3D190(BtEva2Info *self)
{
    return self->x1C < 0x1E;
}

int func_battle_01F3D1A0(BtUnit *unit)
{
    if (func_battle_01F3BF18(unit) != 0) {
        return 0;
    }
    return unit->xA0->x10 == 0;
}

struct Uz { int n; int id[16]; BtUnit *unit[16]; float d[16]; int e[16]; };
struct Us { int id[16]; BtUnit *unit[16]; float d[16]; int e[16]; };
struct Uy { int n; struct Us s; };
struct Ur { char p[0x38]; BtUnit *unit; int x3C; float d; int e; };
static inline void dist(struct Ur *w, BtUnit *a, BtUnit *b)
{
    func_battle_01F40518(&a->x60, &b->x60, &w->e, &w->d);
}
static inline void dist2(BtUnit *a, struct Ur *w, BtUnit *b)
{
    func_battle_01F40518(&a->x60, &b->x60, &w->e, &w->d);
}
void func_battle_01F3D1D8(BtUnit *arg0, int arg1, int arg2)
{
    BtUlist l;
    BtEnv *e = arg0->xAC;
    struct Ur *w = (struct Ur *) arg0->xA8;
    struct Uz *u = (struct Uz *) arg1;
    int i, j, k;
    BtPos *pp = &arg0->x60;
    for (i = 0; i < *(int *) &e->xBC; i++) {
        BtUnit *v = ((BtUnit **) &e->xC0)[i];
        w->unit = v;
        {
            int *pe = &w->e;
            float *pd = &w->d;
            func_battle_01F40518(&arg0->x60, &v->x60, pe, pd);
        }

        *(int *) &l = 0;
        func_battle_01F3D330(arg0, &l, arg2);
        for (j = 0; j < *(int *) &l; j++) {
            k = func_battle_01F46F60((int *) arg1, ((int *) &l)[j + 1]);
            if (k >= 0 && w->d < u->d[k]) {
                u->d[k] = w->d;
                u->unit[k] = w->unit;
                u->e[k] = w->e;
            }
        }
    }
}

__asm__(".align 3");

void func_battle_01F3D330(BtUnit *unit, BtUlist *list, int c2)
{
    BtUnitWork *w;
    int d;

    if (btFlagGet(unit->flag, 9)) {
        func_battle_01F3D678(unit, list, c2);
        return;
    }
    if (btFlagGet(unit->flag, 8)) {
        func_battle_01F3D848((BtEva2Info3 *) unit, list, c2);
        return;
    }
    if (btFlagGet(unit->flag, 27)) {
        func_battle_01F3D778((BtEva2Info2 *) unit, list, c2);
        return;
    }
    if (btFlagGet(unit->flag, 12)) {
        func_battle_01F3D968((BtEva2Info4 *) unit, list, c2);
        return;
    }
    w = unit->xA8;
    d = btAngleDiff(unit->x70, *(int *) &w->x40.y);
    if (c2 & 1) {
        switch (func_battle_01F3FDC8(d, w->x40.x)) {
        default:
            func_001051D0("bteva2.c", 0x73, "0");
            break;
        case 0:
            btUlistAdd(list, 7);
            func_battle_01F3DB28(list, (BtEva2Info5 *) unit);
            break;
        case 1:
            btUlistAdd(list, 7);
            func_battle_01F3DAA8((int) unit, list, 2);
            func_battle_01F3DB68(list, (BtEva2Info6 *) unit);
            func_battle_01F3DBA8(list, (BtEva2Info7 *) unit);
            func_battle_01F3DB28(list, (BtEva2Info5 *) unit);
            func_battle_01F3DAD0(list);
            break;
        case 2:
            btUlistAdd(list, 4);
            break;
        case 3:
            func_battle_01F3DAA8((int) unit, list, 5);
            func_battle_01F3DB68(list, (BtEva2Info6 *) unit);
            func_battle_01F3DBA8(list, (BtEva2Info7 *) unit);
            func_battle_01F3DAD0(list);
            break;
        case 4:
            btUlistAdd(list, 1);
            break;
        case 5:
            btUlistAdd(list, 1);
            func_battle_01F3DAD0(list);
            break;
        case -1:
            break;
        }
    }
    if (c2 & 2) {
        if (unit->x74 != NULL && func_battle_01F3FE98(unit->x74, d, w->x40.x) != 0) {
            btUlistAdd(list, func_battle_01F41628(unit->x40));
            func_battle_01F3DBE8(list, (BtEva2Info8 *) unit);
        }
    }
}

void func_battle_01F3D678(BtUnit *unit, BtUlist *list, int c)
{
    BtUnitWork *w;
    int d;

    w = unit->xA8;
    d = btAngleDiff(unit->x70, *(int *) &w->x40.y);
    if (c & 1) {
        switch (func_battle_01F3FDC8(d, w->x40.x)) {
        case 0:
        case 1:
            btUlistAdd(list, 7);
            break;
        case 2:
            btUlistAdd(list, 4);
            break;
        case -1:
        case 3:
            break;
        case 4:
        case 5:
            btUlistAdd(list, 1);
            break;
        }
    }
}

int func_battle_01F3D778(BtEva2Info2 *self, BtUlist *list, int c2)
{
    BtRefInfo37 *w;
    int d;

    w = self->xA8;
    d = btAngleDiff(self->x70, w->x44);
    if (c2 & 1) {
        switch (func_battle_01F3FDC8(d, w->x40)) {
        default:
            func_001051D0("bteva2.c", 0xE4, "0");
            break;
        case 0:
        case 1:
        case 2:
        case 3:
            btUlistAdd(list, 0xB);
            break;
        case -1:
        case 4:
        case 5:
            break;
        }
    }
}

int func_battle_01F3D848(BtEva2Info3 *self, BtUlist *list, int c2)
{
    BtRefInfo38 *w;
    int d;

    w = self->xA8;
    d = btAngleDiff(self->x70, w->x44);
    if (c2 & 1) {
        switch (func_battle_01F3FDC8(d, w->x40)) {
        default:
            func_001051D0("bteva2.c", 0x10A, "0");
            break;
        case 0:
        case 1:
            btUlistAdd(list, 7);
            break;
        case 2:
            btUlistAdd(list, 4);
            break;
        case 4:
        case 5:
            btUlistAdd(list, 1);
            break;
        case -1:
        case 3:
            break;
        }
    }
}

int func_battle_01F3D968(BtEva2Info4 *self, BtUlist *list, int c2)
{
    BtRefInfo39 *w;
    int d;

    w = self->xA8;
    d = btAngleDiff(self->x70, w->x44);
    if (c2 & 1) {
        switch (func_battle_01F3FDC8(d, w->x40)) {
        default:
            func_001051D0("bteva2.c", 0x13B, "0");
            break;
        case 0:
        case 1:
            btUlistAdd(list, 0x30);
            btUlistAdd(list, 0x2E);
            break;
        case 2:
        case 3:
            btUlistAdd(list, 0x2F);
            break;
        case 4:
        case 5:
            btUlistAdd(list, 0x31);
            break;
        case -1:
            break;
        }
    }
}

void func_battle_01F3DAA8(int a, BtUlist *list, int c)
{
    int n;

    n = list->x0;
    if (n < 0x10) {
        list->x4[n] = c;
        list->x0 = n + 1;
    }
}

void func_battle_01F3DAD0(BtUlist *list)
{
    int n;

    if (func_00164CA0(0xA1F) != 0) {
        n = list->x0;
        if (n < 0x10) {
            list->x4[n] = 0xA;
            list->x0 = n + 1;
        }
    }
}

void func_battle_01F3DB28(BtUlist *list, BtEva2Info5 *self)
{
    int n;

    if (self->x40 == 0xD) {
        n = list->x0;
        if (n < 0x10) {
            list->x4[n] = 0x2D;
            list->x0 = n + 1;
        }
    }
}

void func_battle_01F3DB68(BtUlist *list, BtEva2Info6 *self)
{
    if (self->x40 == 3) {
        if (list->x0 < 0x10) {
            list->x4[list->x0++] = 9;
        }
    }
}

void func_battle_01F3DBA8(BtUlist *list, BtEva2Info7 *self)
{
    int n;

    if (self->x40 == 0xC) {
        n = list->x0;
        if (n < 0x10) {
            list->x4[n] = 0x2B;
            list->x0 = n + 1;
        }
    }
}

void func_battle_01F3DBE8(BtUlist *list, BtEva2Info8 *self)
{
    int n;

    if ((self->x40 == 0xC) && !btFlagGet(&self->x19, 0)) {
        n = list->x0;
        if (n < 0x10) {
            list->x4[n] = 0x2C;
            list->x0 = n + 1;
        }
    }
}

void func_battle_01F3DC38(BtUnit *unit, BtUlist *list)
{
    int n;

    if (btFlagGet(unit->flag, 9)) {
        func_battle_01F3DDC0((int) unit, list);
        return;
    }
    if (btFlagGet(unit->flag, 8)) {
        func_battle_01F3DE68((int) unit, list);
        return;
    }
    if (btFlagGet(unit->flag, 27)) {
        func_battle_01F3DE38((int) unit, list);
        return;
    }
    if (btFlagGet(unit->flag, 12)) {
        func_battle_01F3DEE0((int) unit, list);
        return;
    }
    btUlistAdd(list, 4);
    btUlistAdd(list, 7);
    btUlistAdd(list, 1);
    func_battle_01F3DAA8((int) unit, list, 2);
    func_battle_01F3DAA8((int) unit, list, 5);
    func_battle_01F3DAD0(list);
    func_battle_01F3DBA8(list, (BtEva2Info7 *) unit);
    n = func_battle_01F41628(unit->x40);
    if (n != 0) {
        btUlistAdd(list, n);
        func_battle_01F3DBE8(list, (BtEva2Info8 *) unit);
    }
}

void func_battle_01F3DDC0(int a, BtUlist *list)
{
    btUlistAdd(list, 4);
    btUlistAdd(list, 7);
    btUlistAdd(list, 1);
}

void func_battle_01F3DE38(int a, BtUlist *list)
{
    int n;

    n = list->x0;
    if (n < 0x10) {
        list->x4[n] = 0xB;
        list->x0 = n + 1;
    }
}

void func_battle_01F3DE68(int a, BtUlist *list)
{
    btUlistAdd(list, 4);
    btUlistAdd(list, 7);
    btUlistAdd(list, 1);
}

void func_battle_01F3DEE0(int a, BtUlist *list)
{
    btUlistAdd(list, 0x31);
    btUlistAdd(list, 0x2E);
    btUlistAdd(list, 0x2F);
    btUlistAdd(list, 0x30);
}

void func_battle_01F3DF80(BtUnit *unit, BtUnit *unit2)
{
    unit->x8C = unit2;
}

void func_battle_01F3DF88(BtUnit *unit)
{
    unit->x8C = NULL;
}

int func_battle_01F3DF90(BtUnit *unit)
{
    return unit->x8C != NULL;
}

void func_battle_01F3DFA0(BtUnit *unit)
{
    unit->x40 = 0;
}

int func_battle_01F3DFA8(BtUnit *unit)
{
    return unit->x40 == 0;
}

void func_battle_01F3DFB8(BtUnit *unit)
{
    BtEnv *env;
    BtWork *work;
    char *ptr;
    char n;

    if ((unit->x4 == 2) && (!(D_001DC368 & 0x8000)) && !btFlagGet(unit->flag, 12)) {
        if (func_00164CA0(0xA22) == 0) {
            if (func_battle_01F3E098(unit) != 0) {
                func_00164C18(0xA22, 1);
                env = unit->xAC;
                ptr = &env->flag[1];
                n = (unsigned char) env->flag[1] | 4;
                *ptr = n;
                return;
            }
            return;
        }
        if ((func_00164CA0(0xA23) == 0) && (func_battle_01F3E1E8(unit) != 0)) {
            func_00164C18(0xA23, 1);
            work = unit->xAC->x208;
            ptr = &work->x2;
            n = (unsigned char) work->x2 | 0x40;
            *ptr = n;
        }
    }
}

int func_battle_01F3E098(BtUnit *unit)
{
    if (btFlagGet(unit->xAC->flag, 9)) {
        return 0;
    }
    if (func_00167EE0() != 8) {
        return 0;
    }
    if (func_battle_01F37B48(unit) < 0.3f || unit->x1C < 0x1E || func_battle_01F3D1A0(unit) != 0) {
        func_battle_01F3E138(unit);
        return 1;
    }
    return 0;
}

void func_battle_01F3E138(BtUnit *unit)
{
    func_battle_01F1C990(unit, unit->xAC);
    func_battle_01F58968();
    func_battle_01F3E188(unit);
    func_battle_01F29958();
    func_battle_01F3BE98(unit);
    func_battle_01F3BFE0(unit);
}

void func_battle_01F3E188(BtUnit *unit)
{
    unit->x84 = (void (*)(BtUnit *, BtEnv *)) func_battle_01F33068;
    btFlagOn(unit->flag, 9);
    btFlagOff(unit->flag, 5);
    func_battle_01F3C770(unit);
    D_battle_01F93708 = (int) unit->x20;
    func_battle_01F379E0(unit);
}

int func_battle_01F3E1E8(BtUnit *unit)
{
    int n;
    if (btFlagGet(unit->xAC->flag, 10)) {
        return 0;
    }
    if (func_00167EE0() != 8) {
        return 0;
    }
    if (func_battle_01F37B48(unit) < 0.5f || func_battle_01F3D1A0(unit) != 0) {
        n = 100 - func_battle_01F44958() * 4;
        if (n < 25) {
            n = 25;
        }
        if (unit->x1C >= n && func_00152BC8(func_00159D20()) >= 30) {
            func_battle_01F3E2C8(unit);
            func_battle_01F57250(9);
            return 1;
        }
    }
    return 0;
}

void func_battle_01F3E2C8(BtUnit *unit)
{
    func_battle_01F1CA40(unit, unit->xAC);
    btFlagOn(unit->flag, 10);
    btFlagOff(unit->flag, 5);
    func_battle_01F3C770(unit);
    D_battle_01F93708 = (int) unit->x20;
    func_battle_01F379E0(unit);
    func_battle_01F379F0(unit, 0xC8, 1.0f);
    func_battle_01F299B0();
    func_battle_01F0CD40(unit->xAC, 7);
}
