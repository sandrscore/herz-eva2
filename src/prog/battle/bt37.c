#include "common.h"
#include "battle.h"

void func_battle_01F15AA8(BtEnv *env)
{
    BtUnit *unit;

    unit = env->xC0;
    btFlagOn(env->flag, 33);
    do {
        hhTaskTrans();
        func_battle_01F0B1B0(env);
        func_battle_01F0CCC0(env);
    } while (func_battle_01F15B20((int) unit) == 0);
    btFlagOff(env->flag, 33);
}

int func_battle_01F15B20(int a)
{
    return func_battle_01F37B80((BtUnit *) a);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt37", func_battle_01F15B38);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt37", func_battle_01F15BB8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt37", func_battle_01F15C70);
