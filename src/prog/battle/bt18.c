#include "common.h"
#include "battle.h"

void func_battle_01F0F430(BtEnv *env)
{
    BtUobj *uobj;

    uobj = env->x27C;
    if (uobj != NULL) {
        func_battle_01F53C28(uobj, 0.49999999f);
    }
}
