#include "common.h"
#include "battle.h"

void func_battle_01F57378(int a, int b)
{
    func_00153C10(a, b);
    func_00152ED8(a);
}

int func_battle_01F573A0(int a, int b, int c)
{
    return func_battle_01F573C0(a, (char *) b, c, 0x80808080);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btprim", func_battle_01F573C0);

int func_battle_01F57458(int a, int b, int c)
{
    return func_battle_01F57478(a, (char *) b, c, 0x80808080);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btprim", func_battle_01F57478);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btprim", func_battle_01F57518);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btprim", func_battle_01F57538);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btprim", func_battle_01F57558);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btprim", func_battle_01F575F8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btprim", func_battle_01F576D0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btprim", func_battle_01F57818);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btprim", func_battle_01F57990);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btprim", func_battle_01F57AA0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btprim", func_battle_01F57BC0);

void func_battle_01F57C38(void)
{
    HHObject *obj;

    obj = hhPrimCreate(0xA);
    func_0012B7A0(obj);
    func_battle_01F57AA0(obj, 0x64, 0x32, 0x40404040);
    func_0012B4A8(obj);
    obj->pos[0] = 256.0f;
    obj->pos[1] = 224.0f;
    obj->flags |= 0x440000;
    func_001213D8(obj, 1);
    func_battle_01F3E7E8();
    hhObjectDestroy(obj);
}

void func_battle_01F57CC8(void)
{
    HHObject *obj;

    obj = hhPrimCreate(0xA);
    func_0012B7A0(obj);
    func_battle_01F576D0(obj, 0x64, 0x2000, 0x40404040);
    func_0012B4A8(obj);
    obj->pos[0] = 256.0f;
    obj->pos[1] = 224.0f;
    obj->flags |= 0x440000;
    func_001213D8(obj, 1);
    func_battle_01F3E7E8();
    hhObjectDestroy(obj);
}

void func_battle_01F57D58(void)
{
    HHObject *obj;

    obj = hhPrimCreate(0xA);
    func_0012B7A0(obj);
    func_battle_01F57990(obj, 0x64, 0x40404040);
    func_0012B4A8(obj);
    obj->pos[0] = 256.0f;
    obj->pos[1] = 224.0f;
    obj->flags |= 0x440000;
    func_001213D8(obj, 1);
    func_battle_01F3E7E8();
    hhObjectDestroy(obj);
}

void func_battle_01F57DE8(void)
{
    HHObject *obj;

    obj = hhPrimCreate(0xA);
    func_0012B7A0(obj);
    func_battle_01F57818(obj, 0x64, 0x80808080, 0x32, 0x20202020);
    func_0012B4A8(obj);
    obj->pos[0] = 256.0f;
    obj->pos[1] = 224.0f;
    obj->flags |= 0x440000;
    func_001213D8(obj, 1);
    func_battle_01F3E7E8();
    hhObjectDestroy(obj);
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btprim", D_battle_01F77EF0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btprim", D_battle_01F77F00);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btprim", D_battle_01F77F10);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btprim", D_battle_01F77F20);
