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

void func_battle_01F31AA8(BtUnitWork *uw, BtUnit *unit)
{
    int c;
    if (uw->x2C == 0) {
        uw->x2C = func_battle_01F31E18(uw);
    }
    uw->x28++;
    func_battle_01F31BF0(uw);
    c = uw->x7D;
    if (uw->x2C != 0 || btFlagGet(unit->flag, 26) || uw->x8 != 0) {
        c = 0x80;
        uw->x2C = 0;
    }
    uw->x40 = unit->x60;
    uw->x30 = uw->x28;
    uw->x50 = (unsigned short) unit->x70;
    if (D_001DC368 & 0x80) {
        c = c < 0x40 ? 0x40 : c;
    }
    func_battle_01F36D90(unit, c | (c << 8) | (c << 16) | (c << 24));
    func_battle_01F36CF0(unit, c != 0);
}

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

static inline int btIsKaworu(BtUnit *u) { return u->x4 == 0x11; }
int func_battle_01F31E18(BtUnitWork *arg0)
{
    BtUnit *self = arg0->x0;
    BtUnit *u;
    float d;
    for (u = self->xAC->x80; u != NULL; u = u->x0) {
        if (u == self) {
            continue;
        }
        if (btFlagGet(u->flag, 3)) {
            d = *(float *) &u->xA8->x2C;
        } else if (btIsKaworu(u)) {
            d = 0.7999999f;
        } else {
            continue;
        }
        if (func_battle_01F40318(&self->x60, &u->x60) < d) {
            return 1;
        }
    }
    return 0;
}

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
