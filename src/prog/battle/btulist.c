#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/btulist", func_battle_01F45A28);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btulist", D_battle_01F74630);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btulist", func_battle_01F45CE0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btulist", D_battle_01F74634);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btulist", func_battle_01F45E30);

void func_battle_01F45F30(int *p2)
{
    int i;
    BtUnit *u;
    func_001433A8("btUlistDump(ul:%p)\n", p2);
    for (i = 0; i < p2[0]; i++) {
        u = ((BtUnit **) (p2 + 21))[i];
        func_001433A8("%d:%s(%d)\n", i, func_battle_01F566B0(u->x4), (char) u->x2F);
    }
}
