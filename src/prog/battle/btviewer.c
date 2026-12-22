#include "common.h"
#include "battle.h"

void func_battle_01F0A978(BtResWork *rw, BtEnv *env)
{
    void *w;
    *(int *) &rw->x0 = 0;
    btFlagOn((char *) &rw->x0, 0);
    rw->x28 = env->xEC;
    rw->xE4 = 0;
    rw->xE0 = env;
    rw->x2C = NULL;
    *(float *) &rw->x30 = 0.0f;
    w = (void *) func_battle_01F55E88(0x17, 1);
    ((void (*)(void *, int)) func_0014CC18)(w, 2);
    func_battle_01F55EE8(w, 0, 0x18, 0x3E);
    rw->x4 = w;
    func_battle_01F0AC90(rw);
    func_battle_01F51910((BtEnv *) ((char *) rw + 8), 0x120, 0xF0);
    func_battle_01F0AD60(rw);
    func_battle_01F0AB98(rw, env);
}

void func_battle_01F0AA30(BtUnitWork *uw)
{
    func_battle_01F51A48((BtEnv *) &uw->x8);
    func_battle_01F55ED0(uw->x4);
}

void func_battle_01F0AA60(BtResWork *rw, BtEnv *env)
{
    BtPos p;
    int a;
    float f;
    if (func_battle_01F3E770(0x202C) != 0) {
        func_battle_01F0AED0(rw, (int) env);
        return;
    }
    if (func_battle_01F3E770(0x8080) != 0) {
        func_battle_01F0B010(rw, env, 1);
        btFlagOn(&rw->x0, 4);
        return;
    }
    if (func_battle_01F3E770(0x1010) != 0) {
        func_battle_01F0B010(rw, env, 2);
        btFlagOn(&rw->x0, 4);
        return;
    }
    if (func_battle_01F3E670((BtMapView *) &a, (int) &f) != 0) {
        btFlagOff(&rw->x0, 4);
        func_battle_01F38118(env->xA0, (int) env, a, f);
    } else if (btFlagGet(&rw->x0, 4)) {
        if (rw->x2C != NULL) {
            p = rw->x2C->x60;
            func_battle_01F36ED8(env->xA0, &p);
        }
    }
    func_battle_01F0AB98(rw, env);
    func_battle_01F51D08((void *) ((char *) rw + 8));
}

void func_battle_01F0AB98(BtResWork *rw, BtEnv *env)
{
    BtUnit *u;
    switch (rw->xE4) {
    case 1:
        u = func_battle_01F0F788(env, 1);
        break;
    case 2:
        u = func_battle_01F0F788(env, 2);
        break;
    default:
        goto def;
    }
    if (u == NULL) {
def:
        u = func_battle_01F0F788(env, 0x1F);
    }
    rw->x2C = u;
    if (rw->x30 == (int) u) {
        return;
    }
    rw->x30 = (int) u;
    func_battle_01F0AD60(rw);
    if (env->x0 != 4) {
        func_battle_01F0AC90(rw);
        return;
    }
    func_battle_01F04548((void *) rw, env);
}

void func_battle_01F0AC78(BtUnitWork *uw, int b)
{
    uw->x30 = 0;
    func_battle_01F0AB98(uw, (BtEnv *) b);
}

void func_battle_01F0AC90(BtResWork *rw)
{
    char *ptr;
    BtEnv *env;
    char *ptr2;

    env = rw->xE0;
    if (func_battle_01F0AD28(rw->x2C) != 0) {
        ptr2 = "\026\001詳細情報 \026\002終了";
    } else {
        ptr2 = "\026\002終了";
    }
    if (env->xE4 != 0) {
        ptr = "\026\003エヴァへ \026\004国連軍へ";
    } else {
        ptr = "\026\003エヴァへ";
    }
    func_0014C760(rw->x4);
    func_0014C6B0(rw->x4, "%s %s", ptr2, ptr);
}

