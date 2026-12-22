#include "common.h"
#include "battle.h"

void func_battle_01F11370(BtTabrisInfo *self, BtUnit *unit)
{
    self->x0 = unit;
    func_battle_01F35DD0(&self->x4, unit);
    self->x2C = 0.256f;
}

void func_battle_01F113B0(int a)
{
    func_battle_01F35E20(a + 4);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bttabris", func_battle_01F113C8);

void func_battle_01F115D8(int a, HHObject *obj)
{

    hhTextCls(obj);
    hhTextPrintf(obj, "shinji_at = %d\nkaworu_will = %d", func_00152BC8(1), func_battle_01F2BC10(D_battle_01F5AE98));
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bttabris", func_battle_01F11640);
