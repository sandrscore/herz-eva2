/* DMA packet chains (hig.c, higdma.c): a chain is filled in 0x800-byte chunks of 0x80 tags,
 * the last tag of a chunk links to the next. */
#ifndef GAME_HIGDMA_H
#define GAME_HIGDMA_H

typedef struct DmaTag {             /* sceDmaTag */
    unsigned short qwc;
    unsigned char mark;
    unsigned char id;               /* 0x10 cnt, 0x20 next, 0x30 ref, 0x50 call, 0x70 end */
    struct DmaTag *next;
    unsigned int p[2];              /* two VIF codes */
} DmaTag;

typedef struct PktBuf {
    DmaTag *start;
    DmaTag *cur;
    int count;                      /* tags left in this chunk */
} PktBuf;

/* The chain pointers (D_00231B90, D_00231BB8) are read through a union, alias set 0: the
 * original reloads them after every tag store. */
typedef union PktBufRef { PktBuf *p; } PktBufRef;

static inline void dma_tag(DmaTag **pp, int qwc, int id, DmaTag *next)
{
    (*pp)->id = id;
    (*pp)->next = next;
    (*pp)->qwc = qwc;
    (*pp)++;
}

extern DmaTag *func_0010A0F8(int size);                        /* chunk alloc (dbbuf) */

#endif
