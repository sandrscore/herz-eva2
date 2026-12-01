#include "common.h"

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00186768);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00186BF8);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00186CE8);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00186E80);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00186F40);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00187000);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00187050);

void func_001870C0(void) {
}

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_001870C8);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211E18);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211E30);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211E40);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211E50);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211E68);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211E78);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211E90);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211EA8);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211EB8);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211EE0);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211EE8);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211EF0);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211EF8);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211F18);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211F28);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211F40);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211F50);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211F60);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00187160);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00211F80);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00187180);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_001874F8);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_001876D0);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00187718);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_001877B8);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00187818);

extern char D_001F15B0[];
extern int  func_00187DB8(char *tbl, int n, int state);
extern void func_00189190(int arg, int a, int b, int c);
extern void func_00187C40(int arg);
extern void func_00187A90(int arg);

void func_001879B8(int arg)
{
    int state = 0;
    for (;;) {
        state = func_00187DB8(D_001F15B0, 3, state);
        switch (state) {
        case 0: func_00189190(arg, 0, 0, 0); break;
        case 1: func_00187C40(arg); break;
        case 2: func_00187A90(arg); break;
        default: return;
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00212040);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00212050);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00212060);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00187A90);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00187C08);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00187C40);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00187D38);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00187DB8);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00187EB0);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00187EC8);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_001882D0);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00188490);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_001884A8);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00212130);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00188600);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00188950);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00212168);

INCLUDE_RODATA("asm/nonmatchings/unk_211d50", D_00212170);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00188A98);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00188F68);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00189160);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00189178);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00189190);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00189200);

INCLUDE_ASM("asm/nonmatchings/unk_211d50", func_00189268);
