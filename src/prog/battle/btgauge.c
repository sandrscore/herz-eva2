#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/btgauge", func_battle_01F49488);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btgauge", D_battle_01F74D58);

void func_battle_01F49520(void)
{
    func_00130728((HHTex *) D_battle_01FDE338);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btgauge", func_battle_01F49540);

void func_battle_01F495E0(int a)
{
    func_battle_01F498D8((void *) a);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btgauge", func_battle_01F495F8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btgauge", func_battle_01F496B8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btgauge", func_battle_01F497B8);

void func_battle_01F498D8(BtGaugeInfo2 *self)
{
    hhObjectDestroy((HHObject *) self->x8);
}

void func_battle_01F498F0(BtGaugeInfo2 *self, HHObject *obj)
{
    func_001214E0((HHObject *) self->x8, obj);
    func_001214E0((HHObject *) self->xC, obj);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btgauge", func_battle_01F49930);

void func_battle_01F49978(BtGaugeInfo *self, int b)
{
    func_001213D8((HHObject *) self->x8, b);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btgauge", func_battle_01F49990);

void func_battle_01F499A8(HHObject *obj, float f)
{
    obj->world[0][1] = f;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btgauge", func_battle_01F499B0);
