#include "common.h"
#include "battle.h"

void *func_battle_01F30FD0(int a)
{
    switch (func_battle_01F449A0()) {
    default:
        func_001051D0("btangel3.c", 0x2A, "0");
    case 6:
        return func_battle_01F310E8;
    case 7:
        return func_battle_01F311E0;
    case 8:
        return func_battle_01F31270;
    case 9:
        return func_battle_01F312A0;
    case 10:
        return func_battle_01F31370;
    case 11:
        return func_battle_01F313A0;
    case 12:
        return func_battle_01F31468;
    case 13:
        return func_battle_01F31518;
    case 29:
        return func_battle_01F315C8;
    case 15:
        if (a == 8) {
            return func_battle_01F31680;
        }
        return func_battle_01F31668;
    }
}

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
        func_001051D0("btangel3.c", 0x61, "0");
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
        func_001051D0("btangel3.c", 0x89, "0");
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
        func_001051D0("btangel3.c", 0xBE, "0");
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
        func_001051D0("btangel3.c", 0xF7, "0");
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
        func_001051D0("btangel3.c", 0x115, "0");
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
        func_001051D0("btangel3.c", 0x134, "0");
        break;
    case -1:
        break;
    }
}

void func_battle_01F315C8(int a, int b, int c2)
{
    switch (a) {
    case 0:
    case 1:
        func_battle_01F31748((int *) c2, 0x23);
        func_battle_01F31748((int *) c2, 0x24);
        func_battle_01F31748((int *) c2, 0x25);
        return;
    default:
        func_001051D0("btangel3.c", 0x156, "0");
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
        func_001051D0("btangel3.c", 0x18E, "0");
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
