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

static inline void btHptSet(HHObject *o, char *name)
{
    func_001340A8(*(void **) o->work, name, 0);
}
HHObject *func_battle_01F532F0(BtPos *arg0, int arg1)
{
    short p[8];
    HHObject *o;
    HHObject *t = hhObjectCreate();
    hhObjectEulerSet(t, 0x4000, 0, 0);
    btObjPosVec(t, arg0);
    o = hhPrimCreate(0x6A);
    func_001229B8(o, 2, 2);
    btHptSet(o, "ic.hpt");
    func_0012B7A0(o);
    p[0] = 0;
    p[1] = 0;
    func_battle_01F575F8(o, arg1, (void *) p, 0x80808080U);
    func_0012B4A8(o);
    func_00127560(o, "ic.hmn");
    func_battle_01F59368(o, t);
    return t;
}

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
