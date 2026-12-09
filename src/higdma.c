#define EVA2_NO_HEADER_STRINGS /* this TU has no header block */
#include "common.h"
#include "game/higdma.h"

extern PktBuf *D_00231B90;                                      /* hig.c: the frame being built */
extern PktBuf *D_00231BB8;                                      /* the second chain */
extern PktBuf D_00231BC0[2];
extern int *D_00231BD8;                                         /* its DMA channel */
extern PktBuf *D_00231BDC;                                      /* its chain sent */
extern char D_00231BE0;
extern int D_00215828;                                          /* scratch half in use */
extern char D_00231BF0[];                                       /* scratch memory, two halves */
extern char *D_00281BF0;
extern char *D_00281BF4;
extern const char *D_001F1658;

extern void func_001051D0(const char *file, int line, const char *expr);
extern int func_0018D938(int a, DmaTag **addr);
extern int func_00109490(DmaTag *addr);
extern void *func_0010A070(int size);
extern void func_001BCF94(void *dst, void *src, int size);    /* memcpy */
extern int *func_00199768(int ch);
extern void func_0019A520(int v);
extern void func_0019A550(int v);
extern void func_00199A98(int *ch, DmaTag *tag);
void func_0010A048(void);

/* Close the chunk with a next tag when only one tag is left. */
static inline void dma_chunk(PktBuf *b)
{
    DmaTag *p;

    if (b->count == 1) {
        p = func_0010A0F8(0x800);
        b->cur->p[0] = 0;
        b->cur->p[1] = 0;
        dma_tag(&b->cur, 0, 0x20, p);
        b->count = 0x80;
        b->cur = p;
    }
}

int func_001095A8(DmaTag *addr, int qwc);

func_00109568(int a)
{
    DmaTag *addr;

#line 319
    if (func_0018D938(a, &addr) != 0) func_001051D0(__FILE__, __LINE__, D_001F1658);
    func_00109490(addr);
}

