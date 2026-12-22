#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/btisrafe", func_battle_01F35A30);

void func_battle_01F35AB8(int *p, BtWork *work)
{
    if (func_battle_01F44B80() == 0) {
        return;
    }
    if (*p == work->x8) {
        *p = 0x22;
    }
}

void func_battle_01F35B08(UnitData *p, int b, int c)
{
    UnitData *ptr;
    UnitData *ptr2;
    unsigned int n;
    unsigned int n2;

    ptr = func_0015CDC8(b);
    ptr2 = func_0015CDC8(c);
    n2 = ptr->x0 + ptr2->x0;
    p->x0 = (int) (n2 + (n2 >> 0x1F)) >> 1;
    n = ptr->x14 + ptr2->x14;
    p->x4 = (ptr->x4 + ptr2->x4) * 0.5f;
    p->x14 = (int) (n + (n >> 0x1F)) >> 1;
    p->x18 = (int) (ptr->x18 + ptr2->x18) / 2;
}

void func_battle_01F35BC0(BtUnit *unit)
{
    int n;

    D_battle_01F7B658->x0 = func_0015D170(unit->x4);
    n = func_0015D170(unit->x8);
    D_battle_01F7B658->x4 = n;
    unit->x20 = (short) ((int) (D_battle_01F7B658->x0 + n + 1) / 2);
}

int func_battle_01F35C28(BtUnit *unit)
{
    BtEnv *env;
    int n;
    int n2;
    int n3;

    if (func_battle_01F449A0() == 9) {
        n2 = unit->x1E - unit->x20;
        env = unit->xAC;
        n = (int) (n2 * D_battle_01F7B658->x0) / (int) (D_battle_01F7B658->x0 + D_battle_01F7B658->x4);
        n3 = n2 - n;
        func_battle_01F453E8(env->x208, unit->x4, n, func_battle_01F58DC0(unit->x4, n));
        func_battle_01F453E8(env->x208, unit->x8, n3, func_battle_01F58DC0(unit->x8, n3));
        return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btisrafe", func_battle_01F35CF8);
