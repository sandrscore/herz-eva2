#include "common.h"
#include "battle.h"

void func_battle_01F0B158(BtResultInfo *self, int b)
{
    func_battle_01F55F28(self->x4, b);
}

void func_battle_01F0B170(BtResWork *rw, BtUnit *unit)
{
    if (rw->x2C == unit) {
        rw->x2C = NULL;
        rw->x0 &= ~0x10;
    }
}

void func_battle_01F0B198(BtEnv *env, int b)
{
    func_battle_01F51A98((BtEnv *) &env->flag[6], b);
}

void func_battle_01F0B1B0(BtEnv *env)
{
    if (func_battle_01F3E828() != 0) {
        func_battle_01F0FD40(env);
        func_battle_01F0CAC0(env, 0);
        func_0017C2B8();
        func_battle_01F0CAC0(env, 1);
        hhTaskTrans();
    }
}

void func_battle_01F0B218(BtWork *work)
{
    func_battle_01F0B368((int) work);
    func_battle_01F0B560(work);
    func_battle_01F0B480(work);
    func_battle_01F0B3D0(work);
    func_battle_01F0B3A8();
    if (btFlagGet(&work->x2, 6)) {
        func_battle_01F0B348();
    }
}

void func_battle_01F0B278(void)
{
    HHObject *obj;
    float val;
    int n;
    unsigned int n2;
    unsigned int n3;

    obj = func_battle_01F573A0(0x6E, (int) "rslt_f06.hpt", 0);
    n2 = 0x200 - func_battle_01F57518(obj);
    n = n2 + (n2 >> 0x1F);
    n3 = 0x1C0 - func_battle_01F57538(obj);
    val = (float) ((int) (n3 + (n3 >> 0x1F)) >> 1);
    obj->pos[0] = (float) (n >> 1);
    obj->flags |= 0x440000;
    obj->pos[1] = val;
    func_001213D8(obj, 1);
    func_battle_01F58B38();
    func_battle_01F58A90(0x3C);
    func_battle_01F59200(0x3C);
    func_battle_01F58AD0(0x3C);
    hhObjectDestroy(obj);
}

void func_battle_01F0B348(void)
{
    func_battle_01F58B18();
    func_battle_01F1DC90();
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btresult", func_battle_01F0B368);

void func_battle_01F0B3A8(void)
{
    func_battle_01F540B8();
    func_00114F88(D_battle_01F78F20);
    func_00110848();
}

void func_battle_01F0B3D0(BtWork *work)
{
    struct { int x[12]; } info;
    int n;
    int hit;
    if (func_battle_01F084A0() == 0) {
        func_battle_01F58AD0(0x3C);
        return;
    }
    n = hit = 0;
    func_battle_01F440E8((BtWork *) &work->xE0, &n, &hit);
    func_battle_01F440E8((BtWork *) &work->x104, &n, &hit);
    func_0015D568(hit * 100 / n);
    info.x[4] = func_0015D530();
    func_battle_01F0BAE8((BtResultInfo3 *) &info);
}

struct Rs { int a[6]; int n; int id[5]; };
void func_battle_01F0B480(BtWork *arg0)
{
    struct Rs s;
    int i, id;
    s.n = 0;
    for (i = 0; i < arg0->x4; i++) {
        id = arg0->x14[i];
        if (func_battle_01F57298(id) != 0 || (func_001681F8(id) == 0 && func_00166DF0(id) != 0)) {
            int *p = &s.n;
            int n = *p;
            *p = n + 1;
            s.id[n] = id;
        }
    }
    if (s.n != 0) {
        func_battle_01F0BD28((void *) &s);
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btresult", func_battle_01F0B560);

int func_battle_01F0B670(int a, int b)
{
    int n2;

    n2 = func_battle_01F58EC0(a, b);
    if (n2 != 4) {
        n2 = (func_0015D170(a) == 0) ? 3 : n2;
    }
    return n2;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btresult", func_battle_01F0B6C0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btresult", func_battle_01F0BAE8);

void func_battle_01F0BCD0(int a)
{
    func_0015D058(a);
}

int func_battle_01F0BCE8(int a)
{
    if (func_001681F8(a) != 0) {
        return 4;
    }
    return func_00166E88(a);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btresult", func_battle_01F0BD28);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btresult", func_battle_01F0C008);

void *func_battle_01F0C3A0(int *p, char *buf)
{
    int *ptr;
    int n;
    int n2;
    char *ptr2;

    ptr2 = buf;
    ptr = p;
    n2 = 2;
    *buf = 0;
    do {
        n = *ptr;
        ptr += 1;
        if (n != 0) {
            ptr2 = &ptr2[func_001BE248(ptr2, "%s ", func_battle_01F560E0(n))];
        }
        n2 -= 1;
    } while (n2 >= 0);
    return buf;
}
