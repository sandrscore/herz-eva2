#include "common.h"
#include "battle.h"

void func_battle_01F4FF60(int a, int b, int c)
{
    func_battle_01F4FFD0(D_battle_01FE2130, a, b, c);
}

void func_battle_01F4FF90(int a)
{
    func_battle_01F50128(D_battle_01FE2130, a);
}

void func_battle_01F4FFB0(void)
{
    func_battle_01F500F8(D_battle_01FE2130);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemosc", func_battle_01F4FFD0);

void func_battle_01F500F8(BtDemoscInfo *self)
{
    hhObjectDestroy(self->x0);
    func_00130728((HHTex *) self->x8);
}

void func_battle_01F50128(BtDemoscInfo *self, int b)
{
    func_001213D8(self->x0, b);
}

int func_battle_01F50140(void)
{
    HHObject *obj;

    obj = func_battle_01F573C0(0x72, "demo_liv", 0, 0x80808080);
    obj->pos[0] = 15.0f;
    obj->pos[1] = 24.0f;
    obj->flags |= 0x440000;
    return (int) obj;
}

HHObject *func_battle_01F501A0(int a, int b)
{
    HHObject *o = func_battle_01F573C0(0x72, "demo_p00", 0, 0x80808080);
    int x = 0x1F6 - func_battle_01F57518(o);
    int y = 0x1AC - func_battle_01F57538(o);
    btObjPosSet(o, x, y);
    return o;
}

void func_battle_01F50230(HHObject *obj, int b2, int c2)
{
    char b[16];
    short r[4];
    int i;
    func_0012B7A0(obj);
    r[0] = 4;
    r[1] = 3;
    func_001BE248(b, "%c-%02d", b2 + 'A', c2);
    for (i = 0; b[i] != 0; i++) {
        func_battle_01F57558(obj, func_battle_01F54840(b[i]), (void *) r, 0x80808080);
        r[0] = r[2] + 2;
    }
    func_0012B4A8(obj);
}

HHObject *func_battle_01F502F8(HHObject *obj, int b)
{
    HHObject *n;

    n = func_battle_01F573C0(0x71, (char *) D_battle_01F64240, b, 0x80808080);
    n->pos[0] = 0.0f;
    n->pos[1] = 0.0f;
    n->flags |= 0x440000;
    func_001214E0(n, obj);
    return n;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemosc", func_battle_01F50368);

HHObject *func_battle_01F50538(int a)
{
    HHObject *n;

    n = func_battle_01F50368();
    hhObjectDrawPrioSet(n, a);
    return n;
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemosc", D_battle_01F75B90);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemosc", D_battle_01F75BA8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btdemosc", D_battle_01F75BB8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btdemosc", func_battle_01F50578);
