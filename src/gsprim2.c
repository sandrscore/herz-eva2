#define EVA2_NO_HEADER_STRINGS /* this TU has no header block */
#include "common.h"

#include "game_assert.h"

/* A+D data in the counted GS packet (gsprim.c starts and sends it), and the GS environment. */
typedef unsigned long u_long;       /* EE: 64-bit */
typedef struct GsQword { u_long lo, hi; } GsQword;
typedef struct GsLoopPacket {
    GsQword *top;
    GsQword *cur;
    GsQword *tag;
    short nloop;                    /* +C */
} GsLoopPacket;

extern GsLoopPacket D_002C77C8;
extern char *D_001F19D0, *D_001F19D4;                           /* the two draw buffers */
extern char D_003338E0[], D_00333800[];
extern void func_00190950(char *buf);
extern void func_0018F648(char *buf);
extern void func_0013F228(char *env, char *a, char *b);         /* gsenv.c */

/* Add one register write (A+D: data, then the register address). */
void func_0013F120(u_long reg, u_long data)
{
    GsLoopPacket *pr = &D_002C77C8;
    GsQword *p;

#line 99
    ASSERT(pr->nloop<0x7fff);
    p = pr->cur;
    p->lo = data;
    p->hi = reg;
    pr->cur = p + 1;
    pr->nloop++;
}

void func_0013F1A8(void)
{
    func_00190950(D_001F19D0);
    func_0013F228(D_001F19D0 + 0x70, D_003338E0, D_00333800);
    func_0018F648(D_001F19D4);
    func_0013F228(D_001F19D4, D_003338E0, D_00333800);
}

/* Unreferenced: the original unit ends its rodata with an empty string at 0x203B08. */
static const char D_00203B08[] = "";
