#include "common.h"
#include "battle.h"

static inline int btIsId(BtUnit *u, int id)
{
    return u->x4 == id;
}
BtUnit *func_battle_01F0F788(BtEnv *arg0, int arg1)
{
    BtUnit *u, *r = NULL, *me = arg0->xA0;
    float d, m = 0.4f;
    for (u = arg0->x80; u != NULL; u = u->x0) {
        if (u == me) {
            continue;
        }
        if ((btFlagGet(u->flag, 3) && (arg1 & 1)) || (btIsId(u, 0x11) && (arg1 & 2)) || (btIsId(u, 0x10) && (arg1 & 8)) || (btIsId(u, 0x12) && (arg1 & 0x10))) {
            d = func_battle_01F40318(&me->x60, &u->x60);
            if (d < m) {
                r = u;
                m = d;
            }
        }
    }
    if (r == NULL && (arg1 & 4)) {
        r = func_battle_01F3A688(arg0->x118, me, -1);
    }
    return r;
}

BtUnit *func_battle_01F0F8D8(BtEnv *env, BtUnit *unit)
{
    BtPos pos;
    BtUnit *n;

    n = env->xA0;
    if (n != NULL) {
        pos = n->x60;
        func_battle_01F36ED8(unit, &pos);
        func_battle_01F36CF0(n, 0);
    }
    func_battle_01F0CC58(env, unit);
    func_battle_01F36CF0(unit, 1);
    return n;
}

void func_battle_01F0F970(BtEnv *env, BtWork *work)
{
    char n;

    n = env->x0;
    switch (n) {
    default:
        func_001051D0("btenv8.c", 0x12, "0");
        env->x278 = NULL;
        return;
    case 1:
    case 2:
        env->x278 = NULL;
        return;
    case 3:
    case 4:
    case 5:
        env->x278 = func_battle_01F4E250(work);
        return;
    }
}
