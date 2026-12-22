#include "common.h"
#include "battle.h"

void func_battle_01F446C8(void)
{
    int *ptr;
    int n;
    int n2;
    int i;

    for (i = 0; i < 0x3B; i += 4) {
        n2 = 3;
        func_00161070();
        ptr = &D_battle_01F63110[i];
        do {
            n = *ptr;
            ptr += 1;
            if (n != 0) {
                if (func_001BE594((char *) n, "") == 0) {
                    n = (int) "(なし)";
                }
            } else {
                n = (int) "(なし)";
            }
            n2 -= 1;
            func_001612D8(-1, (char *) n, "○");
        } while (n2 >= 0);
        func_00161348();
        func_001614C8();
    }
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btwindow", D_battle_01F74090);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btwindow", D_battle_01F740A8);
