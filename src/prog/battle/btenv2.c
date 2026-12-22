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

INCLUDE_ASM("asm/prog/battle/nonmatchings/btenv2", func_battle_01F0D418);

void func_battle_01F0D490(BtEnv *env, int b)
{
    env->x21C = b;
    func_battle_01F10688(env);
    func_battle_01F0FE48(env);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btenv2", func_battle_01F0D4C0);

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

INCLUDE_ASM("asm/prog/battle/nonmatchings/btenv2", func_battle_01F0D8F8);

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

INCLUDE_ASM("asm/prog/battle/nonmatchings/btenv2", func_battle_01F0DAD0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btenv2", func_battle_01F0DCA0);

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

INCLUDE_ASM("asm/prog/battle/nonmatchings/btenv2", func_battle_01F0E000);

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
