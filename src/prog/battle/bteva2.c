#include "common.h"
#include "battle.h"

int func_battle_01F3D190(BtEva2Info *self)
{
    return self->x1C < 0x1E;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva2", func_battle_01F3D1A0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva2", func_battle_01F3D1D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bteva2", D_battle_01F71958);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bteva2", D_battle_01F71968);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva2", func_battle_01F3D330);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva2", func_battle_01F3D678);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva2", func_battle_01F3D778);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva2", func_battle_01F3D848);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva2", func_battle_01F3D968);

void func_battle_01F3DAA8(int a, BtUlist *list, int c)
{
    int n;

    n = list->x0;
    if (n < 0x10) {
        list->x4[n] = c;
        list->x0 = n + 1;
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva2", func_battle_01F3DAD0);

void func_battle_01F3DB28(BtUlist *list, BtEva2Info5 *self)
{
    int n;

    if (self->x40 == 0xD) {
        n = list->x0;
        if (n < 0x10) {
            list->x4[n] = 0x2D;
            list->x0 = n + 1;
        }
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva2", func_battle_01F3DB68);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva2", func_battle_01F3DBA8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva2", func_battle_01F3DBE8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva2", func_battle_01F3DC38);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva2", func_battle_01F3DDC0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva2", func_battle_01F3DE38);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva2", func_battle_01F3DE68);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva2", func_battle_01F3DEE0);

void func_battle_01F3DF80(BtUnit *unit, BtUnit *unit2)
{
    unit->x8C = unit2;
}

void func_battle_01F3DF88(BtUnit *unit)
{
    unit->x8C = NULL;
}

int func_battle_01F3DF90(BtUnit *unit)
{
    return unit->x8C != NULL;
}

void func_battle_01F3DFA0(BtUnit *unit)
{
    unit->x40 = 0;
}

int func_battle_01F3DFA8(BtUnit *unit)
{
    return unit->x40 == 0;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva2", func_battle_01F3DFB8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva2", func_battle_01F3E098);

void func_battle_01F3E138(BtUnit *unit)
{
    func_battle_01F1C990(unit, unit->xAC);
    func_battle_01F58968();
    func_battle_01F3E188(unit);
    func_battle_01F29958();
    func_battle_01F3BE98(unit);
    func_battle_01F3BFE0(unit);
}

void func_battle_01F3E188(BtUnit *unit)
{
    unit->x84 = (void (*)(BtUnit *, BtEnv *)) func_battle_01F33068;
    btFlagOn(unit->flag, 9);
    btFlagOff(unit->flag, 5);
    func_battle_01F3C770(unit);
    D_battle_01F93708 = (int) unit->x20;
    func_battle_01F379E0(unit);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva2", func_battle_01F3E1E8);

void func_battle_01F3E2C8(BtUnit *unit)
{
    func_battle_01F1CA40(unit, unit->xAC);
    btFlagOn(unit->flag, 10);
    btFlagOff(unit->flag, 5);
    func_battle_01F3C770(unit);
    D_battle_01F93708 = (int) unit->x20;
    func_battle_01F379E0(unit);
    func_battle_01F379F0(unit, 0xC8, 1.0f);
    func_battle_01F299B0();
    func_battle_01F0CD40(unit->xAC, 7);
}
