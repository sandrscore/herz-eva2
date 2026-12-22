#include "common.h"
#include "battle.h"

static inline int btCmapGet(BtCmap *c, int x, int z)
{
    if (x < 0 || x >= c->x0 || z < 0 || z >= c->x4) {
        func_001433A8("btCmapGet(cmap:%p,cx:%d,cz:%d)is out of map\n", c, x, z);
        return 3;
    }
    return ((char *) c->x8)[z * c->x0 + x];
}
void func_battle_01F3F8F0(BtCmap *arg0, BtCity *arg1)
{
    unsigned short n2;
    unsigned short n3;

    n2 = (unsigned short) arg1->xC;
    n3 = (unsigned short) arg1->xE;
    arg0->x8 = arg1->x10;
    arg0->x0 = (int) (short) n2;
    arg0->x4 = (int) (short) n3;
    arg0->x18 = func_battle_01F46180((short) ((int) ((short) n2 + ((unsigned int) (n2 << 0x10) >> 0x1F)) >> 1), (short) ((int) ((short) n3 + ((unsigned int) (n3 << 0x10) >> 0x1F)) >> 1));
}

void func_battle_01F3F958(BtCmap *cmap)
{
    func_battle_01F461F8((int) cmap->x18);
}

void func_battle_01F3F970(BtCmap *cmap2, int b, int c, int d2, int e, int f, int g)
{
    if (b < 0 || b >= cmap2->x0 || c < 0 || c >= cmap2->x4) {
        func_001433A8("btCmapSet(cmap:%p,cx:%d,cz:%d,data:$%x)is out of map\n", cmap2, b, c, d2);
        return;
    }
    ((char *) cmap2->x8)[cmap2->x0 * c + b] = d2;
}

int func_battle_01F3F9F8(BtCmap *arg0, int arg1, float f2, float f3)
{
    int x0, x1, z1;
    int x, z;
    x0 = (f2 - 0.08999999f) / 0.1f;
    if (x0 < 0) {
        return 0;
    }
    x1 = (f2 + 0.08999999f) / 0.1f;
    if (x1 >= arg0->x0) {
        return 0;
    }
    z = (f3 - 0.08999999f) / 0.1f;
    if (z < 0) {
        return 0;
    }
    z1 = (f3 + 0.08999999f) / 0.1f;
    if (z1 >= arg0->x4) {
        return 0;
    }
    for (; z <= z1; z++) {
        for (x = x0; x <= x1; x++) {
            if (btCmapGet(arg0, x, z) & arg1) {
                return 0;
            }
        }
    }
    return 1;
}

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

int func_battle_01F3FC50(BtCmap *cmap2, int b, int c, int d2, int e, int f)
{
    if (b < 0 || b >= cmap2->x0 || c < 0 || c >= cmap2->x4) {
        func_001433A8("btCmapGet(cmap:%p,cx:%d,cz:%d)is out of map\n", cmap2, b, c);
        return 3;
    }
    return ((char *) cmap2->x8)[c * cmap2->x0 + b];
}
