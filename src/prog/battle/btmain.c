#include "common.h"
#include "battle.h"

int func_battle_01F00000(BtMainInfo *self)
{
    int n2;

    func_0011A0D0(1);
    func_battle_01F44868(self);
    func_battle_01F00180();
    n2 = func_battle_01F00058(D_battle_01F632C0);
    func_battle_01F002A8();
    hhTaskSleep(8U);
    return n2;
}
