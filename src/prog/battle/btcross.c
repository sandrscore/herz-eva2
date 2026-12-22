#include "common.h"
#include "battle.h"

void func_battle_01F521A0(void)
{
    D_battle_01FE59E4 = hhFileArchiveLoad("btldemo/cross.har");
}

void func_battle_01F521C8(void)
{
    func_00114F88(D_battle_01FE59E4);
}

void func_battle_01F521E8(void)
{

}

void func_battle_01F521F0(void)
{

}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcross", func_battle_01F521F8);

void func_battle_01F52358(HHObject *obj)
{
    func_001229B8(obj, 8, 8);
    func_00127648(obj);
}

int func_battle_01F52388(HHObject *obj)
{
    return func_00122A38(obj)->flags & 1;
}

void func_battle_01F523B0(BtUnit *unit)
{
    func_battle_01F523D8(unit);
    func_battle_01F524F8(unit);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcross", func_battle_01F523D8);

void func_battle_01F524C8(void)
{
    func_battle_01F0E910(D_battle_01F63440, 1, 0x5A);
    hhTaskSleep(0xFFFFU);
}

void func_battle_01F524F8(BtUnit *unit)
{
    func_battle_01F0E910(unit->xAC, 0, 0x3C);
}

void func_battle_01F52518(void)
{
    if (func_battle_01F3E770(8) != 0) {
        func_battle_01F52A98(D_battle_01F63440->x9C);
        hhTaskSleep(0x14U);
        func_battle_01F523B0(D_battle_01F63440->x9C);
    }
}
