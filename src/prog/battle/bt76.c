#include "common.h"
#include "battle.h"

float func_battle_01F37B48(BtUnit *unit)
{
    float n2;
    short n;

    n = unit->x1E;
    n2 = 0.0f;
    if (n != 0) {
        n2 = (float) unit->x20 / (float) n;
    }
    return n2;
}

int func_battle_01F37B80(BtUnit *unit)
{
    return func_battle_01F40958((int) &unit->x60);
}

int func_battle_01F37B98(BtUnit *unit, BtEnv *env, int c, float f)
{
    float val;

    val = f;
    if ((unsigned int) (((unit->x70 - c) & 0xFFFF) - 0x7556) < 0x1554U) {
        val *= 2.0f;
    } else {
        func_battle_01F37288(unit, c);
    }
    return func_battle_01F37C80(unit, env, c, val);
}

int func_battle_01F37C20(BtUnit *unit, BtEnv *env, int c, float f)
{
    func_battle_01F37288(unit, c);
    return func_battle_01F37C80(unit, env, c, f);
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt76", func_battle_01F37C80);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt76", func_battle_01F37E90);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt76", func_battle_01F37FD0);

void func_battle_01F38118(BtUnit *unit, int b, int c, float g0)
{
    float val;
    int n;
    char n2;

    val = unit->x48;
    n2 = unit->x2E;
    n = unit->x70;
    unit->x48 = 0.064999994f;
    unit->x70 = c;
    unit->x2E = 0;
    func_battle_01F37C20(unit, (BtEnv *) b, c, g0);
    func_battle_01F36F28(unit, n);
    unit->x2E = n2;
    unit->x48 = val;
}
