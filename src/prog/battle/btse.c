#include "common.h"
#include "battle.h"

#ifdef NON_MATCHING
/* Same code, but the old assembler turns the jump table lui into lw (first function of the file). */
void func_battle_01F58770(void)
{
    char b[64];
    int n;
    void *a;
    switch (func_battle_01F449A0()) {
    case 6:
    case 14:
    default:
        n = 1;
        break;
    case 7:
        n = 2;
        break;
    case 8:
        n = 3;
        break;
    case 9:
        n = 4;
        break;
    case 10:
        n = 5;
        break;
    case 11:
        n = 6;
        break;
    case 12:
        n = 7;
        break;
    case 13:
        n = 8;
        break;
    case 15:
        n = 9;
        break;
    }
    func_001BE248(b, "sound/btlse%02d.har", n);
    a = hhFileArchiveLoad(b);
    func_0010F818((int) (&D_battle_01F6448F)[n]);
    func_00114F88(a);
}
#else
INCLUDE_ASM("asm/prog/battle/nonmatchings/btse", func_battle_01F58770);
#endif
