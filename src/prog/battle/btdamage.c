#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdamage", func_battle_01F534B8);

void func_battle_01F53528(HHObject *obj)
{
    hhObjectDestroy(obj);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdamage", func_battle_01F53540);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdamage", func_battle_01F53608);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdamage", func_battle_01F536D8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdamage", func_battle_01F53818);

void func_battle_01F53888(HHObject *obj, int b)
{
    func_00132B60(func_00122C88(obj, 0x5854U), b);
}

void func_battle_01F538B8(HHObject *obj, int b, int c)
{
    HHObject *obj2;

    obj2 = func_00122C88(obj, 0x5854U);
    obj2->flags |= 0x440000;
    obj2->pos[0] = (float) b;
    obj2->pos[1] = (float) c;
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdamage", D_battle_01F76600);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdamage", func_battle_01F53918);
