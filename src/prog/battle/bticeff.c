#include "common.h"
#include "battle.h"

void func_battle_01F53278(void)
{
    int n;

    n = func_00130BF8("ic.hpt", 0);
    D_battle_01FE5AAC = n;
    if (n == 0) {
        func_001051D0("bticeff.c", 0x12, "iceff_tex!=NULL");
    }
}

void func_battle_01F532D0(void)
{
    func_00130728((HHTex *) D_battle_01FE5AAC);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bticeff", func_battle_01F532F0);

int func_battle_01F533F8(HHObject *obj)
{
    return func_00122A38(obj)->flags & 1;
}

void func_battle_01F53420(void)
{
    if (func_battle_01F3E770(2) != 0) {
        func_battle_01F53458(D_battle_01F63440);
    }
}

void func_battle_01F53458(BtEnv *env)
{
    HHObject *obj;

    obj = func_battle_01F532F0(&env->x9C->x60, 0);
    func_00127648(obj);
    func_001213D8(obj, 1);
    do {
        hhTaskTrans();
    } while (func_battle_01F533F8(obj) != 0);
    hhObjectDestroy(obj);
}
