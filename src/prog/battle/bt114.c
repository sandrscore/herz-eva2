#include "common.h"
#include "battle.h"

void func_battle_01F50740(void)
{
    D_battle_01FE2148 = NULL;
}

void func_battle_01F50750(void)
{
    func_battle_01F507A8();
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt114", func_battle_01F50768);

void func_battle_01F507A8(void)
{
    if (D_battle_01FE2148 != NULL) {
        hhObjectDestroy(D_battle_01FE2148);
        D_battle_01FE2148 = NULL;
    }
}
