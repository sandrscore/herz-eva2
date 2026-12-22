#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt12", func_battle_01F0C430);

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
