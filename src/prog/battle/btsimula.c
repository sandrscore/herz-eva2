#include "common.h"
#include "battle.h"

void func_battle_01F10328(BtEnv *env, BtUnit *unit)
{
    if (btFlagGet(unit->flag, 1)) {
        if (env->x90 != unit->x98) {
            if (env->x90 != NULL) {
                func_battle_01F49CD0(env->x90, 0);
            }
            env->x90 = unit->x98;
            if (env->x90 != NULL) {
                func_battle_01F49D50(env->x90);
            }
        }
    } else if (btFlagGet(unit->flag, 3)) {
        if (env->x94 != unit->x98) {
            if (env->x94 != NULL) {
                func_battle_01F49CD0(env->x94, 0);
            }
            env->x94 = unit->x98;
            if (env->x94 != NULL) {
                func_battle_01F49D50(env->x94);
            }
        }
    }
}

void func_battle_01F103F8(BtEnv *env, int b)
{
    BtUobj *uobj;
    BtUobj *uobj2;

    uobj2 = env->x90;
    if (uobj2 != NULL) {
        func_battle_01F49D10(uobj2, b);
    }
    uobj = env->x94;
    if (uobj != NULL) {
        func_battle_01F49D10(uobj, b);
    }
}

void func_battle_01F10460(BtEnv *env)
{
    BtUobj *uobj;
    BtUobj *uobj2;

    uobj2 = env->x90;
    if (uobj2 != NULL) {
        ((void (*)(BtUobj *, BtEnv *)) uobj2->x40)(uobj2, env);
    }
    uobj = env->x94;
    if (uobj != NULL) {
        ((void (*)(BtUobj *, BtEnv *)) uobj->x40)(uobj, env);
    }
}

void func_battle_01F104B8(BtEnv *env, BtSimulaInfo *self)
{
    if ((env->x210 != self) && (self != NULL)) {
        func_battle_01F105B8(env, self);
        func_battle_01F4FA58((BtBattery *) self, (int) env);
        func_battle_01F4FB60((BtBattery *) self);
        do {
            func_battle_01F4FA58((BtBattery *) self, (int) env);
            hhTaskTrans();
        } while (func_battle_01F4FB70((BtBattery *) self) == 0);
    }
}

void func_battle_01F10540(BtEnv *env)
{
    BtBattery *battery;

    battery = env->x210;
    if (battery == NULL) {
        return;
    }
    func_battle_01F4FB80(battery);
    do {
        func_battle_01F4FA58(battery, (int) env);
        hhTaskTrans();
    } while (func_battle_01F4FB90(battery) == 0);
    func_battle_01F105B8(env, NULL);
}

void func_battle_01F105B8(BtEnv *env, BtSimulaInfo *self)
{
    BtBattery *battery;

    battery = env->x210;
    if (battery != self) {
        if (battery != NULL) {
            func_battle_01F4FA28(battery, 0);
        }
        env->x210 = (BtBattery *) self;
        if (self != NULL) {
            func_battle_01F4FD18((BtBattery *) self, env->x21C);
        }
    }
}

void func_battle_01F10628(BtEnv *env, int b)
{
    BtBattery *battery;

    battery = env->x210;
    if (battery != NULL) {
        func_battle_01F4FA28(battery, b);
    }
}

void func_battle_01F10658(BtEnv *env, int b)
{
    BtBattery *battery;

    battery = env->x210;
    if (battery != NULL) {
        func_battle_01F4FA40(battery, b);
    }
}

void func_battle_01F10688(BtEnv *env)
{
    BtBattery *battery;

    battery = env->x210;
    if (battery != NULL) {
        func_battle_01F4FA58(battery, (int) env);
        func_battle_01F4FCE8(battery, env->x21C);
    }
}

void func_battle_01F106E8(BtEnv *env, char *fmt, ...)
{
    hh_va_list ap;
    __builtin_stdarg_start(ap, fmt);
    if (btFlagGet(env->flag, 3)) {
        func_battle_01F0B108((BtEnv *) &env->x11C, fmt, (int) ap);
    }
}

void func_battle_01F10750(BtEnv *env, int b)
{
    if (btFlagGet(env->flag, 3)) {
        func_battle_01F0B198((BtEnv *) &env->x11C, b);
    }
}

void func_battle_01F10788(BtSimulaInfo2 *self, BtEnv *env)
{
    self->x0 = func_battle_01F44BA8();
    self->x4 = env;
}

void func_battle_01F107C0(int a)
{

}

void func_battle_01F107C8(int a)
{
    func_battle_01F10A30((BtSimulaInfo2 *) a, 0);
    func_battle_01F1D768();
}

void func_battle_01F107E8(int a)
{
    func_battle_01F1D788();
}

void func_battle_01F10800(int a)
{
    if (!(D_001DC368 & 8)) {
        func_battle_01F1D7A8();
    }
}

void func_battle_01F10838(int a)
{
    func_battle_01F10A30((BtSimulaInfo2 *) a, 0x10);
    func_battle_01F1D7C8();
}

void func_battle_01F10858(int a)
{
    func_battle_01F10A30((BtSimulaInfo2 *) a, 0x20);
    func_battle_01F1D808();
}

void func_battle_01F10878(int a)
{
    func_battle_01F1D828();
}

void func_battle_01F10890(int a)
{
    func_battle_01F1D848();
}

void func_battle_01F108A8(BtSimulaInfo2 *self)
{
    func_battle_01F1D868();
    func_battle_01F0CD40(self->x4, 8);
}

void func_battle_01F108D8(BtSimulaInfo2 *self)
{
    func_battle_01F10988(self, func_battle_01F1D888());
}

void func_battle_01F10908(BtSimulaInfo2 *self)
{
    func_battle_01F1B8E0((int) self->x4);
    func_battle_01F10A30(self, 0x30);
    func_battle_01F10A50(self);
    func_battle_01F10988(self, func_battle_01F1D8A8());
    func_battle_01F1B8B8();
}

void func_battle_01F10958(BtSimulaInfo2 *self)
{
    func_battle_01F10988(self, func_battle_01F1D8C8());
}

void func_battle_01F10988(BtSimulaInfo2 *self, int b)
{
    BtEnv *e = self->x4;
    BtWork *w = e->x208;
    int n;
    switch (b) {
    case 6:
        btFlagOff(&w->x2, 4);
        n = 9;
        break;
    case 7:
        btFlagOn(&w->x2, 4);
        n = 9;
        break;
    default:
        func_001051D0("btsimula.c", 0xE1, "0");
    case 1:
        n = 8;
        break;
    }
    func_battle_01F0CD40(e, n);
}

void func_battle_01F10A30(BtSimulaInfo2 *self, int b)
{
    func_battle_01F20288((BtEnv *) &self->x4->x22C, b);
}

void func_battle_01F10A50(BtSimulaInfo2 *self)
{
    func_battle_01F202B8((BtEnv *) &self->x4->x22C);
}
