#include "common.h"
#include "battle.h"

int func_battle_01F54208(int a)
{
    switch (a) {
    default:
        func_001051D0("btsubtex.c", 0x37, "0");
    case 1:
        return 2;
    case 2:
        return 1;
    case 3:
        return 0;
    case 13:
        return 3;
    case 15:
        return 4;
    }
}

int func_battle_01F54280(int a)
{
    switch (a) {
    default:
        func_001051D0("btsubtex.c", 0x49, "0");
    case 3:
        return 0;
    case 4:
        return 1;
    case 7:
        return 2;
    case 8:
        return 3;
    case 9:
        return 4;
    case 10:
        return 5;
    case 11:
        return 6;
    case 12:
        return 7;
    case 13:
        return 8;
    }
}

int func_battle_01F54318(int a)
{
    switch (a) {
    default:
        func_001051D0("btsubtex.c", 0x59, "0");
    case 1:
        return 0;
    case 2:
        return 1;
    case 3:
        return 2;
    case 13:
        return 3;
    case 15:
        return 4;
    }
}

int func_battle_01F54390(int a)
{
    switch (a) {
    default:
        func_001051D0("btsubtex.c", 0x64, "0");
    case 1:
        return 8;
    case 2:
        return 7;
    case 3:
        return 6;
    case 13:
        return 9;
    case 15:
        return 0xA;
    }
}

int func_battle_01F54408(int a)
{
    switch (a) {
    default:
        func_001051D0("btsubtex.c", 0x77, "0");
    case 1:
        return 7;
    case 2:
        return 8;
    case 3:
        return 9;
    case 13:
        return 0xA;
    case 15:
        return 0xB;
    }
}

int func_battle_01F54480(int a)
{
    switch (a) {
    case 0:
    default:
        func_001051D0("btsubtex.c", 0x8A, "0");
    case 1:
        return 0xC;
    case 2:
        return 0xD;
    case 3:
        return 0xE;
    case 4:
        return 0x10;
    case 5:
        return 0x11;
    case 6:
        return 0xF;
    }
}

__asm__(".align 3");

int func_battle_01F544F8(int a)
{
    switch (a) {
    default:
        func_001051D0("btsubtex.c", 0x9C, "0");
    case 1:
        return 0;
    case 2:
        return 1;
    case 3:
        return 2;
    case 4:
        return 3;
    case 5:
        return 4;
    case 34:
        return 5;
    }
}

int func_battle_01F54578(int a)
{
    switch (a) {
    default:
        func_001051D0("btsubtex.c", 0xB0, "0");
    case 3:
        return 1;
    case 1:
        return 2;
    case 2:
        return 3;
    case 13:
        return 4;
    case 15:
        return 5;
    }
}

__asm__(".align 3");

int func_battle_01F545F0(int a)
{
    switch (a) {
    default:
        func_001051D0("btsubtex.c", 0xC3, "0");
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    }
}

__asm__(".align 3");

int func_battle_01F54660(int a)
{
    switch (a) {
    default:
        func_001051D0("btsubtex.c", 0xD6, "0");
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    }
}

int func_battle_01F546D8(int a)
{
    switch (a) {
    default:
        func_001051D0("btsubtex.c", 0xE8, "0");
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    }
}

int func_battle_01F54748(int a)
{
    if (a != 2) {
        if (a < 3) {
            if (a != 1) {
                func_001051D0("btsubtex.c", 0xFA, "0");
                return 1;
            }
            return 1;
        }
        if (a != 3) {
            func_001051D0("btsubtex.c", 0xFA, "0");
            return 1;
        }
        return 3;
    }
    return 2;
}

BtSubtexInfo *func_battle_01F547B8(int a)
{
    int *ptr;

    switch (a) {
    default:
        func_001051D0("btsubtex.c", 0x110, "0");
    case 1:
        return (BtSubtexInfo *) D_battle_01F64300;
    case 4:
        return (BtSubtexInfo *) D_battle_01F64318;
    case 3:
        return (BtSubtexInfo *) D_battle_01F64310;
    case 2:
        return (BtSubtexInfo *) D_battle_01F64308;
    }
}

int func_battle_01F54840(int a)
{
    char c = a;
    struct Nt { char v[1]; } *p = (struct Nt *) D_battle_01F64320;
    int i;
    for (i = 1; i < 21; i++) {
        if (*(char *) (i + (int) p) == c) {
            return i;
        }
    }
    return 0;
}

int func_battle_01F54888(int a)
{
    a = (a < 0) ? 0 : a;
    a = (a < 10) ? a : 9;
    return (int) (&D_battle_01F64338)[a];
}

int func_battle_01F548B0(int a)
{
    int n;
    int n2;

    n2 = a - 1;
    n = (n2 < 0) ? 0 : n2;
    n = (n >= 0xF) ? 0xE : n;
    return (int) (&D_battle_01F64348)[n];
}

int func_battle_01F548E0(int a, int b)
{
    switch (a) {
    case 6:
    default: return 0x26;
    case 8: return 0x27;
    case 10: return 0x28;
    case 12: return 0x29;
    case 14:
    case 29: return 0x2A;
    case 23: return 0x2B;
    case 25: return 0x2C;
    case 27: return 0x2D;
    case 7: return 0x2E;
    case 9: return 0x2F;
    case 11: return 0x30;
    case 13: return 0x31;
    case 24: return 0x32;
    case 26: return 0x33;
    case 28: return 0x34;
    }
}

int func_battle_01F54980(int a)
{
    switch (a) {
    default:
    case 1:
        return 0xB;
    case 2:
        return 0xC;
    case 3:
        return 0xD;
    case 4:
        return 0xE;
    case 5:
        return 0xF;
    }
}
