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

INCLUDE_ASM("asm/prog/battle/nonmatchings/btsubtex", func_battle_01F54480);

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

INCLUDE_ASM("asm/prog/battle/nonmatchings/btsubtex", func_battle_01F54748);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btsubtex", func_battle_01F547B8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btsubtex", func_battle_01F54840);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btsubtex", func_battle_01F54888);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btsubtex", func_battle_01F548B0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btsubtex", func_battle_01F548E0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btsubtex", func_battle_01F54980);
