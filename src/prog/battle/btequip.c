#include "common.h"
#include "battle.h"

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btequip", D_battle_01F734A8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btequip", D_battle_01F734E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btequip", D_battle_01F734F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btequip", D_battle_01F73528);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btequip", D_battle_01F73538);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btequip", D_battle_01F73570);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btequip", D_battle_01F73580);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btequip", D_battle_01F735A0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btequip", D_battle_01F735B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btequip", D_battle_01F735E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btequip", D_battle_01F735F0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btequip", D_battle_01F73618);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btequip", D_battle_01F73630);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btequip", D_battle_01F73668);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btequip", D_battle_01F73678);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btequip", D_battle_01F73688);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btequip", D_battle_01F73698);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btequip", D_battle_01F736C0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btequip", D_battle_01F736D8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btequip", D_battle_01F736E8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btequip", D_battle_01F73700);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btequip", D_battle_01F73710);

struct Equ { int x[10]; };
BtEquipInfo *func_battle_01F415A0(int arg0)
{
    if ((unsigned int) (arg0 - 1) >= 0xDU) {
        func_001051D0("btequip.c", 0x3B, "equ>0 && equ<Arraysize(equipdata)+1");
    }
    return (BtEquipInfo *) &((struct Equ *) D_battle_01F62390)[arg0 - 1];
}

int func_battle_01F41600(int a)
{
    int n2;

    n2 = 1;
    if (a != 0) {
        n2 = func_battle_01F415A0(a)->x1C;
    }
    return n2;
}

int func_battle_01F41628(int a)
{
    int n2;

    n2 = 0;
    if (a != 0) {
        n2 = func_battle_01F415A0(a)->x20;
    }
    return n2;
}

void *func_battle_01F41650(int a)
{
    if (a == 0) {
        return "";
    }
    return func_battle_01F415A0(a)->x24;
}

int func_battle_01F41680(int a)
{
    switch (a) {
    case 9:
        return 1;
    case 10:
        return 1;
    case 11:
        return 1;
    case 12:
        return 1;
    case 13:
        return 1;
    default:
        return 0;
    }
}

int func_battle_01F416B8(int a)
{
    struct Eq { int x0, x4; float x8; int xC; } *t;
    if (a == 0) {
        return 0;
    }
    t = (struct Eq *) func_battle_01F415A0(a);
    if (t->xC > 0 && t->x8 > 0.0f && t->x4 > 0) {
        return 1;
    }
    return 0;
}

void *func_battle_01F41710(int a)
{
    if (a == 0) {
        return "装備なし";
    }
    return func_battle_01F415A0(a)->x0;
}
