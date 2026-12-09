/* Movie player: the audio decoder (SPU2 stream through an IOP ring buffer), the video
 * decoder, the stream reader and the display. */
#include "common.h"

#define NULL ((void *)0)

/* Audio stream header (40 bytes: the "SShd" block, then the "SSbd" block header). */
typedef struct AudioHdr {
    char id[4];                     /* "SShd" */
    int size;
    int type;                       /* 0 PCM big endian, 1 PCM little endian, 2 ADPCM */
    int rate;
    int ch;
    int interSize;
    int loopStart;
    int loopEnd;
    char bodyId[4];                 /* "SSbd" */
    int bodySize;
} AudioHdr;

/* Audio decoder state. */
typedef struct AudioDec {
    int state;                      /* +0x00 0 header, 1 preset, 2 playing, 3 paused */
    AudioHdr hdr;                   /* +0x04 */
    int hdrCount;                   /* +0x2C */
    unsigned char *data;            /* +0x30 EE ring buffer */
    int put;                        /* +0x34 */
    int count;                      /* +0x38 bytes waiting */
    int size;                       /* +0x3C */
    int totalBytes;                 /* +0x40 */
    int iopBuff;                    /* +0x44 */
    int iopBuffSize;                /* +0x48 */
    int iopLastPos;                 /* +0x4C */
    int iopPausePos;                /* +0x50 */
    int totalBytesSent;             /* +0x54 */
    int iopZero;                    /* +0x58 */
    int iopZeroSize;                /* +0x5C */
} AudioDec;

typedef struct SifDma {
    void *data;
    int addr;
    int size;
    int mode;
} SifDma;

extern void func_001433A8(const char *fmt, ...);                /* debug print */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_001935F0();                                     /* sceSdRemote */
extern void func_0019A520(int n);                               /* FlushCache */
extern int func_0019A660(SifDma *d, int n);                     /* sceSifSetDma */
extern int func_0019A640(int id);                               /* sceSifDmaStat */
extern void *func_0014A790(int align, int size);                /* memalign */
extern int func_001A0D40(int size);                             /* sceSifAllocIopHeap */

void func_00183C20(int *pd0, int *d0, int *pd1, int *d1, AudioDec *ad, int pos);
int func_00183CE8(int pd0, int d0, int pd1, int d1, unsigned char *ps0, int s0, unsigned char *ps1, int s1);
int func_00183E50(int iop, void *ee, int size);
void func_00183EC0(int vol);
void func_00183F28(int vol);
void func_00183758(AudioDec *ad);
void func_001837D8(AudioDec *ad);
void func_00183FE0(void *tags, unsigned char *image, int step, int x, int y, int w, int h);
void func_00184248(unsigned long *p, unsigned int spr, unsigned int addr, unsigned int irq,
                   unsigned int id, unsigned int pce, unsigned int qwc);
void func_00184298(void *p, long regs, int nreg, int flg, int prim, int pre, int eop, int nloop);
void func_001842E8(void *p, int addr, long data);
void func_00184318(void *p, int dbp, int dbw, int dpsm);
void func_00184348(void *p, int dir, int dsax, int dsay);
void func_00184378(void *p, unsigned int rrw, int rrh);
void func_001843A0(void *p, unsigned int xdir);

int func_00183698(AudioDec *ad, unsigned char *buf, int size, int iopbuf, int iopsize,
                  void *work, int a, int n)
{
    ad->data = buf;
    ad->size = size;
    ad->iopBuffSize = iopsize;
    ad->iopBuff = iopbuf;
    ad->iopZero = a;
    ad->iopZeroSize = n;
    ad->state = 0;
    ad->hdrCount = 0;
    ad->put = 0;
    ad->count = 0;
    ad->totalBytes = 0;
    ad->totalBytesSent = 0;
    ad->iopLastPos = 0;
    ad->iopPausePos = 0;
    func_001BD148(work, 0, n);
    func_00183E50(ad->iopZero, work, n);
    func_00183EC0(0x3FFF);
    return 1;
}

int func_00183738(void)
{
    func_00183EC0(0);
    return 1;
}

void func_00183758(AudioDec *ad)
{
    ad->state = 3;
    func_00183F28(0);
    ad->iopPausePos = (func_001935F0(1, 0x80E0, 0, 2, 0, 0) & 0xFFFFFF) - ad->iopBuff;
    func_001935F0(1, 0x80D0, 0, 0, ad->iopZero, 0x4000, ad->iopZeroSize);
}

void func_001837D8(AudioDec *ad)
{
    func_00183F28(0x7FFF);
    func_001935F0(1, 0x80E0, 0, 0x13, ad->iopBuff, ad->iopBuffSize / 1024 * 1024, ad->iopBuff + ad->iopPausePos);
    ad->state = 2;
}

