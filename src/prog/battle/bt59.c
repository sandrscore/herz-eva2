#include "common.h"
#include "battle.h"

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt59", func_battle_01F2F4E0);

INCLUDE_ASM("asm/prog/battle/nonmatchings/bt59", func_battle_01F2F580);

void func_battle_01F2F648(void)
{
    int *ptr;
    int i;
    int j;
    int n;

    ptr = D_battle_01F61550;
    n = 0;
    while (1) {
        for (j = 0; j < 2; j++) {
            for (i = 0; i < 2; i += 1) {
                func_battle_01F2F580(*ptr, D_battle_01F61568[j], D_battle_01F61570[i]);
            }
        }
        n += 1;
        ptr += 1;
        if (n >= 6) {
            break;
        }
    }
}
