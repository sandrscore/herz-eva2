#include "common.h"
#include "battle.h"

void func_battle_01F06378(BtEnv *env, BtWork *work)
{
    struct { int on[4]; int v[4]; } s;
    int i, id;
    for (i = 0; i < work->x4; i++) {
        id = work->x14[i];
        if (func_00166C40(id)) {
            *(int *) &s.v[i] = func_00166B80(id);
            func_00166BA0(id, 1);
            *(int *) &s.on[i] = 1;
        } else {
            *(int *) &s.on[i] = 0;
        }
    }
    func_battle_01F064A8(env, work);
    for (i = 0; i < work->x4; i++) {
        if (*(int *) &s.on[i]) {
            id = work->x14[i];
            if (func_00166B80(id) == 1) {
                func_00166BA0(id, *(int *) &s.v[i]);
            }
        }
    }
}

void func_battle_01F064A8(BtEnv *env, BtWork *work)
{
    func_battle_01F0C5A8(env, 1);
    func_battle_01F0C600(env, work);
    func_battle_01F066F0(env, work);
    func_battle_01F0E118(env);
    func_battle_01F588A8();
    func_battle_01F1BC98(env);
retry:
    while (1) {
        hhTaskTrans();
        func_battle_01F17E40(env);
        if (env->x1 != 0) {
            break;
        }
        func_battle_01F0B1B0(env);
        func_battle_01F0CCC0(env);
    }
    func_battle_01F0E560(env);
    if (env->x1 == 1) {
        env->x1 = 0;
        func_battle_01F06F40(env, work);
        goto retry;
    }
    func_battle_01F0E2C8(env);
    func_battle_01F0C800(env);
    func_00110848();
    hhTaskSleep(8);
    switch (env->x1) {
    default:
        func_001051D0("btplay.c", 0x79, "0");
    case 1:
    case 3:
    case 4:
    case 5:
    case 9:
        work->xD4 = 3;
        break;
    case 2:
    case 6:
    case 7:
    case 8:
        work->xD4 = 1;
        break;
    }
}

void func_battle_01F065F0(void)
{
    func_battle_01F4BFF8();
    func_battle_01F49488();
    func_battle_01F48978();
    func_battle_01F47038();
    func_battle_01F36490();
    func_battle_01F49A00();
    func_battle_01F507E8();
    func_battle_01F4F710();
    func_battle_01F317B0();
    func_battle_01F51D50();
    func_battle_01F53278();
    func_battle_01F52C68();
    func_battle_01F55B50();
    func_battle_01F06D50();
}

void func_battle_01F06670(void)
{
    func_battle_01F55BB8();
    func_battle_01F52D70();
    func_battle_01F532D0();
    func_battle_01F51D98();
    func_battle_01F317C0();
    func_battle_01F4F760();
    func_battle_01F50818();
    func_battle_01F49A68();
    func_battle_01F36500();
    func_battle_01F470B8();
    func_battle_01F489F0();
    func_battle_01F49520();
    func_battle_01F4C048();
    func_001382D8();
}

void func_battle_01F066F0(BtEnv *env, BtWork *work)
{
    BtUnit *u;
    int i;
    for (i = 0; i < work->x4; i++) {
        u = func_battle_01F069E0(env, work, i);
        if (*(int *) &u->xC == func_00159D20()) {
            func_battle_01F375B8(u, (int) func_battle_01F13B20);
            env->x94 = u->x98;
            func_battle_01F0CC58(env, u);
            func_battle_01F0D400(env, u);
            btFlagOn(u->flag, 4);
            btFlagOn(u->flag, 5);
            if (func_battle_01F44BA8() != 0) {
                btFlagOn(u->flag, 28);
            }
        }
        if (i == 0) {
            func_battle_01F36ED8(env->x98, &u->x60);
        }
        if (func_battle_01F44B80() != 0) {
            break;
        }
    }
    for (i = 0; i < work->x6; i++) {
        func_battle_01F06C18(env, work, i);
    }
    for (i = 0; i < work->x88; i++) {
        func_battle_01F06948(env, work, i);
    }
    if (btFlagGet((char *) work + 2, 2)) {
        func_battle_01F068A0(env, work);
    }
    switch (env->x0) {
    case 1:
    case 2:
        break;
    case 3:
    case 4:
    case 5:
        env->x90 = NULL;
        env->x94 = NULL;
        break;
    }
}

