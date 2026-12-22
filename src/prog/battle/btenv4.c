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

INCLUDE_ASM("asm/prog/battle/nonmatchings/btenv4", func_battle_01F0EE38);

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

INCLUDE_ASM("asm/prog/battle/nonmatchings/btenv4", func_battle_01F0EFD8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btenv4", func_battle_01F0F088);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btenv4", func_battle_01F0F318);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btenv4", func_battle_01F0F378);

void func_battle_01F0F3F0(BtEnv *env)
{
    env->x27C = NULL;
}
