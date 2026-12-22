#include "common.h"
#include "battle.h"

void func_battle_01F3E350(BtUnit *unit)
{
    if (func_battle_01F591B0(unit->x4) != 0) {
        btFlagOn(unit->flag, 11);
    }
}
