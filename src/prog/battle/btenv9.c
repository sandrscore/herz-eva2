#include "common.h"
#include "battle.h"

void func_battle_01F0F9E8(BtEnv *env)
{
    BtEnemyInfo2 *info;

    info = env->x278;
    if (info != NULL) {
        func_battle_01F4E288((int) info);
        env->x278 = NULL;
    }
}

void func_battle_01F0FA20(BtEnv *env)
{
    BtEnemyInfo2 *info;

    info = env->x278;
    if (info != NULL) {
#ifdef EVA2_DESKTOP
        BtUnit centre = *env->xA0;      /* with the mouse the view does not follow it */
        centre.x60 = env->x10.x20;
        func_battle_01F4E750(info, &centre);
#else
        func_battle_01F4E750(info, env->xA0);
#endif
    }
}

void func_battle_01F0FA58(BtEnv *env, int b)
{
    BtEnemyInfo2 *info;

    info = env->x278;
    if (info != NULL) {
        func_battle_01F4E4F0(info, b);
    }
}

void func_battle_01F0FA88(BtEnv *env, int b)
{
    BtEnemyInfo2 *info;

    info = env->x278;
    if (info != NULL) {
        func_battle_01F4E4B0(info, b);
    }
}

void func_battle_01F0FAB8(BtEnv *env)
{
    char n;

    n = env->x0;
    if (n > 0) {
        if (n >= 3) {
            if (n < 6) {

            } else {
                goto block_7;
            }
            goto block_8;
        }
        env->x20C = func_battle_01F4E898();
        return;
    }
block_7:
    func_001051D0("btenv9.c", 0x19, "0");
block_8:
    env->x20C = NULL;
}

void func_battle_01F0FB30(BtEnv *env)
{
    BtReport *report;

    report = env->x20C;
    if (report != NULL) {
        func_battle_01F4E8C8((int) report);
        env->x20C = NULL;
    }
}

void func_battle_01F0FB68(BtEnv9Info *self, int b, int c)
{
    if (self->x20C != NULL) {
        char *s = func_battle_01F58438(b);
        func_battle_01F4EA98(self->x20C, s, c);
    }
}

void func_battle_01F0FBD0(BtEnv *env)
{
    BtReport *report;

    report = env->x20C;
    if (report != NULL) {
        func_battle_01F4EB80(report);
    }
}

void func_battle_01F0FC00(BtEnv *env, int b)
{
    BtReport *report;

    report = env->x20C;
    if (report != NULL) {
        func_battle_01F4EBD0(report, b);
    }
}

void func_battle_01F0FC30(BtEnv *env, int b)
{
    BtReport *report;

    report = env->x20C;
    if (report != NULL) {
        func_battle_01F4EC28(report, b);
    }
}

void func_battle_01F0FC60(BtEnv9Info2 *self, int b, char *fmt, ...)
{
    hh_va_list ap;
    BtReport *r;
    __builtin_stdarg_start(ap, fmt);
    r = self->x20C;
    if (r != NULL) {
        func_battle_01F4ECC0(r, b, (int) fmt, (int) ap);
    }
}

int func_battle_01F0FCC0(BtNpcevaInfo *self)
{
    if (self->x20C != 0) {
        return !btFlagGet((char *) self->x20C, 0);
    }
    return 0;
}

void func_battle_01F0FCE8(BtEnv *env)
{
    BtReport *report;
    BtReport *report2;

    report2 = env->x20C;
    if (report2 != NULL) {
        func_battle_01F4ECF0(report2);
        report = env->x20C;
        if (btFlagGet(&report->x0, 0)) {
            func_battle_01F4E9E8(report, env->x21C);
        }
    }
}
