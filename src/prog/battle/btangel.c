#include "common.h"
#include "battle.h"

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btangel", D_battle_01F6FE88);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btangel", func_battle_01F2F710);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btangel", func_battle_01F2F8E8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btangel", func_battle_01F2FA18);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btangel", func_battle_01F2FBB8);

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

void func_battle_01F2FE90(BtUnitWork *uw, int b)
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

int func_battle_01F2FF60(BtUnitWork *uw, int b)
{
    return (unsigned int) (((func_battle_01F40440(&uw->x0->x60, uw->xAC + 6) - uw->xA0) & 0xFFFF) + 0x800) < 0x1000U;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btangel", func_battle_01F2FFA8);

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

INCLUDE_ASM("asm/prog/battle/nonmatchings/btangel", func_battle_01F30388);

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

INCLUDE_ASM("asm/prog/battle/nonmatchings/btangel", func_battle_01F30460);

void func_battle_01F304F0(BtEnv *env, BtAngelInfo *self, BtUnit *unit)
{
    func_battle_01F1CCD8(unit);
    func_battle_01F45370(env->x208, unit->xC, 1);
    func_battle_01F0CD40(self->xAC, btFlagGet(unit->flag, 4) ? 4 : 2);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btangel", func_battle_01F30558);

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
