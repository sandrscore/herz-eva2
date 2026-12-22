#include "common.h"
#include "battle.h"

int func_battle_01F10B90(BtUnit *unit, BtEnv *env)
{
    int n = (int) env->xAC;
    int k;
    int r;
    if (n == 0) {
        return func_0010CC00(0x10000);
    }
    if (env->xA8 != NULL) {
        k = (char) unit->x2F % (n + 1);
        if (k >= n) {
            r = func_battle_01F40440(&unit->x60, &env->xA8->x60);
            goto end;
        }
    } else {
        k = (char) unit->x2F % n;
    }
    r = func_battle_01F40440(&unit->x60, (BtPos *) (((int *) ((char *) env + 0xB0))[k] + 0x60));
end:
    return r;
}

int func_battle_01F10C38(BtEnv *env)
{
    BtUnit *u;
    BtUnit *next;
    int d = func_0015CDC8(0x2A);
    for (u = env->x84; u != NULL; u = next) {
        next = u->x0;
        if (u->x4 == 0xF) {
            btFlagOn(u->flag, 2);
            func_battle_01F37100(u, d);
            func_battle_01F36F48(u);
            func_battle_01F4B0B8(u->x98);
            func_battle_01F0DF90(env, u);
            func_battle_01F0D788(env, u);
        }
    }
    func_battle_01F0DCA0(env);
}

BtUnit *func_battle_01F10CF8(BtUnit *unit)
{
    BtUnit *u;
    BtEnv *e = unit->xAC;
    if (btFlagGet(unit->flag, 12)) {
        return NULL;
    }
    for (u = e->x84; u != NULL; u = u->x0) {
        if (u->x4 == 0xF && !btFlagGet(u->flag, 35) && !btFlagGet(u->flag, 36) && func_battle_01F40318(&u->x60, &unit->x60) < 0.1f) {
            break;
        }
    }
    return u;
}

static inline float btCos(int a)
{
    return cosf((((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f);
}
static inline float btSin(int a)
{
    return func_001B51E8((((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f);
}
void func_battle_01F10DB0(BtUnit *arg0, BtEnv *arg1)
{
    struct Nw { int x0; int x4[9]; int ang; float len; BtUnit *x30; } *w = (struct Nw *) arg0->xA8;
    BtPos q, *p;
    int a;
    if (D_001DC368 & 0x400) {
        return;
    }
    a = func_battle_01F372D8(arg0);
    if (func_battle_01F35EC0((BtLaughInfo *) w->x4) != 0) {
        return;
    }
    func_battle_01F10F60((void *) w, arg0);
    if (a != 0 || func_battle_01F11058((void *) w, arg0) == 0) {
        p = func_battle_01F31C78(w->x30->xA8);
        if (func_battle_01F40318(&arg0->x60, p) >= w->len) {
            q.x = p->x + w->len * btCos(w->ang);
            q.z = p->z + w->len * btSin(w->ang);
            func_battle_01F37C20(arg0, arg1, func_battle_01F40440(&arg0->x60, &q), 1.0f);
        } else {
            func_battle_01F37288(arg0, func_battle_01F40440(&arg0->x60, p));
        }
    }
}

void func_battle_01F10F60(BtUnitWork *uw, BtUnit *unit)
{
    int v[2];
    int i;
    BtEnv *e;
    BtUnit *u;
    e = unit->xAC;
    *(float *) &uw->x3C = D_battle_01F66FCC;
    *(BtUnit **) &uw->x30 = NULL;
    for (i = 0; i < e->xBC; i++) {
        u = (BtUnit *) (&e->xC0)[i];
        func_battle_01F40518(&unit->x60, &u->x60, &v[0], (float *) &v[1]);
        if (*(float *) &v[1] < *(float *) &uw->x3C) {
            *(float *) &uw->x3C = *(float *) &v[1];
            *(int *) &uw->x38 = v[0];
            *(BtUnit **) &uw->x30 = u;
            uw->x28 = (u->x2F << 16) / 9;
        }
    }
}

int func_battle_01F11058(int a, BtUnit *unit)
{
    BtUlist l;
    l.x0 = 0;
    func_battle_01F11290(unit, &l);
    if (l.x0 > 0) {
        func_battle_01F110C0(unit, unit->xAC, l.x4[func_0010CC00(l.x0)]);
        return 1;
    }
    return 0;
}

void func_battle_01F110C0(BtUnit *unit, BtEnv *env, int c)
{
    int *w = (int *) unit->xA8;
    int *a = (int *) func_battle_01F40A50(c);
    int n;
    func_battle_01F372C8(unit, ((short *) a)[8]);
    func_battle_01F30330((BtUnit *) w[12], ((short *) a)[10]);
    n = func_battle_01F40AF0(c);
    if (func_battle_01F11250(n, unit, (BtUnit *) w[12]) != 0) {
        func_battle_01F11170(unit, env, n);
    }
    func_battle_01F38648((int) unit, w[12], a[1]);
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt31", D_battle_01F66FCC);

void func_battle_01F11170(BtUnit *unit, BtEnv *env, int c2)
{
    BtDemotInfo s;
    BtUnitWork *w = unit->xA8;
    BtUnit *t = (BtUnit *) w->x30;
    if (t == NULL) {
        func_001051D0("btja2.c", 0xB3, "target!=NULL");
    }
    s.x0 = c2;
    if ((unsigned int) (*(int *) &w->x38 - 0x4000) < 0x8000) {
        s.x4 = 1;
    } else {
        s.x4 = 0;
    }
    s.x8 = -1;
    s.xC = unit->x4;
    s.x10 = 0;
    *(int *) &s.x14 = t->x4;
    s.x1C = func_battle_01F408E0(unit->x60.x);
    s.x20 = func_battle_01F40918(unit->x60.z);
    s.x18 = func_battle_01F29128(unit);
    s.x30 = 0;
    func_battle_01F28BF8(&s, env);
}

int func_battle_01F11250(int a, BtUnit *unit, BtUnit *unit2)
{
    if (a == -1) {
        return 0;
    }
    if (btFlagGet(unit->xAC->flag, 3)) {
        return 0;
    }
    return func_battle_01F37600(unit2) != 0;
}

void func_battle_01F11290(BtUnit *unit, BtUlist *list)
{
    BtUnitWork *w;
    int d;

    w = unit->xA8;
    d = btAngleDiff(unit->x70, (int) w->x38);
    switch (func_battle_01F3FDC8(d, *(float *) &w->x3C)) {
    default:
        func_001051D0("btja2.c", 0xF3, "0");
        break;
    case -1:
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        btUlistAdd(list, 0x33);
        btUlistAdd(list, 0x32);
        break;
    }
}
