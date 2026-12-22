#include "common.h"
#include "battle.h"

void func_battle_01F2BF10(BtWork *work)
{
    func_battle_01F58B18();
    func_battle_01F2BF40(work);
    func_battle_01F58B38();
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btangelev", func_battle_01F2BF40);

int func_battle_01F2C168(int a)
{
    int n;
    int n2;

    n = (int) ((func_battle_01F4E370((BtWork *) a) / 3.2f) + 0.5f);
    n2 = (n < 0) ? 0 : n;
    return (n2 >= 8) ? 7 : n2;
}

int func_battle_01F2C1C8(int a)
{
    int n;
    int n2;

    n = (int) ((func_battle_01F4E3A0((BtWork *) a) / 2.7999998f) + 0.5f);
    n2 = (n < 0) ? 0 : n;
    return (n2 >= 0xF) ? 0xE : n2;
}

void func_battle_01F2C228(void)
{
    Event ev;

    if (func_00167FA0(4) != 0) {
        func_battle_01F15F58();
        ev.x4 = 0x10;
        func_battle_01F2C400(&ev, 0x100);
        func_battle_01F15FC0();
    }
}

void func_battle_01F2C270(BtAngelevInfo *self, int b)
{
    self->x4 = 0;
}

void func_battle_01F2C278(BtAngelevInfo2 *self, int b)
{
    self->x4 = 0xF;
}

void func_battle_01F2C288(BtAngelevInfo3 *self, int b)
{
    self->x4 = 1;
}

void func_battle_01F2C298(BtAngelevInfo4 *self, int b)
{
    self->x4 = 2;
}

void func_battle_01F2C2A8(BtAngelevInfo5 *self, BtWork *work)
{
    int n;
    int n2;

    self->x4 = 3;
    if (func_battle_01F08AE0(NULL) < 2) {
        n2 = 0xC;
        work->xD4 = 3;
        self->x10 = n2;
        return;
    }
    func_battle_01F085C8(work);
    n = func_00152BC8(work->x14[0]);
    if (((int) (n + func_00152BC8(work->x14[1])) / 2) < 0x1E) {
        work->xD4 = 3;
        self->x10 = 0xD;
        return;
    }
    self->x24 = work->x14[0];
    self->x10 = 0xB;
    self->x28 = work->x14[1];
}

void func_battle_01F2C368(BtAngelevInfo6 *self, int b)
{
    self->x4 = 4;
}

void func_battle_01F2C378(BtAngelevInfo7 *self, int b)
{
    self->x4 = 5;
}

void func_battle_01F2C388(BtAngelevInfo8 *self, int b)
{
    self->x4 = 6;
}

void func_battle_01F2C398(BtAngelevInfo9 *self, int b)
{
    self->x4 = 7;
}

void func_battle_01F2C3A8(BtAngelevInfo10 *self, int b)
{
    self->x4 = 9;
}

void func_battle_01F2C3B8(BtAngelevInfo11 *self, int b)
{
    self->x4 = 0xA;
}

void func_battle_01F2C3C8(BtAngelevInfo12 *self, int b)
{
    self->x4 = 0xB;
}

void func_battle_01F2C3D8(BtAngelevInfo13 *self, int b)
{
    self->x4 = 0xC;
}

void func_battle_01F2C3E8(int a)
{
    func_battle_01F2C400((BtEvent1Info *) a, 0x70);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btangelev", func_battle_01F2C400);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btangelev", func_battle_01F2C4B0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btangelev", func_battle_01F2C5B8);
