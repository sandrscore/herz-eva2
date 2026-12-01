#define EVA2_NO_HEADER_STRINGS /* this TU has no header block */
#include "common.h"

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE318);

INCLUDE_ASM("asm/nonmatchings/soundse", func_0010F818);

INCLUDE_ASM("asm/nonmatchings/soundse", func_0010F9E8);

INCLUDE_ASM("asm/nonmatchings/soundse", func_0010FA30);

INCLUDE_ASM("asm/nonmatchings/soundse", func_0010FA88);

INCLUDE_ASM("asm/nonmatchings/soundse", func_0010FA98);

typedef struct { char pad0[44]; signed char vol; signed char pan; signed char state; char pad1; void *buf; } SeSlot;
extern int  func_001BE248(char *dst, const char *fmt, ...);  /* sprintf */
extern void func_0010D2F0(SeSlot *se, const char *path);
extern void *func_001BD148(void *p, int c, unsigned int n); /* memset (returns void *: affects codegen) */

void func_0010FB30(SeSlot *se, const char *name)
{
    char path[32];
    func_001BE248(path, "%s.bin", name);
    func_0010D2F0(se, path);
    se->vol = 127;
    se->pan = 64;
    func_001BD148(se->buf, 0, 381);
    se->state = -1;
}

INCLUDE_ASM("asm/nonmatchings/soundse", func_0010FB98);

INCLUDE_ASM("asm/nonmatchings/soundse", func_0010FBB0);

INCLUDE_ASM("asm/nonmatchings/soundse", func_0010FCE8);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE398);

INCLUDE_ASM("asm/nonmatchings/soundse", func_0010FD60);

INCLUDE_ASM("asm/nonmatchings/soundse", func_0010FDD8);

INCLUDE_ASM("asm/nonmatchings/soundse", func_0010FEE0);

INCLUDE_ASM("asm/nonmatchings/soundse", func_00110068);

INCLUDE_ASM("asm/nonmatchings/soundse", func_001100E8);

INCLUDE_ASM("asm/nonmatchings/soundse", func_00110120);

INCLUDE_ASM("asm/nonmatchings/soundse", func_001101D0);

INCLUDE_ASM("asm/nonmatchings/soundse", func_001102D8);

INCLUDE_ASM("asm/nonmatchings/soundse", func_00110320);

INCLUDE_ASM("asm/nonmatchings/soundse", func_00110410);

INCLUDE_ASM("asm/nonmatchings/soundse", func_00110478);

INCLUDE_ASM("asm/nonmatchings/soundse", func_00110488);

INCLUDE_ASM("asm/nonmatchings/soundse", func_00110500);

INCLUDE_ASM("asm/nonmatchings/soundse", func_00110528);

INCLUDE_ASM("asm/nonmatchings/soundse", func_001105C0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE480);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE490);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE4A0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE4B0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE4C0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE4D0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE4E0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE4F0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE500);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE510);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE520);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE530);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE540);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE550);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE560);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE570);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE580);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE590);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE5A0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE5B0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE5C0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE5D0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE5E0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE5F0);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE600);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE610);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE620);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE630);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE640);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE650);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE660);

INCLUDE_RODATA("asm/nonmatchings/soundse", D_001FE670);

INCLUDE_ASM("asm/nonmatchings/soundse", func_00110600);

INCLUDE_ASM("asm/nonmatchings/soundse", func_00110708);
