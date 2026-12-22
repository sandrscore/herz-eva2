#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt72", func_battle_01F358F0);

int func_battle_01F35990(BtUnit *unit)
{
    int n2;

    if (func_00159D20() == 5) {
        return 0;
    }
    n2 = func_00167FA0(5);
    if (n2 != 0) {
        n2 = func_battle_01F13888(unit);
        if (n2 != 0) {
            n2 = func_battle_01F35A08();
            if (n2 != 0) {
                func_battle_01F13A88(unit);
                n2 = 1;
            }
        }
    }
    return n2;
}

int func_battle_01F35A08(void)
{
    return func_0010CC00(func_0015CB38() + 3) < 2;
}
