#include "common.h"
#include "battle.h"

void func_battle_01F52570(HHObject *obj, int b)
{
    int buf[4];

    if (obj != NULL) {
        buf[0] = b;
        func_00122D88(obj, 0x4C44U, (void (*)(HHObject *, void *)) func_battle_01F525A8, buf);
    }
}

void func_battle_01F525A8(HHObject *obj, int *p)
{
    GM_NO_SIBCALL(obj);
    func_001349D0(obj, *p);
}

void func_battle_01F525C8(void)
{
    D_battle_01FE59E8 = hhFileArchiveLoad("btldemo/dome.har");
}

void func_battle_01F525F0(void)
{
    func_00114F88(D_battle_01FE59E8);
}

void func_battle_01F52610(int a)
{

}

void func_battle_01F52618(void)
{

}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdome", func_battle_01F52620);

void func_battle_01F52740(HHObject *obj)
{
    func_001229B8(obj, 8, 8);
    func_00127648(obj);
}

int func_battle_01F52770(HHObject *obj)
{
    return func_00122A38(obj)->flags & 1;
}

void func_battle_01F52798(BtUnit *unit)
{
    func_battle_01F527C0(unit);
    func_battle_01F528A0(unit);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdome", func_battle_01F527C0);

void func_battle_01F528A0(BtUnit *unit)
{
    func_battle_01F0E910(unit->xAC, 0, 0x3C);
}

void func_battle_01F528C0(void)
{
    if (func_battle_01F3E770(8) != 0) {
        func_battle_01F52798(D_battle_01F634DC);
    }
}
