#include "common.h"
#include "battle.h"

void func_battle_01F5A258(int a, BtChrselInfo *self)
{
    struct It { void *x0; int x4, x8; unsigned char xC, xD, xE, xF, x10; unsigned short x12; } *it;
    struct Hd { char *name; int x4; int (*fn)(int); int xC; } *h = (struct Hd *) self->x0;
    char *m = (char *) func_001596F8(self->x4);
    int i, v;
    for (i = 0; i < self->x14; i++) {
        it = &((struct It *) self->x10)[i];
        if (it->xC != 0 && ((it->x4 | it->x8) & self->x18) && ((struct Hd *) self->x0)->fn(it->x10) * ((struct Hd *) self->x0)->xC > 0) {
            v = it->x12 * a / 100;
            if (v <= 0) {
                v = 1;
            }
            if (v > 0xFFFF) {
                v = 0xFFFF;
            }
            (*(struct It **) (m + 0x23C))[i].x12 = v;
        }
    }
    func_00152ED8(self->x4);
    func_00153D80(self->x4);
    func_0014C760(self->xC);
    func_0014C6B0(self->xC, "%s\n%s\n%-18s%6d\n", func_0015C110(self->x4), ((struct Hd *) self->x0)->name, "ＡＴ", func_00152BC8(self->x4));
    if (self->x8 != 0) {
        func_0014C6B0(self->xC, "%-8sへの友情　%6d\n%-8sへの性愛　%6d\n%-8sへの親愛　%6d\n", func_0015C110(self->x8), func_00152C08(self->x4, self->x8), func_0015C110(self->x8), func_00152C40(self->x4, self->x8), func_0015C110(self->x8), func_00152C78(self->x4, self->x8));
        GM_NO_SIBCALL(a);
    }
}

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
