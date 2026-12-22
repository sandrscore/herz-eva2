#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/btsight", func_battle_01F4BBA8);

void func_battle_01F4BDA8(BtEnv *env)
{
    hhObjectDestroy(*(int *) &env->x0);
    hhObjectDestroy(*(int *) &env->flag[2]);
    hhObjectDestroy(*(int *) &env->flag[6]);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btsight", func_battle_01F4BDE0);

void func_battle_01F4BEB0(BtEnv *env, HHObject *obj)
{
    func_001214E0(*(int *) env, obj);
}

void func_battle_01F4BEC8(BtEnv *env, int b)
{
    func_001213D8(*(int *) &env->x0, b);
    func_001213D8(*(int *) &env->flag[2], b);
}

void func_battle_01F4BF08(BtEnv *env, int b)
{
    func_00123280(*(int *) &env->x0, b);
    func_00123280(*(int *) &env->flag[2], b);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btsight", func_battle_01F4BF48);
