#include "common.h"
#include "battle.h"

void func_battle_01F0FEC8(BtEnv *env, int b)
{
    BtSmap *smap;

    smap = env->x214;
    if (smap != NULL) {
        func_battle_01F54CD8(smap, b);
    }
}

void func_battle_01F0FEF8(BtEnv11Info *self, int b)
{
    BtSmap *smap;

    self->x218 = b;
    smap = self->x214;
    if (smap == NULL) {
        return;
    }
    if (b != 0) {
        func_battle_01F55450(smap);
        return;
    }
    func_battle_01F55400(smap);
}

void func_battle_01F0FF30(BtEnv *env2)
{
    BtMmdlInfo *info;

    if (env2->x7C != NULL) {
        func_001051D0("btenv11.c", 0x11, "env->mmdl==NULL");
    }
    info = func_battle_01F3E9E0(&env2->x10);
    env2->x7C = info;
    func_battle_01F3F6B0(info, &env2->x60);
}
