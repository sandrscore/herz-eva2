#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbtlmap", func_battle_01F454B8);

void func_battle_01F45548(void)
{
    BtBtlmapInfo a, b;
    func_battle_01F45598(&a, func_0017F800(0));
    func_battle_01F45598(&b, func_0017F800(1));
    D_0038C07C = a.x4 + b.x4;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbtlmap", func_battle_01F45598);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbtlmap", func_battle_01F45778);

void func_battle_01F457F8(BtBtlmapInfo2 *self)
{
    func_battle_01F45820(self);
    func_battle_01F458E0(self);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbtlmap", func_battle_01F45820);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbtlmap", func_battle_01F458E0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbtlmap", func_battle_01F45978);
