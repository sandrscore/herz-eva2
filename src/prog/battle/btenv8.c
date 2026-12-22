#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/btenv8", func_battle_01F0F788);

BtUnit *func_battle_01F0F8D8(BtEnv *env, BtUnit *unit)
{
    BtPos pos;
    BtUnit *n;

    n = env->xA0;
    if (n != NULL) {
        pos = n->x60;
        func_battle_01F36ED8(unit, &pos);
        func_battle_01F36CF0(n, 0);
    }
    func_battle_01F0CC58(env, unit);
    func_battle_01F36CF0(unit, 1);
    return n;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btenv8", func_battle_01F0F970);
