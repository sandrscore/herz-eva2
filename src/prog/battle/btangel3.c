#include "common.h"
#include "battle.h"

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btangel3", D_battle_01F70128);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btangel3", D_battle_01F70138);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btangel3", func_battle_01F30FD0);

void func_battle_01F310E8(int a, int b, BtUlist *list)
{
    if (b != 0) {
        func_battle_01F31748(list, 0x13);
    }
    switch (a) {
    case 0:
    case 1:
        func_battle_01F31748(list, 0x14);
        func_battle_01F31748(list, 0x12);
        break;
    case 2:
    case 3:
        func_battle_01F31748(list, 0x14);
        break;
    case 4:
    case 5:
        func_battle_01F31748(list, 0x14);
        break;
    default:
        func_001051D0(D_battle_01F70128, 0x61, D_battle_01F70138);
        break;
    case -1:
        break;
    }
}

void func_battle_01F311E0(int a, int b, BtUlist *list)
{
    switch (a) {
    case 0:
    case 1:
        func_battle_01F31748(list, 0x16);
        break;
    case 2:
    case 3:
        func_battle_01F31748(list, 0x15);
        break;
    case 4:
    case 5:
        func_battle_01F31748(list, 0x15);
        break;
    default:
        func_001051D0(D_battle_01F70128, 0x89, D_battle_01F70138);
        break;
    case -1:
        break;
    }
}

void func_battle_01F31270(int a, int b, int c)
{
    if (b != 0) {
        func_battle_01F31748((int *) c, 0x18);
    }
}

void func_battle_01F312A0(int a, int b, BtUlist *list)
{
    if (b != 0) {
        func_battle_01F31748(list, 0x19);
    }
    switch (a) {
    case 0:
    case 1:
    case 2:
    case 3:
        func_battle_01F31748(list, 0x1A);
        break;
    case 4:
    case 5:
        func_battle_01F31748(list, 0x1A);
        break;
    default:
        func_001051D0(D_battle_01F70128, 0xBE, D_battle_01F70138);
        break;
    case -1:
        break;
    }
}

void func_battle_01F31370(int a, int b, int c)
{
    if (b != 0) {
        func_battle_01F31748((int *) c, 0x1B);
    }
}

void func_battle_01F313A0(int a, int b, BtUlist *list)
{
    switch (a) {
    case 0:
    case 1:
        func_battle_01F31748(list, 0x1C);
        func_battle_01F31748(list, 0x1E);
        break;
    case 2:
    case 3:
        func_battle_01F31748(list, 0x1D);
        break;
    case 4:
    case 5:
        func_battle_01F31748(list, 0x1D);
        break;
    default:
        func_001051D0(D_battle_01F70128, 0xF7, D_battle_01F70138);
        break;
    case -1:
        break;
    }
}

void func_battle_01F31468(int a, int b, BtUlist *list)
{
    if (b != 0) {
        func_battle_01F31748(list, 0x1F);
    }
    switch (a) {
    case 0:
    case 1:
    case 2:
    case 3:
        func_battle_01F31748(list, 0x20);
        break;
    case 4:
    case 5:
        break;
    default:
        func_001051D0(D_battle_01F70128, 0x115, D_battle_01F70138);
        break;
    case -1:
        break;
    }
}

void func_battle_01F31518(int a, int b, BtUlist *list)
{
    switch (a) {
    case 0:
    case 1:
        func_battle_01F31748(list, 0x22);
    case 2:
    case 3:
        func_battle_01F31748(list, 0x21);
        break;
    case 4:
    case 5:
        func_battle_01F31748(list, 0x21);
        break;
    default:
        func_001051D0(D_battle_01F70128, 0x134, D_battle_01F70138);
        break;
    case -1:
        break;
    }
}

void func_battle_01F315C8(int a, int b, int c)
{
    switch (a) {
    case 0:
    case 1:
        func_battle_01F31748((int *) c, 0x23);
        func_battle_01F31748((int *) c, 0x24);
        func_battle_01F31748((int *) c, 0x25);
        return;
    default:
        func_001051D0(D_battle_01F70128, 0x156, D_battle_01F70138);
        return;
    case -1:
    case 2:
    case 3:
    case 4:
    case 5:
        return;
    }
}

void func_battle_01F31668(int a, int b, int c)
{
    func_battle_01F31698(a, 0, c);
}

void func_battle_01F31680(int a, int b, int c)
{
    func_battle_01F31698(a, 1, c);
}

void func_battle_01F31698(int a, int b, BtUlist *list)
{
    switch (a) {
    case 0:
    case 1:
    case 2:
    case 3:
        if (b != 0) {
            func_battle_01F31748(list, 0x27);
        }
        func_battle_01F31748(list, 0x26);
        break;
    case 4:
    case 5:
        func_battle_01F31748(list, 0x26);
        break;
    default:
        func_001051D0(D_battle_01F70128, 0x18E, D_battle_01F70138);
        break;
    case -1:
        break;
    }
}

void func_battle_01F31748(BtUlist *list, int b)
{
    int n;

    if (func_0010CC00((int) func_battle_01F40A50(b)->x12) <= 0) {
        n = list->x0;
        if (n < 0x10) {
            list->x4[n] = b;
            list->x0 = n + 1;
        }
    }
}
