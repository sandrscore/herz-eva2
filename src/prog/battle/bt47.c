#include "common.h"
#include "battle.h"

int func_battle_01F1FE48(BtWork *work)
{
    if (!(((D_001DC368 & 0x40000000) || (func_battle_01F44AF0() != 0)) && (func_00164CA0(0xA1D) == 0))) {
    } else {
        func_00164C18(0xA1D, 1);
        work->x0 |= 0x10;
        func_battle_01F58B18();
        func_battle_01F20190(1);
    }
}

void func_battle_01F1FEC0(BtWork *work)
{
    char n;

    n = work->x0;
    if (n & 0x10) {
        if (!(n & 0x20)) {
            work->x0 = (unsigned char) work->x0 | 0x20;
            func_battle_01F20190(2);
        }
    }
}

void func_battle_01F1FF10(BtWork *work)
{
    char n;

    n = work->x0;
    if (n & 0x10) {
        if (!(n & 0x40)) {
            work->x0 = (unsigned char) work->x0 | 0x40;
            func_battle_01F20190(3);
        }
    }
}

void func_battle_01F1FF60(BtWork *work)
{
    char n;

    n = work->x0;
    if (n & 0x10) {
        if (!(n & 0x80)) {
            work->x0 = (unsigned char) work->x0 | 0x80;
            func_battle_01F20190(4);
        }
    }
}

void func_battle_01F1FFB0(void *p)
{
    if (btFlagGet((char *) p, 4) && !btFlagGet((char *) p + 1, 0)) {
        btFlagOn((char *) p + 1, 0);
        func_battle_01F20190(5);
    }
}

void func_battle_01F20000(void *p)
{
    if (btFlagGet((char *) p, 4) && !btFlagGet((char *) p + 1, 1)) {
        btFlagOn((char *) p + 1, 1);
        func_battle_01F20190(6);
    }
}

void func_battle_01F20050(void *p)
{
    if (btFlagGet((char *) p, 4) && !btFlagGet((char *) p + 1, 2)) {
        btFlagOn((char *) p + 1, 2);
        func_battle_01F20190(7);
    }
}

int func_battle_01F200A0(BtWork *work)
{
    if (btFlagGet(&work->x0, 4)) {
        if (!btFlagGet(&work->x0, 8) || !btFlagGet(&work->x0, 9) || !btFlagGet(&work->x0, 10)) {
            func_battle_01F20190(9);
            return 1;
        }
        if (!btFlagGet(&work->x0, 11)) {
            btFlagOn(&work->x0, 11);
            func_battle_01F20190(10);
        }
    }
    return 0;
}

void func_battle_01F20120(void)
{
    func_battle_01F20190(8);
}

void func_battle_01F20138(BtWork *work)
{
    func_battle_01F201A8(0xB, btFlagGet(&work->x3, 2));
    work->x3 |= 4;
}

void func_battle_01F20178(void)
{
    func_battle_01F20190(0xC);
}

void func_battle_01F20190(int a)
{
    func_battle_01F201A8(a, 0);
}

void func_battle_01F201A8(int a, int b)
{
    Event ev;
    int out[8];
    int arg[20];
    ev.x0 = 3;
    ev.x4 = a;
    func_00182E78((GmEventArg *) arg, 0);
    *(int **) &ev.xC = arg;
    if (func_battle_01F44B80() != 0 || b != 0) {
        ev.x18 = 0x22;
    } else {
        ev.x18 = 0;
    }
    func_battle_01F20228();
    func_battle_01F58F68(&ev, out);
    func_battle_01F20248();
}

void func_battle_01F20228(void)
{
    func_0012A340(0, -0x4001);
}

void func_battle_01F20248(void)
{
    func_0012A340(0, -1);
}
