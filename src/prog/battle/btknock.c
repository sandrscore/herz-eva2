#include "common.h"
#include "battle.h"

int func_battle_01F38648(int a, int b, int c)
{
    return func_battle_01F38660((BtUnit *) a, (BtUnit *) b, c, 1);
}

int func_battle_01F38660(BtUnit *unit, BtUnit *unit2, int c, int d)
{
    BtUnitWork *uw;
    int n3;
    int n2;

    n2 = d;
    func_battle_01F397F0(unit, unit2);
    n3 = func_battle_01F382B8(unit, unit2, c);
    if (n2 != 0) {
        func_battle_01F38AA8(unit2);
    }
    if (btFlagGet(unit2->flag, 1)) {
        uw = unit2->xA8;
        ((void (*)(BtUnitWork *, BtUnit *)) uw->xD0)(uw, unit);
    }
    if (n3 == 0) {
        if (!btFlagGet(unit2->flag, 42)) {
            if (btFlagGet(unit->flag, 4) || (btFlagGet(unit2->flag, 4))) {
                func_battle_01F396A8(unit, (int) unit2);
            }
            func_battle_01F38B30(unit, unit2);
        } else {
            goto block_12;
        }
    } else {
        func_battle_01F39138(unit, unit2, n3);
block_12:
        if (btFlagGet(unit->flag, 4) || (btFlagGet(unit2->flag, 4))) {
            if (n2 != 0) {
                n2 = 0;
                func_battle_01F394B8(unit, unit2, n3);
            }
            func_battle_01F396A8(unit, (int) unit2);
        }
        if (unit2->x20 == 0) {
            func_battle_01F38810(unit, unit2);
            if (unit2->x4 == 0xF) {
                func_battle_01F0E000(unit2->xAC);
            }
        } else {
            if (n2 != 0) {
                func_battle_01F394B8(unit, unit2, n3);
            }
            func_battle_01F389E0(unit, unit2, n3);
            if (btFlagGet(unit2->flag, 41)) {
                func_battle_01F3BFE0(unit2);
            }
        }
    }
    return n3;
}

static inline int btIsId(BtUnit *u, int id)
{
    return u->x4 == id;
}
void func_battle_01F38810(BtUnit *arg0, BtUnit *arg1)
{
    BtEnv *env = arg0->xAC;
    if (btFlagGet(arg1->flag, 3)) {
        if (D_001DC368 & 2) {
            return;
        }
        func_battle_01F29858(arg0, arg1);
        func_battle_01F29B38(arg1);
        func_battle_01F1C1C8(arg1, env);
    } else if (btFlagGet(arg1->flag, 1)) {
        if (D_001DC368 & 4) {
            return;
        }
        func_battle_01F29858(arg0, arg1);
        func_battle_01F1C370(arg0, arg1, env);
    } else if (btIsId(arg1, 18)) {
        func_battle_01F1CBA0(env);
    } else if (btIsId(arg1, 16)) {
        func_battle_01F1CDA8(arg1, env);
    } else if (btFlagGet(arg1->flag, 6)) {
        func_battle_01F38C78(arg1);
        func_battle_01F1E7B0(arg0, arg1);
    } else if (btIsId(arg1, 17)) {
        func_0015C8C0(0x14);
        func_battle_01F1E7B0(arg0, arg1);
    }
    func_battle_01F0DAD0(env, arg1);
    if (env->x220 == 9 && !btFlagGet(env->flag, 31)) {
        btFlagOn(env->flag, 31);
        func_battle_01F1CD60(env);
    }
    if (env->x1 == 0 && func_battle_01F39660(env) == 0) {
        if (func_battle_01F44C28() != 0) {
            func_battle_01F0CD40(env, 3);
        } else {
            func_battle_01F1CBA0(env);
        }
    }
}

void func_battle_01F389E0(BtUnit *unit, BtUnit *unit2, int c)
{
    func_battle_01F397C8(unit2);
    func_battle_01F1E528(unit, unit2, c);
    func_battle_01F38B30(unit, unit2);
    func_battle_01F3DFB8(unit2);
    func_battle_01F3C8E0(unit2);
    if (unit2->xAC->x1 == 0) {
        func_battle_01F35CF8(unit2);
        func_battle_01F38F28((int) unit, unit2);
        func_battle_01F39218(unit, unit2);
        func_battle_01F39330(unit2);
        func_battle_01F39410(unit2);
        if (btFlagGet(unit2->flag, 3)) {
            func_battle_01F35990(unit2);
            GM_NO_SIBCALL(unit);
        }
    }
}

