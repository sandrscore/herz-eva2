#include "common.h"
#include "battle.h"

BtUnit *func_battle_01F102D8(BtEnv *env)
{
    BtPcmis *mis;
    BtUnit *n;

    mis = env->x204;
    n = NULL;
    if (mis != NULL) {
        n = mis->x4;
    }
    return n;
}
