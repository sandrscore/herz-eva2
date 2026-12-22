#include "common.h"
#include "battle.h"

void func_battle_01F0F470(BtEnv *env, int b)
{
    BtUobj *uobj;

    uobj = env->x27C;
    if (uobj != NULL) {
        func_battle_01F53C48(uobj, b);
    }
}

void func_battle_01F0F4A0(BtEnv *env, int b)
{
    btFlagSet(env->flag, 6, b);
    func_battle_01F0F548(env);
}

void func_battle_01F0F4D8(BtEnv *env, BtPos *pos)
{
    BtUobj *uobj;

    uobj = env->x27C;
    if (uobj != NULL) {
        if (pos != NULL) {
            btFlagOn(env->flag, 7);
            func_battle_01F53C20(uobj, pos);
        } else {
            btFlagOff(env->flag, 7);
        }
        func_battle_01F0F548(env);
    }
}

void func_battle_01F0F548(BtEnv *env)
{
    BtUobj *uobj;
    int n;
    char n2;

    uobj = env->x27C;
    if (uobj != NULL) {
        n2 = env->flag[0];
        n = (n2 & 0x40) && (n2 & 0x80);
        func_battle_01F53C30(uobj, n);
    }
}

void func_battle_01F0F598(int a, int b, int c, int d, int e)
{
    BtPos pos;

    pos = *(BtPos *) ((char *) b + 0x60);
    func_battle_01F0F5D8((BtEnv *) a, &pos, c, (void *) d, e);
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt19", D_battle_01F665C0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt19", func_battle_01F0F5D8);
