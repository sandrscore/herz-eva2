#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/btplay", func_battle_01F06378);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btplay", D_battle_01F65498);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btplay", D_battle_01F654A8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btplay", func_battle_01F064A8);

void func_battle_01F065F0(void)
{
    func_battle_01F4BFF8();
    func_battle_01F49488();
    func_battle_01F48978();
    func_battle_01F47038();
    func_battle_01F36490();
    func_battle_01F49A00();
    func_battle_01F507E8();
    func_battle_01F4F710();
    func_battle_01F317B0();
    func_battle_01F51D50();
    func_battle_01F53278();
    func_battle_01F52C68();
    func_battle_01F55B50();
    func_battle_01F06D50();
}

void func_battle_01F06670(void)
{
    func_battle_01F55BB8();
    func_battle_01F52D70();
    func_battle_01F532D0();
    func_battle_01F51D98();
    func_battle_01F317C0();
    func_battle_01F4F760();
    func_battle_01F50818();
    func_battle_01F49A68();
    func_battle_01F36500();
    func_battle_01F470B8();
    func_battle_01F489F0();
    func_battle_01F49520();
    func_battle_01F4C048();
    func_001382D8();
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btplay", func_battle_01F066F0);

BtUnit *func_battle_01F068A0(BtEnv *env, BtWork *work, int c)
{
    BtUnit *n;

    n = func_battle_01F36558(0x10, 0);
    func_battle_01F375C0(n, func_battle_01F40E88(0x10));
    func_battle_01F375E0(n, func_battle_01F40ED0(0x10));
    func_battle_01F36ED8(n, func_battle_01F40640(&work->xAC));
    func_battle_01F36F28(n, -0x4000);
    func_battle_01F0D788(env, n);
    n->xA8 = func_battle_01F317C8(n);
    return n;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btplay", func_battle_01F06948);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btplay", func_battle_01F069E0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btplay", func_battle_01F06B58);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btplay", func_battle_01F06C18);

void func_battle_01F06D50(void)
{
    hhLightColorRGBSet(func_00139138()->x10, 0.8f, 0.8f, 0.8f);
    func_00139138()->x4 = 0;
    func_00139138()->x8 = 0;
    func_00139138()->xC = 0;
}
