#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/btulist", func_battle_01F45A28);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btulist", D_battle_01F74630);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btulist", func_battle_01F45CE0);

struct Ul { int n; struct { int id[20]; BtUnit *u[20]; } s; };
BtUnit *func_battle_01F45E30(BtUlistInfo *arg0, BtUnit *arg1, BtUnit *arg2)
{
    struct Ul *l = (struct Ul *) arg0;
    int i, k;
    float min = D_battle_01F74634;
    float d;
    BtUnit *r = NULL;
    BtUnit *u;
    for (i = 0; i < l->n; i++) {
        u = l->s.u[i];
        if (u == arg1) {
            k = i + 1;
            if (k >= l->n) {
                k = 0;
            }
            r = l->s.u[k];
            break;
        }
        d = func_battle_01F40318(&arg2->x60, &u->x60);
        if (d < min) {
            min = d;
            r = u;
        }
    }
    return r;
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btulist", D_battle_01F74634);

void func_battle_01F45F30(int *p2)
{
    int i;
    BtUnit *u;
    func_001433A8("btUlistDump(ul:%p)\n", p2);
    for (i = 0; i < p2[0]; i++) {
        u = ((BtUnit **) (p2 + 21))[i];
        func_001433A8("%d:%s(%d)\n", i, func_battle_01F566B0(u->x4), (char) u->x2F);
    }
}
