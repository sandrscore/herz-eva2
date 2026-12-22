#include "common.h"
#include "battle.h"

struct Dem { int id; char c[4]; };
int func_battle_01F28AA0(int arg0, BtUnit *arg1, BtPos *arg2)
{
    int i;
    struct Dem *d = (struct Dem *) D_battle_01F60410;
    for (i = 0; i < 0x21; i++, d++) {
        if (d->id == arg0) {
            goto found;
        }
    }
    return 0;
found:
    for (i = 0; i < 4; i++) {
        if (func_battle_01F28B58(d->c[i], (int) arg1, (void *) arg2) != 0) {
            return 1;
        }
    }
    return 0;
}

int func_battle_01F28B58(int a, int b, BtUnit *unit)
{
    switch (a) {
    default:
        func_001051D0("btdemoc.c", 0x71, "0");
    case 0:
        return 0;
    case 1:
        return unit->x4 == 8;
    case 2:
        return btFlagGet(unit->flag, 12);
    case 3:
        return btFlagGet(unit->flag, 9);
    case 4:
        return unit->x40 == 0xA || unit->x40 == 0xB;
    case 5:
        return unit->x4 == 9;
    }
}
