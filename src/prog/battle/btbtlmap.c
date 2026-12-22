#include "common.h"
#include "battle.h"

struct Rest { char pad[0x7948]; int n; };
void func_battle_01F454B8(void)
{
    BtBtlmapInfo a;
    BtBtlmapInfo b;
    int n, m, h;
    func_battle_01F45598(&a, func_0017F800(0));
    func_battle_01F45598(&b, func_0017F800(1));
    n = ((struct Rest *) &D_00384738)->n;
    ((struct Rest *) &D_00384738)->n = 0;
    h = n / 2;
    m = h;
    if (h >= b.x4) {
        m = b.x4;
    }
    b.x30 = m;
    a.x30 = n - m;
    func_battle_01F45778((BtBtlmapInfo2 *) &a);
    func_battle_01F457F8((BtBtlmapInfo2 *) &b);
}

void func_battle_01F45548(void)
{
    BtBtlmapInfo a, b;
    func_battle_01F45598(&a, func_0017F800(0));
    func_battle_01F45598(&b, func_0017F800(1));
    D_0038C07C = a.x4 + b.x4;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbtlmap", func_battle_01F45598);

void func_battle_01F45778(BtBtlmapInfo2 *self)
{
    int n;
    func_battle_01F45820(self);
    n = func_0010CC00(3) + 1;
    n -= self->x34;
    while (n > 0) {
        if (self->x30 <= 0) {
            break;
        }
        if (func_battle_01F45978(self, 0x20) == 0) {
            break;
        }
        self->x30--;
        n--;
    }
    func_battle_01F458E0(self);
}

void func_battle_01F457F8(BtBtlmapInfo2 *self)
{
    func_battle_01F45820(self);
    func_battle_01F458E0(self);
}

struct Bm { short w, h; char *p; };
void func_battle_01F45820(BtBtlmapInfo2 *arg0)
{
    struct Bm *m = (struct Bm *) arg0->x38;
    int x, z;
    int hit = 0;
    char *p;
    arg0->x34 = 0;
    for (z = m->h - 1; z >= 0; z--) {
        for (x = 0; x < m->w; x++) {
            p = &m->p[m->w * z + x];
            if ((*p & 0x70) == 0x20) {
                hit = 1;
                if (*p & 4) {
                    *p &= ~4;
                    arg0->x34++;
                }
            }
        }
        if (hit) {
            break;
        }
    }
    arg0->x30 -= arg0->x34;
}

void func_battle_01F458E0(BtBtlmapInfo2 *self)
{
    int i;
again:
    if (self->x30 > 0) {
        func_battle_01F400F0((BtMapInfo *) &D_battle_01F636D0, 4);
        for (i = 0; i < 4; i++) {
            if (func_battle_01F45978(self, ((int *) &D_battle_01F636D0)[i]) != 0) {
                self->x30--;
                goto again;
            }
        }
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbtlmap", func_battle_01F45978);
