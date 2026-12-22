#include "common.h"
#include "battle.h"

static inline int btIsId(BtUnit *u, int id)
{
    return u->x4 == id;
}
void func_battle_01F45A28(BtUlistInfo *arg0, BtEnv *arg1, int arg2)
{
    struct Ul { int n; BtUnit *list[20]; BtUnit *out[20]; float far; float (*tbl)[20]; } *l = (struct Ul *) arg0;
    float d[20][20];
    BtUnit *u;
    int i, j, k;
    l->n = 0;
    for (u = arg1->x80; u != NULL; u = u->x0) {
        if (!btFlagGet(u->flag, 15) || btFlagGet(u->flag, 16)) {
            continue;
        }
        switch (arg2) {
        default:
            func_001051D0("btulist.c", 0x29, "0");
        case 1:
            if (!btFlagGet(u->flag, 3)) {
                continue;
            }
            break;
        case 2:
            if (!btIsId(u, 0x11)) {
                continue;
            }
            break;
        }
        if (!(l->n < 20)) {
            func_001051D0("btulist.c", 0x32, "ul->list_num<btULIST_LIST_SIZE");
        }
        if (l->n < 20) {
            l->list[l->n++] = u;
        }
    }
    if (l->n < 4 || l->n > 8) {
        for (i = 0; i < l->n; i++) {
            l->out[i] = l->list[i];
        }
        return;
    }
    l->tbl = d;
    for (i = 0; i < l->n - 1; i++) {
        for (j = i + 1; j < l->n; j++) {
            d[j][i] = d[i][j] = func_battle_01F40318(&l->list[i]->x60, &l->list[j]->x60);
        }
    }
    l->far = D_battle_01F74630;
    func_battle_01F40688(l->n - 1, func_battle_01F45CE0, arg0);
    func_001433A8("ulist---------------------\n");
    for (k = 0; k < l->n; k++) {
        func_001433A8("%d:%s\n", k, func_battle_01F566B0(l->out[k]->x4));
    }
}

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

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btulist", D_battle_01F74630);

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
