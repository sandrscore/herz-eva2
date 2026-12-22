#include "common.h"
#include "battle.h"

void func_battle_01F44EC8(BtWork *work)
{
    func_battle_01F43360(&work->x104);
    func_battle_01F43360(&work->xE0);
    func_battle_01F45548();
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btwork", func_battle_01F44EF8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btwork", func_battle_01F44F58);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btwork", func_battle_01F44FC8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btwork", func_battle_01F450A0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btwork", func_battle_01F45298);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btwork", func_battle_01F452E0);

void func_battle_01F45328(BtWork *work, int b)
{
    work->x128 += b;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btwork", func_battle_01F45338);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btwork", func_battle_01F45370);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btwork", func_battle_01F453E8);
