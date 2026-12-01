#include "common.h"

INCLUDE_RODATA("asm/nonmatchings/option", D_0020FBC0);

INCLUDE_RODATA("asm/nonmatchings/option", D_0020FBD0);

INCLUDE_RODATA("asm/nonmatchings/option", D_0020FBE0);

INCLUDE_RODATA("asm/nonmatchings/option", D_0020FBE8);

INCLUDE_RODATA("asm/nonmatchings/option", D_0020FBF0);

INCLUDE_RODATA("asm/nonmatchings/option", D_0020FBF8);

INCLUDE_RODATA("asm/nonmatchings/option", D_0020FC00);

INCLUDE_RODATA("asm/nonmatchings/option", D_0020FC08);

INCLUDE_RODATA("asm/nonmatchings/option", D_0020FC18);

INCLUDE_RODATA("asm/nonmatchings/option", D_0020FC28);

INCLUDE_ASM("asm/nonmatchings/option", func_0017B4C8);

INCLUDE_ASM("asm/nonmatchings/option", func_0017B7D8);

INCLUDE_ASM("asm/nonmatchings/option", func_0017B8E0);

INCLUDE_ASM("asm/nonmatchings/option", func_0017B950);

INCLUDE_ASM("asm/nonmatchings/option", func_0017BBC8);

INCLUDE_ASM("asm/nonmatchings/option", func_0017BD70);

INCLUDE_ASM("asm/nonmatchings/option", func_0017BE80);

INCLUDE_ASM("asm/nonmatchings/option", func_0017C0A0);

typedef struct { int pad0; short h; short pad1; int pad2; } OptTbl;              /* 12 bytes */
typedef struct { int pad0; int arg; int pad1; int enable; OptTbl *tbl; } OptItem; /* 20 bytes */
typedef struct { OptItem *items; char pad0[100]; int sel[23]; int count; } Option; /* sel +104, count +196 */
extern void func_0017C5A8(int arg, int h);

void func_0017C110(Option *o)
{
    int i;
    OptItem *it = o->items;
    for (i = 0; i < o->count; i++, it++) {
        if (it->enable > 0)
            func_0017C5A8(it->arg, it->tbl[o->sel[i]].h);
    }
}

INCLUDE_RODATA("asm/nonmatchings/option", D_0020FC60);

INCLUDE_RODATA("asm/nonmatchings/option", D_0020FC90);

INCLUDE_ASM("asm/nonmatchings/option", func_0017C1A8);

INCLUDE_ASM("asm/nonmatchings/option", func_0017C2B8);

INCLUDE_ASM("asm/nonmatchings/option", func_0017C3C0);

INCLUDE_ASM("asm/nonmatchings/option", func_0017C3F8);

INCLUDE_ASM("asm/nonmatchings/option", func_0017C438);

INCLUDE_ASM("asm/nonmatchings/option", func_0017C4A8);

INCLUDE_RODATA("asm/nonmatchings/option", D_0020FCE0);

INCLUDE_ASM("asm/nonmatchings/option", func_0017C4C0);

void func_0017C540(void) {
}

INCLUDE_ASM("asm/nonmatchings/option", func_0017C548);

INCLUDE_ASM("asm/nonmatchings/option", func_0017C5A8);
