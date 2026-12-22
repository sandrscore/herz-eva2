#include "common.h"
#include "battle.h"

void func_battle_01F13A88(BtUnit *unit)
{
    BtEnv *env;
    int n;

    env = unit->xAC;
    func_battle_01F1B8E0((int) env);
    n = func_battle_01F1DB18(unit);
    if (env->x210 == unit->xA0) {
        func_battle_01F105B8(env, NULL);
    }
    func_battle_01F1B8B8();
    if (n != 0) {
        func_battle_01F3CA38(unit);
        func_battle_01F13700();
    }
}

void func_battle_01F13B20(BtUnit *unit, BtEnv *env)
{
    int c;
    float f, d;
    BtUnitWork *w = unit->xA8;
    BtUnit *t;
    int r, n;
    func_battle_01F3C5D8(unit);
    func_battle_01F3C6C8(unit);
    func_battle_01F3AC80(env->x118, (int) unit);
    func_battle_01F32648(w);
    func_battle_01F50AD0(unit->x9C);
    func_battle_01F142A0(unit, env);
    r = func_battle_01F3C188(unit, (int) env);
    if (btFlagGet(env->flag, 3)) {
        if (func_battle_01F3E770(0x4043) != 0) {
            func_battle_01F0E468(env);
        } else {
            func_battle_01F0AA60(&env->x11C, env);
        }
    } else {
        if (func_battle_01F35EC0((BtLaughInfo *) &w->x4) != 0) {
            return;
        }
        n = func_battle_01F3E650();
        if (n & 0x1010) {
            func_battle_01F0E338(env);
            return;
        }
        if (n != 0) {
            if (unit->x90 == 0) {
                func_battle_01F13D98(unit, env, r);
            } else {
                func_0010FBB0(0x3E);
            }
            return;
        }
        if (r == 0) {
            return;
        }
        if (func_battle_01F3E670((BtMapView *) &c, (int) &f) != 0) {
            if (func_battle_01F37B98(unit, env, c, f) == 1) {
                func_battle_01F1B1A8(unit, 1);
            } else {
                func_battle_01F3CE78(unit);
            }
        }
    }
    func_battle_01F353D8(w, env);
    func_battle_01F35400(w, (BtNpcevaInfo *) env);
    if (w->x28 == 2) {
        func_battle_01F1C4C0(unit, (BtCounterInfo5 *) env);
    }
    func_battle_01F14348(unit, (BtCounterInfo *) env);
    func_battle_01F1C640((int) unit, (BtCounterInfo *) env);
    func_battle_01F1BEA8((BtCounterInfo2 *) env);
    func_battle_01F1BF18((BtCounterInfo3 *) env);
    t = w->x38;
    if (t != NULL) {
        d = func_battle_01F40318(&unit->x60, &t->x60);
        if (d <= *(float *) &w->x30) {
            func_battle_01F0F4D8(env, NULL);
            func_battle_01F58910();
            func_battle_01F1B9B8(unit, env);
        }
        if (d <= t->xA8->x90) {
            func_battle_01F1C7E8((int) unit, (BtCounterInfo6 *) env);
        }
        func_battle_01F0FEF8((BtEnv11Info *) env, d <= *(float *) &w->x30);
        GM_NO_SIBCALL(unit);
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt35", func_battle_01F13D98);

void func_battle_01F14178(BtUnit *unit, BtUlist *list, int c)
{
    int n;

    if (!btFlagGet(unit->flag, 12)) {
        n = list->x0;
        if (n < 0x10) {
            list->x4[n] = c;
            list->x0 = n + 1;
        }
    }
}

int func_battle_01F141B0(BtUnit *unit, int *p)
{
    char b[128];
    char n[128];
    int i, r, k;
    func_001526F0((int) unit->x2C, n);
    func_00161070();
    func_battle_01F59510(func_battle_01F41378(0), 0, (char *) D_battle_01F62778);
    for (i = 0; i < p[0]; i++) {
        r = p[i + 1];
        k = func_battle_01F41378(r);
        func_001BE248(b, func_battle_01F40B80(r), n);
        if (func_battle_01F59510(k, r, b) < 0) {
            break;
        }
    }
    r = func_00161348();
    func_001614C8();
    return r;
}

void func_battle_01F142A0(BtUnit *unit, BtEnv *env)
{
    if ((func_battle_01F44AB0() != 0) && !btFlagGet(env->flag, 18) && (func_battle_01F51028((int) unit->x9C) < 0.1f)) {
        btFlagOn(env->flag, 18);
        func_battle_01F1B8E0((int) env);
        func_battle_01F1D6E8();
        func_battle_01F1B8B8();
    }
}

void func_battle_01F14348(BtUnit *unit, int b)
{
    if ((func_battle_01F44AB0() != 0) && (func_battle_01F51028((int) unit->x9C) < 0.5f)) {
        func_battle_01F1C6D0((void *) b);
    }
}
