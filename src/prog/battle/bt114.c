#include "common.h"
#include "battle.h"

void func_battle_01F50740(void)
{
    D_battle_01FE2148 = NULL;
}

void func_battle_01F50750(void)
{
    func_battle_01F507A8();
}

void func_battle_01F50768(void)
{
    HHObject **p = (HHObject **) &D_battle_01FE2148;
    *p = func_00152B40(1, 0x3C);
    func_001213D8(*p, 1);
}

void func_battle_01F507A8(void)
{
    if (D_battle_01FE2148 != NULL) {
        hhObjectDestroy(D_battle_01FE2148);
        D_battle_01FE2148 = NULL;
    }
}
