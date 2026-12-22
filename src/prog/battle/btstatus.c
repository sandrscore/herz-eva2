#include "common.h"
#include "battle.h"

void func_battle_01F18C68(void)
{
    int n;
    int n2;
    int n3;
    int n4;

    n3 = 1;
    n4 = 0;
    n2 = func_0014DAB0(0x4000, 0x4000, 0xC, 8, -1);
    while (1) {
        if (n3 >= (D_001DC958 + 1)) {
            break;
        }
        n = n3;
        n3 += 1;
        func_0014DCB0(n2, func_battle_01F566B0(n));
    }
loop2:
    n4 = func_0014DDF8(n2, n4);
    if (n4 >= 0) {
        func_0014E4A0(n2);
        func_battle_01F18D30(n4 + 1);
        func_0014E438(n2);
        goto loop2;
    }
    func_0014DC50(n2);
}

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
