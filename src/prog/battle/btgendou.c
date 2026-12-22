#include "common.h"
#include "battle.h"

void func_battle_01F136E0(void)
{
    func_battle_01F29A08();
    func_0015CB58();
}

void func_battle_01F13700(void)
{
    func_00164C18(0xA06, 1);
    func_battle_01F29A40();
    func_0015CB58();
}

int func_battle_01F13728(BtEnv *env)
{
    BtUnit *u;
    if (!func_00164CA0(0xA03)) {
        return 0;
    }
    if (func_00164CA0(0xA04)) {
        return 0;
    }
    switch (func_battle_01F449A0()) {
    case 9:
    case 0xF:
        return 0;
    }
    if (btFlagGet(env->flag, 0)) {
        return 0;
    }
    if (env->xBC <= 0) {
        return 0;
    }
    if (func_battle_01F30218(env->xC0) >= 4.7999997f) {
        return 0;
    }
    u = (BtUnit *) func_battle_01F0DE78(env, 1);
    if (u == NULL) {
        return 0;
    }
    if (btFlagGet(u->flag, 33)) {
        return 0;
    }
    if (btFlagGet(u->flag, 8)) {
        return 0;
    }
    return !btFlagGet(u->flag, 9);
}

int func_battle_01F13810(BtEnv *env)
{
    BtUnit **unit;
    BtUnit *unit2;
    int n3;
    int n2;

    n3 = 0;
    n2 = 0;
    if ((int) env->xAC > 0) {
        unit = &env->xB0;
        do {
            unit2 = *unit;
            unit += 1;
            n2 += 1;
            if ((func_battle_01F13888(unit2) != 0)) {
                n3 += 1;
            }
        } while (n2 < (int) env->xAC);
    }
    return n3;
}

static inline int nearAny(BtUnit *u, BtEnv *e)
{
    int i;
    for (i = 0; i < *(int *) &e->xBC; i++) {
        if (func_battle_01F40318(&u->x60, &((BtUnit **) &e->xC0)[i]->x60) < 2.7999995f) {
            return 1;
        }
    }
    return 0;
}
static inline int flagOr(BtUnit *u)
{
    return btFlagGet(u->flag, 11) || btFlagGet(u->flag, 12);
}
int func_battle_01F13888(BtUnit *arg0)
{
    BtEnv *e = arg0->xAC;
    int i, k;
    k = func_battle_01F449A0();
    if (k == 9 || k == 0xF) {
        return 0;
    }
    if (btFlagGet(arg0->flag, 11)) {
        return 0;
    }
    if (btFlagGet(arg0->flag, 12)) {
        return 0;
    }
    if (arg0->x4 >= 4) {
        goto no;
    }
    if (arg0->x4 <= 0) {
        goto no;
    }
    if (func_00164CA0(0xA25) != 0) {
        return 0;
    }
no:
    if (func_00164CA0(0xA05) == 0) {
        return 0;
    }
    if (btFlagGet(arg0->xAC->flag, 8)) {
        return 0;
    }
    if (arg0->x28 >= 0x1E) {
        return 0;
    }
    for (i = 0; i < *(int *) &e->xBC; i++) {
        if (func_battle_01F40318(&arg0->x60, &((BtUnit **) &e->xC0)[i]->x60) < 2.7999995f) {
            return 1;
        }
    }
    return 0;
}

void func_battle_01F139C0(BtEnv *env)
{
    BtUnit *unit;
    BtUnit *unit2;
    int n;

    func_battle_01F1B8E0((int) env);
    n = func_battle_01F1DAF0();
    func_battle_01F1B8B8();
    if (n != 0) {
        unit2 = func_battle_01F0DE78(env, 1);
        if (unit2 == NULL) {
            func_001051D0("btgendou.c", 0xCD, "eva!=NULL");
        }
        func_battle_01F3B7D8(unit2, (int) env, 0x39);
        unit = env->xC0;
        if (unit != NULL) {
            unit->x20 = 0;
            func_battle_01F10460(env);
            func_battle_01F1C370(unit2, unit, env);
        }
        func_battle_01F136E0();
    }
}
