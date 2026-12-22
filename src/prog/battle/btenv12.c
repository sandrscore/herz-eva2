#include "common.h"
#include "battle.h"

void func_battle_01F0FF88(BtEnv *env)
{
    BtMmdlInfo *info;

    info = env->x7C;
    if (info != NULL) {
        func_battle_01F3EB48(info);
        env->x7C = NULL;
    }
}

void func_battle_01F0FFC0(BtEnv *env, BtRing *ring)
{
    ring->x0 = env->x8C;
    env->x8C = ring;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btenv12", func_battle_01F0FFD0);

void func_battle_01F10040(BtEnv *env)
{
    BtRing *ring;
    BtRing *ring2;

    ring2 = env->x8C;
    if (ring2 != NULL) {
        do {
            ring = ring2->x0;
            if (func_battle_01F55C80((Bt128Info *) ring2) != 0) {
                func_battle_01F0FFD0(env, ring2);
                func_battle_01F55C58(ring2);
            }
            ring2 = ring;
        } while (ring2 != NULL);
    }
}

void func_battle_01F100B0(BtEnv *env)
{
    BtRing *ring;
    BtRing *ring2;

    ring2 = env->x8C;
    if (ring2 != NULL) {
        do {
            ring = ring2->x0;
            func_battle_01F55C58(ring2);
            ring2 = ring;
        } while (ring2 != NULL);
    }
    env->x8C = NULL;
}

void func_battle_01F10100(BtEnv *env, int b)
{
    BtRing *ring;
    BtRing *ring2;

    ring2 = env->x8C;
    if (ring2 != NULL) {
        do {
            ring = ring2->x0;
            func_battle_01F55E58(ring2, b);
            ring2 = ring;
        } while (ring2 != NULL);
    }
}

void func_battle_01F10148(BtEnv *env, int b)
{
    BtRing *ring;
    BtRing *ring2;

    ring2 = env->x8C;
    if (ring2 != NULL) {
        do {
            ring = ring2->x0;
            func_battle_01F55E70(ring2, b);
            ring2 = ring;
        } while (ring2 != NULL);
    }
}

void func_battle_01F10190(BtEnv *env)
{
    if (env->x0 == 2) {
        env->x204 = func_battle_01F14510(env);
        return;
    }
    env->x204 = NULL;
}

void func_battle_01F101D8(BtEnv *env)
{
    BtPcmis *mis;

    mis = env->x204;
    if (mis != NULL) {
        func_battle_01F14548((int) mis);
        env->x204 = NULL;
    }
}

int func_battle_01F10210(BtEnv *env)
{
    BtPcmis *mis;

    mis = env->x204;
    if (!((mis != NULL) && (env->x1 == 0))) {
    } else {
        func_battle_01F143B8(mis, env);
    }
}

void func_battle_01F10248(BtEnv *env, int b)
{
    BtPcmis *mis;

    mis = env->x204;
    if (mis != NULL) {
        func_battle_01F14890(mis, b);
    }
}
