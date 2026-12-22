#include "common.h"
#include "battle.h"

void func_battle_01F0ED88(BtEnv *env, BtUobj *uobj)
{
    BtUobj *uobj2;

    uobj2 = env->x94;
    if (uobj2 != uobj) {
        if (uobj2 != NULL) {
            func_battle_01F49DE0(uobj2);
            do {
                hhTaskTrans();
                func_battle_01F10460(env);
            } while (func_battle_01F49DF0(env->x94) == 0);
        }
        env->x94 = uobj;
        func_battle_01F49DC0(uobj);
        do {
            hhTaskTrans();
            func_battle_01F10460(env);
        } while (func_battle_01F49DD0(env->x94) == 0);
    }
}

void func_battle_01F0EE28(BtEnv *env, BtEff *eff)
{
    eff->x0 = env->x88;
    env->x88 = eff;
}

void func_battle_01F0EE38(BtEnv *env, BtUnit *unit)
{
    BtUnit **pp;
    for (pp = (BtUnit **) &env->x88; *pp != NULL; pp = &(*pp)->x0) {
        if (*pp == unit) {
            *pp = unit->x0;
            return;
        }
    }
    func_001051D0("btenv4.c", 0x27, "0");
}

void func_battle_01F0EEA8(BtEnv *env)
{
    BtEff *eff;
    BtEff *eff2;

    eff2 = env->x88;
    if (eff2 != NULL) {
        do {
            eff = eff2->x0;
            if (func_battle_01F52108(eff2) == 0) {
                func_battle_01F0EE38(env, eff2);
                func_battle_01F51EB8(eff2);
            }
            eff2 = eff;
        } while (eff2 != NULL);
    }
}

void func_battle_01F0EF18(BtEnv *env, int b)
{
    BtEff *eff;
    BtEff *eff2;

    eff2 = env->x88;
    if (eff2 != NULL) {
        eff = eff2;
        do {
            func_battle_01F51F58(eff, b);
            eff2 = eff2->x0;
            eff = eff2;
        } while (eff2 != NULL);
    }
}

void func_battle_01F0EF60(BtEnv *env, int b)
{
    BtEff *eff;
    BtEff *eff2;

    eff2 = env->x88;
    if (eff2 != NULL) {
        eff = eff2;
        do {
            func_battle_01F51FA8(eff, b);
            eff2 = eff2->x0;
            eff = eff2;
        } while (eff2 != NULL);
    }
}

void func_battle_01F0EFA8(BtEnv *env)
{
    func_battle_01F520D0(env->x88);
    env->x88 = NULL;
}

void func_battle_01F0EFD8(BtEnv *env)
{
    int i;
    func_battle_01F0F088(env);
    if (btFlagGet(env->flag, 36)) {
        return;
    }
    if (env->x9C != NULL && func_battle_01F0F318(env->x9C) != 0) {
        return;
    }
    for (i = 0; i < (int) env->xAC; i++) {
        BtUnit *u = ((BtUnit **) &env->xB0)[i];
        if (u != env->x9C && func_battle_01F0F318(u) != 0) {
            return;
        }
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btenv4", func_battle_01F0F088);

int func_battle_01F0F318(BtUnit *unit)
{
    if (btFlagGet(unit->flag, 21)) {
        ((void (*)(BtEnv *, int)) func_battle_01F1E858)((BtEnv *) unit, unit->xA8->xC0);
        return 1;
    }
    if (!btFlagGet(unit->flag, 20) && btFlagGet(unit->flag, 22)) {
        func_battle_01F1E9B8((int) unit);
        return 1;
    }
    return 0;
}

int func_battle_01F0F378(BtUnit *unit)
{
    short n;
    int n2;

    n = unit->x22;
    if (n != 0) {
        n2 = (int) (func_001B51E8(((float) unit->x24 * 1.5707963f) / (float) n) * 160.0f);
        return (n2 >= 0x81) ? 0x80 : n2;
    }
    return 0;
}

void func_battle_01F0F3F0(BtEnv *env)
{
    env->x27C = NULL;
}
