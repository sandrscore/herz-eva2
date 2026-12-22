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

void func_battle_01F3F970(BtCmap *cmap2, int b, int c, int d2, int e, int f, int g)
{
    if (b < 0 || b >= cmap2->x0 || c < 0 || c >= cmap2->x4) {
        func_001433A8("btCmapSet(cmap:%p,cx:%d,cz:%d,data:$%x)is out of map\n", cmap2, b, c, d2);
        return;
    }
    ((char *) cmap2->x8)[cmap2->x0 * c + b] = d2;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcmap", func_battle_01F3F9F8);

void func_battle_01F3FBA8(BtCmapInfo2 *self, BtPos *pos, BtPos *pos2, BtCmapInfo3 *info)
{
    BtRefInfo41 *info2;

    info2 = self->x18;
    info2->x4 = self;
    info2->x8 = (short) (int) (pos->x / 0.1f);
    info2->xA = (short) (int) (pos->z / 0.1f);
    info2->xC = (short) (int) (pos2->x / 0.1f);
    info2->xE = (short) (int) (pos2->z / 0.1f);
    func_battle_01F46200((int) info2, (int) info);
}

int func_battle_01F3FC50(BtCmap *cmap, int b, int c, int d, int e, int f)
{
    if (b < 0 || b >= cmap->x0 || c < 0 || c >= cmap->x4) {
        func_001433A8(D_battle_01F72220, cmap, b, c);
        return 3;
    }
    return ((char *) cmap->x8)[c * cmap->x0 + b];
}
