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

HHObject *func_battle_01F52620(BtPos *pos)
{
    HHObject *t = hhObjectCreate();
    HHObject *o = hhObjectGetByID(0xB00700);
    hhObjectGroupMasterSet(o, t);
    func_001214E0(o, t);
    func_00127490(o, 0);
    btObjPosVec(t, pos);
    *(BtPos *) t->scale = *(BtPos *) D_battle_01F640B0;
    t->flags |= 0x440000;
    t->flags = (t->flags & ~0x200000) | ((t->scale[0] != 1.0f || t->scale[1] != 1.0f || t->scale[2] != 1.0f) << 21);
    return t;
}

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

void func_battle_01F527C0(BtUnit *unit)
{
    HHObject *o;
    int i, n;
    func_001433A8("btDomeAtUnit(%p)\n", unit);
    func_battle_01F0E910(unit->xAC, 1, 0x3C);
    o = (HHObject *) func_battle_01F52620(&unit->x60);
    func_battle_01F52740(o);
    func_001213D8(o, 1);
    func_0010FBB0(btFlagGet(unit->flag, 3) ? 0x105C : 0x105B);
    for (i = 0; i <= 120; i++) {
        hhTaskTrans();
        n = func_0014FAA0(0x80, 0, i, 120);
        func_battle_01F36D90(unit, n | (n << 8) | (n << 16) | (n << 24));
    }
    hhObjectDestroy(o);
}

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
