#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3B598);

void func_battle_01F3B668(BtUnit *unit, BtEnv *env, int c, BtUnit *unit2)
{
    BtDemoskInfo2 local[1];
    if (func_battle_01F3B6B8(local, unit, unit2, c) != 0) {
        func_battle_01F28BF8((BtDemotInfo *) local, env);
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3B6B8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3B7D8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3B8D0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bteva", D_battle_01F717E0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3BB00);

void func_battle_01F3BBE8(BtUnit *unit, BtUnit *unit2, int c)
{
    BtInfoInfo6 *info;
    int n;

    info = func_battle_01F40A50(c);
    func_battle_01F40F18(unit, unit2, c, 0);
    n = func_battle_01F40AF0(c);
    if ((n != -1) && (func_battle_01F40250((int) unit->x7C, n) != 0)) {
        func_battle_01F3B598(unit, unit2, info->x4, n);
    }
    func_battle_01F3BB00(unit, unit2, info->x4, c);
    func_battle_01F41220(unit, unit2);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3BCA8);

BtUnit *func_battle_01F3BD08(BtUnit *unit, int b)
{
    int n;

    n = func_battle_01F3A688(unit->xAC->x118, unit, 0x16);
    if ((n != 0) && (b != 0)) {
        n = (func_battle_01F3DFA8((BtUnit *) n) != 0) ? 0 : n;
    }
    return (BtUnit *) n;
}

void func_battle_01F3BD68(BtUnit *unit, int b)
{
    BtEnv *env;

    env = unit->xAC;
    func_battle_01F3BDC0(unit, (BtUnit *) b);
    if (env->x210 == unit->xA0) {
        func_battle_01F10540(env);
    }
}

void func_battle_01F3BDC0(BtUnit *unit, BtUnit *unit2)
{
    BtCable *cable;

    cable = unit->x9C;
    func_battle_01F3DF80(unit2, unit);
    func_battle_01F50A20(cable, unit2);
    func_battle_01F3D030(unit);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3BE18);

void func_battle_01F3BE98(BtUnit *unit)
{
    BtCable *cable2;
    BtUnit *unit2;

    cable2 = unit->x9C;
    if (cable2 == NULL) {
        func_001051D0(D_battle_01F717E0, 0x1DB, "cable!=NULL");
    }
    unit2 = cable2->x8;
    if (unit2 == NULL) {
        return;
    }
    func_battle_01F3DF88(unit2);
    func_battle_01F50A20(cable2, NULL);
    func_battle_01F3D030(unit);
}

int func_battle_01F3BF18(BtUnit *unit)
{
    return unit->x9C->x8 != NULL;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3BF28);

void func_battle_01F3BFE0(BtUnit *unit)
{
    if (unit->x40 != 0) {
        func_battle_01F3C008(unit, 0);
    }
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bteva", D_battle_01F71818);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3C008);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3C130);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3C188);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3C240);

int func_battle_01F3C338(BtUnit *unit)
{
    return (btFlagGet(unit->flag, 7)) != 0;
}

int func_battle_01F3C348(BtUnit *unit)
{
    return unit->x1C >= 0x1E;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3C358);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3C398);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3C428);

int func_battle_01F3C578(BtUnit *unit, BtEvaInfo *self, int c, int *p)
{
    BtInfoInfo6 *info;

    info = func_battle_01F40A50(c);
    *p += info->x10;
    return func_battle_01F38468(unit, self, info->x4, 1);
}

void func_battle_01F3C5D8(BtUnit *unit)
{
    int n;
    int n2;
    int n3;
    int n4;

    n2 = func_battle_01F372D8(unit);
    switch (n2) {
    case 0:
        break;
    default:
        func_001051D0(D_battle_01F717E0, 0x36A, "0");
        break;
    case 1:
        func_battle_01F37318(unit);
        break;
    case 2:
        if (btFlagGet(unit->flag, 4)) {
            func_0010FBB0(0x105F);
        }
        func_battle_01F49020((BtUobj *) &unit->x80->x30, 0);
        break;
    }
    if (!btFlagGet(unit->flag, 33)) {
        n4 = unit->x38;
        n = unit->x30;
        if (n4 < n) {
            n3 = n4 + unit->x34;
            unit->x38 = n3;
            if (n < n3) {
                unit->x38 = n;
            }
        }
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3C6C8);

void func_battle_01F3C770(BtUnit *unit)
{
    short n;

    n = unit->x22;
    func_battle_01F3C7C0(unit);
    if (n != unit->x22) {
        func_battle_01F0F088(unit->xAC);
    }
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3C7C0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3C8E0);

int func_battle_01F3C990(BtUnit *unit, int b)
{
    if (unit->x28 < 0x1E) {
        if (btFlagGet(unit->flag, 4) || (func_battle_01F44B80() != 0)) {
            func_battle_01F0E560((BtEnv *) b);
            func_battle_01F3B7D8(unit, b, 0xD);
            func_battle_01F1C960(unit, b);
        } else {
            func_battle_01F1EFB8(unit);
        }
        btFlagOn(unit->flag, 33);
        return 1;
    }
    return 0;
}

void func_battle_01F3CA38(BtUnit *unit)
{
    BtEnv *env;

    env = unit->xAC;
    btFlagOn(env->flag, 8);
    btFlagOn(unit->flag, 8);
    btFlagOff(unit->flag, 5);
    func_battle_01F3C770(unit);
    unit->x84 = (void (*)(BtUnit *, BtEnv *)) func_battle_01F33068;
    func_battle_01F3BE98(unit);
    func_battle_01F3BFE0(unit);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3CAA8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3CB58);

void func_battle_01F3CD28(BtUnit *unit)
{
    func_battle_01F0D4C0(unit->xAC, &unit->x60, 6.4f);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3CD58);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3CDD8);

void func_battle_01F3CE30(BtUnit *unit)
{
    btFlagOn(unit->flag, 7);
    func_battle_01F3C188(unit, (int) unit->xAC);
    func_battle_01F3C770(unit);
    func_battle_01F1F338(unit);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3CE78);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3CF40);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3CFD0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bteva", func_battle_01F3D030);
