#include "common.h"
#include "battle.h"

void func_battle_01F3F8F0(BtCmap *cmap, BtCity *city)
{
    unsigned short n;
    unsigned short n2;

    n = (unsigned short) city->xC;
    n2 = (unsigned short) city->xE;
    cmap->x8 = city->x10;
    cmap->x0 = (int) (short) n;
    cmap->x4 = (int) (short) n2;
    cmap->x18 = func_battle_01F46180((short) ((int) ((short) n + ((unsigned int) (n << 0x10) >> 0x1F)) >> 1), (short) ((int) ((short) n2 + ((unsigned int) (n2 << 0x10) >> 0x1F)) >> 1));
}

void func_battle_01F3F958(BtCmap *cmap)
{
    func_battle_01F461F8((int) cmap->x18);
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btcmap", D_battle_01F72220);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcmap", func_battle_01F3F970);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcmap", func_battle_01F3F9F8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcmap", func_battle_01F3FBA8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcmap", func_battle_01F3FC50);
