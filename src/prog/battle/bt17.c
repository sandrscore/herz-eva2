#include "common.h"
#include "battle.h"

void func_battle_01F0F3F8(BtEnv *env)
{
    BtUobj *uobj;

    uobj = env->x27C;
    if (uobj != NULL) {
        func_battle_01F53A50((int) uobj);
        env->x27C = NULL;
    }
}
