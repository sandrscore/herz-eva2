/* Graphics start-up on Sony's HiG library (memory, GS, display and draw environment) and the
 * double-buffered DMA packet chain each frame's drawing is added to. */
#include "common.h"

/* A DMA tag with its two trailing words (VIF codes). */
typedef struct DmaTag {             /* sceDmaTag */
    unsigned short qwc;
    unsigned char mark;
    unsigned char id;               /* 0x20 next, 0x50 call, 0x70 end */
    struct DmaTag *next;
    unsigned int p[2];
} DmaTag;

typedef struct PktBuf {
    DmaTag *start;
    DmaTag *cur;
    int count;                      /* tags left in this chunk */
} PktBuf;

extern void *D_00231B88;                                        /* HiG work memory */
extern int *D_00231B8C;
extern PktBuf *D_00231B90;                                      /* the frame being built */
extern PktBuf D_00231B98[2];
extern PktBuf *D_00231BB0;                                      /* the frame sent */
extern int *D_00231BB4;                                         /* VIF1 DMA channel */
extern const char *D_001F1658;                                  /* HiG error message */
extern void *D_001F19D0;                                        /* HiG GS context */
extern void *D_001F19D4;
extern unsigned short D_00215816;                               /* pad buttons */
extern const DmaTag D_001FD190[2];
extern const DmaTag D_001FD1B0[2];
extern const DmaTag D_001FD1D0[2];
extern const DmaTag D_001FD1F0[2];

extern void func_001051D0(const char *file, int line, const char *expr);
extern void *func_0014A790(int align, int size);
extern void func_0014A530(void *p);
extern int func_0018AB88(void *mem, int size);
extern int func_0018B0C8(int a, int b, int c);
extern int func_0018DB48(int a, int b);
extern int func_0018E448(int a);
extern int func_0018E558(int w, int h);
extern int *func_0018DFB0(void);
extern int *func_00199768(int ch);                             /* sceDmaGetChan */
extern void func_0018E6E8(int v);
extern void func_0018F0D0(int v);
extern void func_00190AD8(void *g, int a, int b, int c, int d);
extern void func_00190B00(void *g, int a);
extern void func_00190B10(void *g, int a);
extern void func_001922E8(void *g, int r, int gr, int b);
extern void func_00191DE8(void *g, int a, int b, int c, int d, int e);
extern void func_00191D20();
extern void func_00191C68(void *g, int a, int b, int c, int d, int e, int f);
extern void func_001923C8(void *g, int a, int b, int c);
extern void func_001919F0(void *g, int a, int b, int c, int d, int e, int f, int h);
extern void func_00192448(void *g, int a, int b, int c, int d, int e, int f, int h, int i);
extern void func_00192590(void *g, int a);
extern void func_00199790(int v);
extern void func_0019AEB8(int v);
extern void func_00197AA8(int a, int b);
extern void func_0019A520(int v);
extern void func_0019A550(int v);
extern void func_00199A98(int *ch, DmaTag *tag);               /* sceDmaSend */
extern void func_001052C8(DmaTag *tag);
extern int func_0018D938(int a, DmaTag **addr);
extern DmaTag *func_0010A0F8(int size);
extern void func_001095A8(const DmaTag *pkt, int qwc);
extern void func_00197120(void);
extern void func_00142090(void);
extern int func_0018E3A0(void);
extern void func_0013F1A8(void);
extern void func_0013F408(void);
extern void func_0013F500(void);
extern void func_0013F578(void);
extern void func_00109FD8(void);
extern void func_00109D58(void);
extern void func_00109DA0(void);
extern void func_0010A008(void);
extern void func_0010A048(void);
extern void func_00109DA8(void);
extern void func_00109DE8(void);
extern void func_00142608(void);
extern void func_0010A068(void);
extern void func_00109E30(void);
extern void func_0010A010(void);
extern void func_0012E050(void);

#define HIG_CHECK(e) if ((e) != 0) func_001051D0(__FILE__, __LINE__, D_001F1658)

void func_00109278(void);
void func_001092B8(void);
int func_00109490(DmaTag *addr);

#ifdef NON_MATCHING /* the ZTST stack argument (2) is loaded first, not after the register arguments */
void func_00108E58(void)
{
    D_00231B88 = func_0014A790(0x40, 0x1000);
#line 56
    HIG_CHECK(func_0018AB88(D_00231B88, 0x1000));
#line 61
    HIG_CHECK(func_0018B0C8(0, 0, 0x400));
    func_00197120();
#line 69
    HIG_CHECK(func_0018DB48(0, 0x100000));
#line 80
    HIG_CHECK(func_0018E448(0x101));
    func_0018F0D0(0x20);
#line 88
    HIG_CHECK(func_0018E558(0x200, 0xE0));
    func_00190AD8(D_001F19D0, 0, 0, 0, 0);
    func_00190B00(D_001F19D0, 0);
    func_00190B10(D_001F19D0, 4);
    func_001922E8(D_001F19D4, 0x19, 0x19, 0x19);
    func_00191DE8(D_001F19D0, 0, 1, 0, 1, 0);
    func_00191D20(D_001F19D0, 1, 6, 0, 0, 0, 0, 1, 2);
    func_00191C68(D_001F19D0, 0, 0, 0, 0, 0, 0);
    func_001923C8(D_001F19D4, 0x80, 1, 0x80);
    func_001919F0(D_001F19D0, 0, 0, 1, 1, 0, 0, 0);
    func_00192448(D_001F19D4, 1, 1, 1, 1, 1, 0, 0, 0);
    func_00192590(D_001F19D4, 1);
    func_00142090();
    D_00231B8C = func_0018DFB0();
}
#else
INCLUDE_ASM("asm/nonmatchings/hig", func_00108E58);
#endif