int func_battle_01F0AD28(BtUnit *unit)
{
    if (unit != NULL) {
        if (btFlagGet(unit->flag, 3)) {
            return 1;
        }
        if (unit->x4 == 0x16) {
            return 2;
        }
    }
    return 0;
}

void func_battle_01F0AD60(BtResWork *rw)
{
    BtUnit *unit;

    unit = rw->x2C;
    if ((unit == NULL) || !btFlagGet(unit->flag, 17)) {
        func_battle_01F0AE78(rw, 0);
        return;
    }
    func_battle_01F0AE78(rw, 1);
    func_battle_01F51B18(&*(int *) ((char *) rw + 0x8), (BtVunitInfo2 *) unit);
}

void func_battle_01F0ADD0(BtResWork *rw, int b)
{
    if (b != 0) {
        rw->x0 |= 2;
    } else {
        rw->x0 &= ~2;
    }
    func_battle_01F0AE30(rw);
}

void func_battle_01F0AE00(BtResWork *rw, int b)
{
    char n;

    if (b != 0) {
        rw->x0 |= 1;
    } else {
        rw->x0 &= ~0x1;
    }
    func_battle_01F0AE30(rw);
}

void func_battle_01F0AE30(BtResWork *rw)
{
    int n;
    char n2;

    func_battle_01F0AE78(rw, btFlagGet(&rw->x0, 2));
    n2 = rw->x0;
    n = (n2 & 2) && (n2 & 1);
    func_battle_01F55F28(rw->x4, n);
}

void func_battle_01F0AE78(BtResWork *rw, int b)
{
    int n;
    char n2;
    char n3;

    if (b != 0) {
        rw->x0 |= 4;
    } else {
        rw->x0 &= ~0x4;
    }
    n = 0;
    if (b != 0) {
        n2 = rw->x0;
        if (n2 & 2) {
            n = (btBit(n2, 1)) != 0;
        }
    }
    func_battle_01F51A98((BtEnv *) &*(int *) ((char *) rw + 0x8), n);
}

void func_battle_01F0AED0(BtResWork *rw, int b)
{
    int *v = (int *) rw->x2C;
    switch (((int (*)(int *)) func_battle_01F0AD28)(v)) {
    default:
        func_001051D0("btviewer.c", 0x162, "0");
    case 1:
        ((void (*)(int *)) func_battle_01F0AF80)(v);
        func_battle_01F0AC90(rw);
        return;
    case 2:
        ((void (*)(int *)) func_battle_01F0AFC8)(v);
        func_battle_01F0AC90(rw);
    case 0:
        break;
    }
}

void func_battle_01F0AF80(BtUnit *unit)
{
    BtEnv *env;

    env = unit->xAC;
    func_battle_01F0FC00(env, 0);
    func_battle_01F2D898(unit);
    func_battle_01F0FC00(env, 1);
}

void func_battle_01F0AFC8(BtUnit *unit)
{
    BtEnv *env;

    env = unit->xAC;
    func_battle_01F0FC00(env, 0);
    func_battle_01F2EB68(unit);
    func_battle_01F0FC00(env, 1);
}

void func_battle_01F0B010(BtResWork *rw, BtEnv *env, int c)
{
    int *l = (int *) ((char *) rw + 0x34);
    BtUnit *u;
    BtUnit *t;
    rw->xE4 = c;
    func_battle_01F0AC78(rw, (int) env);
    func_battle_01F0E078(env, rw->x2C);
    u = env->xA0;
    func_battle_01F45A28((void *) l, env, c);
    if (l[0] != 0) {
        t = func_battle_01F45E30((void *) l, rw->x2C, u);
        if (t != NULL) {
            func_battle_01F55F28(rw->x4, 0);
            func_battle_01F0B0D8(rw, env, t, -1);
            func_battle_01F55F28(rw->x4, 1);
        }
        rw->xE4 = 0;
    }
}

void func_battle_01F0B0D8(BtUnitWork *uw, BtEnv *env, BtUnit *unit, int d)
{
    func_battle_01F0F598((int) env, (int) unit, d, (int) func_battle_01F0AB98, (int) uw);
}
