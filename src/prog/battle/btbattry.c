#include "common.h"
#include "battle.h"

void func_battle_01F4F710(void)
{
    void *ret_3;
    HHTex *ret_0;
    ret_0 = func_00130BF8((char *) D_battle_01F642F0, 0);
    D_battle_01FE20A8 = ret_0;
    ret_3 = func_battle_01F407F0((int) D_battle_01F642F0);
    D_battle_01FE20AC = ret_3;
    D_battle_01FE2128 = 0;
}

void func_battle_01F4F760(void)
{
    func_00116708((HHFontSet *) D_battle_01FE20AC);
    func_00130728((HHTex *) D_battle_01FE20A8);
}

struct Bat { int x[10]; };
BtSimulaInfo *func_battle_01F4F790(BtUnit *arg0)
{
    struct Bat *b;
    if (D_battle_01FE2128 >= 3) {
        func_001051D0("btbattry.c", 0x5A, "bt_battery_num<btBATTERY_SIZE");
    }
    b = &((struct Bat *) D_battle_01FE20B0)[D_battle_01FE2128++];
    func_battle_01F4F838((BtBattery *) b, arg0);
    return (BtSimulaInfo *) b;
}

void func_battle_01F4F820(int a)
{
    func_battle_01F4FA10((BtBattery *) a);
}

void func_battle_01F4F838(BtBattery *battery, BtUnit *unit)
{
    struct Row { int x0, x4; short x8, xA; } *r;
    HHObject *o;
    HHObject *a, *b, *c, *p;
    int id = unit->x4;
    if (unit->x8 != 0) {
        id = 0x22;
    }
    r = (struct Row *) func_battle_01F3FD58(id, D_battle_01F63F10, 0x48, 0xC);
    a = (HHObject *) func_battle_01F573A0(0x67, (int) D_battle_01F642C0, 0);
    btObjPosSet(a, 352.0f, 60.0f);
    battery->x0 = a;
    battery->x24 = 0x17C - func_battle_01F57538(a);
    battery->x4 = o = (HHObject *) func_battle_01F573A0(0x66, r->x4, r->x8);
    func_battle_01F59368(o, battery->x0);
    btObjPosSet(battery->x4, r->xA, 0.0f);
    battery->x8 = b = (HHObject *) func_00132968(D_battle_01FE20AC, 5, 1, 0x66);
    func_battle_01F59368(b, battery->x0);
    btObjPosSet(battery->x8, 50.0f, 20.0f);
    battery->xC = c = (HHObject *) func_00132968(D_battle_01FE20AC, 2, 1, 0x66);
    func_battle_01F59368(c, battery->x0);
    p = battery->xC;
    btObjScaleSet(p, 0.5f, 0.5f, 0.5f);
    btObjPosSet(p, 120.0f, 20.0f);
    battery->x10 = func_battle_01F41C98();
    battery->x14 = -1;
    battery->x18 = 0;
    battery->x20 = 0;
}

void func_battle_01F4FA10(BtBattery *battery)
{
    hhObjectDestroy(battery->x0);
}

void func_battle_01F4FA28(BtBattery *battery, int b)
{
    func_001213D8(battery->x0, b);
}

void func_battle_01F4FA40(BtBattery *battery, int b)
{
    func_00123280(battery->x0, b);
}

void func_battle_01F4FA58(BtBattery *battery, int b2)
{
    int a, b, c, n;
    if (battery->x20 == 0) {
        if (battery->x14 == battery->x10) {
            goto end;
        }
        battery->x14 = battery->x10;
    }
    c = battery->x14 * 0x14;
    n = c / 100;
    c %= 100;
    a = n / 60;
    b = n % 60;
    if (a != 0 && b != 0) {
        c = func_0010CC00(100);
    }
    if (a >= 10) {
        a = 9;
        b = 59;
        c = 99;
    }
    hhTextPrintf((HHObject *) battery->x8, "%l%d:%02d", a, b);
    hhTextPrintf((HHObject *) battery->xC, "%l%02d", c);
end:
    func_battle_01F4FBA0(battery);
}

void func_battle_01F4FB60(BtBattery *battery)
{
    battery->x18 = 1;
}