BtUnit *func_battle_01F068A0(BtEnv *env, BtWork *work)
{
    BtUnit *n;

    n = func_battle_01F36558(0x10, 0);
    func_battle_01F375C0(n, func_battle_01F40E88(0x10));
    func_battle_01F375E0(n, func_battle_01F40ED0(0x10));
    func_battle_01F36ED8(n, func_battle_01F40640(&work->xAC));
    func_battle_01F36F28(n, -0x4000);
    func_battle_01F0D788(env, n);
    n->xA8 = func_battle_01F317C8(n);
    return n;
}

BtUnit *func_battle_01F06948(BtEnv *env, BtWork *work, int c)
{
    BtUnit *n;

    n = func_battle_01F36558(0x11, 0);
    func_battle_01F36ED8(n, func_battle_01F40640((BtWork *) ((char *) work + (c * 4) + 0x8C)));
    func_battle_01F36F28(n, -0x4000);
    func_battle_01F0D788(env, n);
    n->x2F = (char) c;
    n->xA8 = func_battle_01F317C8(n);
    return n;
}

BtUnit *func_battle_01F069E0(BtEnv *env, BtWork *work, int c2)
{
    struct Wk { int x0, x4; struct { int id[12]; short x30[3]; } t; } *w = (struct Wk *) work;
    int id = w->t.id[c2];
    BtUnit *u;
    if (func_battle_01F44B80() != 0) {
        u = func_battle_01F36558(id, w->t.id[c2 + 1]);
    } else {
        u = func_battle_01F36558(id, 0);
        func_battle_01F3E350(u);
    }
    func_battle_01F375E0(u, func_battle_01F40ED0(id));
    func_battle_01F36ED8(u, func_battle_01F40640((BtMiscInfo *) &work->x2C[c2]));
    func_battle_01F36F28(u, -0x4000);
    func_battle_01F0D788(env, u);
    u->x2F = c2;
    u->xA8 = func_battle_01F317C8(u);
    switch (env->x0) {
    default:
        func_001051D0("btplay.c", 0x14A, "0");
    case 1:
    case 2:
    case 3:
    case 4:
        if (w->t.x30[c2] >= 0) {
            func_battle_01F06B58(u, env, work, c2);
        }
        break;
    case 5:
        break;
    }
    func_battle_01F3C008(u, work->x20[c2]);
    if (btFlagGet(u->flag, 12)) {
        u->x2C = 3;
    }
    return u;
}

void func_battle_01F06B58(BtUnit *unit2, BtEnv *env, BtWork *work, int d)
{
    BtPos pos;
    BtCityInfo3 *info;
    BtUnit *unit3;
    float val;
    float val2;
    short n;

    n = *(short *) ((char *) ((BtWork *) ((char *) work + (d * 2))) + 0x38);
    if (n >= 0) {
        info = func_battle_01F439D0(work->xDC, (int) n);
        val = (float) info->x2;
        val2 = (float) info->x4;
        *(int *) &pos.y = 0;
        pos.x = val * 0.1f;
        pos.z = val2 * 0.1f;
        unit3 = func_battle_01F3A580(env->x118, &pos);
        if (unit3 == NULL) {
            func_001051D0("btplay.c", 0x179, "unit!=NULL");
        }
        func_battle_01F3BDC0(unit2, unit3);
    }
}

BtUnit *func_battle_01F06C18(BtEnv *env, BtWork *work, int c)
{
    struct Pw { char pad[0x40]; int id[9]; short p[8][2]; } *s = (struct Pw *) work;
    int id = s->id[c];
    BtUnit *u;
    if (id == 0xF) {
        u = func_battle_01F36558(0xF, c);
    } else {
        u = func_battle_01F36558(id, 0);
    }
    func_battle_01F375C0(u, func_battle_01F40E88(id));
    func_battle_01F375E0(u, func_battle_01F40ED0(id));
    func_battle_01F36ED8(u, func_battle_01F40640((BtMiscInfo *) s->p[c]));
    func_battle_01F36F28(u, 0x4000);
    func_battle_01F375B8(u, (int) func_battle_01F2F710);
    func_battle_01F0D788(env, u);
    env->x90 = u->x98;
    if (id == 0xF) {
        btFlagOn(u->flag, 26);
    }
    if (id == 9) {
        btFlagOn(u->flag, 30);
    }
    u->xA8 = func_battle_01F317C8(u);
    return u;
}

void func_battle_01F06D50(void)
{
    hhLightColorRGBSet(func_00139138()->x10, 0.8f, 0.8f, 0.8f);
    func_00139138()->x4 = 0;
    func_00139138()->x8 = 0;
    func_00139138()->xC = 0;
}
