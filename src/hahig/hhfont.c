#define EVA2_NO_HHMODEL /* header block is the warning only */
#include "common.h"

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_00115D78);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhfont", D_001FF378);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_00115E20);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_00116068);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_00116180);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", FontLinkTex);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_001165A8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_001165F8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_001166A0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_00116708);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_00116740);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_00116780);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhfont", D_001FF3E0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhfont", D_001FF3F8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", hhFontLoadByID);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", hhFontLoadByName);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_00116920);

void func_00116980(void) {
}

void func_00116988(void) {
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", hhFontCharMake);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhfont", D_001FF4F0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhfont", D_001FF518);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhfont", D_001FF540);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhfont", D_001FF550);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", hhFontCharFree);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_00116D00);

typedef struct { int pad0; void *tex; } HHFont;
extern void  func_00130728(void *tex);
extern void  func_00115D78(HHFont *self, int a, int b, int c, int d);
extern void *func_00130BF8(int a, int b);

void func_00116E98(HHFont *self, int name, int a, int b, int c)
{
    if (self->tex)
        func_00130728(self->tex);
    func_00115D78(self, a, b, c, 0);
    self->tex = func_00130BF8(name, 1);
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_00116F28);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_00116FB8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_001170D0);

void func_001171E8(void) {
}

void func_001171F0(void) {
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_001171F8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_00117268);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_001172A0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_001172B8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_001172C8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_001172E0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_001172E8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_001173B8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_001174D0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_001176C0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_00117888);
