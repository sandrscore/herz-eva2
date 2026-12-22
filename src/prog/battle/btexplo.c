#include "common.h"
#include "battle.h"

void func_battle_01F528F8(void)
{
    D_battle_01FE59EC = hhFileArchiveLoad("btl/explo.har");
}

void func_battle_01F52920(void)
{
    func_00114F88(D_battle_01FE59EC);
}

void func_battle_01F52940(void)
{

}

void func_battle_01F52948(void)
{

}

HHObject *func_battle_01F52950(BtPos *pos)
{
    HHObject *n;
    HHObject *obj2;

    n = hhObjectCreate();
    hhObjectEulerSet(n, 0x4000, 0, 0);
    *(BtPos *) ((char *) n + 0x80) = *pos;
    n->flags |= 0x440000;
    obj2 = func_0012FB68(0x6D);
    func_001229B8(obj2, 2, 2);
    func_00122A40(obj2, 0);
    func_0012FBE8(obj2, (int) "explo.hpt", 0);
    func_0012FA80(obj2, 0x20, 0x20);
    obj2->scale[2] = 0.00625f;
    obj2->scale[1] = 0.00625f;
    obj2->scale[0] = 0.00625f;
    obj2->flags = ((obj2->flags | 0x440000) & 0xFFDFFFFF) | 0x200000;
    func_00127560(obj2, "explo.hmn");
    func_battle_01F59368(obj2, n);
    return n;
}

int func_battle_01F52A70(HHObject *obj)
{
    return func_00122A38(obj)->flags & 1;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btexplo", func_battle_01F52A98);

void func_battle_01F52BD8(void)
{
    if (func_battle_01F3E770(2) != 0) {
        func_battle_01F52C10(D_battle_01F63440);
    }
}

void func_battle_01F52C10(BtEnv *env)
{
    HHObject *obj;

    obj = func_battle_01F52950(&env->x9C->x60);
    func_00127648(obj);
    func_001213D8(obj, 1);
    do {
        hhTaskTrans();
    } while (func_battle_01F52A70(obj) != 0);
    hhObjectDestroy(obj);
}