void func_battle_01F38AA8(BtUnit *unit)
{
    BtEff *eff;
    BtEnv *env;

    env = unit->xAC;
    eff = func_battle_01F51DA0(0U, &unit->x60);
    if (eff != NULL) {
        func_battle_01F0EE28(env, eff);
        if ((func_battle_01F37600(unit) != 0) || (func_battle_01F37B80(unit) != 0)) {
            func_0010FBB0(0x104B);
        }
    }
}

void func_battle_01F38B30(BtUnit *unit, BtUnit *unit2)
{
    BtEnv *e = unit->xAC;
    if (func_battle_01F44AB0() != 0) {
    if (!btFlagGet(e->flag, 19) && btFlagGet(unit->flag, 4)) {
        if (!btFlagGet(unit->flag, 9) && !btFlagGet(unit->flag, 8)) {
        btFlagOn(e->flag, 19);
        func_battle_01F1B8E0((int) e);
        func_battle_01F1D728();
        func_battle_01F20290((BtEnv *) &e->x22C, unit);
        func_battle_01F20288((BtEnv *) &e->x22C, 0x130);
        func_battle_01F1DB58();
        func_battle_01F1B8B8();
        return;
        }
    } else if (!btFlagGet(e->flag, 20) && btFlagGet(unit2->flag, 4)) {
        if (!btFlagGet(unit2->flag, 9) && !btFlagGet(unit2->flag, 8)) {
        btFlagOn(e->flag, 20);
        func_battle_01F1B8E0((int) e);
        func_battle_01F1D748();
        func_battle_01F1B8B8();
        return;
        }
    }
    }
}

void func_battle_01F38C78(BtUnit *unit)
{
    BtPos *p = &unit->x60;
    BtEnv *e = unit->xAC;
    int x = p->x / 0.1f;
    int z = p->z / 0.1f;
    func_battle_01F0D128(e, x, z);
    func_battle_01F38D08(e, x, z);
}

void func_battle_01F38D08(BtEnv *env, int b, int c2)
{
    int i, j, x, z, k;
    BtCmap *c = &env->x60;
    for (j = -18; j < 19; j += 2) {
        z = c2 + j;
        if (z < 0) {
            continue;
        }
        if (z >= c->x4) {
            break;
        }
        for (i = -18; i < 19; i += 2) {
            x = b + i;
            if (x < 0) {
                continue;
            }
            if (x >= c->x0) {
                break;
            }
            if (j * j + i * i - 2 < func_0010CC00(0x21D)) {
                k = func_battle_01F3FC50(c, x, z);
                if (!(k & 4)) {
                    switch (k & 0x70) {
                    case 0x10:
                    case 0x30:
                    case 0x40:
                        func_battle_01F0D128(env, x, z);
                        func_battle_01F45328(env->x208, 1);
                        if (func_0010CC00(3) == 0) {
                            func_battle_01F38EB0(env, x, z);
                        }
                        break;
                    }
                }
            }
        }
    }
}

void func_battle_01F38EB0(BtEnv *env, int b, int c)
{
    BtPos pos;
    BtEff *eff;

    *(int *) &pos.y = 0;
    pos.x = (float) (b + 1) * 0.1f;
    pos.z = (float) (c + 1) * 0.1f;
    eff = func_battle_01F51DA0(0U, &pos);
    if (eff != NULL) {
        func_battle_01F0EE28(env, eff);
    }
}

void func_battle_01F38F28(int a, BtUnit *unit)
{
    BtEnv *e = unit->xAC;
    if (func_00159D20() != 3 && func_battle_01F44B80() == 0 && func_battle_01F44C78() == 0 && unit->x4 == 0x12 && !(func_battle_01F37B48(unit) >= 0.5f)) {
        BtUnit *u = func_battle_01F0DE78(e, 1);
        if (u != NULL) {
            if (btFlagGet(u->flag, 33)) {
                goto no;
            }
            if (btFlagGet(u->flag, 8)) {
                goto no;
            }
        } else {
            if (func_battle_01F0DEB8(e, 1) != NULL) {
                goto no;
            }
            if (func_0015D390(3) == 0) {
                goto no;
            }
        }
        if (func_battle_01F08AE0(NULL) >= 2 && func_battle_01F390B8() != 0) {
            func_battle_01F39050(e);
        }
    no:;
    }
}

