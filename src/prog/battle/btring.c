#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/btring", func_battle_01F57E80);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btring", func_battle_01F57ED0);

void func_battle_01F58270(HHObject *obj, int b, int c, int d)
{
    hhPrimAddFLine(obj, b, c, b, c, d);
}

void func_battle_01F58290(BtRingInfo *self, char *buf)
{
    int n;

    n = self->xE4->xC;
    if (n != 0) {
        func_0014B1E0((void *) n, buf);
    }
}

void func_battle_01F582C8(int a, char *buf)
{
    func_001623E0(a, 0, 0, 0, buf);
}

void func_battle_01F582F0(int a, char *fmt, ...)
{
    hh_va_list ap;
    __builtin_stdarg_start(ap, fmt);
    func_001C0FC8((char *) D_battle_01FE5C50, fmt, ap);
    func_001623E0(a, 0, 0, 0, (char *) D_battle_01FE5C50);
}

void func_battle_01F58380(int a, BtImInfo *self, ...)
{
    hh_va_list ap;
    __builtin_stdarg_start(ap, self);
    func_001C0FC8((char *) D_battle_01FE5C50, (char *) (self + 2), ap);
    func_00161830(a);
    func_00161C08(self->x0);
    func_00162210(a, 0, 0, 0, (char *) D_battle_01FE5C50, self->x0);
    func_00161928();
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btring", func_battle_01F58438);

int func_battle_01F58510(int a)
{
    switch (a) {
    default:
        return a;
    case 1:
        return 0x3E;
    case 2:
        return 0x41;
    case 3:
        return 0x43;
    case 13:
        return 0x45;
    case 15:
        return 0x46;
    }
}
