#include "common.h"
#include "battle.h"

void func_battle_01F0D398(BtEnv *env, int b)
{
    BtUobj *uobj;
    BtUobj *uobj2;

    uobj2 = env->x90;
    if (uobj2 != NULL) {
        func_battle_01F49CD0(uobj2, b);
    }
    uobj = env->x94;
    if (uobj != NULL) {
        func_battle_01F49CD0(uobj, b);
    }
}

void func_battle_01F0D400(BtEnv *env, BtUnit *unit)
{
    env->x9C = unit;
    func_battle_01F0F3F0(env);
}

int func_battle_01F0D418(BtEnv *env)
{
    BtUnit *u = env->xA0;
    int d;
    if (u == NULL) {
        return 0;
    }
    if (!btFlagGet(u->flag, 3)) {
        return 0;
    }
    if (u->xA8->x38 == NULL) {
        if (u->x70 >= 0 && u->x70 < 0x8000) {
            return 1;
        }
    } else {
        d = func_battle_01F40440(&u->x60, &u->xA8->x38->x60);
        if (d > 0 && d < 0x8000) {
            return 1;
        }
    }
    return 0;
}

void func_battle_01F0D490(BtEnv *env, int b)
{
    env->x21C = b;
    func_battle_01F10688(env);
    func_battle_01F0FE48(env);
}

void func_battle_01F0D4C0(BtEnv *env, BtPos *pos, float f)
{
    BtPos p, q;
    BtUnit *u;
    BtCmap *c = &env->x60;
    int x, z, k;
    p.y = 0.0f;
    for (p.z = pos->z - f; p.z < pos->z + f; p.z += 0.2f) {
        z = (int) (p.z / 0.1f);
        if (z < 0) {
            continue;
        }
        z |= 1;
        if (z >= c->x4) {
            break;
        }
        for (p.x = pos->x - f; p.x < pos->x + f; p.x += 0.2f) {
            x = (int) (p.x / 0.1f);
            if (x < 0) {
                continue;
            }
            x |= 1;
            if (x >= c->x0) {
                break;
            }
            if (func_battle_01F40318(&p, pos) >= f) {
                continue;
            }
            k = func_battle_01F3FC50(c, x, z);
            if (k & 4) {
                continue;
            }
            switch (k & 0x70) {
            case 0x10:
                func_battle_01F0D128(env, x, z);
                func_battle_01F45328(env->x208, 1);
                break;
            case 0x20:
            case 0x30:
            case 0x40:
            case 0x50:
                q.x = x * 0.1f;
                q.z = z * 0.1f;
                u = func_battle_01F3A580(env->x118, &q);
                if (u != NULL) {
                    if (u->x4 == 0x15 && func_battle_01F3DF90(u) != 0) {
                        break;
                    }
                    func_battle_01F0D128(env, x, z);
                    func_battle_01F0DAD0(env, u);
                }
                break;
            }
        }
    }
}

void func_battle_01F0D788(BtEnv *env, BtUnit *unit)
{
    unit->xAC = env;
    unit->x0 = env->x80;
    env->x80 = unit;
}

void func_battle_01F0D7A0(BtEnv *env, BtUnit *unit)
{
    BtUnit **pp;
    for (pp = (BtUnit **) &env->x80; *pp != NULL; pp = &(*pp)->x0) {
        if (*pp == unit) {
            *pp = unit->x0;
            return;
        }
    }
    func_001051D0("btenv2.c", 0x32, "0");
}

void func_battle_01F0D810(BtEnv *env)
{
    BtUnit *u;
    if (btFlagGet(env->flag, 33)) {
        return;
    }
    for (u = env->x80; u != NULL; u = u->x0) {
        if (env->x1 != 0) {
            return;
        }
        func_battle_01F37458(u, env);
        u->x84(u, env);
    }
    if (env->x1 == 0 && func_battle_01F0D8F8(env) != 0) {
        if (func_battle_01F44C28() != 0) {
            func_battle_01F0CD40(env, 3);
        } else {
            func_battle_01F1CBA0(env);
        }
    }
    if (func_00167EE0() != 8 && func_battle_01F0DA20(env) != 0) {
        func_00167F00(8);
        GM_NO_SIBCALL(env);
    }
}