void func_battle_01F39050(BtEnv *env)
{
    BtWork *work;

    work = env->x208;
    func_battle_01F1CEF8(env);
    func_battle_01F45370(work, 3, 1);
    func_battle_01F44390(&work->x104, 1.0f);
    func_battle_01F443F8(&work->xE0, 0.5f);
    func_battle_01F0CD40(env, 2);
}

int func_battle_01F390B8(void)
{
    int i;
    for (i = 1; i < 0x11; i++) {
        if (i != 3 && i != 0x10 && func_00167FA0(i) != 0) {
            if (func_00152CB0(3, i) >= 700) {
                return 1;
            }
        }
    }
    return 0;
}

void func_battle_01F39138(BtUnit *unit, BtUnit *unit2, int c)
{
    short n;
    short n2;

    n = unit->x1C;
    n2 = unit2->x1C;
    func_battle_01F29708(unit, unit2, c);
    func_battle_01F39198(unit, (int) n);
    func_battle_01F39198(unit2, (int) n2);
}

void func_battle_01F39198(BtUnit *unit, int b)
{
    if (!btFlagGet(unit->flag, 9) && !btFlagGet(unit->flag, 8) && !btFlagGet(unit->flag, 33)) {
        if (unit->x1C > b) {
            btFlagOn(unit->flag, 38);
            btFlagOff(unit->flag, 39);
            return;
        }
        if (unit->x1C < b) {
            btFlagOff(unit->flag, 38);
            btFlagOn(unit->flag, 39);
            return;
        }
    }
    btFlagOff(unit->flag, 38);
    btFlagOff(unit->flag, 39);
}

void func_battle_01F39218(BtUnit *unit, BtUnit *unit2)
{
    BtEnv *e = unit2->xAC;
    if (func_battle_01F44AF0() == 0) {
        return;
    }
    if (btFlagGet(unit->flag, 1) && btFlagGet(unit2->flag, 3)) {
        if (btFlagGet(unit2->flag, 9)) {
            return;
        }
        if (btFlagGet(unit2->flag, 19)) {
            goto on;
        }
    }
    if (btFlagGet(unit2->flag, 1) && btFlagGet(unit->flag, 3) && !btFlagGet(unit->flag, 9) && func_battle_01F37B48(unit2) < 0.7f) {
on:
        if (!btFlagGet(e->flag, 34)) {
            btFlagOn(e->flag, 34);
            func_battle_01F1B8E0((int) e);
            func_battle_01F1D9F8();
            func_battle_01F1B8B8();
        }
    }
}

void func_battle_01F39330(BtUnit *unit)
{
    BtEnv *env;

    env = unit->xAC;
    if (!(btFlagGet(unit->flag, 1) && !(func_battle_01F37B48(unit) >= 0.5f) && (func_00167FA0(6) != 0) && (func_00167FA0(5) != 0) && (func_battle_01F449A0() != 0xF) && (func_battle_01F44BA8() == 0) && !btFlagGet(env->flag, 26) && ((env->flag[3] = (unsigned char) env->flag[3] | 4, (func_0010CC00(4) <= 0)) || (D_001DC368 < 0)))) {
        return;
    }
    func_battle_01F1B8E0((int) env);
    func_battle_01F1D150();
    GM_NO_SIBCALL(unit);
    func_battle_01F1B8B8();
}

int func_battle_01F39410(BtUnit *unit)
{
    BtEnv *env;

    env = unit->xAC;
    if (!((func_00159D20() == 5) && !btFlagGet(env->flag, 27) && btFlagGet(unit->flag, 3) && (func_battle_01F13888(unit) != 0))) {
    } else {
        func_battle_01F39488(env);
    }
}

void func_battle_01F39488(BtEnv *env)
{
    btFlagOn(env->flag, 27);
    func_battle_01F1B8E0((int) env);
    func_battle_01F1D170();
    func_battle_01F1B8B8();
}

