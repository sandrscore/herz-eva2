#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/btchrsel", func_battle_01F5A258);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78D68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78D78);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btchrsel", func_battle_01F5A468);

int func_battle_01F5A6E0(int a, int b, int c)
{
    int r = func_0015B628((char **) D_battle_01F64680, a, b, (c == 0) ? 0 : (c - 1));
    if (r < 0) {
        return r;
    }
    return r + 1;
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E18);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E28);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E30);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E40);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E50);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E58);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E60);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E70);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E78);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E80);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E90);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78E98);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78EA0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btchrsel", D_battle_01F78EA8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btchrsel", func_battle_01F5A728);
