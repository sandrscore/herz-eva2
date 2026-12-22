#include "common.h"
#include "battle.h"

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btcity", D_battle_01F73E00);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcity", func_battle_01F43228);

void func_battle_01F43360(BtCity *city)
{
    if (!btFlagGet(&city->x0, 0)) {
        city->x0 |= 1;
        func_battle_01F435F0(city, city->x4);
    }
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btcity", D_battle_01F73E60);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcity", func_battle_01F433A8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcity", func_battle_01F435F0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcity", func_battle_01F43698);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcity", func_battle_01F438C8);

BtCityInfo3 *func_battle_01F439D0(BtCity *city, int b)
{
    return (BtCityInfo3 *) &city->x18[b];
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcity", func_battle_01F439E8);

void func_battle_01F43A58(BtCity *city, int b, int c, BtMiscInfo *self)
{
    BtCityInfo3 *info;

    if ((unsigned int) c >= 8U) {
        func_001051D0(D_battle_01F73E00, 0x173, "dir>=0 && dir<Arraysize(add)");
    }
    info = func_battle_01F439D0(city, b);
    self->x0 = info->x2 + D_battle_01F62758[c];
    self->x2 = (unsigned short) info->x4 + *(unsigned short *) ((char *) &D_battle_01F62758[c] + 0x2);
}

int func_battle_01F43B00(BtCity *city, BtOpera1Info8 *self, int *p, int d)
{
    BtRefInfo36 *info;
    int *ptr;
    int n;
    int n2;
    int n3;
    int n5;

    ptr = p;
    n3 = 0;
    info = city->x18;
    n5 = 0;
    if (city->x14 > 0) {
        do {
            if (info->x0 == 0x15) {
                n = info->x2 - self->x0;
                n2 = info->x4 - self->x2;
                if ((((n * n) + (n2 * n2)) < 0xA) && (n5 < d)) {
                    *ptr = n3;
                    ptr += 1;
                    n5 += 1;
                }
            }
            n3 += 1;
            info = (BtRefInfo36 *) ((char *) info + 6);
        } while (n3 < city->x14);
    }
    return n5;
}

void func_battle_01F43B90(BtCity *city)
{
    BtRefInfo36 *info;
    int n;

    n = 0;
    info = city->x18;
    if (city->x14 > 0) {
        do {
            n += 1;
            if (info->x0 == 0x14) {
                info->x0 = 0;
            }
            info = (BtRefInfo36 *) ((char *) info + 6);
        } while (n < city->x14);
    }
}

void func_battle_01F43BD8(BtCity *city)
{
    BtRefInfo36 *info;
    int n;

    n = 0;
    info = city->x18;
    if (city->x14 > 0) {
        do {
            if (info->x0 == 0x16) {
                info->x1 = (char) D_battle_01F62748[func_0010CC00(3)];
            }
            n += 1;
            info = (BtRefInfo36 *) ((char *) info + 6);
        } while (n < city->x14);
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcity", func_battle_01F43C70);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcity", func_battle_01F43D20);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcity", func_battle_01F43F10);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcity", func_battle_01F440E8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcity", func_battle_01F441A0);

int func_battle_01F441F0(BtCity *city, int b, int c, int d)
{
    city->x20 = 0x15;
    return func_battle_01F44210(city, (BtCityInfo5 *) b, c, d);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcity", func_battle_01F44210);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcity", func_battle_01F442F0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcity", func_battle_01F44390);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcity", func_battle_01F443F8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcity", func_battle_01F44460);
