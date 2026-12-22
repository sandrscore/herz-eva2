#include "common.h"
#include "battle.h"

int func_battle_01F45FD8(int a)
{
    void *ptr;

    ptr = func_0014A420((a * 0x10) + 0x10);
    *(short *) ((char *) ptr + 0x0) = a;
    *(short *) ((char *) ptr + 0x2) = 0;
    return (int) ptr;
}

void func_battle_01F46010(void *p)
{
    func_0014A530(p);
}

void func_battle_01F46028(BtPoslistInfo *self, int b, BtPos *pos)
{
    if (b < 0) {
        func_001433A8("btPoslistSet():idx<0 です\n");
        return;
    }
    if (b < self->x0) {
        self->x10[b] = *pos;
    }
}

struct Pl { short x0; short x2; int pad[3]; BtPos pos[1]; };
void func_battle_01F46090(BtPoslistInfo2 *arg0)
{
    struct Pl *p = (struct Pl *) arg0;
    int i;
    func_001433A8("---------btPoslistDump(pl:%p)size:%d\n", arg0, arg0->x0);
    for (i = 0; i < arg0->x2; i++) {
        func_001433A8("%d:(%g,%g,%g)\n", i, p->pos[i].x, p->pos[i].y, p->pos[i].z);
    }
}
