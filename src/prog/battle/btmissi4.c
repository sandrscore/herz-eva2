#include "common.h"
#include "battle.h"

void func_battle_01F05510(int a, BtWork *work)
{
    func_battle_01F065F0();
    func_battle_01F05558(D_battle_01F63440, work, a);
    func_battle_01F06670();
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btmissi4", func_battle_01F05558);

int func_battle_01F05678(int a)
{
    return func_001615B0((char **) D_battle_01F5AB30) == 0;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btmissi4", func_battle_01F056A0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btmissi4", func_battle_01F05710);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btmissi4", func_battle_01F058E0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btmissi4", func_battle_01F05990);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btmissi4", func_battle_01F05A90);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btmissi4", func_battle_01F05B68);

void func_battle_01F05F00(HHObject *obj)
{
    hhObjectDestroy(obj);
}

void func_battle_01F05F18(HHObject *obj, int b)
{
    func_001213D8(obj, b);
}

void func_battle_01F05F30(HHObject *obj, int b)
{
    obj->flags |= 0x440000;
    obj->pos[0] = (float) b;
}

void func_battle_01F05F50(int a, int b)
{
    func_battle_01F593A0((HHObject *) a, b);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btmissi4", func_battle_01F05F68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btmissi4", D_battle_01F653A0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btmissi4", func_battle_01F05FE0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btmissi4", func_battle_01F06070);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btmissi4", func_battle_01F06120);

void func_battle_01F061C0(BtMissi4Info3 *self, BtWork *work)
{
    self->x10 = work;
    self->x4 = func_battle_01F590B0();
    func_battle_01F06218(self, work);
    self->x0 = hhFileArchiveLoad("btl/brief.har");
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btmissi4", func_battle_01F06218);

void func_battle_01F062B8(int *p)
{
    func_00114F88(*p);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btmissi4", func_battle_01F062D0);
