#include "common.h"
#include "battle.h"

void func_battle_01F320E0(BtUnitWork *uw, int b)
{
    int i;
    int sum = 0;
    char *p;
    uw->x94 = func_battle_01F3FD58(b, D_battle_01F61580, 0xA0, 0x10);
    uw->x9C = 0;
    uw->xA0 = 0x4000;
    p = (char *) uw->x94 + 8;
    for (i = 0; i < 7; i++) {
        if (p[i] == 0) {
            func_001433A8("%sの移動方向の確率分布に0あり", func_battle_01F566B0(b));
        }
        sum += p[i];
    }
    if (sum != 0x20) {
        func_001433A8("%sの移動方向の確率分布の和が%dになりません", func_battle_01F566B0(b), 0x20);
    }
}
