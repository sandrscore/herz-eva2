#include "common.h"
#include "battle.h"

int func_battle_01F38190(BtUnit *unit, BtPos *pos)
{
    if (unit->x9C != NULL) {
        if (func_battle_01F50F58(unit->x9C, pos->x, pos->z) != 0) {
            return 1;
        }
    }
    func_battle_01F36ED8(unit, pos);
    return 0;
}
