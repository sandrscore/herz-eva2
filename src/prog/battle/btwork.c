#include "common.h"
#include "battle.h"

void func_battle_01F44EC8(BtWork *work)
{
    func_battle_01F43360(&work->x104);
    func_battle_01F43360(&work->xE0);
    func_battle_01F45548();
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btwork", func_battle_01F44EF8);

int func_battle_01F44F58(BtWork *work, int b)
{
    if (btFlagGet(&work->x0, 1) && b == func_00159D20()) {
        return 0;
    }
    return func_battle_01F44FC8((BtAuto1Info *) work, b);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btwork", func_battle_01F44FC8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btwork", func_battle_01F450A0);

int func_battle_01F45298(BtWork *work, int b)
{
    int i;
    for (i = 0; i < work->x4; i++) {
        if (work->x8[i] == b) {
            return i;
        }
    }
    return -1;
}

int func_battle_01F452E0(BtWork *work, int b)
{
    int i;
    for (i = 0; i < work->x4; i++) {
        if (work->x14[i] == b) {
            return i;
        }
    }
    return -1;
}

void func_battle_01F45328(BtWork *work, int b)
{
    work->x128 += b;
}

int func_battle_01F45338(BtWork *work)
{
    if (!btFlagGet(&work->x2, 1)) {
        if (work->x128 < 100) {
            return 0;
        }
        if (work->x128 < 300) {
            return 1;
        }
    }
    return 2;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btwork", func_battle_01F45370);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btwork", func_battle_01F453E8);
