#include "common.h"
#include "battle.h"

void func_battle_01F1E318(BtEnv *env)
{
    D_battle_01F790A0 = env;
    func_00182E78((GmEventArg *) D_battle_01F790B0, (int) func_battle_01F1F4C0);
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C808);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C818);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1E348);

void func_battle_01F1E480(BtUnit *unit, int b, BtPos *pos)
{
    func_battle_01F1F5A0(0);
    func_battle_01F1E348(unit, b, pos);
    func_battle_01F1F5A0(1);
}

void func_battle_01F1E4D8(BtUnit *unit)
{
    func_battle_01F1F5A0(0);
    func_battle_01F1F300(unit);
    func_battle_01F1F5A0(1);
}

void func_battle_01F1E510(int a)
{
    func_battle_01F1F2C8((BtEvent2Info18 *) a);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1E528);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1E7B0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1E858);

void func_battle_01F1E9B8(int a)
{
    func_battle_01F1EB40((BtEvent2Info4 *) a);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1E9D0);

void func_battle_01F1EA90(int a)
{
    func_battle_01F1EF48((BtEvent2Info13 *) a);
}

void func_battle_01F1EAA8(int a)
{
    func_battle_01F1EF80((BtEvent2Info14 *) a);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1EAC0);

void func_battle_01F1EB20(void)
{
    char buf[128];
    func_battle_01F1F440(buf, 1);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1EB40);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1EB78);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1EBB0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1EBE8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1EC20);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1EC58);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1EC90);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1ECD0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1ED10);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1ED58);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1EDA0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1EDD0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1EE18);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1EE58);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1EE98);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1EED8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1EF10);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1EF48);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1EF80);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1EFB8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1EFF0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1F018);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1F068);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1F0A0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1F0D8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1F110);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1F150);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1F190);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1F1C8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1F208);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1F238);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1F270);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1F2A0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1F2C8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1F300);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1F338);

void func_battle_01F1F370(BtUnit *unit)
{
    BtEnv *env;

    env = unit->xAC;
    if (btFlagGet(unit->flag, 4)) {
        func_battle_01F1F5A0(0);
        func_battle_01F1B8E0((int) env);
        func_battle_01F1F3E8(unit);
        func_battle_01F1B8B8();
        func_battle_01F1F5A0(1);
        return;
    }
    func_battle_01F1F3E8(unit);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1F3E8);

void func_battle_01F1F420(int a, int b)
{
    D_battle_01F790A4 = 1;
    func_battle_01F1F440((Event *) a, b);
}

void func_battle_01F1F440(Event *ev, int b)
{
    char buf[32];
    BtWork *work;

    work = D_battle_01F790A0->x208;
    ev->xC = (int) D_battle_01F790B0;
    ev->x0 = 2;
    ev->x4 = b;
    if (work != NULL) {
        func_battle_01F35A30(ev, work);
    }
    D_battle_01F790FC = func_battle_01F1F5C8(b);
    func_battle_01F58F68(ev, buf);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1F4C0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1F5A0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1F5C8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1F618);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C850);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C868);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C878);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C890);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C8B0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C8D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C8F8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C920);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C948);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C970);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C990);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C9B8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6C9E0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CA08);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CA30);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CA48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CA60);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CA78);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CA88);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CAB0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CAD8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CAF8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CB18);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CB40);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CB68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CB90);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CBB8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CBE0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CC08);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CC20);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CC38);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CC50);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CC70);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CC88);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CCA0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CCB8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CCD0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1F680);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1F910);

int func_battle_01F1F940(BtEvent2Info30 *self)
{
    int n2;

    n2 = func_battle_01F426C8(D_battle_01F5D788, &self->x4, 0x4000, 0x20);
    if (n2 != 0) {
        self->xC = func_0015CCC0(self->x4);
    }
    return n2;
}

int func_battle_01F1F9A8(int a)
{
    return func_battle_01F1FB88((BtEvent2Info20 *) a, D_battle_01F5D7A0);
}

void func_battle_01F1F9C8(int a)
{
    func_battle_01F1FB88((BtEvent2Info20 *) a, D_battle_01F5D7B8);
}

void func_battle_01F1F9E8(int a)
{
    func_battle_01F1FB88((BtEvent2Info20 *) a, D_battle_01F5D7D0);
}

int func_battle_01F1FA08(int a)
{
    return func_battle_01F1FB88((BtEvent2Info20 *) a, D_battle_01F5D7D8);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1FA28);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1FAD8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CD20);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CD28);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CD30);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CD38);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CD40);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CD48);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CD50);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btevent2", D_battle_01F6CD58);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btevent2", func_battle_01F1FB88);
