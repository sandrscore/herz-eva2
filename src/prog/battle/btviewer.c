#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/btviewer", func_battle_01F0A978);

void func_battle_01F0AA30(BtUnitWork *uw)
{
    func_battle_01F51A48((BtEnv *) &uw->x8);
    func_battle_01F55ED0(uw->x4);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btviewer", func_battle_01F0AA60);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btviewer", func_battle_01F0AB98);

void func_battle_01F0AC78(BtUnitWork *uw, int b)
{
    uw->x30 = 0;
    func_battle_01F0AB98(uw, (BtEnv *) b);
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btviewer", D_battle_01F65BD8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btviewer", D_battle_01F65BF0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btviewer", D_battle_01F65BF8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btviewer", D_battle_01F65C10);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btviewer", func_battle_01F0AC90);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btviewer", func_battle_01F0AD28);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btviewer", func_battle_01F0AD60);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btviewer", func_battle_01F0ADD0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btviewer", func_battle_01F0AE00);

void func_battle_01F0AE30(BtResWork *rw)
{
    int n;
    char n2;

    func_battle_01F0AE78(rw, btFlagGet(&rw->x0, 2));
    n2 = rw->x0;
    n = (n2 & 2) && (n2 & 1);
    func_battle_01F55F28(rw->x4, n);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btviewer", func_battle_01F0AE78);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btviewer", func_battle_01F0AED0);

void func_battle_01F0AF80(BtUnit *unit)
{
    BtEnv *env;

    env = unit->xAC;
    func_battle_01F0FC00(env, 0);
    func_battle_01F2D898(unit);
    func_battle_01F0FC00(env, 1);
}

void func_battle_01F0AFC8(BtUnit *unit)
{
    BtEnv *env;

    env = unit->xAC;
    func_battle_01F0FC00(env, 0);
    func_battle_01F2EB68(unit);
    func_battle_01F0FC00(env, 1);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btviewer", func_battle_01F0B010);

void func_battle_01F0B0D8(BtUnitWork *uw, BtEnv *env, BtUnit *unit, int d)
{
    func_battle_01F0F598((int) env, (int) unit, d, (int) func_battle_01F0AB98, (int) uw);
}