void func_00183840(AudioDec *ad)
{
    func_001837D8(ad);
}

void func_00183858(AudioDec *ad)
{
    func_00183758(ad);
    ad->state = 0;
    ad->hdrCount = 0;
    ad->put = 0;
    ad->count = 0;
    ad->totalBytes = 0;
    ad->totalBytesSent = 0;
    ad->iopLastPos = 0;
    ad->iopPausePos = 0;
}

/* The free space to fill: up to two pieces (p1, n1) and (p2, n2). */
void func_001838A0(AudioDec *ad, unsigned char **p1, int *n1, unsigned char **p2, int *n2)
{
    int a, b, hp, rd;

    if (ad->state == 0) {
        hp = ad->hdrCount;
        *n1 = 40 - hp;
        *p1 = (unsigned char *)&ad->hdr + hp;
        *n2 = ad->size;
        *p2 = ad->data;
        return;
    }
    rd = ad->put;
    a = ad->size - rd;
    b = ad->size - ad->count;
    if (a >= b) {
        *n1 = b;
        *p1 = ad->data + rd;
        *n2 = 0;
        *p2 = NULL;
        return;
    }
    *n1 = a;
    *p1 = ad->data + rd;
    *p2 = ad->data;
    *n2 = b - (ad->size - ad->put);
}

/* Commits size bytes written after func_001838A0; prints the header once it is complete. */
void func_00183948(AudioDec *ad, int size)
{
    int n;

    if (ad->state == 0) {
        n = 40 - ad->hdrCount;
        if (size < n)
            n = size;
        ad->hdrCount += n;
        size -= n;
        if (ad->hdrCount >= 40) {
            ad->state = 1;
            func_001433A8("-------- audio information --------------------\n");
            func_001433A8("[%c%c%c%c]\n"
                          "header size:                            %d\n"
                          "type(0:PCM big, 1:PCM little, 2:ADPCM): %d\n"
                          "sampling rate:                          %dHz\n"
                          "channels:                               %d\n"
                          "interleave size:                        %d\n"
                          "interleave start block address:         %d\n"
                          "interleave end block address:           %d\n",
                          ad->hdr.id[0], ad->hdr.id[1], ad->hdr.id[2], ad->hdr.id[3],
                          ad->hdr.size, ad->hdr.type, ad->hdr.rate, ad->hdr.ch,
                          ad->hdr.interSize, ad->hdr.loopStart, ad->hdr.loopEnd);
            func_001433A8("[%c%c%c%c]\n"
                          "data size:                              %d\n",
                          ad->hdr.bodyId[0], ad->hdr.bodyId[1], ad->hdr.bodyId[2], ad->hdr.bodyId[3],
                          ad->hdr.bodySize);
        }
    }
    ad->put = (ad->put + size) % ad->size;
    ad->count += size;
    ad->totalBytes += size;
}

/* The IOP buffer has been filled once. */
int func_00183A58(AudioDec *ad)
{
    return ad->totalBytesSent >= ad->iopBuffSize;
}

/* Sends what fits of the EE buffer to the IOP buffer; returns the bytes sent. */
int func_00183A70(AudioDec *ad)
{
    int pd0, d0, pd1, d1;
    int pos, s, cnt, len0, len1;
    unsigned char *ps0, *ps1;
    int ret = 0;

    switch (ad->state) {
    case 0:
        return 0;
    case 1:
        pos = ad->totalBytesSent % ad->iopBuffSize;
        pd0 = ad->iopBuff + pos;
        d0 = ad->iopBuffSize - ad->totalBytesSent;
        pd1 = 0;
        d1 = 0;
        break;
    case 2:
        pos = (func_001935F0(1, 0x8100, 0) & 0xFFFFFF) - ad->iopBuff;
        func_00183C20(&pd0, &d0, &pd1, &d1, ad, pos);
        break;
    case 3:
        return 0;
    }
    s = (ad->put - ad->count + ad->size) % ad->size;
    cnt = ad->count / 1024 * 1024;
    ps0 = ad->data + s;
    ps1 = ad->data;
    len0 = ad->size - s < cnt ? ad->size - s : cnt;
    len1 = cnt - len0;
    if (d0 + d1 >= 1024 && len0 + len1 >= 1024)
        ret = func_00183CE8(pd0, d0, pd1, d1, ps0, len0, ps1, len1);
    ad->count -= ret;
    ad->totalBytesSent += ret;
    ad->iopLastPos = (ad->iopLastPos + ret) % ad->iopBuffSize;
    return ret;
}

