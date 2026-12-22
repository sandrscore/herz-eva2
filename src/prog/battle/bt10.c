#include "common.h"
#include "battle.h"

void func_battle_01F0B108(BtEnv *env, char *buf, int c)
{
    func_0014C760(*(int *) &env->flag[2]);
#ifdef EVA2_DESKTOP    /* a va_list is an array there, passed by address */
    func_0014C720(*(int *) &env->flag[2], buf, *(hh_va_list *) c);
#else
    func_0014C720(*(int *) &env->flag[2], buf, (hh_va_list) c);
#endif
}
