#include "common.h"
#include "battle.h"

int func_battle_01F46F60(struct Buf *arg0, int b2)
{
    struct Bb { int n; int id[32]; float t[32]; } *b = (struct Bb *) arg0;
    int i, r;
    int n = b->n;
    for (i = 0; i < b->n; i++) {
        if (b->id[i] == b2) {
            return i;
        }
    }
    if (n < 0x10) {
        float *p = &D_battle_01F74994;
        b->id[n] = b2;
        b->t[b->n] = *p;
        return b->n++;
    }
    return -1;
}

INCLUDE_RODATA("asm/prog/battle/nonmatchings/bt102", D_battle_01F74994);
