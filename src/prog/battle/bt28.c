#include "common.h"
#include "battle.h"

void func_battle_01F102F0(BtEnv *env)
{
    BtPcmis *mis;

    mis = env->x204;
    if (mis != NULL) {
        func_battle_01F14748(mis, env);
    }
}
