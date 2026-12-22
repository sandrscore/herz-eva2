#include "common.h"
#include "battle.h"

void func_battle_01F1B8A0(BtEnv *env)
{
    D_battle_01F7904C = (int) env;
    env->x26C = 0;
    env->x270 = 0;
    env->x274 = 0;
}

void func_battle_01F1B8B8(void)
{
    func_battle_01F0ED28(D_battle_01F63440);
    hhTaskSleep(8U);
}

void func_battle_01F1B8E0(int a)
{
    func_battle_01F0ECB8((BtEnv *) a);
}

void func_battle_01F1B8F8(BtUnit *unit, BtEnv *env, int c)
{
    BtUnit *unit2;

    func_battle_01F1B8E0((int) env);
    func_battle_01F1C0E0(env, unit);
    func_battle_01F52A98(unit);
    hhTaskSleep(0x14U);
    func_battle_01F523B0(unit);
    func_battle_01F36CF0(unit, 0);
    if (c == 0) {
        func_battle_01F20288((BtEnv *) &env->x22C, 0x140);
        func_battle_01F1D520(unit);
    } else {
        func_battle_01F1D1E0((BtCounterInfo4 *) unit);
    }
    unit2 = env->x9C;
    if ((unit2 != NULL) && (unit2 != unit)) {
        func_battle_01F1C0E0(env, unit2);
    }
    func_battle_01F1B8B8();
}

void func_battle_01F1B9B8(BtUnit *unit, BtEnv *env)
{
    int *c;
    if (btFlagGet(env->flag, 12)) {
        return;
    }
    btFlagOn(env->flag, 12);
    if (D_001DC368 & 8) {
        return;
    }
    if (btFlagGet(env->flag, 0)) {
        return;
    }
    if (func_battle_01F44AB0() != 0) {
        func_battle_01F1B8E0(env);
        func_battle_01F20288(&env->x22C, 0xF0);
        func_battle_01F1D708();
        func_battle_01F1B8B8();
        return;
    }
    c = (int *) &env->x224;
    if (*c != 0) {
        func_battle_01F1B8E0(env);
        func_battle_01F10838((void *) c);
        func_battle_01F1B8B8();
        return;
    }
    if (func_battle_01F44AF0() != 0) {
        if (!btFlagGet(unit->flag, 9)) {
            func_battle_01F1B8E0(env);
            func_battle_01F1D9D8();
            func_battle_01F1B8B8();
        }
        return;
    }
    if (func_battle_01F44C28() != 0) {
        return;
    }
    func_battle_01F1B8E0(env);
    func_battle_01F1D0E0(unit);
    func_battle_01F1B8B8();
}

void func_battle_01F1BB30(BtUnit *unit, BtEnv *env)
{
    BtPos pos;

    if (!btFlagGet(unit->flag, 48)) {
        btFlagOn(unit->flag, 48);
        func_battle_01F1B8E0((int) env);
        func_battle_01F1C0E0(env, unit);
        pos = unit->x60;
        func_battle_01F36ED8(env->x98, &pos);
        if (!btFlagGet(env->flag, 12)) {
            btFlagOn(env->flag, 12);
            func_battle_01F1D0E0(unit);
        } else {
            func_battle_01F1D118((BtCounterInfo9 *) unit);
        }
        func_battle_01F1B8B8();
    }
}

void func_battle_01F1BBF8(BtUnit *unit, BtEnv *env)
{
    func_battle_01F1B8E0((int) env);
    func_battle_01F1C0E0(env, unit);
    func_battle_01F384E8(unit, 0x78);
    func_battle_01F1D080();
    func_battle_01F1B8B8();
    func_battle_01F58BF8(0x34, 0x78);
}

void func_battle_01F1BC60(BtEnv *env)
{
    func_battle_01F1B8E0((int) env);
    func_battle_01F20288((BtEnv *) &env->x22C, 0x80);
    func_battle_01F1D0A0();
    func_battle_01F1B8B8();
}