void func_battle_01F394B8(BtUnit *arg0, BtUnit *arg1, int arg2)
{
    struct Kn { BtUnit *x0; struct { int a[8]; } x4; } *a = NULL, *b = NULL, *c;
    BtEnv *env = arg0->xAC;
    int n = 1, i;
    if (arg2 != 0) {
        n = arg2;
    }
    if (btFlagGet(arg1->flag, 1)) {
        if (!btFlagGet(arg0->flag, 3) && !btIsId(arg0, 16)) {
            return;
        }
        a = (struct Kn *) arg1->xA8;
        func_battle_01F35E28((BtLaughInfo2 *) &a->x4, n, func_battle_01F40440(&arg0->x60, &arg1->x60));
        if (btFlagGet(arg0->flag, 4)) {
            goto knock;
        }
        return;
    } else if (btFlagGet(arg1->flag, 3)) {
        b = (struct Kn *) arg1->xA8;
        func_battle_01F35E28((BtLaughInfo2 *) &b->x4, n, func_battle_01F40440(&arg0->x60, &arg1->x60));
        if (btFlagGet(arg1->flag, 4)) {
            goto knock;
        }
        return;
    } else {
        if (btIsId(arg1, 16)) {
            c = (struct Kn *) arg1->xA8;
            i = func_battle_01F40440(&arg0->x60, &arg1->x60);
            func_battle_01F35E28((BtLaughInfo2 *) &c->x4, n, i);
        }
        return;
    }
knock:
    func_001433A8("knockback\n");
    for (i = 0; i < 60; i++) {
        hhTaskTrans();
        if (a != NULL) {
            func_battle_01F35EC0((BtLaughInfo *) &a->x4);
        }
        if (b != NULL) {
            func_battle_01F35EC0((BtLaughInfo *) &b->x4);
            func_battle_01F50AD0(b->x0->x9C);
        }
        func_battle_01F0CC70(env);
        func_battle_01F0EEA8(env);
        func_battle_01F0FCE8(env);
    }
}

int func_battle_01F39660(BtEnv *env)
{
    BtUnit *u;
    for (u = env->x80; u != NULL; u = u->x0) {
        if (btFlagGet(u->flag, 3)) {
            return 1;
        }
        if (btIsId(u, 0x10)) {
            return 1;
        }
    }
    return 0;
}

void func_battle_01F396A8(BtUnit *unit, int b2)
{
    BtEnv *e = unit->xAC;
    BtUobj *a = (BtUobj *) e->x90;
    BtUobj *b = (BtUobj *) e->x94;
    int i;
    for (i = 0; i < 20; i++) {
        hhTaskTrans();
        func_battle_01F397A0(e);
    }
    if (a != NULL) {
        func_battle_01F4B310((void *) a);
        do {
            hhTaskTrans();
            ((void (*)(BtUobj *, BtEnv *)) a->x40)(a, e);
            func_battle_01F397A0(e);
        } while (func_battle_01F4B328((void *) a) == 0);
    }
    if (b != NULL) {
        func_battle_01F4B310((void *) b);
        do {
            hhTaskTrans();
            ((void (*)(BtUobj *, BtEnv *)) b->x40)(b, e);
            func_battle_01F397A0(e);
        } while (func_battle_01F4B328((void *) b) == 0);
    }
    for (i = 0; i < 40; i++) {
        hhTaskTrans();
        func_battle_01F397A0(e);
    }
}

void func_battle_01F397A0(BtEnv *env)
{
    func_battle_01F0EEA8(env);
    func_battle_01F0FCE8(env);
}

void func_battle_01F397C8(BtUnit *unit)
{
    if (btFlagGet(unit->flag, 41)) {
        func_battle_01F1F370(unit);
    }
}

void func_battle_01F397F0(BtUnit *unit, BtUnit *unit2)
{
    if ((unit2->x4 == 0xF) && (btFlagGet(unit->flag, 3) || ((unit->x4 ^ 0x10) == 0))) {
        func_battle_01F10328(unit2->xAC, unit2);
        func_battle_01F10460(unit2->xAC);
        if (btFlagGet(unit2->xAC->flag, 3)) {
            func_battle_01F49CD0(unit2->x98, 0);
        }
    }
}
