/* A stage lookup compiled with ee-gcc 2.9-991111, like the HiG library that follows it. */
#define EVA2_NO_HEADER_STRINGS /* this TU has no header block */
#include "common.h"

extern int D_001F15F8[];
extern int D_001F1658;

/* Selects a stage's entry in D_001F15F8 and returns its count. */
int func_00189968(int i)
{
    static const int tbl[] = { 2, 4, 4, 4, 4, 4, 4, 3, 3, 1, 4, 4, 4, 4, 4, 4, 4, 0 };

    D_001F1658 = D_001F15F8[i];
    return tbl[i];
}
