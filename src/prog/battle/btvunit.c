#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/btvunit", func_battle_01F51910);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btvunit", func_battle_01F51A48);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btvunit", func_battle_01F51A98);

void func_battle_01F51AD8(BtVunitInfo *self, int b)
{
    func_00123280((HHObject *) self->x10, b);
    func_00123280((HHObject *) self->x14, b);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btvunit", func_battle_01F51B18);

int func_battle_01F51CA8(int a)
{
    switch (a) {
    case 3:
        return 7;
    case 4:
        return 8;
    case 7:
        return 9;
    case 8:
        return 0xA;
    case 9:
        return 0xB;
    case 10:
        return 0xC;
    default:
        return -1;
    }
}

void func_battle_01F51D08(BtVunitInfo3 *self)
{
    BtVunitInfo2 *info;
    short n;

    info = self->x18;
    if (info != NULL) {
        n = info->x20;
        if (self->x1C != n) {
            self->x1C = (int) n;
            hhTextPrintf((HHObject *) self->x14, "%l%3d", n);
        }
    }
}
