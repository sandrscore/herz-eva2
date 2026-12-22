#include "common.h"
#include "battle.h"

void func_battle_01F13A88(BtUnit *unit)
{
    BtEnv *env;
    int n;

    env = unit->xAC;
    func_battle_01F1B8E0((int) env);
    n = func_battle_01F1DB18(unit);
    if (env->x210 == unit->xA0) {
        func_battle_01F105B8(env, NULL);
    }
    func_battle_01F1B8B8();
    if (n != 0) {
        func_battle_01F3CA38(unit);
        func_battle_01F13700();
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt35", func_battle_01F13B20);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt35", func_battle_01F13D98);

void func_battle_01F14178(BtUnit *unit, BtUlist *list, int c)
{
    int n;

    if (!btFlagGet(unit->flag, 12)) {
        n = list->x0;
        if (n < 0x10) {
            list->x4[n] = c;
            list->x0 = n + 1;
        }
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt35", func_battle_01F141B0);

void func_battle_01F142A0(BtUnit *unit, BtEnv *env)
{
    if ((func_battle_01F44AB0() != 0) && !btFlagGet(env->flag, 18) && (func_battle_01F51028((int) unit->x9C) < 0.1f)) {
        btFlagOn(env->flag, 18);
        func_battle_01F1B8E0((int) env);
        func_battle_01F1D6E8();
        func_battle_01F1B8B8();
    }
}

void func_battle_01F14348(BtUnit *unit, int b)
{
    if ((func_battle_01F44AB0() != 0) && (func_battle_01F51028((int) unit->x9C) < 0.5f)) {
        func_battle_01F1C6D0((void *) b);
    }
}
