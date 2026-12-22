#include "common.h"
#include "battle.h"

BtUobj *func_battle_01F53A20(void)
{
    func_battle_01F53A68(D_battle_01FE5AB0);
    return D_battle_01FE5AB0;
}

void func_battle_01F53A50(int a)
{
    func_battle_01F53BE8((BtGuideInfo2 *) a);
}

void func_battle_01F53A68(BtUobj *uobj)
{
    HHObject *obj;
    HHObject *obj2;

    uobj->x0 = 0;
    uobj->x4 = NULL;
    obj = hhObjectCreate();
    uobj->xC = obj;
    hhObjectEulerSet(obj, 0x4000, 0, 0);
    func_00122880(uobj->xC, (void (*)(HHObject *, void *)) func_battle_01F53AD8);
    uobj->xC->userparam = uobj;
    obj2 = func_battle_01F53C60();
    uobj->x10 = obj2;
    func_001214E0(obj2, uobj->xC);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btguide", func_battle_01F53AD8);

void func_battle_01F53BE8(BtGuideInfo2 *self)
{
    hhObjectDestroy((HHObject *) self->x10);
    hhObjectDestroy((HHObject *) self->xC);
}

void func_battle_01F53C18(BtUobj *uobj, BtPos *pos)
{
    uobj->x0 = (int) pos;
}

void func_battle_01F53C20(BtUobj *uobj, BtPos *pos)
{
    uobj->x4 = (int) pos;
}

void func_battle_01F53C28(BtUobj *uobj, float f)
{
    *(float *) &uobj->x8 = f;
}

void func_battle_01F53C30(BtUobj *uobj, int b)
{
    func_001213D8((HHObject *) uobj->x10, b);
}

void func_battle_01F53C48(BtUobj *uobj, int b)
{
    func_00123280((HHObject *) uobj->x10, b);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btguide", func_battle_01F53C60);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btguide", func_battle_01F53D50);
