#include "common.h"
#include "battle.h"

void func_battle_01F2F710(BtUnit *unit, BtEnv *env)
{
    BtUnitWork *w = unit->xA8;
    int r;
    if (D_001DC368 & 0x200) {
        return;
    }
    func_battle_01F3C5D8(unit);
    func_battle_01F31AA8(w, unit);
    func_battle_01F32080(w, unit);
    if (func_battle_01F321F0(w) != 0) {
        func_battle_01F2F8E8(w, env);
    }
    if (func_battle_01F35EC0((BtLaughInfo *) &w->x4) == 0 && (*(short *) &unit->x90 != 0 || func_battle_01F31EC0(w) == 0 || func_battle_01F2FA18(w, env) == 0)) {
        if (w->xA8 != 0) {
            if (func_battle_01F2FEC8(w) == 0) {
                goto none;
            }
            switch (w->xA8) {
            default:
                func_001051D0("btangel.c", 0x56, "0");
                goto melee;
            case 5:
                r = func_battle_01F2FF18(w);
                goto check;
            case 3:
            case 6:
            melee:
                func_battle_01F2FE90(w, env);
                break;
            case 2:
                r = func_battle_01F2FF60(w);
            check:
                if (r == 0) {
                    goto none;
                }
            case 1:
            case 4:
                func_battle_01F2FE00(w, env);
                break;
            }
        } else {
            goto idle;
        none:
            func_battle_01F31F38(w);
        idle:
            func_battle_01F2FDC8(w, (int) env);
        }
        func_battle_01F30FB0(w, (int) env);
        func_battle_01F30610(unit);
        func_battle_01F2FD48(w, unit, env);
        func_battle_01F358F0(env);
    }
    if (!btFlagGet(unit->flag, 25)) {
        func_battle_01F3AAF0(env->x118, unit);
        GM_NO_SIBCALL(unit);
    }
}

void func_battle_01F2F8E8(BtUnitWork *uw, BtEnv *env)
{
    BtUnit *u = uw->x0;
    int a;
    if (u->x4 == 0xF) {
        uw->xA0 = ((int (*)(BtUnit *, BtEnv *)) func_battle_01F10B90)(u, env);
        return;
    }
    if (env->xA4 != NULL) {
        uw->xA0 = func_battle_01F40440(&u->x60, &env->xA4->x60);
        return;
    }
    if (func_battle_01F44AB0() != 0 || func_battle_01F44AF0() != 0) {
        if (env->xAC != NULL) {
            a = func_battle_01F40440(&u->x60, &env->xB0->x60);
            if (a >= 0x1000 && a < 0x7000) {
                uw->xA0 = a;
                return;
            }
        }
    }
loop:
        a = uw->xA0 = func_battle_01F32228(uw);
        if (u->x60.x < 3.2f) {
            if (a > 0x4000) {
                goto loop;
            }
        } else if (u->x60.x > uw->x70 - 3.2f) {
            if (a < 0x4000) {
                goto loop;
            }
        }
}

struct Rl { int n; int id[67]; };
struct Rc { int x0, x4; int x8, xC; short x10, x12; };
int func_battle_01F2FA18(BtUnitWork *arg0, BtEnv *arg1)
{
    struct Rl l;
    BtUnit *t, *u;
    struct Rc *c;
    int id, d;
    t = (void *) func_battle_01F31EC8(arg0);
    if (t == NULL) {
        return 0;
    }
    u = arg0->x0;
    func_battle_01F40518(&u->x60, &t->x60, (void *) &arg0->xB0, (void *) &arg0->xB4);
    func_battle_01F30280(u, (void *) &l);
    if (l.n == 0) {
        return 0;
    }
    id = l.id[func_0010CC00(l.n)];
    c = (void *) func_battle_01F40A50(id);
    if (func_0010CC00(c->x12) != 0) {
        return 0;
    }
    func_battle_01F372C8(u, c->x10);
    if (btFlagGet(t->flag, 3)) {
        BtUnit *w = (void *) func_battle_01F3B358(arg1->x118, t);
        t = w != NULL ? w : t;
    }
    if (btFlagGet(t->flag, 4)) {
        if (func_battle_01F2FBB8(u, t, id) != 0) {
            return 1;
        }
    } else {
        if (func_battle_01F30460(u, t, id) != 0) {
            return 1;
        }
        d = (int) func_battle_01F40AF0(id);
        if (func_battle_01F30558((void *) d, u, t) != 0) {
            func_battle_01F2FFA8(u, arg1, (void *) d);
        }
        func_battle_01F38648((int) u, (int) t, c->x4);
    }
    if (id == 0x1C && btFlagGet(t->flag, 3)) {
        func_battle_01F29BD0(u, (void *) t);
    }
    return 1;
}

