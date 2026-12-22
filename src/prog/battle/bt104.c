#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt104", func_battle_01F48978);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt104", func_battle_01F489F0);

void func_battle_01F48A20(BtUobj *uobj)
{
    func_001BD148(uobj, 0, 0x1C);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt104", func_battle_01F48A40);

void func_battle_01F48C78(Bt104Info *self)
{
    int n;
    int n2;
    int n3;

    n3 = self->x18;
    if (n3 != 0) {
        func_battle_01F498D8((void *) n3);
    }
    n = self->x14;
    if (n != 0) {
        func_battle_01F498D8((void *) n);
    }
    n2 = self->x8;
    if (n2 != 0) {
        hhObjectDestroy((HHObject *) n2);
    }
}

void func_battle_01F48CD8(BtUobj *uobj, HHObject *obj)
{
    BtGaugeInfo3 *info;
    BtGaugeInfo3 *info2;

    if (uobj->x0 & 0x20) {
        func_001214E0(uobj->xC, obj);
        func_001214E0(uobj->x10, obj);
    } else {
        func_001214E0(uobj->x8, obj);
        info2 = uobj->x14;
        if (info2 != NULL) {
            func_battle_01F498F0(info2, obj);
        }
        info = uobj->x18;
        if (info != NULL) {
            func_battle_01F498F0(info, obj);
        }
    }
}

void func_battle_01F48D78(BtUobj *uobj, int b)
{
    func_001525E8(&uobj->x4, b);
    func_battle_01F48DA8(uobj);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt104", func_battle_01F48DA8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt104", func_battle_01F48FD8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt104", func_battle_01F49008);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt104", func_battle_01F49020);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt104", func_battle_01F49058);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt104", func_battle_01F49090);

void func_battle_01F490C8(BtUobj *uobj)
{
    BtGaugeInfo3 *info;
    BtGaugeInfo3 *info2;
    HHObject *obj;
    int n;
    int n2;
    int n3;

    obj = uobj->x8;
    n = uobj->x0 & 1;
    if (obj != NULL) {
        func_001213D8(obj, n);
    }
    info = uobj->x14;
    if (info != NULL) {
        n2 = 0;
        if (n != 0) {
            n2 = (uobj->x0 & 6) == 2;
        }
        func_battle_01F49978((BtGaugeInfo *) info, n2);
    }
    info2 = uobj->x18;
    if (info2 == NULL) {
        return;
    }
    n3 = (n != 0) && (uobj->x0 & 4);
    func_battle_01F49978((BtGaugeInfo *) info2, n3);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt104", func_battle_01F49168);

void func_battle_01F491F8(BtUobj *uobj, int b)
{
    int n;
    int n2;

    func_00123280(uobj->x8, b);
    n2 = uobj->x14;
    if (n2 != 0) {
        func_battle_01F49990((HHObject *) n2, b);
    }
    n = uobj->x18;
    if (n != 0) {
        func_battle_01F49990((HHObject *) n, b);
    }
}

void func_battle_01F49268(int a, int b)
{

}

void func_battle_01F49270(void)
{
    func_battle_01F49488();
    func_battle_01F48978();
    func_battle_01F492A8();
    func_battle_01F489F0();
    func_battle_01F49520();
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt104", func_battle_01F492A8);
