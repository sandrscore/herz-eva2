#include "common.h"
#include "battle.h"

void func_battle_01F06DA8(BtWork *work)
{
    BtGeofroInfo g;
    func_0017ABA0();
    func_battle_01F58770();
    func_battle_01F06E30(work, &g);
    work->x12C = g.x10;
    func_battle_01F28368(&g.x0);
    func_battle_01F287F0((work->xDC != &work->x104) ? 0 : 2, g.x10);
    func_battle_01F521A0();
    func_battle_01F528F8();
    func_battle_01F525C8();
    func_0017AC88();
}

struct Gf { int x0; int id[3]; int x10; };
void func_battle_01F06E30(BtWork *arg0, BtGeofroInfo *arg1)
{
    struct Gf *g = (struct Gf *) arg1;
    int i;
    g->x0 = func_battle_01F449A0();
    for (i = 0; i < 3; i++) {
        if (i < arg0->x4) {
            g->id[i] = arg0->x8[i];
            func_battle_01F29190(&g->id[i]);
        } else {
            g->id[i] = 0;
        }
    }
    if (func_battle_01F449A0() == 0x1D) {
        g->id[1] = 3;
    }
    g->x10 = func_battle_01F28F60();
}

void func_battle_01F06F10(void)
{
    func_battle_01F525F0();
    func_battle_01F52920();
    func_battle_01F521C8();
    func_battle_01F28910();
}

void func_battle_01F06F40(BtEnv *env, BtWork *work)
{
    BtCity *city;
    BtUnit *unit;

    city = &work->xE0;
    func_battle_01F0C8B0(env, 0);
    func_battle_01F0F4D8(env, NULL);
    func_battle_01F0EFA8(env);
    func_battle_01F100B0(env);
    func_battle_01F102A8(env);
    func_battle_01F0FE10(env);
    func_001382D8();
    func_battle_01F0CF70(env, 0);
    func_battle_01F0CC58(env, env->x98);
    func_battle_01F07068(env, work);
    func_battle_01F0F088(env);
    func_battle_01F0E2F8(env);
    func_battle_01F07A88();
    func_battle_01F1BC60(env);
    unit = env->x9C;
    if (unit != NULL) {
        func_battle_01F0CC58(env, unit);
    } else {
        func_battle_01F0CF70(env, 1);
    }
    func_battle_01F58910();
    func_battle_01F29D28();
    func_0015C8C0(0xC8);
    func_battle_01F443F8(city, 0.4f);
    func_battle_01F44390(city, 0.4f);
}

void func_battle_01F07068(BtEnv *env, BtWork *work)
{
    func_battle_01F070F0(env);
    func_battle_01F071D0(env, work);
    func_battle_01F079B8(env, work);
    func_battle_01F07418(env);
    func_battle_01F072A0(env, work);
    func_battle_01F0D030(env, (int) &env->xC0->x60);
    func_battle_01F07718(env);
    btFlagOn(env->flag, 23);
}

void func_battle_01F070F0(BtEnv *env)
{
    BtCable *cable;
    BtUnit *unit;
    BtUnit *unit2;
    char n;

    unit2 = env->x80;
    if (unit2 != NULL) {
        do {
            n = unit2->flag[0];
            unit = unit2->x0;
            if (n & 8) {
                cable = unit2->x9C;
                if (func_battle_01F3BF18(unit2) != 0) {
                    func_battle_01F3DF88(cable->x8);
                }
                func_battle_01F50A20(cable, NULL);
                func_battle_01F37A30(unit2);
                func_battle_01F37A78(unit2);
            } else if (n & 2) {
                func_battle_01F37A30(unit2);
            } else if ((unit2->x4 ^ 0x11) == 0) {
                func_battle_01F0D7A0(env, unit2);
                func_battle_01F36CC8(unit2);
            }
            unit2 = unit;
        } while (unit2 != NULL);
    }
}

void func_battle_01F071D0(BtEnv *env, BtWork *work)
{
    void *p = &work->x104;
    work->xDC = p;
    func_battle_01F4D1D0(&env->x10);
    func_battle_01F0FF88(env);
    func_battle_01F3F958(&env->x60);
    func_battle_01F399C0((int) env->x118);
    func_battle_01F4CF38(1);
    func_battle_01F287F0(2, work->x12C);
    func_battle_01F4D040(&env->x10, ((int *) p)[2]);
    func_battle_01F3F8F0(&env->x60, p);
    func_battle_01F0FF30(env);
    env->x58 = env;
    env->x60.x14 = env;
    env->x118 = func_battle_01F39878(work->xDC, env);
    btFlagOn(env->flag, 0);
}

void func_battle_01F072A0(BtEnv *env, BtWork *work)
{
    BtPos p;
    int n, i;
    BtUnit *u;
    BtUnitWork *w;
    BtCity *c = &work->x104;
    n = 100 - func_battle_01F43F10(c);
retry:
    p.z = (n * (func_0010CC00(15) + 100) / 100 * 10) * 0.1f / 12.5f;
    p.x = (func_0010CC00(c->xC - 4) + 2) * 0.1f;
    p.y = 0;
    for (i = 0; i < (int) env->xAC; i++) {
        if ((float) (int) func_battle_01F40318(&(&env->xB0)[i]->x60, &p) < 0.8f) {
            goto retry;
        }
    }
    u = env->xC0;
    func_battle_01F36ED8(u, &p);
    w = u->xA8;
    func_battle_01F31A90(w);
    func_battle_01F31930(w, u);
    btFlagOn(u->flag, 26);
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btgeofro", D_battle_01F655B0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btgeofro", func_battle_01F07418);

struct Xy { short x, y; };
void func_battle_01F075F8(BtCmap *arg0, BtPos *arg1)
{
    int l[4];
    int i;
    float x, z;
    func_00152A90(l, 4);
    for (i = 0; i < 4; i++) {
        x = arg1->x + 2.0f * (((struct Xy *) D_battle_01F5AB70)[l[i]].x * 0.1f);
        z = arg1->z + 2.0f * (((struct Xy *) D_battle_01F5AB70)[l[i]].y * 0.1f);
        if (func_battle_01F3F9F8(arg0, 1, x, z) != 0) {
            arg1->x = x;
            arg1->z = z;
            return;
        }
    }
    func_001051D0(D_battle_01F655B0, 0x156, "0");
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btgeofro", func_battle_01F07718);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btgeofro", func_battle_01F07918);

void func_battle_01F079B8(BtEnv *env2, BtWork *work)
{
    if (env2->xA4 != NULL) {
        func_001051D0(D_battle_01F655B0, 0x1B4, "env->nerv==NULL");
    }
    func_battle_01F07A10(env2, &work->x104);
}

void func_battle_01F07A10(BtEnv *env, BtCity *city)
{
    BtCityInfo5 *info;
    BtUnit *unit;

    info = func_battle_01F441A0(city);
    if (info != NULL) {
        unit = func_battle_01F36558(0x12, 0);
        func_battle_01F36E70(unit, (int) info->x2, (int) info->x4);
        func_battle_01F0D788(env, unit);
        env->xA4 = unit;
    }
}

struct S7 { char pad[0x794E]; short v; };
void func_battle_01F07A88(void)
{
    ((struct S7 *) &D_00384738)->v++;
    if (func_0010CC00(4) < ((struct S7 *) &D_00384738)->v) {
        func_00167F00(8);
    }
}
