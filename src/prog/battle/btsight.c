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

void func_battle_01F4BF48(HHObject **obj, int b)
{
    int col;
    if (b < 0) {
        func_001051D0("btsight.c", 0xBC, "fade>=0");
    }
    if (b > 0xFF) {
        func_001051D0("btsight.c", 0xBD, "fade<=255");
    }
    *(char *) &obj[6] = b;
    col = (b << 24) | 0x808080;
    func_00134038(*(HHMaterial **) obj[1]->work, col);
    func_00134038(*(HHMaterial **) obj[2]->work, col);
}
