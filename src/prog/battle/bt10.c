#include "common.h"
#include "battle.h"

void func_battle_01F0B108(BtEnv *env, char *buf, int c)
{
    func_0014C760(*(int *) &env->flag[2]);
    func_0014C720(*(int *) &env->flag[2], buf, (hh_va_list) c);
}
