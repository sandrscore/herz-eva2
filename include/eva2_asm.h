#ifndef EVA2_ASM_H
#define EVA2_ASM_H
/* INCLUDE_ASM / INCLUDE_RODATA with begin/end markers. gcc 2.96 only emits a section directive
 * when its believed section changes; tools/fix_sections.py uses the markers to restore that
 * section after each block (the blocks switch sections behind the compiler's back). */
#if !defined(M2CTX) && !defined(PERMUTER)
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__( \
        "# EVA2-ASM-BEGIN\n" \
        ".section .text\n" \
        "    .set noat\n" \
        "    .set noreorder\n" \
        "    .include \"" FOLDER "/" #NAME ".s\"\n" \
        "    .set reorder\n" \
        "    .set at\n" \
        "# EVA2-ASM-END\n" \
    )
#define INCLUDE_RODATA(FOLDER, NAME) \
    __asm__( \
        "# EVA2-ASM-BEGIN\n" \
        ".section .rodata\n" \
        "    .include \"" FOLDER "/" #NAME ".s\"\n" \
        "# EVA2-ASM-END\n" \
    )
#endif
#include "include_asm.h"
#endif