void func_battle_01F1BC98(BtEnv *env)
{
    int *p;
    if (func_battle_01F44AB0() != 0) {
        func_battle_01F1B8E0((int) env);
        func_battle_01F1D688();
        func_battle_01F1B8B8();
        btFlagOn(env->flag, 37);
        return;
    }
    p = (int *) &env->x224;
    if (*p != 0) {
        if (btFlagGet(&env->x208->x2, 4)) {
            func_battle_01F20A90(env);
            return;
        }
        func_battle_01F1B8E0((int) env);
        func_battle_01F107C8((int) p);
        func_battle_01F1B8B8();
        return;
    }
    if (func_battle_01F44BE8() != 0) {
        func_battle_01F1B8E0((int) env);
        func_battle_01F20288((BtEnv *) &env->x22C, 0x50);
        func_battle_01F1D8E8();
        func_battle_01F1B8B8();
        env->x270 = 0x78;
        env->x274 = 0x258;
        return;
    }
    if (func_battle_01F44AF0() != 0) {
        func_battle_01F1B8E0((int) env);
        func_battle_01F20288((BtEnv *) &env->x22C, 0x110);
        func_battle_01F1D968((BtEvent1Info2 *) env);
        func_battle_01F1B8B8();
        func_battle_01F15AA8(env);
        func_battle_01F1B8E0((int) env);
        func_battle_01F1D998();
        func_battle_01F1B8B8();
        func_battle_01F15A30((unsigned char *) env->x204, 1);
        return;
    }
    if (D_001DC368 & 8) {
        return;
    }
    func_battle_01F1B8E0((int) env);
    func_battle_01F1C0E0(env, env->xC0);
    func_battle_01F20288((BtEnv *) &env->x22C, 0xA0);
    func_battle_01F1D458();
    if (btFlagGet(&env->x208->x2, 2)) {
        func_battle_01F1DAC0();
    }
    if (env->x9C != NULL) {
        func_battle_01F1C0E0(env, env->x9C);
    } else {
        func_battle_01F1C0E0(env, env->x98);
    }
    func_battle_01F1B8B8();
}

void func_battle_01F1BEA8(BtCounterInfo2 *self)
{
    int n;
    int n2;

    n = self->x22C.x10.x34;
    n2 = n - 1;
    if (n != 0) {
        self->x22C.x10.x34 = n2;
        if ((n2 == 0) && (func_battle_01F44BE8() != 0)) {
            func_battle_01F1B8E0((int) self);
            func_battle_01F20288(&self->x22C, 0x60);
            func_battle_01F1D908();
            func_battle_01F1B8B8();
        }
    }
}

void func_battle_01F1BF18(BtCounterInfo3 *self)
{
    int n;

    n = self->x274;
    if (n != 0) {
        self->x274 = n - 1;
    }
}

void func_battle_01F1BF30(BtCounterInfo4 *self, BtUnit *unit, BtEnv *env)
{
    func_battle_01F1B8E0((int) env);
    func_battle_01F1C0E0(env, unit);
    func_battle_01F52A98(unit);
    hhTaskSleep(0x14U);
    func_battle_01F523D8(unit);
    if ((func_battle_01F449A0() == 0xB) && (self->x4 == 2)) {
        func_battle_01F1D2F8();
    } else if (func_battle_01F44AF0() != 0) {
        func_battle_01F1DA18();
    } else {
        func_battle_01F1D550();
    }
    func_battle_01F58AD0(0x78);
    func_battle_01F524F8(unit);
    func_battle_01F36CF0(unit, 0);
    func_battle_01F1B8B8();
}

void func_battle_01F1C010(BtUnit *unit, BtEnv *env)
{
    func_battle_01F0E588(env);
    func_battle_01F1B8E0((int) env);
    func_battle_01F1C0E0(env, unit);
    func_battle_01F52A98(unit);
    hhTaskSleep(0x14);
    if (!btFlagGet(unit->flag, 34)) {
        btFlagOn(unit->flag, 34);
        func_battle_01F37940(unit, 1);
        func_battle_01F1D5B0(env);
    } else {
        btFlagOn(unit->flag, 36);
        func_battle_01F523D8(unit);
        func_battle_01F36CF0(unit, 0);
        func_battle_01F1D5B0(env);
        func_battle_01F524F8(unit);
    }
    if (env->xA0 != NULL) {
        func_battle_01F1C0E0(env, env->xA0);
    }
    func_battle_01F1B8B8();
}

void func_battle_01F1C0E0(BtEnv *env, BtUnit *unit)
{
    BtPos a;
    BtPos b;
    int i;
    func_battle_01F378F8(unit);
    a = *(BtPos *) ((char *) env + 0x30);
    b.y = a.y;
    for (i = 0; i <= 0x5A; i++) {
        hhTaskTrans();
        if (func_battle_01F42DD8() != 0) {
            i = 0x5A;
        }
        b.x = func_battle_01F40830(a.x, unit->x60.x, i, 0x5A);
        b.z = func_battle_01F40830(a.z, unit->x60.z, i, 0x5A);
        func_battle_01F4D468((void *) ((char *) env + 0x10), (int) &b);
    }
}