void func_001090A8(void)
{
    func_0018E3A0();
    func_0014A530(D_00231B88);
}

void func_001090D0(int field)
{
    *D_00231B8C = 0;
    func_0018E6E8(0);
}

void func_001090F8(void)
{
    func_0013F1A8();
}

void func_00109110(void)
{
}

void func_00109118(void)
{
    func_0013F408();
}

void func_00109130(void)
{
    func_0013F500();
}

void func_00109148(void)
{
    func_0013F578();
}

void func_00109160(void)
{
}

void func_00109168(void)
{
}

void func_00109170(void)
{
}

void func_00109178(void)
{
    func_001095A8(D_001FD190, 2);
}

void func_00109198(void)
{
    func_001095A8(D_001FD1B0, 2);
}

void func_001091B8(void)
{
    func_001095A8(D_001FD1D0, 2);
}

int func_001091D8(void)
{
    return 0;
}

void func_001091E0(void)
{
    func_001095A8(D_001FD1F0, 2);
}

void func_00109200(void)
{
    func_00109FD8();
    func_00199790(1);
    func_0019AEB8(1);
    D_00231BB4 = func_00199768(1);
    D_00231B90 = D_00231B98;
    func_00109D58();
    func_00109278();
    func_001092B8();
}

void func_00109258(void)
{
    func_00109DA0();
    func_0010A008();
}

void func_00109278(void)
{
    DmaTag *p;

    func_0010A048();
    p = func_0010A0F8(0x800);
    D_00231B90->start = p;
    D_00231B90->cur = p;
    D_00231B90->count = 0x80;
    func_00109DA8();
}

static inline void dma_tag(DmaTag **pp, int qwc, int id, DmaTag *next)
{
    (*pp)->id = id;
    (*pp)->next = next;
    (*pp)->qwc = qwc;
    (*pp)++;
}

void func_001092B8(void)
{
    PktBuf *b;

    func_00109DE8();
    func_00142608();
    b = D_00231B90;
    b->cur->p[0] = 0x06000000;
    b->cur->p[1] = 0;
    dma_tag(&b->cur, 0, 0x70, 0);
    D_00231BB0 = D_00231B90;
    func_0010A068();
}

void func_00109330(void)
{
    func_00109E30();
    D_00231B90 = D_00231B90 == &D_00231B98[0] ? &D_00231B98[1] : &D_00231B98[0];
    func_0010A010();
}

void func_00109370(void)
{
    if (D_00215816 & 0x20) {
        func_001052C8(D_00231B90->start);
    }
    func_0019A520(0);
    *D_00231BB4 |= 0x40;
    func_0012E050();
    func_00199A98(D_00231BB4, D_00231BB0->start);
}

void func_001093E0(void)
{
    func_0019A550(0);
    *D_00231BB4 |= 0x40;
    func_0012E050();
    func_00199A98(D_00231BB4, D_00231BB0->start);
}

void func_00109430(void)
{
    func_00197AA8(0, 0);
}

int func_00109450(int a)
{
    DmaTag *addr;
    int ret;

    ret = func_0018D938(a, &addr);
    if (ret == 0) {
        func_00109490(addr);
    }
    return ret;
}

#ifdef NON_MATCHING /* the reload of the frame pointer is scheduled earlier and the tag registers differ */
int func_00109490(DmaTag *addr)
{
    PktBuf *b;
    DmaTag *p;

    b = D_00231B90;
    if (b->count == 1) {
        p = func_0010A0F8(0x800);
        b->cur->p[0] = 0;
        b->cur->p[1] = 0;
        dma_tag(&b->cur, 0, 0x20, p);
        b->count = 0x80;
        b->cur = p;
        b = D_00231B90;
    }
    b->cur->p[0] = 0;
    b->cur->p[1] = 0;
    dma_tag(&b->cur, 0, 0x50, addr);
    D_00231B90->count--;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/hig", func_00109490);
#endif

INCLUDE_RODATA("asm/nonmatchings/hig", D_001FD190);

INCLUDE_RODATA("asm/nonmatchings/hig", D_001FD1B0);

INCLUDE_RODATA("asm/nonmatchings/hig", D_001FD1D0);

INCLUDE_RODATA("asm/nonmatchings/hig", D_001FD1F0);
