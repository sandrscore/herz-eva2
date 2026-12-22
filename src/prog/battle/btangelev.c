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

void func_battle_01F2C400(Event *ev, int b)
{
    int arg[20];
    int out[8];
    BtEnv *e = D_battle_01F63440;
    BtWork *w = D_battle_01F632C0;
    func_00182E78((GmEventArg *) arg, 0);
    ev->x0 = 6;
    ev->xC = (int) arg;
    e->x208 = w;
    func_battle_01F20268(&e->x22C, e);
    func_battle_01F20288((BtEnv *) &e->x22C, b);
    ev->x4C = (int) func_battle_01F202B8;
    ev->x50 = &e->x22C;
    func_battle_01F58F68(ev, out);
    func_battle_01F20280((int) &e->x22C);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btangelev", func_battle_01F2C4B0);

void func_battle_01F2C5B8(BtAngelevInfo14 *self)
{
    int cur = 0;
    int m = func_0014DAB0(0x4000, 0x4000, 0xC, 5, -1);
    while (1) {
        func_0014E3C0(m);
        func_0014DD50(m, "エリア１:%s", func_battle_01F56DE8(self->x34));
        func_0014DD50(m, "エリア２:%s", func_001527C8(self->x38));
        func_0014DD50(m, "使徒番号:%d", self->x2C);
        func_0014DD50(m, "パイロット１:%s", func_battle_01F560E0(self->x24));
        func_0014DD50(m, "パイロット２:%s", func_battle_01F560E0(self->x28));
        cur = func_0014DDF8(m, cur);
        if (cur < 0) {
            break;
        }
        switch (cur) {
        case 0:
            if (++self->x34 >= 8) {
                self->x34 = 0;
            }
            break;
        case 1:
            if (++self->x38 >= 16) {
                self->x38 = 1;
            }
            break;
        case 2:
            if (++self->x2C >= 20) {
                self->x2C = 3;
            }
            break;
        case 3:
            self->x24 = func_battle_01F43150(self->x24);
            break;
        case 4:
            self->x28 = func_battle_01F43150(self->x28);
            break;
        }
    }
    func_0014DC50(m);
}
