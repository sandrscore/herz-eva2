#include "common.h"
#include "battle.h"

BtCmapInfo *func_battle_01F46180(int a, int b)
{
    if ((unsigned int) ((a * b * 4) + 0x8C) > 0x1A9D8U) {
        func_001051D0("btc2work.c", 0x36, "sizeofBTC2WORK(wid,hei)<=btC2WORK_SIZE");
    }
    D_battle_01FBED40->x0 = a;
    D_battle_01FBED40->x2 = b;
    return D_battle_01FBED40;
}

void func_battle_01F461F8(int a)
{

}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btc2work", func_battle_01F46200);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btc2work", func_battle_01F46390);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btc2work", func_battle_01F46578);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btc2work", func_battle_01F46810);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btc2work", func_battle_01F46C10);
