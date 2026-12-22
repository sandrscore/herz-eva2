#include "common.h"
#include "battle.h"

void func_battle_01F3E390(BtUnit *unit)
{
    char n;

    if ((unit->x4 == 2) && ((n = unit->flag[1], ((n & 2) != 0)) || (n & 4))) {
        unit->x20 = (short) D_battle_01F93708;
    }
}