/* The free area of the IOP ring buffer, in whole kilobytes, given its play position. */
void func_00183C20(int *pd0, int *d0, int *pd1, int *d1, AudioDec *ad, int pos)
{
    int len = (pos + ad->iopBuffSize - ad->iopLastPos - 1024) % ad->iopBuffSize;

    if (pos - ad->iopLastPos >= 0 && pos - ad->iopLastPos < 1024) {
        *pd0 = ad->iopBuff;
        *d0 = 0;
        *pd1 = ad->iopBuff;
        *d1 = 0;
        return;
    }
    len = len / 1024 * 1024;
    if (ad->iopBuffSize - ad->iopLastPos >= len) {
        *pd0 = ad->iopBuff + ad->iopLastPos;
        *d0 = len;
        *pd1 = 0;
        *d1 = 0;
        return;
    }
    *pd0 = ad->iopBuff + ad->iopLastPos;
    *d0 = ad->iopBuffSize - ad->iopLastPos;
    *pd1 = ad->iopBuff;
    *d1 = len - (ad->iopBuffSize - ad->iopLastPos);
}

/* Copies two EE pieces into two IOP pieces; returns the bytes copied. */
int func_00183CE8(int pd0, int d0, int pd1, int d1, unsigned char *ps0, int s0, unsigned char *ps1, int s1)
{
    int diff;

    if (d0 + d1 < s0 + s1) {
        diff = s0 + s1 - (d0 + d1);
        if (diff >= s1) {
            s0 -= diff - s1;
            s1 = 0;
        } else {
            s1 -= diff;
        }
    }
    if (d0 <= s0) {
        func_00183E50(pd0, ps0, d0);
        func_00183E50(pd1, ps0 + d0, s0 - d0);
        func_00183E50(pd1 + s0 - d0, ps1, s1);
    } else if (s1 >= d0 - s0) {
        func_00183E50(pd0, ps0, s0);
        func_00183E50(pd0 + s0, ps1, d0 - s0);
        func_00183E50(pd1, ps1 + d0 - s0, s1 - (d0 - s0));
    } else {
        func_00183E50(pd0, ps0, s0);
        func_00183E50(pd0 + s0, ps1, s1);
    }
    return s0 + s1;
}

/* EE to IOP DMA, waiting for it to finish. */
int func_00183E50(int iop, void *ee, int size)
{
    SifDma d;
    int id;

    if (size <= 0)
        return 0;
    d.data = ee;
    d.addr = iop;
    d.size = size;
    d.mode = 0;
    func_0019A520(0);
    id = func_0019A660(&d, 1);
    while (func_0019A640(id) >= 0)
        ;
    return size;
}

/* Master volume of both cores. */
void func_00183EC0(int vol)
{
    int i;

    for (i = 0; i < 2; i++) {
        func_001935F0(1, 0x8010, i | 0x980, vol);
        func_001935F0(1, 0x8010, i | 0xA80, vol);
    }
}

/* Input volume of core 0. */
void func_00183F28(int vol)
{
    func_001935F0(1, 0x8010, 0xF80, vol);
    func_001935F0(1, 0x8010, 0x1080, vol);
}

void func_00183F70(void *tags, unsigned char *image, int x, int y, int w, int h)
{
    func_00183FE0(tags, image, 0x400, x, y, w, h);
}

void func_00183FA8(void *tags, unsigned char *image, int x, int y, int w, int h)
{
    func_00183FE0(tags, image, 0, x, y, w, h);
}

/* DMA chain that uploads a w x h picture to the GS at (x, y), one 16x16 macroblock per
 * transfer; step is the picture's bytes per macroblock (0 repeats one block). */
void func_00183FE0(void *tags, unsigned char *image, int step, int x, int y, int w, int h)
{
    unsigned long *p = (unsigned long *)(((unsigned int)tags & 0x0FFFFFFF) | 0x20000000);
    int mbx = w >> 4;
    int mby = h >> 4;
    int i, j, eop;

    func_00184248(p, 0, 0, 0, 1, 0, 3);
    p += 2;
    func_00184298(p, 0xE, 1, 0, 0, 0, 0, 2);
    p += 2;
    func_00184318(p, 0, 10, 0);
    p += 2;
    func_00184378(p, 16, 16);
    p += 2;
    for (j = 0; j < mbx; j++) {
        for (i = 0; i < mby; i++) {
            eop = i == mby - 1 && j == mbx - 1;
            func_00184248(p, 0, 0, 0, 1, 0, 4);
            p += 2;
            func_00184298(p, 0xE, 1, 0, 0, 0, 0, 2);
            p += 2;
            func_00184348(p, 0, x + j * 16, y + i * 16);
            p += 2;
            func_001843A0(p, 0);
            p += 2;
            func_00184298(p, 0, 0, 2, 0, 0, eop, 0x40);
            p += 2;
            func_00184248(p, 0, (unsigned int)image & 0x0FFFFFFF, 0, 3, 0, 0x40);
            p += 2;
            image += step;
        }
    }
    do {
        func_00184248(p, 0, 0, 0, 7, 0, 0);     /* end tag; not a tail call */
    } while (0);
}