int func_battle_01F2FBB8(BtUnit *unit, BtUnit *unit2, int c)
{
    int half = 0, r = 0, k;
    BtEnv *env = unit->xAC;
    BtAngelInfo *t = (BtAngelInfo *) func_battle_01F40A50(c);
    if (c == 0x18) {
        half = func_0010CC00(10) < 2;
    }
    if (func_battle_01F40F18(unit, unit2, c, half) != 0) {
        func_battle_01F29CB8(unit2, unit);
        func_00164C18(0xA29, 1);
        r = 1;
    } else {
        if (func_battle_01F30460(unit, unit2, c) != 0) {
            return 0;
        }
        if (func_battle_01F30388(unit, unit2) == 0) {
            k = func_battle_01F40AF0(c);
            if (func_battle_01F30558(k, unit, unit2) != 0) {
                func_battle_01F2FFA8(unit, env, k);
            }
        }
        func_battle_01F38648(unit, unit2, ((int *) t)[1]);
        if (env->x1 != 0) {
            goto end;
        }
        if ((((unsigned short *) t)[16] & 0x40) && !half && btFlagGet(unit2->flag, 5) && !btFlagGet(unit2->flag, 33)) {
            func_battle_01F1CAB0(unit->xAC);
        }
    }
    func_battle_01F41220(unit, unit2);
end:
    return r;
}

void func_battle_01F2FD48(BtUnitWork *uw, BtUnit *unit, BtEnv *env)
{
    BtSimulaInfo2 *s;
    if (!btFlagGet(env->flag, 0)) {
        if (unit->x60.z >= uw->x78) {
            s = &env->x224;
            if (s->x0 != 0) {
                func_battle_01F10908(s);
            } else {
                func_battle_01F1BBF8(unit, env);
                func_battle_01F0CD40(env, 1);
            }
        }
    }
    GM_NO_SIBCALL(uw);
}

void func_battle_01F2FDC8(BtUnitWork *uw, int b)
{
    BtUnit *unit;

    unit = uw->x0;
    func_battle_01F37C20(unit, (BtEnv *) b, uw->xA0, 1.0f);
    func_battle_01F306C8(unit);
}

void func_battle_01F2FE00(BtUnitWork *uw, BtEnv *env)
{
    int dir;
    float len;
    BtUnit *u = (BtUnit *) uw->x0;
    func_battle_01F40518(&u->x60, (BtPos *) ((char *) uw->xAC + 0x60), &dir, &len);
    if (len < 0.128f) {
        func_battle_01F37288(u, dir);
    } else {
        func_battle_01F37C20(u, env, dir, 1.0f);
        func_battle_01F306C8(u);
    }
}

void func_battle_01F2FE90(BtUnitWork *uw, BtEnv *env)
{
    BtUnit *unit;

    unit = uw->x0;
    func_battle_01F37288(unit, func_battle_01F40440(&unit->x60, uw->xAC + 6));
}

int func_battle_01F2FEC8(BtUnitWork *uw)
{
    BtUnit *unit;

    unit = func_battle_01F31EC8(uw);
    return (unit == NULL) ? 0 : (func_battle_01F40318(&uw->x0->x60, &unit->x60) <= uw->xB8) ? 1 : 0;
}

