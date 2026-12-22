#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt47", func_battle_01F1FE48);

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

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt47", func_battle_01F1FFB0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt47", func_battle_01F20000);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt47", func_battle_01F20050);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt47", func_battle_01F200A0);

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

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt47", func_battle_01F201A8);

void func_battle_01F20228(void)
{
    func_0012A340(0, -0x4001);
}

void func_battle_01F20248(void)
{
    func_0012A340(0, -1);
}