/* DMA tag. */
void func_00184248(unsigned long *p, unsigned int spr, unsigned int addr, unsigned int irq,
                   unsigned int id, unsigned int pce, unsigned int qwc)
{
    *p = (unsigned long)spr << 63 | (unsigned long)(addr & ~0xF) << 32 | (unsigned long)irq << 31 |
         (unsigned long)id << 28 | (unsigned long)pce << 26 | (unsigned long)qwc;
}

/* GIF tag. */
void func_00184298(void *p, long regs, int nreg, int flg, int prim, int pre, int eop, int nloop)
{
    int *w = p;

    w[0] = eop << 15 | nloop;
    w[1] = pre << 14 | prim << 15 | flg << 26 | nreg << 28;
    w[2] = regs & 0xFFFFFFFF;
    w[3] = regs >> 32;
}

/* A+D register write. */
void func_001842E8(void *p, int addr, long data)
{
    int *w = p;

    w[2] = addr;
    w[1] = data >> 32;
    w[0] = data & 0xFFFFFFFF;
    w[3] = 0;
}

/* BITBLTBUF. */
void func_00184318(void *p, int dbp, int dbw, int dpsm)
{
    func_001842E8(p, 0x50, (long)dpsm << 56 | (long)dbw << 48 | (long)dbp << 32);
}

/* TRXPOS. */
void func_00184348(void *p, int dir, int dsax, int dsay)
{
    func_001842E8(p, 0x51, (long)dir << 59 | (long)dsay << 48 | (long)dsax << 32);
}

/* TRXREG. */
void func_00184378(void *p, unsigned int rrw, int rrh)
{
    func_001842E8(p, 0x52, (long)rrh << 32 | (unsigned long)rrw);
}

/* TRXDIR. */
void func_001843A0(void *p, unsigned int xdir)
{
    func_001842E8(p, 0x53, (unsigned long)xdir);
}

/* Starts a GIF (channel 2) DMA chain. */
void func_001843C0(void *tag)
{
    *(volatile int *)0x1000A030 = (int)tag & 0x0FFFFFFF;
    *(volatile int *)0x1000A020 = 0;
    *(volatile int *)0x1000A000 = 0x105;
}

/* EE memory or a hang. */
void *func_00184400(int size, const char *name)
{
    void *p = func_0014A790(0x40, size);

    if (p == NULL) {
        func_001433A8("Cannot allocate %d bytes of EE memory for %s\n", size, name);
        for (;;)
            ;
    }
    func_001433A8("Allocated %7d bytes of  EE memory for %s\n", size, name);
    return p;
}

/* IOP memory or a hang. */
int func_00184498(int size, const char *name)
{
    int p = func_001A0D40(size);

    if (p == 0) {
        func_001433A8("Cannot allocate %d bytes of IOP memory for %s\n", size, name);
        for (;;)
            ;
    }
    func_001433A8("Allocated %7d bytes of IOP memory for %s\n", size, name);
    return p;
}

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00184528);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00184628);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00184688);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00184710);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00184C00);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00184D48);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00184E18);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00184F80);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00185000);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00185038);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_001850F8);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00185188);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00185498);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_001854F0);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_001855A0);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00185728);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_001857A0);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_001858B0);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_001858E8);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00185930);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00185A60);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00185B20);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00185B58);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00185BB0);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00185BF8);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00185C50);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00185CA0);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00185D30);

INCLUDE_ASM("asm/nonmatchings/unk_211668", func_00185DC8);

INCLUDE_RODATA("asm/nonmatchings/unk_211668", D_00211A50);

INCLUDE_RODATA("asm/nonmatchings/unk_211668", D_00211A58);

INCLUDE_RODATA("asm/nonmatchings/unk_211668", D_00211A60);

INCLUDE_RODATA("asm/nonmatchings/unk_211668", D_00211A68);

INCLUDE_RODATA("asm/nonmatchings/unk_211668", D_00211A70);

INCLUDE_RODATA("asm/nonmatchings/unk_211668", D_00211A78);

INCLUDE_RODATA("asm/nonmatchings/unk_211668", D_00211A88);

INCLUDE_RODATA("asm/nonmatchings/unk_211668", D_00211AB0);

INCLUDE_RODATA("asm/nonmatchings/unk_211668", D_00211AD0);

INCLUDE_RODATA("asm/nonmatchings/unk_211668", D_00211AF0);