static inline void btCounterTurn(BtUnit *unit, BtEnv *env)
{
    int r;
    if (btFlagGet(unit->flag, 4)) {
        func_battle_01F0E588(env);
        func_battle_01F1B8F8(unit, env, 0);
        func_battle_01F0CD40(env, 4);
        return;
    }
    if (env->x9C != NULL) {
        r = func_00152CB0(func_00159D20(), unit->xC);
        if (func_0010CC00(1500) < r && !btFlagGet(env->flag, 30)) {
            btFlagOn(env->flag, 30);
            func_battle_01F1B8F8(unit, env, 1);
            func_00167F00(8);
            func_battle_01F57378(func_00159D20(), -5);
            func_battle_01F3C770(env->x9C);
            func_battle_01F10460(env);
            return;
        }
    }
    func_battle_01F1B8F8(unit, env, 0);
}

void func_battle_01F1C1C8(BtUnit *unit, BtEnv *env)
{
    int *c = (int *) &env->x224;
    func_battle_01F10460(env);
    if (*c != 0) {
        func_battle_01F0E588(env);
        func_battle_01F1B8E0(env);
        func_battle_01F52A98(unit);
        func_battle_01F108D8((void *) c);
        func_battle_01F1B8B8();
        return;
    }
    if (func_battle_01F44B80() != 0) {
        func_battle_01F1B8F8(unit, env, 0);
        func_battle_01F1CBA0(env);
        return;
    }
    btCounterTurn(unit, env);
}

void func_battle_01F1C370(BtUnit *unit, BtUnit *unit2, BtEnv *env)
{
    int *c = (int *) &env->x224;
    func_battle_01F10460(env);
    if (*c != 0) {
        func_battle_01F0E588(env);
        func_battle_01F1B8E0((int) env);
        func_battle_01F52A98(unit2);
        func_battle_01F384E8(unit2, 0x78);
        func_battle_01F108A8((void *) c);
        func_battle_01F58AD0(0x78);
        func_battle_01F1B8B8();
    } else if (unit2->x4 == 0xF) {
        env->x220++;
        func_battle_01F1C010(unit2, env);
        if (env->x220 == 0x12) {
            func_battle_01F58BF8(0x34, 0x78);
            func_battle_01F0CD40(env, 2);
        }
    } else {
        func_battle_01F0E588(env);
        func_battle_01F1BF30((BtCounterInfo4 *) unit, unit2, env);
        func_battle_01F0CD40(env, 2);
    }
}

void func_battle_01F1C4C0(BtUnit *unit, BtEnv *env)
{
    if (btFlagGet(unit->flag, 32)) {
        return;
    }
    btFlagOn(unit->flag, 32);
    if (func_battle_01F44AB0() != 0) {
        func_battle_01F1B8E0(env);
        func_battle_01F1D6A8();
        func_battle_01F1B8B8();
        env->x26C = 0x78;
        return;
    }
    if (func_battle_01F44BA8() != 0) {
        func_battle_01F1B8E0(env);
        func_battle_01F107E8(&env->x224);
        func_battle_01F1B8B8();
        env->x26C = 0x78;
        return;
    }
    if (func_battle_01F44AF0() != 0) {
        func_battle_01F1B8E0(env);
        func_battle_01F20288(&env->x22C, 0x120);
        func_battle_01F1D9B8();
        func_battle_01F0F598(env, unit, -1, 0, 0);
        func_battle_01F1B8B8();
        func_battle_01F15A30(env->x204, 0);
        return;
    }
    switch (func_battle_01F449A0()) {
    case 11:
    case 13:
    case 15:
    case 29:
        break;
    default:
        if (!btFlagGet(env->flag, 0)) {
            func_battle_01F1B8E0(env);
            func_battle_01F1D258(unit);
            func_battle_01F1B8B8();
        }
        btFlagOn(env->flag, 23);
        break;
    }
}

