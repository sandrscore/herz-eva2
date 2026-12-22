#include "common.h"
#include "battle.h"

void func_battle_01F136E0(void)
{
    func_battle_01F29A08();
    func_0015CB58();
}

void func_battle_01F13700(void)
{
    func_00164C18(0xA06, 1);
    func_battle_01F29A40();
    func_0015CB58();
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btgendou", func_battle_01F13728);

int func_battle_01F13810(BtEnv *env)
{
    BtUnit **unit;
    BtUnit *unit2;
    int n3;
    int n2;

    n3 = 0;
    n2 = 0;
    if ((int) env->xAC > 0) {
        unit = &env->xB0;
        do {
            unit2 = *unit;
            unit += 1;
            n2 += 1;
            if ((func_battle_01F13888(unit2) != 0)) {
                n3 += 1;
            }
        } while (n2 < (int) env->xAC);
    }
    return n3;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btgendou", func_battle_01F13888);

void func_battle_01F139C0(BtEnv *env)
{
    BtUnit *unit;
    BtUnit *unit2;
    int n;

    func_battle_01F1B8E0((int) env);
    n = func_battle_01F1DAF0();
    func_battle_01F1B8B8();
    if (n != 0) {
        unit2 = func_battle_01F0DE78(env, 1);
        if (unit2 == NULL) {
            func_001051D0("btgendou.c", 0xCD, "eva!=NULL");
        }
        func_battle_01F3B7D8(unit2, (int) env, 0x39);
        unit = env->xC0;
        if (unit != NULL) {
            unit->x20 = 0;
            func_battle_01F10460(env);
            func_battle_01F1C370(unit2, unit, env);
        }
        func_battle_01F136E0();
    }
}
