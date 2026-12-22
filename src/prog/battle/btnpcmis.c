#include "common.h"
#include "battle.h"

void func_battle_01F353D8(BtUnitWork *uw, BtEnv *env)
{
    uw->x28 = func_battle_01F356D8(uw, env);
}

void func_battle_01F35400(BtUnitWork *uw, BtNpcevaInfo *self)
{
    if (func_00159D20() == 4) {
        return;
    }
    if (btFlagGet(uw->x0->flag, 33) || btFlagGet(uw->x0->flag, 9) || btFlagGet(uw->x0->flag, 8)) {
        return;
    }
    switch (uw->x28) {
    default:
        func_001051D0("btnpcmis.c", 0x46, "0");
        break;
    case 0:
        break;
    case 1:
        func_battle_01F35660((BtUnitstInfo *) uw, self);
        break;
    case 2:
        func_battle_01F355D8((BtNpc *) uw);
        break;
    case 3:
        func_battle_01F355B8((int) uw);
        break;
    case 4:
        func_battle_01F35560((BtNpc *) uw);
        break;
    case 5:
        func_battle_01F35508((BtNpc *) uw);
        break;
    }
    GM_NO_SIBCALL(uw);
}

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

#ifdef NON_MATCHING
/* Matches, but only with the pointer load written in both far cases. */
void func_battle_01F355D8(BtNpc *npc)
{
    BtPos *p;

    if (func_battle_01F51028(npc->x0->x9C) > 0.1f) {
        p = (BtPos *) npc->x3C;
    } else {
        *(int *) &npc->x44 = *(unsigned short *) &npc->x44;
        if (*(int *) &npc->x44 < 0x98E4 || *(int *) &npc->x44 > 0xE71C) {
            p = (BtPos *) npc->x3C;
        } else {
            func_battle_01F32438(npc, 5, NULL);
            return;
        }
    }
    func_battle_01F32438(npc, 6, p);
}
#else
INCLUDE_ASM("asm/prog/battle/nonmatchings/btnpcmis", func_battle_01F355D8);
#endif

int func_battle_01F35660(BtUnitstInfo *self, BtNpcevaInfo *info)
{
    if (!(btFlagGet(&self->x0->x14, 4) && (func_00167FF0(4) != 0) && (func_battle_01F32388(self) != 0) && (func_battle_01F0FCC0(info) != 0))) {
    } else {
        func_battle_01F1A3D8((BtUnit *) self->x0);
    }
}

static inline int btWalkKind(BtUnitWork *uw)
{
    BtUnit *t;
    if (uw->x40.x < 0.256f) {
        return 5;
    }
    t = (BtUnit *) uw->x0->x74;
    if (t != NULL && uw->x40.x < *(float *) ((char *) t + 4)) {
        return 4;
    }
    if (uw->x40.x < *(float *) ((char *) uw + 0x2C)) {
        return 3;
    }
    if (uw->x0->x60.z - 11.9999985f <= *(float *) ((char *) uw->x3C + 8)) {
        return 2;
    }
    return 1;
}
int func_battle_01F356D8(BtUnitWork *uw, BtEnv *arg1)
{
    func_battle_01F326F0(uw, arg1, 0);
    if (uw->x38 != NULL) {
        return btWalkKind(uw);
    }
    return 0;
}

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
