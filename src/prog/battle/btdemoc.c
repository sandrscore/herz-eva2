#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemoc", func_battle_01F28AA0);

int func_battle_01F28B58(int a, int b, BtUnit *unit)
{
    switch (a) {
    default:
        func_001051D0("btdemoc.c", 0x71, "0");
    case 0:
        return 0;
    case 1:
        return unit->x4 == 8;
    case 2:
        return btFlagGet(unit->flag, 12);
    case 3:
        return btFlagGet(unit->flag, 9);
    case 4:
        return unit->x40 == 0xA || unit->x40 == 0xB;
    case 5:
        return unit->x4 == 9;
    }
}
