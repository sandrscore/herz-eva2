#include "common.h"
#include "battle.h"

void func_battle_01F102A8(BtEnv *env)
{
    BtPcmis *mis;

    mis = env->x204;
    if (mis != NULL) {
        func_battle_01F146E0(mis);
    }
}
