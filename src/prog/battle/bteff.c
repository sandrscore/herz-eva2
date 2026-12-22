#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteff", func_battle_01F51D50);

void func_battle_01F51D98(void)
{

}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bteff", D_battle_01F76028);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bteff", D_battle_01F76030);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteff", func_battle_01F51DA0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteff", func_battle_01F51EB8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteff", func_battle_01F51F58);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteff", func_battle_01F51FA8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteff", func_battle_01F51FF8);

void func_battle_01F520D0(BtEff *eff)
{
    BtEff *eff2;
    BtEff *eff3;

    eff3 = eff;
    if (eff3 != NULL) {
        do {
            eff2 = eff3->x0;
            func_battle_01F51EB8(eff3);
            eff3 = eff2;
        } while (eff3 != NULL);
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteff", func_battle_01F52108);
