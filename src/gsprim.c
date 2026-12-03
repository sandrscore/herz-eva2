#define EVA2_NO_HEADER_STRINGS /* this TU has no header block */
#include "common.h"

#include "game_assert.h"

/* GS packets built in the double buffer: a GIF tag followed by 64-bit register writes
 * (REGLIST, two per quadword), or a tag whose NLOOP is counted while data is added. */
typedef unsigned long u_long;       /* EE: 64-bit */
typedef struct GsQword { u_long lo, hi; } GsQword;

typedef struct GsRegPacket {
    GsQword *top;                   /* +0 packet start */
    GsQword *cur;                   /* +4 next free quadword */
    GsQword *tag;                   /* +8 current GIF tag */
    unsigned char nreg;             /* +C registers in the current tag */
} GsRegPacket;

/* sceGifTag (libgraph.h), first doubleword. */
typedef struct GsGifTagLo {
    u_long NLOOP : 15;
    u_long EOP : 1;
    u_long pad16 : 16;
    u_long id : 14;
    u_long PRE : 1;
    u_long PRIM : 11;
    u_long FLG : 2;
    u_long NREG : 4;
} GsGifTagLo;

typedef struct GsLoopPacket {
    GsQword *top;
    GsQword *cur;
    GsQword *tag;
    short nloop;                    /* +C */
} GsLoopPacket;

extern GsRegPacket D_002C77B8;
extern GsLoopPacket D_002C77C8;
extern GsQword D_001D8490;                                      /* REGLIST GIF tag template */
extern GsQword D_001D84A0;                                      /* counted GIF tag template */
extern GsQword *func_0010A180(void);                            /* double buffer: current */
extern void func_0010A190(GsQword *end);                        /* double buffer: advance */
extern void func_001095A8(GsQword *p, int qwc);                 /* send */

void func_0013EEB0(void)
{
    GsQword *p = func_0010A180();

    D_002C77B8.cur = p + 1;
    *p = D_001D8490;
    D_002C77B8.tag = p;
    D_002C77B8.top = p;
    D_002C77B8.nreg = 0;
}

void func_0013EF00(void)
{
    GsRegPacket *pk = &D_002C77B8;

    pk->tag->lo = (pk->tag->lo & (~0UL >> 4)) | ((u_long)pk->nreg << 60) | 0x8000;
    func_001095A8(pk->top, pk->cur - pk->top);
    func_0010A190(pk->cur);
}

/* Store one 64-bit value: a new quadword for even counts, the upper half for odd ones. A full
 * tag (16 registers) is closed and a new one started. */
static inline void gs_reg_put(GsRegPacket *pk, u_long data)
{
    if (pk->nreg >= 16) {
        GsQword *tag = pk->tag;
        GsQword *p = pk->cur;

        pk->tag = p;
        pk->cur = p + 1;
        tag->lo &= ~0UL >> 4;
        *p = D_001D8490;
        pk->nreg = 0;
    }
    if (!(pk->nreg & 1)) {
        GsQword *p = pk->cur;

        p->lo = data;
        pk->cur = p + 1;
        p->hi = 0;
    } else {
        ((u_long *)pk->cur)[-1] = data;
    }
}

#ifdef NON_MATCHING /* the original copies the packet-state address into a second register for the full-tag and store part */
/* Add a register write (reg < 14: the REGS field holds 4-bit descriptors). */
void func_0013EF70(int reg, u_long data)
{
    GsRegPacket *pk;

#line 111
    ASSERT(reg<0x0e);
    pk = &D_002C77B8;
    gs_reg_put(pk, data);
    pk->tag->hi |= (u_long)reg << (pk->nreg * 4);
    pk->nreg++;
}
#else
INCLUDE_ASM("asm/nonmatchings/gsprim", func_0013EF70);
#endif

void func_0013F070(void)
{
    GsQword *p = func_0010A180();

    D_002C77C8.cur = p + 1;
    D_002C77C8.top = p;
    D_002C77C8.tag = p;
    *p = D_001D84A0;
    D_002C77C8.nloop = 0;
}

void func_0013F0C0(void)
{
    GsLoopPacket *pk = &D_002C77C8;

    ((GsGifTagLo *)&pk->tag->lo)->NLOOP = pk->nloop;
    func_001095A8(pk->top, pk->cur - pk->top);
    func_0010A190(pk->cur);
}
