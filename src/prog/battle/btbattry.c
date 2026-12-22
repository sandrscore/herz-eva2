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

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbattry", func_battle_01F4F838);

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

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbattry", func_battle_01F4FA58);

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
void func_battle_01F4FBA0(BtBattery *arg0, int arg1, int arg2, int arg3)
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

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbattry", func_battle_01F4FE20);
