#include "common.h"
#include "battle.h"

void func_battle_01F32E68(BtUnit *unit, int b)
{
    int n;
    void *t;
    if (D_001DC368 & 0x800) {
        return;
    }
    if (unit->x90 == 0) {
        if (func_battle_01F40318(&unit->x60, (BtPos *) (b + 0x60)) < unit->x74->x4) {
            n = (int) func_battle_01F40A50(0x28);
            t = (void *) func_battle_01F55C00(unit, b);
            if (t != NULL) {
                func_battle_01F372C8(unit, ((short *) n)[8]);
                func_battle_01F0FFC0(unit->xAC, t);
            }
        }
    } else {
        unit->x92++;
        if (unit->x92 >= unit->x90) {
            unit->x90 = 0;
        }
    }
}