int func_battle_01F4FB70(BtBattery *battery)
{
    return battery->x18 == 0;
}

void func_battle_01F4FB80(BtBattery *battery)
{
    battery->x18 = 3;
}

int func_battle_01F4FB90(BtBattery *battery)
{
    return battery->x18 == 0;
}

static inline void btObjPosX(HHObject *o, float x)
{
    o->pos[0] = x;
    o->flags |= 0x440000;
}
void func_battle_01F4FBA0(BtBattery *arg0)
{
    switch (arg0->x18) {
    default:
        func_001051D0("btbattry.c", 0x104, "0");
        return;
    case 0:
        break;
    case 1:
        func_battle_01F4FA28(arg0, 1);
        arg0->x18 = 2;
        arg0->x1A = 0;
    case 2:
        btObjPosX(arg0->x0, func_0014FAF8(0x20A, 0x160, arg0->x1A, 0x1E));
        arg0->x1A++;
        if (arg0->x1A > 0x1E) {
            arg0->x18 = 0;
        }
        break;
    case 3:
        arg0->x18 = 4;
        arg0->x1A = 0;
    case 4:
        btObjPosX(arg0->x0, func_0014FB68(0x160, 0x20A, arg0->x1A, 0x1E));
        arg0->x1A++;
        if (arg0->x1A > 0x1E) {
            arg0->x18 = 0;
            func_battle_01F4FA28(arg0, 0);
        }
        break;
    }
}

void func_battle_01F4FCE8(BtBattery *battery, int b)
{
    HHObject *obj;
    int n;

    n = 0x3C;
    if (b != 0) {
        n = battery->x24;
    }
    obj = battery->x0;
    obj->pos[1] = (float) n;
    obj->flags |= 0x440000;
}

void func_battle_01F4FD18(BtBattery *battery, int b)
{
    HHObject *obj;

    obj = battery->x0;
    obj->pos[0] = 352.0f;
    obj->flags |= 0x440000;
    func_battle_01F4FCE8(battery, b);
    func_battle_01F4FA28(battery, 1);
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btbattry", D_battle_01F759B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btbattry", D_battle_01F759C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btbattry", D_battle_01F759C8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btbattry", D_battle_01F759D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btbattry", D_battle_01F759D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btbattry", D_battle_01F759E0);

void func_battle_01F4FD68(void)
{
    int b[12];
    int e[44];
    int i = 0;
    e[2] = 0;
    while (1) {
        i = func_0015B628((char **) D_battle_01F63F58, 0x4000, 0x4000, i);
        switch (i) {
        case 0:
            e[1] = 1;
            break;
        case 1:
            e[1] = 2;
            break;
        case 2:
            e[1] = 3;
            break;
        case 3:
            e[1] = 4;
            break;
        case 4:
            e[1] = 5;
            break;
        case 5:
            e[1] = 0x22;
            break;
        default:
            return;
        }
        func_battle_01F065F0();
        func_battle_01F4FE20((BtBattery *) b, (int) e);
        func_battle_01F06670();
    }
}

static inline int menuPad(void)
{
    hhTaskTrans();
    func_001137C8(2, 0xA, "X button ... Escape");
    func_001137C8(2, 0xB, "L1,R1    ... Number Inc,Dec");
    func_001137C8(2, 0xC, "Rup button ... Frame In");
    func_001137C8(2, 0xD, "Rlf Button ... Frame Out");
    return func_battle_01F3E770(0xDC);
}
void func_battle_01F4FE20(BtBattery *arg0, int arg1)
{
    int k;
    func_battle_01F4F838(arg0, (BtUnit *) arg1);
    arg0->x20 = 1;
    arg0->x14 = 0x5DC;
    func_battle_01F4FA28(arg0, 1);
    while (!((k = menuPad()) & 0x40)) {
        if (k & 0x10) {
            func_battle_01F4FB60(arg0);
        }
        if (k & 0x80) {
            func_battle_01F4FB80(arg0);
        }
        if (k & 4) {
            arg0->x14--;
        }
        if (k & 8) {
            arg0->x14++;
        }
        func_battle_01F4FA58(arg0, (int) D_battle_01F63440);
    }
    func_battle_01F4FA10(arg0);
}