int func_battle_01F2FF18(BtUnitWork *uw)
{
    if (func_battle_01F37B48(uw->x0) < 0.5f) {
        uw->xA8 = 0;
        return 0;
    }
    return 1;
}

int func_battle_01F2FF60(BtUnitWork *uw)
{
    return (unsigned int) (((func_battle_01F40440(&uw->x0->x60, uw->xAC + 6) - uw->xA0) & 0xFFFF) + 0x800) < 0x1000U;
}

void func_battle_01F2FFA8(BtUnit *unit, BtEnv *env, int c2)
{
    struct Ds { int x0, x4, x8; int xC; int x10, x14, x18, x1C, x20, x24, x28, x2C, x30; char pad[0xC]; } d;
    BtUnitWork *w = unit->xA8;
    BtUnit *t = (BtUnit *) w->xAC;
    if (t == NULL) {
        func_001051D0("btangel.c", 0x20B, "target!=NULL");
    }
    if (func_battle_01F28AA0(c2, unit, t) != 0) {
        return;
    }
    d.x0 = c2;
    if (w->xB0 >= 0x4000 && w->xB0 < 0xC000) {
        d.x4 = 1;
    } else {
        d.x4 = 0;
    }
    d.x8 = -1;
    d.xC = t->x4;
    d.x14 = unit->x4;
    d.x10 = 0;
    d.x1C = func_battle_01F408E0(unit->x60.x);
    d.x20 = func_battle_01F40918(unit->x60.z);
    d.x18 = func_battle_01F29128(unit);
    d.x24 = func_battle_01F3BF18(t) != 0;
    d.x28 = btFlagGet(t->flag, 8);
    d.x30 = !btFlagGet(t->flag, 7);
    if (func_battle_01F29358(&d, env) == 0 && func_battle_01F291F0(&d, t) == 0 && func_battle_01F292A0(&d, t) == 0) {
        func_battle_01F28BF8(&d, env);
    }
}

void func_battle_01F30108(BtUnit *unit, BtEnv *env, int c)
{
    int buf[16];

    buf[2] = -1;
    buf[5] = unit->x4;
    buf[1] = (unsigned int) ((unsigned short) unit->x70 - 0x4000) > 0x7FFFU;
    buf[0] = c;
    buf[3] = 0;
    buf[4] = 0;
    if (c == 0x47) {
        buf[5] = 0x21;
    }
    buf[6] = 0;
    buf[7] = func_battle_01F408E0(unit->x60.x);
    buf[8] = func_battle_01F40918(unit->x60.z);
    buf[6] = func_battle_01F29128(unit);
    buf[9] = 0;
    buf[10] = 0;
    buf[12] = 0;
    func_battle_01F28BF8(buf, env);
}

int func_battle_01F301B8(int a, int b, int c)
{
    return (int) ((func_battle_01F30218((void *) a) * 12.5f) / 0.1f) / 100;
}

float func_battle_01F30218(BtUnit *unit)
{
    float t;
    if (func_battle_01F44C50() != 0) {
        return 0.0f;
    }
    if (btFlagGet(unit->xAC->flag, 0)) {
        return 0.0f;
    }
    t = *(float *) ((char *) unit->xA8 + 0x78) - unit->x60.z;
    if (t < 0.0f) {
        t = 0.0f;
    }
    return t;
}

void func_battle_01F30280(BtUnit *unit, float *p)
{
    int *w = (int *) unit->xA8;
    int d = btAngleDiff(unit->x70, w[44]);
    int a = func_battle_01F3FDC8(d, ((float *) w)[45]);
    int b = 0;
    if (unit->x74 != NULL) {
        b = func_battle_01F3FE98(unit->x74, d, ((float *) w)[45]) != 0;
    }
    *p = 0.0f;
    ((void (*)(int, int, float *)) w[53])(a, b, p);
}