void func_battle_01F1C640(int a, BtCounterInfo *self)
{
    int *p;
    if (self->x22C.x10.x30 == 0) {
        return;
    }
    if (--self->x22C.x10.x30 != 0) {
        return;
    }
    if (func_battle_01F44AB0() != 0) {
        func_battle_01F1C6D0(self);
        return;
    }
    p = (int *) ((char *) self + 0x224);
    if (*p != 0) {
        func_battle_01F1B8E0((int) self);
        func_battle_01F10800((int) p);
        func_battle_01F1B8B8();
    }
}

void func_battle_01F1C6D0(BtCounterInfo *self)
{
    if (!btFlagGet((char *) self + 2, 28)) {
        btFlagOn((char *) self + 2, 28);
        func_battle_01F1B8E0((int) self);
        func_battle_01F20288(&self->x22C, 0x40);
        func_battle_01F1D6C8();
        func_battle_01F1B8B8();
        btFlagOff((char *) self + 2, 37);
    }
}

void func_battle_01F1C740(int a, int b)
{
    func_battle_01F1C758((BtUnit *) a, (void *) b);
}

void func_battle_01F1C758(BtUnit *unit, BtEnv *env)
{
    BtEvfunc *f;
    int *p = (int *) &env->x224;
    if (!btFlagGet(env->flag, 15)) {
        btFlagOn(env->flag, 15);
        if (*p != 0) {
            f = &env->x22C;
            func_battle_01F1B8E0((int) env);
            func_battle_01F20290(f, unit);
            func_battle_01F20288(f, 0x130);
            func_battle_01F10890((int) p);
            func_battle_01F1B8B8();
        }
    }
    GM_NO_SIBCALL(unit);
}

void func_battle_01F1C7E8(int a, BtCounterInfo6 *self)
{
    if (!btFlagGet((char *) self + 4, 0)) {
        btFlagOn((char *) self + 4, 0);
        func_001433A8("btEventAtCounter1()%d\n", self->x224);
    }
}

void func_battle_01F1C838(int a, BtEnv *env)
{
    int *p = (int *) &env->x224;
    if (btFlagGet(env->flag, 17)) {
        return;
    }
    btFlagOn(env->flag, 17);
    if (*p != 0) {
        func_battle_01F1B8E0((int) env);
        func_battle_01F10878((int) p);
        func_battle_01F1B8B8();
        return;
    }
    if (func_battle_01F449A0() != 0xC) {
        return;
    }
    func_battle_01F1B8E0((int) env);
    func_battle_01F1DB78();
    func_battle_01F1B8B8();
}

void func_battle_01F1C8F0(BtUnit *unit, char *buf)
{
    int *p = (int *) (buf + 0x224);
    if (*p != 0) {
        func_battle_01F1B8E0((int) buf);
        func_battle_01F10958(p);
        func_battle_01F1B8B8();
    } else {
        func_battle_01F1B8E0((int) buf);
        func_battle_01F1D1B8((BtCounterInfo10 *) unit);
        func_battle_01F1B8B8();
    }
}

void func_battle_01F1C960(BtUnit *unit, int b)
{
    func_battle_01F1B8E0(b);
    func_battle_01F1D190(unit);
    func_battle_01F1B8B8();
}

void func_battle_01F1C990(BtUnit *unit, BtEnv *env)
{
    BtUnit *unit2 = env->x9C;
    BtEnv *view = (BtEnv *) &env->x22C;

    func_battle_01F1B8E0((int) env);
    func_battle_01F1C0E0(env, unit);
    func_battle_01F20290(view, unit);
    func_battle_01F20288(view, 0xC0);
    func_battle_01F1CF90(unit);
    if (env->x210 == unit->xA0) {
        func_battle_01F105B8(env, NULL);
    }
    if (unit2 != NULL) {
        func_battle_01F1C0E0(env, unit2);
        func_battle_01F0ED88(env, unit2->x98);
    }
    func_battle_01F1B8B8();
}

void func_battle_01F1CA40(BtUnit *unit, BtEnv *env)
{
    BtEvfunc *evf;

    func_battle_01F1B8E0((int) env);
    evf = &env->x22C;
    func_battle_01F1C0E0(env, unit);
    func_battle_01F20288((BtEnv *) evf, 0xE0);
    func_battle_01F20290((BtEnv *) evf, unit);
    func_battle_01F1D008(unit);
    func_battle_01F1B8B8();
}

