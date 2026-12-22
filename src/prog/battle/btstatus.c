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

void func_battle_01F18D30(int a)
{
    struct Ud { int x0; float x4; float x8; int xC, x10, x14, x18; short x1C, x1E; } *s = (struct Ud *) func_0015CDC8(a);
    void *w = func_0014C5D0(0x4000, 0x4000, 0xC, 0xA, -1);
    func_0014C6B0(w, "%s", func_battle_01F566B0(a));
    func_0014C6B0(w, "\n耐久力　　　:%3d", s->x0);
    func_0014C6B0(w, "\nヘイフリック:%3d％", func_battle_01F18E70(s->x4));
    func_0014C6B0(w, "\nシンクロ率　:%3d％", func_battle_01F18E70(s->x8));
    func_0014C6B0(w, "\nＡＴＦ　　　:%3d", s->xC);
    func_0014C6B0(w, "\n中和レンジ　:%3d", s->x10);
    func_0014C6B0(w, "\n移動速度　　:%3d", s->x14);
    func_0014C6B0(w, "\n旋回速度　　:%3d", s->x18);
    func_0014C6B0(w, "\n戦力　　　　:%3d", s->x1C);
    func_0014C6B0(w, "\nダメージ配分:%3d", s->x1E);
    func_0014C7A0(w);
    func_0014C610(w);
}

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