int func_battle_01F0D8F8(BtEnv *env)
{
    BtUnit *a = NULL;
    BtUnit *u;
    int i;
    if (env->xAC == 0) {
        return 1;
    }
    if (env->xBC != 0) {
        a = env->xC0;
    }
    for (i = 0; i < (int) env->xAC; i++) {
        u = ((BtUnit **) &env->xB0)[i];
        if (!btFlagGet(u->flag, 33)) {
            goto clear;
        }
        if (btFlagGet(u->flag, 46)) {
            btFlagOff(u->flag, 46);
            goto clear;
        }
        if (a != NULL && func_battle_01F40318(&u->x60, &a->x60) < 1.6f) {
            goto clear;
        }
        if (env->xA4 == NULL && u->x1C >= 0x1E) {
            goto clear;
        }
    }
    env->x284++;
    return env->x284 >= 0x12C;
clear:
    env->x284 = 0;
    return 0;
}

int func_battle_01F0DA20(BtEnv *env)
{
    BtUnit **unit;
    BtUnit *unit2;
    BtUnit *unit3;
    BtUnit *unit4;
    int n;
    char n2;

    unit3 = env->xAC;
    n = 0;
    if ((int) unit3 > 0) {
        unit = &env->xB0;
        unit4 = unit3;
        do {
            unit2 = *unit;
            n2 = unit2->flag[1];
            unit += 1;
            if (!(btBit(n2, 2)) && ((n2 & 1) == 0)) {
                if (!btFlagGet(unit2->flag, 33)) {
                    n += 1;
                }
            }
            unit4 = (BtUnit *) ((char *) unit4 - 1);
        } while (unit4 != NULL);
    }
    return n == 1;
}

void func_battle_01F0DA80(BtEnv *env)
{
    BtUnit *unit;
    BtUnit *unit2;

    unit2 = env->x80;
    if (unit2 != NULL) {
        unit = unit2;
        do {
            func_battle_01F37458(unit, env);
            unit2 = unit2->x0;
            unit = unit2;
        } while (unit2 != NULL);
    }
}

static inline int isId(BtUnit *u, int id)
{
    return u->x4 == id;
}
static inline int gone(BtUnit *u)
{
    return btFlagGet(u->flag, 3) || btFlagGet(u->flag, 1);
}
void func_battle_01F0DAD0(BtEnv *arg0, BtUnit *arg1)
{
    btFlagOff(arg1->flag, 2);
    func_battle_01F37A30(arg1);
    if (btFlagGet(arg0->flag, 3)) {
        func_battle_01F0B170(&arg0->x11C, arg1);
    }
    if (btFlagGet(arg1->flag, 6)) {
        func_battle_01F39C98(arg0->x118, arg1);
        func_battle_01F36B70(arg1);
        return;
    }
    if (isId(arg1, 0x11)) {
        func_battle_01F0D7A0(arg0, arg1);
        func_battle_01F36B70(arg1);
        func_battle_01F0DCA0(arg0);
        return;
    }
    func_battle_01F0D7A0(arg0, arg1);
    func_battle_01F0DF38((void *) arg0, arg1);
    func_battle_01F0DCA0(arg0);
    if (arg0->x90 == arg1->x98) {
        func_battle_01F49CD0(arg1->x98, 0);
        arg0->x90 = NULL;
    }
    if (arg0->x94 == arg1->x98) {
        func_battle_01F49CD0(arg1->x98, 0);
        arg0->x94 = NULL;
    }
    if (arg0->x210 != NULL && arg0->x210 == (void *) arg1->xA0) {
        func_battle_01F4FA28(arg0->x210, 0);
        arg0->x210 = NULL;
    }
    if (btFlagGet(arg1->flag, 3)) {
        func_battle_01F3ACA0(arg0->x118, (int) arg1);
        func_battle_01F3BE98(arg1);
        if (arg1->xA8->xC4 != NULL) {
            func_battle_01F15A80(arg1->xA8->xC4);
        }
    }
    if (!btFlagGet(arg1->flag, 3)) {
        if (!btFlagGet(arg1->flag, 1)) {
            return;
        }
    }
    func_battle_01F0F088(arg0);
}

