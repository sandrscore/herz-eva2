#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemosk", func_battle_01F28BF8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemosk", func_battle_01F28E00);

int func_battle_01F28F28(int a)
{
    switch (a) {
    case 0xF:
    case 0x14:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x39:
    case 0x3F:
    case 0x40:
    case 0x41:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4A:
    case 0x52:
        return 1;
    default:
        return 0;
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemosk", func_battle_01F28F60);

int func_battle_01F28FE0(BtDemoskInfo *self)
{
    if (func_battle_01F29060(self, 5, 0x1E) >= 0) {
        if (func_battle_01F29060(self, 0x11, 0) < 0) {
            return 0;
        }
        if (func_battle_01F29060(self, 0x13, 0x1E) < 0) {
            return 1;
        }
        goto block_7;
    }
block_7:
    return 2;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemosk", func_battle_01F29060);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemosk", func_battle_01F290A0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemosk", func_battle_01F29128);

void func_battle_01F29190(int *p)
{
    if ((*p == 2) && (func_00164CA0(0xA25) != 0)) {
        *p = 0x24;
    }
}

void func_battle_01F291D8(BtDemotInfo *self)
{
    if (self->x0 == 0x31) {
        self->x8 = 0;
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemosk", func_battle_01F291F0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemosk", func_battle_01F292A0);
