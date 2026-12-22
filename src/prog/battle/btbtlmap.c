#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbtlmap", func_battle_01F454B8);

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

INCLUDE_ASM("asm/prog/battle/nonmatchings/btbtlmap", func_battle_01F45820);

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