void func_battle_01F1CAB0(BtEnv *env)
{
    if (btFlagGet(env->flag, 21)) {
        return;
    }
    btFlagOn(env->flag, 21);
    if (func_00159D20() != 1) {
        return;
    }
    switch (func_battle_01F449A0()) {
    case 6:
    case 0xB:
    case 0xD:
    case 0xF:
        break;
    default:
        if (func_00164CA0(0xA29) == 0) {
            func_00164C18(0xA29, 1);
            func_battle_01F1B8E0((int) env);
            func_battle_01F1D948();
            func_battle_01F1B8B8();
        }
        break;
    }
}

void func_battle_01F1CB70(BtCounterInfo7 *self)
{
    func_battle_01F1B8E0((int) self);
    func_battle_01F1D410(self->x208);
    func_battle_01F1B8B8();
}

void func_battle_01F1CBA0(BtEnv *env)
{
    BtUnit *unit;

    func_battle_01F1B8E0((int) env);
    unit = env->xA4;
    if (unit != NULL) {
        func_battle_01F1C0E0(env, unit);
    }
    func_00110AC8(0, 0x3C);
    func_battle_01F58BF8(0x34, 0xA0);
    func_00110B78();
    func_battle_01F0CAC0(env, 0);
    func_00138838(0x34);
    func_battle_01F1D0C0();
    func_battle_01F1B8B8();
    func_battle_01F0CD40(env, 5);
}

void func_battle_01F1CC28(BtUnit *unit)
{
    char *flag = unit->flag;
    if (!btFlagGet(flag, 37)) {
        btFlagOn(flag, 37);
        if (btFlagGet(flag, 4)) {
            func_battle_01F1B8E0((int) unit->xAC);
            func_battle_01F1D280((BtCounterInfo8 *) unit);
            func_battle_01F1B8B8();
        } else {
            func_battle_01F1F068((BtEvent2Info19 *) unit);
        }
    }
    GM_NO_SIBCALL(unit);
}

void func_battle_01F1CCA0(int a)
{
    func_battle_01F1B8E0(a);
    func_battle_01F20288(a + 0x22C, 0x90);
    func_battle_01F1D2A8();
    func_battle_01F1B8B8();
}

void func_battle_01F1CCD8(BtUnit *unit)
{
    BtEnv *env;
    BtEvfunc *evf;
    BtUnit *unit2;

    env = unit->xAC;
    evf = &env->x22C;
    unit2 = env->xC0;
    func_battle_01F1B8E0((int) env);
    func_battle_01F20288((BtEnv *) evf, 0xB0);
    func_battle_01F20290((BtEnv *) evf, unit);
    func_battle_01F1DA38(unit);
    func_battle_01F0DAD0(env, unit);
    func_battle_01F0DAD0(env, unit2);
    func_battle_01F1B8B8();
}

void func_battle_01F1CD60(BtEnv *env)
{
    func_battle_01F1B8E0((int) env);
    func_battle_01F20288((BtEnv *) &env->x22C, 0xD0);
    func_battle_01F1D318();
    func_battle_01F1B8B8();
    func_battle_01F10C38(env);
}

void func_battle_01F1CDA8(BtUnit *unit, BtEnv *env)
{
    int i, j, id;
    BtUnit *u;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            id = D_battle_01F5D170[j];
            u = func_battle_01F0DE78(env, id);
            if (u == NULL) {
                continue;
            }
            switch (i) {
            case 0:
                if (btFlagGet(u->flag, 33)) {
                    continue;
                }
            case 1:
                if (btFlagGet(u->flag, 9) || btFlagGet(u->flag, 8)) {
                    continue;
                }
            }
            goto found;
        }
    }
    return;
found:
    func_battle_01F1B8E0((int) env);
    func_battle_01F1C0E0(env, unit);
    func_battle_01F1DA98(id);
    func_battle_01F384E8(unit, 0xB4);
    func_battle_01F1B8B8();
}

void func_battle_01F1CEF8(BtEnv *env)
{
    BtUnit *unit;
    BtUnit *unit2;

    func_battle_01F1B8E0((int) env);
    unit = func_battle_01F0DE78(env, 1);
    if (unit != NULL) {
        func_battle_01F384E8(unit, 0x3C);
    }
    unit2 = env->xA4;
    if (unit2 != NULL) {
        func_battle_01F1C0E0(env, unit2);
    }
    func_battle_01F20288((BtEnv *) &env->x22C, 0x150);
    func_battle_01F1D358();
    func_battle_01F1B8B8();
}

void func_battle_01F1CF68(BtEnv *env)
{
    D_battle_01F7909C = env;
    func_00182E78((GmEventArg *) D_battle_01F79050, 0);
}

