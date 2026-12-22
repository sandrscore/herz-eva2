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

void func_battle_01F498F0(BtGaugeInfo3 *self, HHObject *obj)
{
    func_001214E0((HHObject *) self->x8, obj);
    func_001214E0((HHObject *) self->xC, obj);
}

void func_battle_01F49930(BtGaugeInfo4 *self, int b, int c)
{
    HHObject *obj;
    HHObject *obj2;
    float val;
    float val2;

    obj2 = self->x8;
    val = (float) b;
    obj = self->xC;
    val2 = (float) c;
    obj2->flags |= 0x440000;
    obj2->pos[0] = val;
    obj2->pos[1] = val2;
    obj->pos[0] = val;
    obj->pos[1] = val2;
    obj->flags |= 0x440000;
}

void func_battle_01F49978(BtGaugeInfo *self, int b)
{
    func_001213D8((HHObject *) self->x8, b);
}

void func_battle_01F49990(BtGaugeInfo5 *self, int b)
{
    func_00123280((HHObject *) self->x8, b);
}

void func_battle_01F499A8(HHObject *obj, float f)
{
    obj->world[0][1] = f;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btgauge", func_battle_01F499B0);
