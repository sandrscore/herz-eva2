#include "common.h"
#include "battle.h"
#include "desktop_pointer.h"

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
        DESKTOP_WALK(0);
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

struct Ul0 { int n; int id[16]; BtUnit * u[16]; float x[16]; int k[16]; };
static inline void listAdd(BtUlist *l, int v)
{
    if (l->x0 < 16) {
        l->x4[l->x0++] = v;
    }
}
void func_battle_01F13D98(BtUnit *arg0, BtEnv *arg1, int arg2)
{
    BtUlist l;
    BtUnitWork *w = arg0->xA8;
    BtUnit *a = NULL, *b = NULL;
    int c = 0;
    int i, j, r;
    func_battle_01F326F0(w, arg1, 1);
    l.x0 = 0;
    if (arg2 == 0) {
        listAdd(&l, 0x66);
    } else {
        c = func_battle_01F3BCA8(arg0);
        if (c != 0) {
            listAdd(&l, 0x64);
        }
        b = func_battle_01F3BD08(arg0, 0);
        if (b != NULL && !btFlagGet(arg0->flag, 29)) {
            func_battle_01F14178(arg0, &l, 0x65);
        }
        a = func_battle_01F10CF8(arg0);
        if ((*(int *) ((char *) w + 0x38)) != 0) {
            if (func_battle_01F44C28()) {
                func_battle_01F3D1D8(arg0, (int) &l, 3);
            } else {
                func_battle_01F3D330(arg0, &l, 3);
                for (i = 0; i < l.x0; i++) {
                    ((struct Ul0 *) &l)->u[i] = (BtUnit *) w->x38;
                    ((struct Ul0 *) &l)->x[i] = w->x40.x;
                    ((struct Ul0 *) &l)->k[i] = *(int *) &w->x40.y;
                }
            }
        }
        listAdd(&l, 0x66);
        if (a == NULL && b == NULL && *(int *) &arg0->x40 != 0 && !btFlagGet(arg0->flag, 29)) {
            listAdd(&l, 0x68);
        }
        if (a != NULL && !btFlagGet(arg0->flag, 29)) {
            func_battle_01F14178(arg0, &l, 0x69);
        }
        if (c == 0 && func_battle_01F3BF18(arg0) && !btFlagGet(arg1->flag, 37)) {
            listAdd(&l, 0x6B);
        }
        if (((int (*)(BtUnit *)) func_battle_01F1A1C0)(arg0)) {
            listAdd(&l, 0x67);
        }
    }
    func_battle_01F4EBD0(arg1->x20C, 0);
    r = func_battle_01F141B0(arg0, (int *) &l);
    func_battle_01F4EBD0(arg1->x20C, 1);
    if (r == 0) {
        return;
    }
    func_battle_01F0FBD0(arg1);
    switch (r) {
    case 0x64:
        func_battle_01F1B2C8(arg0, c);
        break;
    case 0x6B:
        func_battle_01F1B1A8(arg0, 0);
        break;
    case 0x65:
        func_battle_01F1B3B8(arg0, b);
        break;
    case 0x66:
        func_battle_01F0E338(arg1);
        break;
    case 0x67:
        func_battle_01F1A158(arg1);
        break;
    case 0x68:
        func_battle_01F1B780(arg0);
        break;
    case 0x69:
        func_battle_01F1B660(arg0, a);
        break;
    default:
        j = func_battle_01F46FF0((int *) &l, r);
        if (j >= 0) {
            w->x38 = (BtUnit *) ((struct Ul0 *) &l)->u[j];
            w->x40.x = ((struct Ul0 *) &l)->x[j];
            *(int *) &w->x40.y = ((struct Ul0 *) &l)->k[j];
            func_battle_01F3B8D0(arg0, arg1, r);
        }
        break;
    }
}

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
    DESKTOP_BACK(1);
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