static inline int btIsId(BtUnit *u, int id)
{
    return u->x4 == id;
}
void func_battle_01F0DCA0(BtEnv *arg0)
{
    struct En { char pad[0x80]; BtUnit *top; char pad84[0x24]; BtUnit *xA8; int evacnt; BtUnit *eva[3]; int aglcnt; BtUnit *agl[9]; int xE4; } *s = (struct En *) arg0;
    BtUnit *u;
    s->evacnt = 0;
    s->aglcnt = 0;
    s->xE4 = 0;
    s->xA8 = NULL;
    for (u = s->top; u != NULL; u = u->x0) {
        if (btFlagGet(u->flag, 3)) {
            if (s->evacnt >= 3) {
                func_001051D0("btenv2.c", 0x129, "env->evacnt<btENV_EVA_SIZE");
            }
            s->eva[s->evacnt++] = u;
        } else if (btFlagGet(u->flag, 1)) {
            if (s->aglcnt >= 9) {
                func_001051D0("btenv2.c", 0x12C, "env->aglcnt<btENV_AGL_SIZE");
            }
            s->agl[s->aglcnt++] = u;
        } else if (btIsId(u, 0x10)) {
            s->xA8 = u;
        } else if (btIsId(u, 0x11)) {
            s->xE4++;
        }
    }
}

void func_battle_01F0DDE8(BtEnv *env, int b)
{
    BtUnit *unit;
    BtUnit *unit2;

    unit2 = env->x80;
    if (unit2 != NULL) {
        unit = unit2;
        do {
            func_battle_01F36DF8(unit, b);
            unit2 = unit2->x0;
            unit = unit2;
        } while (unit2 != NULL);
    }
}

void func_battle_01F0DE30(BtEnv *env, int b)
{
    BtUnit *unit;
    BtUnit *unit2;

    unit2 = env->x80;
    if (unit2 != NULL) {
        unit = unit2;
        do {
            func_battle_01F36CF0(unit, b);
            unit2 = unit2->x0;
            unit = unit2;
        } while (unit2 != NULL);
    }
}

BtUnit *func_battle_01F0DE78(BtEnv *env, int b)
{
    BtUnit *u;
    for (u = env->x80; u != NULL; u = u->x0) {
        if (u->x4 == b) {
            return u;
        }
    }
    return NULL;
}

void *func_battle_01F0DEB8(BtEnv *env, int b)
{
    BtUnit *u;
    for (u = (BtUnit *) env->x84; u != NULL; u = u->x0) {
        if (u->x4 == b) {
            return u;
        }
    }
    return NULL;
}

void *func_battle_01F0DEF8(BtEnv *env, int b)
{
    BtUnit *u;
    for (u = env->x80; u != NULL; u = u->x0) {
        if (u->xC == b) {
            return u;
        }
    }
    return NULL;
}

void func_battle_01F0DF38(BtEnv2Info *self, void *p)
{
    *(int *) p = (int) self->x84;
    self->x84 = (int) p;
}

void func_battle_01F0DF48(BtEnv *env, int b)
{
    BtUnit *unit;
    BtUnit *unit2;

    unit2 = env->x84;
    if (unit2 != NULL) {
        unit = unit2;
        do {
            func_battle_01F36DF8(unit, b);
            unit2 = unit2->x0;
            unit = unit2;
        } while (unit2 != NULL);
    }
}

void func_battle_01F0DF90(BtEnv *env, BtUnit *unit)
{
    BtUnit **p;
    for (p = (BtUnit **) &env->x84; *p != NULL; p = &(*p)->x0) {
        if (*p == unit) {
            *p = unit->x0;
            return;
        }
    }
    func_001051D0("btenv2.c", 0x1BD, "0");
}

void func_battle_01F0E000(BtEnv *env)
{
    BtUnit *u;
    for (u = env->x80; u != NULL; u = u->x0) {
        if (btFlagGet(u->flag, 1)) {
            if (env->x90 == NULL) {
                goto found;
            }
        } else if (btFlagGet(u->flag, 3)) {
            if (env->x94 == NULL) {
                goto found;
            }
        }
    }
    return;
found:
    func_battle_01F10328(env, u);
}

void func_battle_01F0E078(BtEnv *env, BtUnit *unit)
{
    BtUnit **unit2;
    BtUnit *unit3;
    BtUnit *unit4;
    BtUnit *unit5;

    if (unit != NULL) {
        unit4 = env->x80;
        if (unit4 != unit) {
loop_2:
            if (unit4 != NULL) {
                unit4 = unit4->x0;
                if (unit4 == unit) {
                    goto block_4;
                }
                goto loop_2;
            }
        } else {
block_4:
            func_battle_01F0D7A0(env, unit);
            unit2 = &env->x80;
            unit5 = env->x80;
            if (unit5 != NULL) {
                do {
                    unit2 = &unit5->x0;
                    unit3 = unit5->x0;
                    unit5 = unit3;
                } while (unit3 != NULL);
            }
            *unit2 = unit;
            unit->x0 = NULL;
        }
    }
}
