#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/btulog", func_battle_01F2B038);

void func_battle_01F2B100(int a, int b)
{
    Event ev;
    int out[8];
    int arg[20];
    ev.x0 = 5;
    ev.x4 = a;
    ev.x10 = b;
    func_00182E78((GmEventArg *) arg, 0);
    *(int **) &ev.xC = arg;
    ev.x2C = func_battle_01F44958() + 2;
    *(void **) &ev.x48 = func_battle_01F2B168;
    func_battle_01F58F68(&ev, out);
}

int func_battle_01F2B168(int a)
{
    if (func_00164CA0(0xA25) != 0) {
        switch (a) {
        case 2:
            return 0;
        case 36:
            a = 2;
            break;
        }
    } else if (a == 0x24) {
        return 0;
    }
    return func_battle_01F45298(D_battle_01F79FA0, a) >= 0;
}

INCLUDE_ASM("asm/prog/battle/nonmatchings/btulog", func_battle_01F2B1D8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btulog", func_battle_01F2B2E0);
