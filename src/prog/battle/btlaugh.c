#include "common.h"
#include "battle.h"

void func_battle_01F35DD0(BtLaughInfo *self, BtUnit *unit)
{
    int *p = (int *) ((char *) unit->xAC + 0x60);
    self->x0 = unit;
    self->x14 = 0.1f;
    self->x1C = 0.1f;
    self->x18 = p[0] * 0.1f - 0.1f;
    self->x20 = p[1] * 0.1f - 0.1f;
    self->x4 = 0;
}

void func_battle_01F35E20(int a)
{

}

void func_battle_01F35E28(BtLaughInfo2 *self, int b, int c)
{
    b = (b < 0) ? 0 : b;
    b = (b < 0x33) ? b : 0x32;
    self->x4 = b;
    self->x8 = c;
    self->xC = 0;
    self->x10 = 0.2f;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btlaugh", func_battle_01F35E60);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btlaugh", func_battle_01F35EC0);

int func_battle_01F360E8(BtUnit *unit)
{
    if (unit->x9C == NULL) {
        return 0;
    }
    if (func_battle_01F3BF18(unit) == 0) {
        return 0;
    }
    return func_battle_01F51060((BtPos *) unit->x9C) <= 0.2f;
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btlaugh", D_battle_01F70F30);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btlaugh", func_battle_01F36148);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btlaugh", func_battle_01F36360);
