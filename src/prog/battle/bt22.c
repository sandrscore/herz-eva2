#include "common.h"
#include "battle.h"

void func_battle_01F0FD40(BtEnv *env)
{
    BtReport *report;

    report = env->x20C;
    if (report != NULL) {
        func_battle_01F4EC58((int) report);
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt22", func_battle_01F0FD70);

void func_battle_01F0FE10(BtEnv *env)
{
    BtSmap *smap;

    smap = env->x214;
    if (smap != NULL) {
        func_battle_01F54A60((int) smap);
        env->x214 = NULL;
    }
}

void func_battle_01F0FE48(BtEnv *env)
{
    BtSmap *smap;

    smap = env->x214;
    if (smap != NULL) {
        func_battle_01F54D60(smap, env);
        func_battle_01F553D0(env->x214, env->x21C);
    }
}

void func_battle_01F0FE98(BtEnv *env, int b)
{
    BtSmap *smap;

    smap = env->x214;
    if (smap != NULL) {
        func_battle_01F54CA8(smap, b);
    }
}
