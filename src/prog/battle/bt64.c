#include "common.h"
#include "battle.h"

void func_battle_01F32080(BtUnitWork *uw, BtUnit *unit)
{
    int n;
    int n2;

    n = uw->xCC;
    n2 = n - 1;
    if (n != 0) {
        uw->xCC = n2;
        if (n2 == 0) {
            unit->x48 = unit->x44;
        }
    }
}

void func_battle_01F320A8(BtUnitWork *uw, int b)
{
    BtUnit *unit;
    int n;

    n = uw->xCC + b;
    uw->xCC = n;
    if (n >= 0xF1) {
        uw->xCC = 0xF0;
    }
    unit = uw->x0;
    unit->x48 = unit->x44 * 0.125f;
}
