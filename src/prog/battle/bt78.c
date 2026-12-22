#include "common.h"
#include "battle.h"

typedef struct { long l[22]; } Uc;
int func_battle_01F381F0(BtUnit *arg0, BtUnit *arg1, int arg2)
{
    Uc a = *(Uc *) arg0;
    Uc b = *(Uc *) arg1;
    func_battle_01F382B8((void *) &a, (void *) &b, arg2);
    return ((BtUnit *) &b)->x20 == 0;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt78", func_battle_01F382B8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt78", func_battle_01F38468);

void func_battle_01F384E8(BtUnit *unit, int b)
{
    int i, n;
    for (i = 0; i <= b; i++) {
        hhTaskTrans();
        if (func_battle_01F42DD8() != 0) {
            i = b;
        }
        n = func_0014FAA0(0x80, 0, i, b);
        func_battle_01F36D90(unit, n | (n << 8) | (n << 16) | (n << 24));
        func_battle_01F36CF0(unit, n != 0);
    }
}

void func_battle_01F38598(BtUnit *unit, int b)
{
    int i, n;
    for (i = 0; i <= b; i++) {
        hhTaskTrans();
        if (func_battle_01F42DD8() != 0) {
            i = b;
        }
        n = func_0014FAA0(0, 0x80, i, b);
        func_battle_01F36D90(unit, (((n | (n << 8)) | (n << 16)) | (n << 24)));
        func_battle_01F36CF0(unit, n != 0);
    }
}
