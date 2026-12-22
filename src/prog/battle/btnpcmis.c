#include "common.h"
#include "battle.h"

void func_battle_01F353D8(BtUnitWork *uw)
{
    uw->x28 = func_battle_01F356D8(uw);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpcmis", func_battle_01F35400);

void func_battle_01F35508(BtNpc *npc)
{
    if ((func_battle_01F357A8(npc, 1) == 0) && (func_battle_01F35898(npc) == 0)) {
        func_battle_01F32438(npc, 4, NULL);
    }
}

void func_battle_01F35560(BtNpc *npc)
{
    if ((func_battle_01F35790((int) npc) == 0) && (func_battle_01F35840(npc) == 0)) {
        func_battle_01F32438(npc, 3, NULL);
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpcmis", func_battle_01F355B8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpcmis", func_battle_01F355D8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpcmis", func_battle_01F35660);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpcmis", func_battle_01F356D8);

int func_battle_01F35790(int a)
{
    return func_battle_01F357A8((BtNpc *) a, 0);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpcmis", func_battle_01F357A8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpcmis", func_battle_01F35840);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpcmis", func_battle_01F35898);