#ifdef NON_MATCHING /* the chunk code: the frame pointer's reload is scheduled early and the tag registers differ */
int func_001095A8(DmaTag *addr, int qwc)
{
    PktBuf *b;

    dma_chunk(D_00231B90);
    b = D_00231B90;
    b->cur->p[0] = 0;
    b->cur->p[1] = qwc | 0x50000000;
    dma_tag(&b->cur, qwc, 0x30, addr);
    D_00231B90->count--;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/higdma", func_001095A8);
#endif

#ifdef NON_MATCHING /* the chunk code: the frame pointer's reload is scheduled early and the tag registers differ */
int func_00109698(DmaTag *addr, int qwc)
{
    PktBuf *b;

    dma_chunk(D_00231B90);
    b = D_00231B90;
    b->cur->p[0] = 0;
    b->cur->p[1] = qwc | 0x51000000;
    dma_tag(&b->cur, qwc, 0x30, addr);
    D_00231B90->count--;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/higdma", func_00109698);
#endif

void func_00109788(void *src, int qwc)
{
    int size;
    void *p;

    size = qwc * 16;
    p = func_0010A070(size);
    func_001BCF94(p, src, size);
    func_001095A8(p, qwc);
}

#ifdef NON_MATCHING /* the chunk code: the frame pointer's reload is scheduled early and the tag registers differ */
int func_001097F0(int addr16, DmaTag *addr, int qwc)
{
    PktBuf *b;

    dma_chunk(D_00231B90);
    b = D_00231B90;
    b->cur->p[0] = 0x01000101;
    b->cur->p[1] = addr16 | (qwc << 16) | 0x6C000000;
    dma_tag(&b->cur, qwc, 0x30, addr);
    D_00231B90->count--;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/higdma", func_001097F0);
#endif

#ifdef NON_MATCHING /* the chunk code: the frame pointer's reload is scheduled early and the tag registers differ */
void func_001098F8(DmaTag *addr, int qwc)
{
    PktBuf *b;

    dma_chunk(D_00231B90);
    b = D_00231B90;
    b->cur->p[0] = 0;
    b->cur->p[1] = 0;
    dma_tag(&b->cur, qwc, 0x30, addr);
    D_00231B90->count--;
}
#else
INCLUDE_ASM("asm/nonmatchings/higdma", func_001098F8);
#endif

#ifdef NON_MATCHING /* the chunk code: the frame pointer's reload is scheduled early and the tag registers differ */
int func_001099D8(void)
{
    PktBuf *b;

    dma_chunk(D_00231B90);
    b = D_00231B90;
    b->cur->p[0] = 0x11000000;
    b->cur->p[1] = 0;
    dma_tag(&b->cur, 0, 0x10, 0);
    D_00231B90->count--;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/higdma", func_001099D8);
#endif

#ifdef NON_MATCHING /* the chunk code: the frame pointer's reload is scheduled early and the tag registers differ */
int func_00109AA8(void)
{
    PktBuf *b;

    dma_chunk(D_00231B90);
    b = D_00231B90;
    b->cur->p[0] = 0x14000000;
    b->cur->p[1] = 0;
    dma_tag(&b->cur, 0, 0x10, 0);
    D_00231B90->count--;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/higdma", func_00109AA8);
#endif

#ifdef NON_MATCHING /* the chunk code: the frame pointer's reload is scheduled early and the tag registers differ */
int func_00109B78(void)
{
    PktBuf *b;

    dma_chunk(D_00231B90);
    b = D_00231B90;
    b->cur->p[0] = 0;
    b->cur->p[1] = 0x17000000;
    dma_tag(&b->cur, 0, 0x10, 0);
    D_00231B90->count--;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/higdma", func_00109B78);
#endif

#ifdef NON_MATCHING /* the chunk code: the frame pointer's reload is scheduled early and the tag registers differ */
int func_00109C48(int start, int end)
{
    PktBuf *b;

    dma_chunk(D_00231B90);
    b = D_00231B90;
    b->cur->p[0] = start | 0x03000000;
    b->cur->p[1] = ((end - start) >> 1) | 0x02000000;
    dma_tag(&b->cur, 0, 0x10, 0);
    D_00231B90->count--;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/higdma", func_00109C48);
#endif

int func_00109D48(void)
{
    return 0;
}

int func_00109D50(void)
{
    return 0;
}

void func_00109D58(void)
{
    D_00231BD8 = func_00199768(2);
    *(volatile int *)0x10003010 = 4;
    D_00231BB8 = D_00231BC0;
}

void func_00109DA0(void)
{
}

void func_00109DA8(void)
{
    DmaTag *p;

    D_00231BE0 = 1;
    p = func_0010A0F8(0x800);
    D_00231BB8->start = p;
    D_00231BB8->cur = p;
    D_00231BB8->count = 0x80;
}

void func_00109DE8(void)
{
    dma_tag(&D_00231BB8->cur, 0, 0x70, 0);
    D_00231BDC = D_00231BB8;
}

void func_00109E30(void)
{
    D_00231BB8 = D_00231BB8 == &D_00231BC0[0] ? &D_00231BC0[1] : &D_00231BC0[0];
}

void func_00109E58(void)
{
    int *ch;

    func_0019A520(0);
    ch = D_00231BD8;
    *ch &= ~0x40;
    func_00199A98(ch, D_00231BDC->start);
}

void func_00109EA0(void)
{
    int *ch;

    func_0019A550(0);
    ch = D_00231BD8;
    *ch &= ~0x40;
    func_00199A98(ch, D_00231BDC->start);
}

#ifdef NON_MATCHING /* the chunk code: the frame pointer's reload is scheduled early and the tag registers differ */
void func_00109EE8(DmaTag *addr, int qwc)
{
    dma_chunk(D_00231BB8);
    dma_tag(&D_00231BB8->cur, qwc, 0x30, addr);
    D_00231BB8->count--;
}
#else
INCLUDE_ASM("asm/nonmatchings/higdma", func_00109EE8);
#endif

char func_00109FC0(void)
{
    char c;

    c = D_00231BE0;
    D_00231BE0 = 0;
    return c;
}

void func_00109FD8(void)
{
    D_00215828 = 0;
    D_00281BF0 = D_00231BF0;
    func_0010A048();
}

void func_0010A008(void)
{
}

void func_0010A010(void)
{
    D_00215828 ^= 1;
    D_00281BF0 = D_00231BF0 + D_00215828 * 0x28000;
}

void func_0010A048(void)
{
    D_00281BF4 = D_00281BF0 + 0x28000;
}

void func_0010A068(void)
{
}