void func_battle_01F30330(BtUnit *unit, int b)
{
    BtEff *eff;

    if (b != 0) {
        func_battle_01F320A8(unit->xA8, b);
        eff = func_battle_01F51DA0(4U, &unit->x60);
        if (eff != NULL) {
            func_battle_01F0EE28(unit->xAC, eff);
        }
    }
}

int func_battle_01F30388(BtUnit *unit, BtUnit *unit2)
{
    if (unit->x4 != 0xB) {
        return 0;
    }
    if (unit2->x4 != 2) {
        return 0;
    }
    if (btFlagGet(unit2->flag, 43)) {
        return 0;
    }
    if (btFlagGet(unit->xAC->flag, 25)) {
        return 0;
    }
    btFlagOn(unit->xAC->flag, 25);
    func_battle_01F30408((int) unit->xAC, unit, unit2);
    return 1;
}

void func_battle_01F30408(int a, BtUnit *unit, BtUnit *unit2)
{
    BtUnitWork *uw;

    uw = unit->xA8;
    if (uw->xAC == NULL) {
        uw->xAC = (BtPos *) unit2;
    }
    func_battle_01F1CCA0(a);
    func_battle_01F29C08();
    func_battle_01F3CA38(unit2);
    func_00164C18(0xA05, 1);
    func_battle_01F13700();
}

int func_battle_01F30460(BtUnit *unit, BtUnit *unit2, int c2)
{
    BtEnv *e = unit->xAC;
    if (c2 != 0x22) {
        return 0;
    }
    if (!btFlagGet(unit2->flag, 3)) {
        return 0;
    }
    if (unit->x4 != 0xD) {
        func_001051D0("btangel.c", 0x2F0, "agl->uid==uid_アルミサエル");
    }
    func_battle_01F304F0(e, (BtAngelInfo *) unit, unit2);
    return 1;
}

void func_battle_01F304F0(BtEnv *env, BtAngelInfo *self, BtUnit *unit)
{
    func_battle_01F1CCD8(unit);
    func_battle_01F45370(env->x208, unit->xC, 1);
    func_battle_01F0CD40(self->xAC, btFlagGet(unit->flag, 4) ? 4 : 2);
}

int func_battle_01F30558(int a, BtUnit *unit, BtUnit *unit2)
{
    BtEnv *e = unit->xAC;
    if (a != -1 && !btFlagGet(e->flag, 3) && btFlagGet(unit2->flag, 3)) {
        if (e->x0 == 1) {
            if (btFlagGet(unit2->flag, 4) || func_battle_01F37600(unit2) != 0) {
                if (func_battle_01F40250((int) unit->x7C, a) != 0) {
                    return 1;
                }
            }
        } else if (e->x0 == 2) {
            if (func_battle_01F37B80(unit) != 0) {
                if (func_battle_01F40250((int) unit->x7C, a) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

int func_battle_01F30610(BtUnit *unit)
{
    BtEnv *env;

    env = unit->xAC;
    if (!((func_00159D20() == 5) && !btFlagGet(env->flag, 27) && (func_battle_01F13728(env) != 0))) {
    } else {
        func_battle_01F39488(env);
    }
}

void func_battle_01F30668(BtAngelInfo2 *self)
{
    func_0012E410("angel");
    func_001137C8(2, 2, "b_stat:%s", func_battle_01F56E20(self->xA8));
    func_0012E5E0("angel");
}

static inline void btDirLen(BtPos *a, BtPos *b, int *dir, float *len)
{
    func_battle_01F40518(a, b, dir, len);
}
void func_battle_01F306C8(BtUnit *arg0)
{
    BtEnv *e = arg0->xAC;
    int i;
    BtUnit *u;
    int dir;
    float len;
    for (i = 0; i < (int) e->xAC; i++) {
        u = ((BtUnit **) &e->xB0)[i];
        btDirLen(&arg0->x60, &u->x60, &dir, &len);
        if (len < 0.064f) {
            func_battle_01F35E60((BtUnitWork *) &u->xA8->x4, dir);
        }
    }
}