void func_battle_01F1CF90(BtUnit *unit)
{
    int r;
    if (func_00152BC8(unit->xC) < 0x1E) {
        r = 1;
    } else {
        r = func_battle_01F3D1A0(unit) ? 3 : 2;
    }
    func_battle_01F1CFE0(r);
}

void func_battle_01F1CFE0(int a)
{
    Event ev;

    ev.x10 = a;
    func_battle_01F1DCD8(&ev, 3);
}

void func_battle_01F1D008(BtUnit *unit)
{
    int r;
    if (func_00152BC8(unit->xC) < 0x1E) {
        r = 1;
    } else {
        r = func_battle_01F3D1A0(unit) ? 3 : 2;
    }
    func_battle_01F1D058(r);
}

void func_battle_01F1D058(int a)
{
    Event ev;

    ev.x10 = a;
    func_battle_01F1DCD8(&ev, 4);
}

void func_battle_01F1D080(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 5);
}

void func_battle_01F1D0A0(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x5F);
}

void func_battle_01F1D0C0(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 6);
}

void func_battle_01F1D0E0(BtUnit *unit)
{
    Event ev;

    ev.x18 = unit->x4;
    *(enum BtPid *) &ev.x14 = unit->xC;
    func_battle_01F1DCD8(&ev, 7);
}

void func_battle_01F1D118(BtCounterInfo9 *self)
{
    Event ev;

    ev.x18 = self->x4;
    ev.x14 = self->xC;
    func_battle_01F1DCD8(&ev, 0x2D);
}

void func_battle_01F1D150(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 8);
}

void func_battle_01F1D170(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 9);
}

void func_battle_01F1D190(BtUnit *unit)
{
    Event ev;

    ev.x14 = unit->xC;
    func_battle_01F1DCD8(&ev, 0xA);
}

void func_battle_01F1D1B8(BtCounterInfo10 *self)
{
    Event ev;

    ev.x18 = self->x4;
    func_battle_01F1DCD8(&ev, 0xB);
}

void func_battle_01F1D1E0(BtUnit *unit)
{
    Event ev;
    BtUnit *u = unit->xAC->x9C;
    ev.x10 = 0;
    if (u != NULL && !btFlagGet(u->flag, 33) && btFlagGet(u->flag, 5)) {
        ev.x10 = 0x10;
    }
    ev.x14 = func_00159D20();
    ev.x1C = unit->xC;
    func_battle_01F1DCD8(&ev, 0xC);
}

void func_battle_01F1D258(BtCounterInfo12 *self)
{
    Event ev;

    ev.x18 = self->x4;
    func_battle_01F1DCD8(&ev, 0xD);
}

void func_battle_01F1D280(BtCounterInfo8 *self)
{
    Event ev;

    ev.x18 = self->x4;
    func_battle_01F1DCD8(&ev, 0xE);
}

void func_battle_01F1D2A8(void)
{
    func_battle_01F1D2D0((func_battle_01F44990() == 0) ? 4 : 5);
}

void func_battle_01F1D2D0(int a)
{
    Event ev;

    ev.x10 = a;
    func_battle_01F1DCD8(&ev, 0x10);
}

void func_battle_01F1D2F8(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x11);
}

void func_battle_01F1D318(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x12);
}

void func_battle_01F1D338(void)
{
    char buf[128];
    func_battle_01F1DCD8(buf, 0x13);
}

void func_battle_01F1D358(void)
{
    int n;
    int n2;
    int n3;
    int n4;

    n2 = 1;
    n3 = 0x80000000;
    n4 = 1;
    do {
        if ((n2 != 3) && (func_00167FA0(n2) != 0)) {
            n = func_00152CB0(3, n2);
            if (n3 < n) {
                n3 = n;
                n4 = n2;
            }
        }
        n2 += 1;
    } while (n2 < 0x10);
    func_battle_01F1D3E8(n4);
}

void func_battle_01F1D3E8(int a)
{
    Event ev;

    ev.x14 = a;
    func_battle_01F1DCD8(&ev, 0x14);
}

void func_battle_01F1D410(BtCounterInfo13 *self)
{
    func_battle_01F1D430(self->x14, self->x18);
}

void func_battle_01F1D430(int a, int b)
{
    Event ev;

    ev.x24 = a;
    ev.x28 = b;
    func_battle_01F1DCD8(&ev, 0x15);
}
