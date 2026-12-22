#include "common.h"
#include "battle.h"

void func_battle_01F507E8(void)
{
    D_battle_01FE5690 = 0;
    func_001339E0((float (*)[4]) D_battle_01FE56A0, (float (*)[4]) D_battle_01F63F90);
}

void func_battle_01F50818(void)
{

}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btcable", D_battle_01F75D90);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcable", func_battle_01F50820);

void func_battle_01F50968(BtCable *cable)
{
    cable->x11A0 = 0;
    cable->x11A8 = 0;
}

void func_battle_01F50978(BtCable *cable)
{
    hhObjectDestroy((HHObject *) cable->x444);
}

void func_battle_01F50990(BtCable *cable, int b)
{
    char n;

    if (b != 0) {
        cable->x0 |= 2;
    } else {
        cable->x0 &= ~0x2;
    }
    func_battle_01F509C0(cable);
}

void func_battle_01F509C0(BtCable *cable)
{
    int n;
    char n2;

    n2 = cable->x0;
    n = (n2 & 1) && (n2 & 2);
    func_001213D8((HHObject *) cable->x444, n);
}

void func_battle_01F509F0(BtCable *cable, int b)
{
    char n;

    if (b != 0) {
        cable->x0 |= 1;
    } else {
        cable->x0 &= ~0x1;
    }
    func_battle_01F509C0(cable);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcable", func_battle_01F50A20);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcable", func_battle_01F50AD0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcable", func_battle_01F50E00);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcable", func_battle_01F50F58);

float func_battle_01F51028(int a)
{
    return func_battle_01F51060((void *) a) / 10.399999f;
}

float func_battle_01F51060(BtPos *pos)
{
    float n;

    n = 10.399999f - pos->w;
    if (n < 0.0f) {
        n = 0.0f;
    }
    return n;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcable", func_battle_01F51090);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcable", func_battle_01F511A8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcable", func_battle_01F51370);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcable", func_battle_01F514D0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcable", func_battle_01F51618);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btcable", D_battle_01F75E34);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btcable", func_battle_01F516B8);

BtPos *func_battle_01F51850(BtCable *cable, BtPos *pos, int c)
{
    BtUnit *u = cable->x8;
    int i = cable->x10 - c - 1;
    if (i < 0) {
        i = 0;
    }
    *pos = cable->x20[i];
    pos->x += u->x60.x;
    pos->z += u->x60.z;
    return pos;
}

void func_battle_01F518C0(BtCable *cable, int b)
{
    cable->x450 = b;
    cable->x0 = (unsigned char) cable->x0 | 4;
    func_battle_01F50AD0(cable);
}

void func_battle_01F518E8(BtCable *cable)
{
    cable->x0 = (unsigned char) cable->x0 & 0xFB;
    func_battle_01F50AD0(cable);
}
