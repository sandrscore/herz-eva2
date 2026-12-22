#include "common.h"
#include "battle.h"

void func_battle_01F15AA8(BtEnv *env)
{
    BtUnit *unit;

    unit = env->xC0;
    btFlagOn(env->flag, 33);
    do {
        hhTaskTrans();
        func_battle_01F0B1B0(env);
        func_battle_01F0CCC0(env);
    } while (func_battle_01F15B20((int) unit) == 0);
    btFlagOff(env->flag, 33);
}

int func_battle_01F15B20(int a)
{
    return func_battle_01F37B80((BtUnit *) a);
}

void func_battle_01F15B38(BtPcmis *mis, BtEnv *env)
{
    BtUnit *u = mis->x4;
    if (u == NULL) {
        ((void (*)(BtPcmis *, BtEnv *)) func_battle_01F15CE8)(mis, env);
    } else if (u->x4 == 0x16) {
        func_battle_01F0FBD0(env);
        func_battle_01F2EB68(u);
    } else if (btFlagGet(u->flag, 3)) {
        func_battle_01F15BB8((Bt37Info *) mis, env);
    }
}

void func_battle_01F15BB8(Bt37Info *self, BtEnv *env)
{
    int info[68];
    BtUnit *u = (BtUnit *) self->x4;
    int n;
    func_battle_01F15C70((Bt37Info2 *) info, self, (int) env);
    func_battle_01F4EBD0(env->x20C, 0);
    n = func_battle_01F413D0((void *) info);
    func_battle_01F0FC00(env, 1);
    switch (n) {
    case 0:
        break;
    case 0x76:
        func_battle_01F0FBD0(env);
        func_battle_01F13A88((void *) u);
        break;
    case 0x6E:
        func_battle_01F0FBD0(env);
        func_battle_01F2D898((void *) u);
        break;
    }
}

void func_battle_01F15C70(BtUlist *list, Bt37Info *self, int c)
{
    list->x0 = 0;
    btUlistAdd(list, 0);
    btUlistAdd(list, 0x6E);
    if (func_battle_01F13888(self->x4) != 0) {
        btUlistAdd(list, 0x76);
    }
}
