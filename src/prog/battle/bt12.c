#include "common.h"
#include "battle.h"

void func_battle_01F0C430(void)
{
    int r = func_battle_01F0C558();
    int n;
    if (func_battle_01F44AB0() != 0 && func_00166C40(1) != 0) {
        func_00183268(0x1000);
        func_001382D8();
        func_00182F08(1);
        func_00182988(r);
        func_battle_01F44CF0(0);
    } else {
        func_battle_01F44CF0(func_00182988(r));
    }
    if (func_battle_01F44AB0() != 0) {
        n = func_0015D150(2);
        n = n - func_0015D170(2);
        func_0015D1E0(2, n * 3 / 4);
    }
}

void func_battle_01F0C510(void)
{
    func_0015AAB8(func_0015ABD0() + 0x5A0);
    func_battle_01F44CF0(1);
    func_00182A60();
}

void func_battle_01F0C540(void)
{
    func_battle_01F0C430();
}

int func_battle_01F0C558(void)
{
    if (func_battle_01F44AB0() != 0) {
        return 1;
    }
    if (func_battle_01F44AF0() != 0) {
        return 1;
    }
    return func_00182958(func_battle_01F44958());
}
