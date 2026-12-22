#include "common.h"
#include "battle.h"

void func_battle_01F353D8(BtUnitWork *uw)
{
    uw->x28 = func_battle_01F356D8(uw);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpcmis", func_battle_01F35400);

void func_battle_01F35508(BtNpc *npc)
{
    if ((func_battle_01F357A8(npc, 1) == 0) && (func_battle_01F35898(npc) == 0)) {
        func_battle_01F32438(npc, 4, NULL);
    }
}

void func_battle_01F35560(BtNpc *npc)
{
    if ((func_battle_01F35790((int) npc) == 0) && (func_battle_01F35840(npc) == 0)) {
        func_battle_01F32438(npc, 3, NULL);
    }
}

void func_battle_01F355B8(int a)
{
    GM_NO_SIBCALL(a);
    func_battle_01F35790(a);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpcmis", func_battle_01F355D8);

int func_battle_01F35660(BtUnitstInfo *self, BtNpcevaInfo *info)
{
    if (!(btFlagGet(&self->x0->x14, 4) && (func_00167FF0(4) != 0) && (func_battle_01F32388(self) != 0) && (func_battle_01F0FCC0(info) != 0))) {
    } else {
        func_battle_01F1A3D8((BtUnit *) self->x0);
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpcmis", func_battle_01F356D8);

int func_battle_01F35790(int a)
{
    return func_battle_01F357A8((BtNpc *) a, 0);
}

int func_battle_01F357A8(BtNpc *npc, int b)
{
    BtUnit *u = npc->x0;
    if (u->x22 < 0x1E) {
        if (b != 0 && func_battle_01F326A8(npc) > 0) {
            func_battle_01F32438(npc, 4, NULL);
            return 1;
        }
    } else if (!(func_battle_01F37B48(u) < 0.3f)) {
        return 0;
    }
    func_battle_01F32438(npc, 1, NULL);
    return 1;
}

int func_battle_01F35840(BtNpc *npc)
{
    int n;

    n = func_battle_01F326A8(npc);
    if (func_battle_01F32660(npc) >= n) {
        return 0;
    }
    func_battle_01F32438(npc, 2, NULL);
    return 1;
}

int func_battle_01F35898(BtNpc *npc)
{
    int n;

    n = func_battle_01F326A8(npc);
    if (n >= func_battle_01F32660(npc)) {
        return 0;
    }
    func_battle_01F32438(npc, 3, NULL);
    return 1;
}
