#include "common.h"
#include "battle.h"

void func_battle_01F10278(BtEnv *env, int b)
{
    BtPcmis *mis;

    mis = env->x204;
    if (mis != NULL) {
        func_battle_01F14818(mis, b);
    }
}
