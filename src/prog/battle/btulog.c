#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/btulog", func_battle_01F2B038);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btulog", func_battle_01F2B100);

int func_battle_01F2B168(int a)
{
    if (func_00164CA0(0xA25) != 0) {
        switch (a) {
        case 2:
            return 0;
        case 36:
            a = 2;
            break;
        }
    } else if (a == 0x24) {
        return 0;
    }
    return func_battle_01F45298(D_battle_01F79FA0, a) >= 0;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btulog", func_battle_01F2B1D8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btulog", func_battle_01F2B2E0);
