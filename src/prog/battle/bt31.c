#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt31", func_battle_01F10B90);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt31", func_battle_01F10C38);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt31", func_battle_01F10CF8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt31", func_battle_01F10DB0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt31", D_battle_01F66FCC);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt31", func_battle_01F10F60);

int func_battle_01F11058(int a, BtUnit *unit)
{
    BtUlist l;
    l.x0 = 0;
    func_battle_01F11290(unit, &l);
    if (l.x0 > 0) {
        func_battle_01F110C0(unit, unit->xAC, l.x4[func_0010CC00(l.x0)]);
        return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt31", func_battle_01F110C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt31", D_battle_01F66FD0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt31", func_battle_01F11170);

int func_battle_01F11250(int a, BtUnit *unit, BtUnit *unit2)
{
    if (a == -1) {
        return 0;
    }
    if (btFlagGet(unit->xAC->flag, 3)) {
        return 0;
    }
    return func_battle_01F37600(unit2) != 0;
}

void func_battle_01F11290(BtUnit *unit, BtUlist *list)
{
    BtUnitWork *w;
    int d;

    w = unit->xA8;
    d = btAngleDiff(unit->x70, (int) w->x38);
    switch (func_battle_01F3FDC8(d, *(float *) &w->x3C)) {
    default:
        func_001051D0(D_battle_01F66FD0, 0xF3, "0");
        break;
    case -1:
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        btUlistAdd(list, 0x33);
        btUlistAdd(list, 0x32);
        break;
    }
}
