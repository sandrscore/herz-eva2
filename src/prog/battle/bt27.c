#include "common.h"
#include "battle.h"

int func_battle_01F102D8(BtEnv *env, int b)
{
    BtPcmis *mis;
    BtUnit *unit;

    mis = env->x204;
    unit = NULL;
    if (mis != NULL) {
        unit = mis->x4;
    }
    return (int) unit;
}
