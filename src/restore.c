#include "common.h"

INCLUDE_ASM("asm/nonmatchings/restore", func_0016D068);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016D0F0);

INCLUDE_RODATA("asm/nonmatchings/restore", D_0020D968);

INCLUDE_RODATA("asm/nonmatchings/restore", D_0020D978);

INCLUDE_RODATA("asm/nonmatchings/restore", D_0020D988);

INCLUDE_RODATA("asm/nonmatchings/restore", D_0020D9A8);

INCLUDE_RODATA("asm/nonmatchings/restore", D_0020D9C8);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016D2C8);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016D3F8);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016D4D8);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016D518);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016D538);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016D560);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016D580);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016D5A0);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016D5C8);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016D5E8);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016D6D8);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016D778);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016D7C8);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016D850);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016D9A8);

void func_0016D9B8(void) {
}

INCLUDE_ASM("asm/nonmatchings/restore", func_0016D9C0);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016D9D8);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016D9F0);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016DA78);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016DA90);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016DAA8);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016DAD0);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016DB08);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016DB68);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016DBA8);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016DBD0);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016DBF8);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016DC20);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016DC48);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016DC70);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016DC98);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016DD00);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016DD70);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016DD88);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016DDA8);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016DE80);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016DEB0);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016DEF0);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016DF30);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016DF68);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016DFA0);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E030);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E048);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E060);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E078);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E090);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E120);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E280);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E330);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E378);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E398);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E4F8);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E720);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E758);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E790);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E7A0);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E7C8);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E870);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E8A8);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E8E0);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E910);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E958);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E9B0);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E9F8);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016EA40);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016EA58);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016EB70);

extern int func_0014B898(int name, int a, int b, int c);
extern int func_0016ED58(int flags, int id);
extern int func_0016EC40(int flags, int id);   /* static in the original; still asm */

int func_0016EBD0(int flags, int name)
{
    int id = -1;
    if (name)
        id = func_0014B898(name, 0, 0, 100);
    if (flags & 0x8000)
        return func_0016ED58(flags, id);
    return func_0016EC40(flags, id);
}

INCLUDE_ASM("asm/nonmatchings/restore", func_0016EC40);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016ED58);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016EE40);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016EE90);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016F048);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016F098);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016F2A0);
