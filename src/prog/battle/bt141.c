#include "common.h"
#include "battle.h"

void func_battle_01F588A8(void)
{
    int n;

    n = 0xC;
    D_battle_01FE5D50 &= 0xFE;
    if (func_battle_01F449A0() == 0xF) {
        n = 0x10;
        D_battle_01FE5D50 |= 1;
    }
    func_00110600(n);
    func_00110780();
}

void func_battle_01F58910(void)
{
    BtEnv *env = (void *) D_battle_01F63440;
    if (!btFlagGet((char *) &D_battle_01FE5D50, 0)) {
        btFlagOn((char *) &D_battle_01FE5D50, 0);
        func_battle_01F0FD40((void *) env);
        func_00110600(0xD);
        func_00110780();
    }
}

void func_battle_01F58968(void)
{
    func_00110600(0x10);
    func_00110780();
    D_battle_01FE5D50 |= 1;
}
