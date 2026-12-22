#include "common.h"
#include "battle.h"

void func_battle_01F521A0(void)
{
    D_battle_01FE59E4 = hhFileArchiveLoad("btldemo/cross.har");
}

void func_battle_01F521C8(void)
{
    func_00114F88(D_battle_01FE59E4);
}

void func_battle_01F521E8(void)
{

}

void func_battle_01F521F0(void)
{

}

HHObject *func_battle_01F521F8(BtPos *pos)
{
    HHObject *g = hhObjectCreate();
    HHObject *o = hhObjectGetByID(0xB00600);
    hhObjectGroupMasterSet(o, g);
    func_001214E0(o, g);
    func_00127490(o, 0);
    func_0011E130((HHModel *) o, 0, NULL);
    func_0011E130((HHModel *) o, 1, NULL);
    func_0011E130((HHModel *) o, 2, NULL);
    func_0011E130((HHModel *) o, 3, NULL);
    btObjPosVec(g, pos);
    *(BtPos *) g->scale = *(BtPos *) D_battle_01F640A0;
    g->flags |= 0x440000;
    g->flags = (g->flags & 0xFFDFFFFF) | ((g->scale[0] != 1.0f || g->scale[1] != 1.0f || g->scale[2] != 1.0f) << 21);
    return g;
}

void func_battle_01F52358(HHObject *obj)
{
    func_001229B8(obj, 8, 8);
    func_00127648(obj);
}

int func_battle_01F52388(HHObject *obj)
{
    return func_00122A38(obj)->flags & 1;
}

void func_battle_01F523B0(BtUnit *unit)
{
    func_battle_01F523D8(unit);
    func_battle_01F524F8(unit);
}

void func_battle_01F523D8(BtUnit *unit)
{
    HHObject *o;
    void *t = hhTaskMake(func_battle_01F524C8, 0xA);
    int i, n;
    hhTaskSleep(10);
    o = (HHObject *) func_battle_01F521F8(&unit->x60);
    func_battle_01F52358(o);
    func_001213D8(o, 1);
    func_0010FBB0(btFlagGet(unit->flag, 3) ? 0x105C : 0x105B);
    for (i = 0; i <= 180; i++) {
        hhTaskTrans();
        n = func_0014FAA0(0x80, 0, i, 180);
        func_battle_01F36D90(unit, n | (n << 8) | (n << 16) | (n << 24));
    }
    hhObjectDestroy(o);
    hhTaskKill(t);
}

void func_battle_01F524C8(void)
{
    func_battle_01F0E910(D_battle_01F63440, 1, 0x5A);
    hhTaskSleep(0xFFFFU);
}

void func_battle_01F524F8(BtUnit *unit)
{
    func_battle_01F0E910(unit->xAC, 0, 0x3C);
}

void func_battle_01F52518(void)
{
    if (func_battle_01F3E770(8) != 0) {
        func_battle_01F52A98(D_battle_01F63440->x9C);
        hhTaskSleep(0x14U);
        func_battle_01F523B0(D_battle_01F63440->x9C);
    }
}
