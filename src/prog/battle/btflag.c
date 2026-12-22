#include "common.h"
#include "battle.h"

void func_battle_01F3E3D0(void)
{
    int n;
    int n2;

    n = func_00164CA0(0xA25);
    func_battle_01F3E468(D_battle_01F61990);
    n2 = func_00164CA0(0xA25);
    if (n == n2) {
        return;
    }
    if (n2 == 0) {
        func_0015D218(2);
        func_0015D218(1);
        func_0015D218(3);
        return;
    }
    func_0015D218(0x24);
    func_0015D218(0x23);
    func_0015D218(0x25);
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btflag", D_battle_01F71C68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btflag", D_battle_01F71C78);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btflag", D_battle_01F71C98);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btflag", D_battle_01F71CA8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btflag", D_battle_01F71CC8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btflag", D_battle_01F71CE0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btflag", D_battle_01F71CF8);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btflag", D_battle_01F71D10);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btflag", D_battle_01F71D20);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btflag", D_battle_01F71D38);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btflag", D_battle_01F71D50);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btflag", D_battle_01F71D68);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btflag", D_battle_01F71D78);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btflag", D_battle_01F71D88);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btflag", D_battle_01F71DA0);

INCLUDE_RODATA("asm/prog/battle/nonmatchings/btflag", D_battle_01F71DB8);

INCLUDE_ASM("asm/prog/battle/nonmatchings/btflag", func_battle_01F3E468);

void func_battle_01F3E5A8(int a, BtFlagInfo2 *self)
{
    if (a != 0) {
        if (a != 1) {
            func_001051D0("btflag.c", 0x82, "0");
            goto block_3;
        }
    } else {
block_3:
        if (func_00164CA0(self->xC) != 0) {
            func_00164C18(self->xC, 0);
        } else {
            func_00164C18(self->xC, 1);
        }
    }
    func_00164CA0(self->xC);
}
