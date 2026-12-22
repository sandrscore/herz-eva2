#include "common.h"
#include "battle.h"

void func_battle_01F317B0(void)
{
    D_battle_01F7B650 = 0;
}

void func_battle_01F317C0(void)
{

}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btunitwk", func_battle_01F317C8);

void func_battle_01F31910(BtSimulaInfo *self)
{
    ((void (*)()) self->x110)();
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btunitwk", func_battle_01F31930);

void func_battle_01F31A90(BtUnitWork *uw)
{
    func_battle_01F35E20((int) &uw->x4);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btunitwk", func_battle_01F31AA8);

void func_battle_01F31BA8(BtUnitWork *uw)
{
    int n;

    uw->x7C = 0;
    n = func_battle_01F41C20();
    uw->x84 = 0;
    uw->x7D = 0;
    uw->x88 = n;
    uw->x80 = (int) (n + ((unsigned int) n >> 0x1F)) >> 1;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btunitwk", func_battle_01F31BF0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btunitwk", func_battle_01F31C78);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btunitwk", func_battle_01F31E18);

int func_battle_01F31EC0(int a)
{
    return 1;
}

BtUnit *func_battle_01F31EC8(BtUnitWork *uw)
{
    BtUnit *u = (BtUnit *) uw->xAC;
    if (u != NULL) {
        if (!btFlagGet(u->flag, 2) || (u->x4 == 0x15 && func_battle_01F3DF90(u) != 0)) {
            func_battle_01F31F38(uw);
            u = NULL;
        }
    }
    return u;
}

void func_battle_01F31F38(BtUnitWork *uw)
{
    uw->xAC = NULL;
    uw->xA8 = 0;
}

void func_battle_01F31F48(BtAngel *angel, int b, int c)
{
    angel->xC8 = b;
    angel->xC4 = c;
    angel->xBC = angel->xB8;
    angel->xC0 = 0;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btunitwk", func_battle_01F31F60);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btunitwk", func_battle_01F31FF0);

void func_battle_01F32068(BtUnitWork *uw)
{
    BtUnit *unit;

    unit = uw->x0;
    uw->xCC = 0;
    unit->x48 = unit->x44;
}
