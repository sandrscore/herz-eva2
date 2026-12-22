#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/btstatus", func_battle_01F18C68);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btstatus", func_battle_01F18D30);

int func_battle_01F18E70(float f)
{
    return (int) ((f * 100.0f) + 0.5f);
}

void func_battle_01F18E98(void)
{
    char buf[256];
    int n2;

    n2 = func_0014C5D0(0x4000, 0x4000, 0x13, 8, -1);
    func_0014C6B0(n2, "使徒の耐久力の計算方法\n　%s", func_battle_01F41880(buf));
    func_0014C6B0(n2, "\n使徒の移動速度の計算方法\n　%s", func_battle_01F41AC8(buf));
    func_0014C6B0(n2, "\n使徒のシンクロ率の計算方法\n　%s", func_battle_01F41998(buf));
    func_0014C6B0(n2, "\n使徒の戦力の計算方法\n　%s", func_battle_01F41E38(buf));
    func_0014C7A0(n2);
    func_0014C610(n2);
}
