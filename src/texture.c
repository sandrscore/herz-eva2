/* Texture manager: texture records built from "PP" picture files, their GS register packet,
 * GS memory (gsmem.c) and the upload packets. */
#include "common.h"
#include "game_assert.h"

typedef unsigned long u_long;       /* EE: 64-bit */

#define SCE_GS_PSMCT32  0
#define SCE_GS_PSMCT24  1
#define SCE_GS_PSMCT16  2
#define SCE_GS_PSMT8    19
#define SCE_GS_PSMT4    20

#define SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((u_long)(tbp) | ((u_long)(tbw) << 14) | ((u_long)(psm) << 20) | ((u_long)(tw) << 26) | \
     ((u_long)(th) << 30) | ((u_long)(tcc) << 34) | ((u_long)(tfx) << 35) | ((u_long)(cbp) << 37) | \
     ((u_long)(cpsm) << 51) | ((u_long)(csm) << 55) | ((u_long)(csa) << 56) | ((u_long)(cld) << 61))
#define SCE_GS_SET_TEX1(lcm, mxl, mmag, mmin, mtba, l, k) \
    ((u_long)(lcm) | ((u_long)(mxl) << 2) | ((u_long)(mmag) << 5) | ((u_long)(mmin) << 6) | \
     ((u_long)(mtba) << 9) | ((u_long)(l) << 19) | ((u_long)(k) << 32))
#define SCE_GS_SET_MIPTBP1(tbp1, tbw1, tbp2, tbw2, tbp3, tbw3) \
    ((u_long)(tbp1) | ((u_long)(tbw1) << 14) | ((u_long)(tbp2) << 20) | ((u_long)(tbw2) << 34) | \
     ((u_long)(tbp3) << 40) | ((u_long)(tbw3) << 54))
#define SCE_GS_SET_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm) \
    ((u_long)(sbp) | ((u_long)(sbw) << 16) | ((u_long)(spsm) << 24) | ((u_long)(dbp) << 32) | \
     ((u_long)(dbw) << 48) | ((u_long)(dpsm) << 56))
#define SCE_GS_SET_TRXPOS(ssax, ssay, dsax, dsay, dir) \
    ((u_long)(ssax) | ((u_long)(ssay) << 16) | ((u_long)(dsax) << 32) | ((u_long)(dsay) << 48) | \
     ((u_long)(dir) << 59))
#define SCE_GS_SET_TRXREG(rrw, rrh) ((u_long)(rrw) | ((u_long)(rrh) << 32))
#define SCE_GS_SET_TRXDIR(xdr) ((u_long)(xdr))
#define SCE_GS_BITBLTBUF 0x50
#define SCE_GS_TRXPOS    0x51
#define SCE_GS_TRXREG    0x52
#define SCE_GS_TRXDIR    0x53

typedef struct GifTag {             /* sceGifTag */
    u_long NLOOP : 15;
    u_long EOP : 1;
    u_long pad16 : 16;
    u_long id : 14;
    u_long PRE : 1;
    u_long PRIM : 11;
    u_long FLG : 2;
    u_long NREG : 4;
    u_long REGS;
} GifTag;

typedef struct GsTex0 {             /* sceGsTex0 */
    u_long TBP0 : 14;
    u_long TBW : 6;
    u_long PSM : 6;
    u_long TW : 4;
    u_long TH : 4;
    u_long TCC : 1;
    u_long TFX : 2;
    u_long CBP : 14;
    u_long CPSM : 4;
    u_long CSM : 1;
    u_long CSA : 5;
    u_long CLD : 3;
} GsTex0;

typedef struct GsTex1 {             /* sceGsTex1 */
    u_long LCM : 1;
    u_long pad01 : 1;
    u_long MXL : 3;
    u_long MMAG : 1;
    u_long MMIN : 3;
    u_long MTBA : 1;
    u_long pad10 : 9;
    u_long L : 2;
    u_long pad21 : 11;
    u_long K : 12;
    u_long pad44 : 20;
} GsTex1;

typedef struct GsMem {              /* a block of GS memory (gsmem.c) */
    unsigned int addr;
    int size;
    struct GsMem *next;
    struct GsMem *prev;
    short stat;
    short pad12;
} GsMem;

#define TEXSTAT_TRANS   0x01        /* keep in GS memory */
#define TEXSTAT_CLUT    0x02
#define TEXSTAT_LOCK    0x04
#define TEXSTAT_FREE    0x08
#define TEXSTAT_MFREE   0x10        /* free the main-memory copies */
#define TEXSTAT_USE     0x40

typedef struct TexInfo {            /* 0xA0 */
    GifTag tag;                     /* A+D: TEX0, TEX1, MIPTBP1, MIPTBP2 */
    union { GsTex0 b; u_long v; } tex0;
    u_long tex0_addr;
    union { GsTex1 b; u_long v; } tex1;
    u_long tex1_addr;
    u_long miptbp1;
    u_long miptbp1_addr;
    u_long miptbp2;
    u_long miptbp2_addr;
    struct TexInfo *next;           /* +0x50 */
    short w, h;                     /* +0x54 */
    short tw, th;                   /* +0x58 power-of-two size */
    short stat;                     /* +0x5C */
    char psm;
    char cpsm;
    short cw, ch;                   /* +0x60 CLUT size */
    GsMem *gPix;                    /* +0x64 */
    GsMem *gClut;
    void *mPix;                     /* +0x6C main-memory copies */
    void *mClut;
    char tpsm;                      /* +0x74 the upload's format and size */
    char pad75;
    short tw2, th2;
    short mip;                      /* +0x7A mipmap levels */
    short pktsize;                  /* +0x7C */
    short mipofs[6];                /* +0x7E */
    char mipbw[6];                  /* +0x8A */
    int pad90;
    int size;                       /* +0x94 */
    int gsize;                      /* +0x98 */
    int pad9C;
} TexInfo;

typedef struct PicHdr {             /* "PP", "Pp" or "pP" picture file */
    char id[2];
    char psm;
    char cpsm;
    short w, h;
    char mip;                       /* +8 ("pP" only) */
} PicHdr;

typedef struct PdHdr {              /* "PPD" pixel data */
    char id[3];
    char psm;
    short wid, hei;
} PdHdr;
#define PDHDR_ID "PPD"

#define mFREE_SIZE 0x100
#define mFree D_00281E00
#define mFree_idx D_00282200
#define texlist D_00281BF8
#define texcount D_00282204

extern int D_001D3C18;
extern int D_001D3C1C;
extern int D_001D3C20;
extern int D_001D3C24;
extern int D_001D3C28;
extern int D_001D3C2C;
extern GsMem D_001D3C30[];
extern unsigned short D_00215816;                               /* debug pad buttons */
extern TexInfo *D_00281BF8;
extern TexInfo *D_00281C00[];
extern void *D_00281E00[mFREE_SIZE];
extern int D_00282200;
extern int D_00282204;
extern GsMem *D_00281BFC;
extern GsMem *D_00282208;
extern int D_0028220C;
extern const GifTag D_001FD760;
extern const GifTag D_001FD770;
extern const GifTag D_001FD780;
extern const GifTag D_001FD850;
extern const GifTag D_001FD860;
extern const GifTag D_001FD870;
extern const GifTag D_001FD880;

extern void func_001051D0(const char *file, int line, const char *expr);
extern void *func_0014A790(int align, int size);
extern void func_0014A530(void *p);
extern int func_001BEBB0(const void *a, const void *b, int n);  /* strncmp */
extern void func_001BCF94(void *dst, const void *src, int n);  /* memcpy */
extern void func_001BD148(void *p, int c, int n);              /* memset */
extern int func_0018EB40(int w, int h, int psm);
extern int func_0018EA88(int w, int h, int psm);
extern GsMem *func_0010C3C8(int align, int size);
extern void func_0010C688(GsMem *m);
extern void func_0010C720(void);
extern void func_0010C780(void);
extern void func_0010C870(void);
extern int func_0010C8C8(TexInfo *info, unsigned int *addr);
extern void *func_0010A070(int size);
extern int func_001095A8(void *addr, int qwc);
extern int func_00109698(void *addr, int qwc);
extern int func_001099D8(void);
extern void func_00109EE8(void *addr, int qwc);
extern void func_00109178(void);
extern void func_00142B40(int v);
extern int func_001B9A70(float f);
extern void hhDbgPrintBegin(const char *name);
extern void func_001137C8(int x, int y, const char *fmt, ...);
extern void func_00113620(void);
extern int func_001433A8(const char *fmt, ...);

TexInfo *func_0010A930(char *pp, int trans, int mip);
int func_0010AE20(TexInfo *info);
int func_0010AEC8(TexInfo *info);
int func_0010B040(TexInfo *info);
int func_0010B150(int w, int h, int psm);
void func_0010B1F8(TexInfo *info);
int func_0010B420(int n);
int func_0010B458(int n);
TexInfo *func_0010B4A0(void);
void func_0010B508(TexInfo *info);
void func_0010B5B8(TexInfo *info);
void func_0010B6A0(unsigned int addr, int w, int h, int psm, void *data);
void func_0010B910(TexInfo *info);
void func_0010B990(void);
void func_0010BC68(unsigned int addr, int w, int h, int psm, void *data);
void func_0010BE70(unsigned int addr, int w, int h, int psm, void *data);
int func_0010C010(TexInfo *info, int now);
void func_0010C208(TexInfo *info);
void func_0010C360(GsMem *m);

#define NLOOP_MAX 0x7FFF
#define NULL 0
#define strncmp func_001BEBB0
/* Indexed textures need an even buffer width. */
#define TBW_ALIGN(psm, tbw) if ((psm) <= SCE_GS_PSMT4) if ((psm) >= SCE_GS_PSMT8) (tbw) = ((tbw) + 1) & ~1
#define IS_PSM_INDEXED(psm) ((psm) <= SCE_GS_PSMT4 && (psm) >= SCE_GS_PSMT8)

void func_0010A288(void)
{
    TexInfo *info;
    TexInfo *next;

    func_0010C870();
    while (mFree_idx > 0) {
        func_0014A530(mFree[--mFree_idx]);
    }
    for (info = texlist; info != 0; info = next) {
        next = info->next;
        if (info->stat & TEXSTAT_MFREE) {
            D_001D3C20++;
            info->stat &= ~TEXSTAT_MFREE;
            if (info->mPix != 0) {
#line 200
                ASSERT(mFree_idx<mFREE_SIZE);
                mFree[mFree_idx++] = info->mPix;
                info->mPix = 0;
            }
            if (info->mClut != 0) {
#line 203
                ASSERT(mFree_idx<mFREE_SIZE);
                mFree[mFree_idx++] = info->mClut;
                info->mClut = 0;
            }
        }
        if (info->stat & TEXSTAT_LOCK) {
            info->stat &= ~TEXSTAT_LOCK;
        } else if (info->stat & TEXSTAT_FREE) {
            func_0010B5B8(info);
            D_001D3C24++;
        }
    }
    if (D_00215816 & 0x80) {
        func_0010C720();
    }
    hhDbgPrintBegin("TextureMan");
    func_001137C8(1, 2, "Texture TransCount2%6d", D_001D3C28);
    func_001137C8(1, 3, "Texture Size       %6x", D_001D3C2C);
    func_001137C8(1, 4, "Texture Count      %6d", texcount);
    func_00113620();
    D_001D3C28 = 0;
    D_001D3C1C = 0;
    D_001D3C2C = 0;
}

void func_0010A500(TexInfo *info)
{
    func_0010C010(info, 0);
}

void func_0010A518(void)
{
    D_001D3C18 = 0;
}

void func_0010A528(void)
{
    int i;
    TexInfo *info;

    func_0010B990();
    for (i = 0; i < D_001D3C18; i++) {
        info = D_00281C00[i];
        info->stat &= ~TEXSTAT_USE;
        if (info->gPix != 0) {
            info->gPix->stat = info->stat;
        }
        if (info->gClut != 0) {
            info->gClut->stat = info->stat;
        }
    }
}

void func_0010A5A8(TexInfo *info)
{
    func_0010C010(info, 1);
}

void func_0010A5C0(TexInfo *info)
{
    info->stat |= TEXSTAT_USE;
    if (info->gPix != 0) {
        info->gPix->stat = info->stat;
    }
    if (info->stat & TEXSTAT_CLUT) {
        if (info->gClut != 0) {
            info->gClut->stat = info->stat;
        }
    }
}

void func_0010A600(TexInfo *info)
{
    info->stat |= TEXSTAT_FREE;
    texcount--;
}

TexInfo *func_0010A628(char *pp, int trans)
{
    TexInfo *info;
    PicHdr *hdr;
    int size;
    int csize;

    if (0) {
        func_001433A8("TextureFromPp(%08x,%d)%c%c\n", pp, trans, pp[0], pp[1]);
    }
    if (func_001BEBB0(pp, "pP", 2) == 0) {
        return func_0010A930(pp, trans, 1);
    }
    if (func_001BEBB0(pp, "Pp", 2) == 0) {
        return func_0010A930(pp, trans, 0);
    }
#line 423
    ASSERT(strncmp(pp,"PP",2)==0);
    hdr = (PicHdr *)pp;
    pp += 8;
    info = func_0010B4A0();
    info->w = hdr->w;
    info->h = hdr->h;
    info->tw = func_0010B420(info->w);
    info->th = func_0010B420(info->h);
    info->psm = hdr->psm;
    info->tw2 = hdr->w;
    info->th2 = hdr->h;
    info->tpsm = hdr->psm;
    info->mip = 0;
#line 441
    ASSERT((info->psm)==SCE_GS_PSMCT32 || (info->psm)==SCE_GS_PSMCT24 || (info->psm)==SCE_GS_PSMCT16 || (info->psm)==SCE_GS_PSMT8 || (info->psm)==SCE_GS_PSMT4);
    size = func_0010B150(info->w, info->h, info->psm);
    info->size = size;
    info->mPix = func_0014A790(0x10, (size + 0xF) & ~0xF);
#line 447
    ASSERT(info->mPix!=NULL);
    func_001BCF94(info->mPix, pp, size);
    pp += size;
    info->gsize = func_0018EB40(info->w, info->h, info->psm);
    switch (info->psm) {
    case SCE_GS_PSMT8:
        info->cw = 16;
        info->ch = 16;
        goto clut;
    case SCE_GS_PSMT4:
        info->cw = 8;
        info->ch = 2;
    clut:
        info->stat |= TEXSTAT_CLUT;
        info->cpsm = hdr->cpsm;
#line 463
        ASSERT((info->cpsm)==SCE_GS_PSMCT32 || (info->cpsm)==SCE_GS_PSMCT16);
        csize = func_0010B150(info->cw, info->ch, info->cpsm);
        info->mClut = func_0014A790(0x10, (csize + 0xF) & ~0xF);
#line 465
        ASSERT(info->mClut!=NULL);
        func_001BCF94(info->mClut, pp, csize);
        break;
    }
    func_0010B1F8(info);
    if (trans) {
        info->stat |= TEXSTAT_MFREE | TEXSTAT_TRANS;
        func_0010AE20(info);
    }
    return info;
}

TexInfo *func_0010A930(char *pp, int trans, int mip)
{
    TexInfo *info;
    PicHdr *hdr;
    PdHdr *dh;
    int size;
    int csize;

    hdr = (PicHdr *)pp;
    if (mip == 0) {
        pp += 8;
    } else {
        mip = hdr->mip;
        pp += 0x10;
    }
    info = func_0010B4A0();
    info->w = hdr->w;
    info->h = hdr->h;
    info->tw = func_0010B420(info->w);
    info->th = func_0010B420(info->h);
    info->psm = hdr->psm;
    info->mip = mip;
#line 524
    ASSERT((info->psm)==SCE_GS_PSMCT32 || (info->psm)==SCE_GS_PSMCT24 || (info->psm)==SCE_GS_PSMCT16 || (info->psm)==SCE_GS_PSMT8 || (info->psm)==SCE_GS_PSMT4);
    dh = (PdHdr *)pp;
    pp += 8;
#line 527
    ASSERT(strncmp(dh->id,PDHDR_ID,sizeof(dh->id))==0);
    info->tpsm = dh->psm;
    info->tw2 = dh->wid;
    info->th2 = dh->hei;
    size = func_0010B150(info->tw2, info->th2, info->tpsm);
    info->size = size;
    info->mPix = func_0014A790(0x10, (size + 0xF) & ~0xF);
#line 540
    ASSERT(info->mPix!=NULL);
    func_001BCF94(info->mPix, pp, size);
    pp += size;
    info->gsize = func_0018EB40(info->tw2, info->th2, info->tpsm);
    switch (info->psm) {
    case SCE_GS_PSMT8:
        info->cw = 16;
        info->ch = 16;
        goto clut;
    case SCE_GS_PSMT4:
        info->cw = 8;
        info->ch = 2;
    clut:
        info->stat |= TEXSTAT_CLUT;
        info->cpsm = hdr->cpsm;
#line 556
        ASSERT((info->cpsm)==SCE_GS_PSMCT32 || (info->cpsm)==SCE_GS_PSMCT16);
        dh = (PdHdr *)pp;
        pp += 8;
#line 559
        ASSERT(strncmp(dh->id,PDHDR_ID,sizeof(dh->id))==0);
        ASSERT(dh->psm==info->cpsm);
        ASSERT(dh->wid==info->cw);
        ASSERT(dh->hei==info->ch);
        csize = func_0010B150(info->cw, info->ch, info->cpsm);
        info->mClut = func_0014A790(0x10, (csize + 0xF) & ~0xF);
#line 564
        ASSERT(info->mClut!=NULL);
        func_001BCF94(info->mClut, pp, csize);
        break;
    }
    func_0010B1F8(info);
    if (trans) {
        info->stat |= TEXSTAT_MFREE | TEXSTAT_TRANS;
        func_0010AE20(info);
    }
    return info;
}

TexInfo *func_0010AC90(int w, int h, int psm)
{
    TexInfo *info;
    int size;

    info = func_0010B4A0();
    info->w = w;
    info->h = h;
    info->tw = func_0010B420(info->w);
    info->th = func_0010B420(info->h);
    info->psm = psm;
    info->tw2 = w;
    info->th2 = h;
    info->mip = 0;
    info->tpsm = psm;
    size = func_0010B150(info->w, info->h, info->psm);
    info->size = size;
    info->mPix = func_0014A790(0x10, (size + 0xF) & ~0xF);
#line 621
    ASSERT(info->mPix!=NULL);
    info->gsize = func_0018EB40(info->tw2, info->th2, info->tpsm);
    if (IS_PSM_INDEXED(info->psm)) {
        switch (info->psm) {
        case SCE_GS_PSMT8:
            info->cw = 16;
            info->ch = 16;
            break;
        case SCE_GS_PSMT4:
            info->cw = 8;
            info->ch = 2;
            break;
        }
        info->cpsm = SCE_GS_PSMCT32;
        info->stat |= TEXSTAT_CLUT;
        info->mClut = func_0014A790(0x10, (func_0010B150(info->cw, info->ch, SCE_GS_PSMCT32) + 0xF) & ~0xF);
#line 643
        ASSERT(info->mClut!=NULL);
    }
    func_0010B1F8(info);
    return info;
}

int func_0010AE20(TexInfo *info)
{
    int size;

    size = 0;
    info->stat |= 0x20;
    if (info->gPix == 0) {
        size = func_0010AEC8(info);
    }
    info->gPix->stat = info->stat;
    if (info->stat & TEXSTAT_CLUT) {
        if (info->gClut == 0) {
            size += func_0010B040(info);
        }
        info->gClut->stat = info->stat & ~0x20;
    }
    info->stat &= ~0x20;
    info->gPix->stat = info->stat;
    return size;
}

int func_0010AEC8(TexInfo *info)
{
    int size;
    GsMem *m;
    int tbp;

#line 706
    ASSERT(info->mPix!=NULL);
    size = func_0018EB40(info->tw2, info->th2, info->tpsm);
    info->gPix = func_0010C3C8(0x40, size);
#line 713
    ASSERT(info->gPix!=NULL);
    m = info->gPix;
    tbp = m->addr >> 6;
    info->tex0.b.TBP0 = tbp;
    if (info->mip > 0) {
        info->miptbp1 = SCE_GS_SET_MIPTBP1(info->mipofs[0] + tbp, info->mipbw[0], info->mipofs[1] + tbp, info->mipbw[1], info->mipofs[2] + tbp, info->mipbw[2]);
        info->miptbp2 = SCE_GS_SET_MIPTBP1(info->mipofs[3] + tbp, info->mipbw[3], info->mipofs[4] + tbp, info->mipbw[4], info->mipofs[5] + tbp, info->mipbw[5]);
    }
    func_0010B6A0(m->addr, info->tw2, info->th2, info->tpsm, info->mPix);
    return size;
}

int func_0010B040(TexInfo *info)
{
    int size;
    unsigned int addr;

#line 756
    ASSERT(info->stat&TEXSTAT_CLUT);
    ASSERT(info->mClut!=NULL);
    size = func_0018EA88(info->cw, info->ch, info->cpsm);
    info->gClut = func_0010C3C8(0x40, size);
#line 764
    ASSERT(info->gClut!=NULL);
    addr = info->gClut->addr;
    info->tex0.b.CBP = addr >> 6;
    func_0010B6A0(addr, info->cw, info->ch, info->cpsm, info->mClut);
    return size;
}

int func_0010B150(int w, int h, int psm)
{
    switch (psm) {
    default:
#line 786
        ASSERT(0);
    case 0x00:
    case 0x30:
        return w * h * 4;
    case 0x01:
    case 0x31:
        return w * h * 3;
    case 0x02:
    case 0x0A:
    case 0x32:
    case 0x3A:
        return w * h * 2;
    case 0x13:
    case 0x1B:
        return w * h;
    case 0x14:
    case 0x24:
    case 0x2C:
        return (w * h) >> 1;
    }
}

void func_0010B1F8(TexInfo *info)
{
    int tbw;

    info->tag = D_001FD760;
    info->tex0_addr = 6;
    info->tex1_addr = 0x14;
    tbw = (info->w + 63) >> 6;
    TBW_ALIGN(info->psm, tbw);
    info->tex0.v = SCE_GS_SET_TEX0(0, tbw, info->psm, func_0010B458(info->tw), func_0010B458(info->th), 1, 0, 0, 0, 0, 0, 0);
    if (info->stat & TEXSTAT_CLUT) {
        info->tex0.v |= SCE_GS_SET_TEX0(0, 0, 0, 0, 0, 0, 0, 0, info->cpsm, 0, 0, 1);
    }
    info->tex1.v = SCE_GS_SET_TEX1(1, info->mip, 1, 2, 0, 0, 0);
    if (info->mip > 0) {
        int w = info->w, h = info->h, i, tbp = 0, bw;

        for (i = 0; i < 6; i++) {
            tbp += func_0018EB40(w, h, info->psm) >> 6;
            info->mipofs[i] = tbp;
            w = (w + 1) >> 1;
            if (w == 0) w = 1;
            bw = (w + 63) >> 6;
            TBW_ALIGN(info->psm, bw);
            info->mipbw[i] = bw;
            h = (h + 1) >> 1;
            if (h == 0) h = 1;
        }
        info->miptbp1_addr = 0x34;
        info->miptbp2_addr = 0x36;
        info->tag.NLOOP = 4;
    }
    info->pktsize = (info->tag.NLOOP + 1) << 4;
}

int func_0010B420(int n)
{
    int s;

    for (s = 16; s <= 0x400; s <<= 1) {
        if (s >= n) {
            return s;
        }
    }
    return 0x400;
}

int func_0010B458(int n)
{
    int i;

    for (i = 10; i > 0; i--) {
        if ((n >> i) & 1) {
            break;
        }
    }
    return i;
}

TexInfo *func_0010B4A0(void)
{
    TexInfo *info;

    info = func_0014A790(0x10, sizeof(TexInfo));
    func_001BD148(info, 0, sizeof(TexInfo));
    info->next = texlist;
    texlist = info;
    texcount++;
    return info;
}

void func_0010B508(TexInfo *info)
{
    TexInfo *p;

    p = texlist;
    if (p != 0) {
        if (p == info) {
            texlist = info->next;
            goto done;
        }
        for (; p->next != 0; p = p->next) {
            if (p->next == info) {
                p->next = info->next;
                goto done;
            }
        }
    }
#line 980
    ASSERT(0);
done:
    func_0014A530(info);
}

void func_0010B5B8(TexInfo *info)
{
    if (info->mPix != 0) {
        func_0014A530(info->mPix);
    }
    if (info->mClut != 0) {
        func_0014A530(info->mClut);
    }
    if (info->gPix != 0) {
        func_0010C688(info->gPix);
    }
    if (info->gClut != 0) {
        func_0010C688(info->gClut);
    }
    func_0010B508(info);
}

void func_0010B630(void)
{
    TexInfo *info;
    TexInfo *next;

    for (info = texlist; info != 0; info = next) {
        next = info->next;
        if (info->gPix != 0 && !(info->gPix->stat & 0x61)) {
            func_0010C688(info->gPix);
            info->gPix = 0;
        }
    }
}

void func_0010B698(void)
{
}

#ifdef NON_MATCHING /* the upload loop: the n*16 shift and the counter increment are scheduled after the second call */
void func_0010B6A0(unsigned int addr, int w, int h, int psm, void *data)
{
    int qsize;
    int blk;
    int n;
    int i;
    u_long *pkt;
    GifTag *q;
    int tbw;

    qsize = (func_0010B150(w, h, psm) + 0xF) >> 4;
    blk = (qsize + 0x7FFE) / 0x7FFF;
    pkt = func_0010A070(blk * 16 + 0x50);
    *(GifTag *)pkt = D_001FD770;
    pkt[3] = SCE_GS_BITBLTBUF;
    pkt[5] = SCE_GS_TRXPOS;
    pkt[7] = SCE_GS_TRXREG;
    pkt[9] = SCE_GS_TRXDIR;
    tbw = (w + 0x3F) >> 6;
    TBW_ALIGN(psm, tbw);
    pkt[2] = SCE_GS_SET_BITBLTBUF(0, 0, 0, addr >> 6, tbw, psm);
    i = 0;
    pkt[6] = SCE_GS_SET_TRXREG(w, h);
    pkt[4] = SCE_GS_SET_TRXPOS(0, 0, 0, 0, 0);
    pkt[8] = SCE_GS_SET_TRXDIR(0);
    func_001099D8();
    func_001095A8(pkt, 5);
    if (qsize != 0) {
        q = (GifTag *)(pkt + 10);
        do {
            n = qsize > 0x7FFF ? 0x7FFF : qsize;
            *q = D_001FD780;
            q->NLOOP = n;
            qsize -= n;
            func_001095A8(q++, 1);
            i++;
            func_001095A8(data, n);
            data = (char *)data + n * 16;
        } while (qsize != 0);
    }
#line 1169
    ASSERT(i==blk);
    func_00109178();
    D_001D3C1C++;
}
#else
INCLUDE_ASM("asm/nonmatchings/texture", func_0010B6A0);
#endif

void func_0010B8B0(TexInfo *info)
{
    if (!(info->stat & TEXSTAT_TRANS)) {
        if (info->gPix != 0) {
            func_0010C688(info->gPix);
            info->gPix = 0;
        }
        if (info->gClut != 0) {
            func_0010C688(info->gClut);
            info->gClut = 0;
        }
    }
}

/* The GIF tag templates are 16-byte aligned; the original pads after the jump table. */
__asm__(".section .rodata\n\t.align 4\n\t.previous");
INCLUDE_RODATA("asm/nonmatchings/texture", D_001FD760);

INCLUDE_RODATA("asm/nonmatchings/texture", D_001FD770);

INCLUDE_RODATA("asm/nonmatchings/texture", D_001FD780);

INCLUDE_RODATA("asm/nonmatchings/texture", D_001FD790);

void func_0010B910(TexInfo *info)
{
    func_001433A8("Texinfo(%p)stat:%x", info, info->stat);
    if (info->gPix != 0) {
        func_001433A8("\n\tgPix(addr:%x,size:%x,stat:%x)", info->gPix->addr, info->gPix->size, info->gPix->stat);
    }
    if (info->gClut != 0) {
        func_001433A8("\n\tgClut(addr:%x,size:%x,stat:%x)", info->gClut->addr, info->gClut->size, info->gClut->stat);
    }
    func_001433A8("\n");
}

void func_0010B990(void)
{
    TexInfo *info;
    GsMem *gPix;
    int amount;

    if (D_00215816 & 0x80) {
        amount = 0;
        func_001433A8("---TextureHipEnd()----\n");
        for (info = texlist; info != 0; info = info->next) {
            if (info->stat & TEXSTAT_USE) {
                func_0010B910(info);
                gPix = info->gPix;
#line 1229
                ASSERT(gPix!=NULL);
                amount += gPix->size;
                if (info->gClut != 0) {
                    amount += info->gClut->size;
                }
            }
        }
        func_0010C780();
        func_001433A8("amount:%5x\n", amount);
    }
}

void func_0010BA90(TexInfo *info, int mmin, float lod)
{
#line 1280
    ASSERT(lod>=0 && lod<=6);
    if (info->mip < lod) {
        lod = info->mip;
    }
    info->tex1.b.LCM = 1;
    info->tex1.b.K = lod * 16.0f;
    info->tex1.b.MMIN = mmin;
}

void func_0010BB80(TexInfo *info, int l, int mmin, float k)
{
    info->tex1.b.LCM = 0;
    info->tex1.b.K = k * 16.0f;
    info->tex1.b.L = l;
    info->tex1.b.MMIN = mmin;
}

void func_0010BC38(TexInfo *info, int tfx)
{
    info->tex0.b.TFX = tfx;
}

#ifdef NON_MATCHING /* the upload loop: the n*16 shift and the counter increment are scheduled after the second call */
void func_0010BC68(unsigned int addr, int w, int h, int psm, void *data)
{
    int qsize;
    int blk;
    int n;
    int i;
    u_long *pkt;
    GifTag *q;
    int tbw;

    qsize = (func_0010B150(w, h, psm) + 0xF) >> 4;
    blk = (qsize + 0x7FFE) / 0x7FFF;
    pkt = func_0010A070(blk * 16 + 0x50);
    *(GifTag *)pkt = D_001FD850;
    pkt[3] = SCE_GS_BITBLTBUF;
    pkt[5] = SCE_GS_TRXPOS;
    pkt[7] = SCE_GS_TRXREG;
    pkt[9] = SCE_GS_TRXDIR;
    tbw = (w + 0x3F) >> 6;
    TBW_ALIGN(psm, tbw);
    pkt[2] = SCE_GS_SET_BITBLTBUF(0, 0, 0, addr >> 6, tbw, psm);
    i = 0;
    pkt[6] = SCE_GS_SET_TRXREG(w, h);
    pkt[4] = SCE_GS_SET_TRXPOS(0, 0, 0, 0, 0);
    pkt[8] = SCE_GS_SET_TRXDIR(0);
    func_00109698(pkt, 5);
    if (qsize != 0) {
        q = (GifTag *)(pkt + 10);
        do {
            n = qsize > 0x7FFF ? 0x7FFF : qsize;
            *q = D_001FD860;
            q->NLOOP = n;
            qsize -= n;
            func_001095A8(q++, 1);
            i++;
            func_001095A8(data, n);
            data = (char *)data + n * 16;
        } while (qsize != 0);
    }
#line 1422
    ASSERT(i==blk);
    func_00109178();
    D_001D3C1C++;
}
#else
INCLUDE_ASM("asm/nonmatchings/texture", func_0010BC68);
#endif

__asm__(".section .rodata\n\t.align 4\n\t.previous");
INCLUDE_RODATA("asm/nonmatchings/texture", D_001FD850);

INCLUDE_RODATA("asm/nonmatchings/texture", D_001FD860);

INCLUDE_RODATA("asm/nonmatchings/texture", D_001FD870);

INCLUDE_RODATA("asm/nonmatchings/texture", D_001FD880);

void func_0010BE70(unsigned int addr, int w, int h, int psm, void *data)
{
    int qsize;
    u_long *pkt;
    int tbw;

    qsize = (func_0010B150(w, h, psm) + 0xF) >> 4;
#line 1472
    ASSERT(qsize<NLOOP_MAX);
    pkt = func_0010A070(0x60);
    *(GifTag *)pkt = D_001FD870;
    pkt[3] = SCE_GS_BITBLTBUF;
    pkt[5] = SCE_GS_TRXPOS;
    pkt[7] = SCE_GS_TRXREG;
    pkt[9] = SCE_GS_TRXDIR;
    tbw = (w + 0x3F) >> 6;
    TBW_ALIGN(psm, tbw);
    pkt[2] = SCE_GS_SET_BITBLTBUF(0, 0, 0, addr >> 6, tbw, psm);
    *(GifTag *)(pkt + 10) = D_001FD880;
    ((GifTag *)(pkt + 10))->NLOOP = qsize;
    pkt[6] = SCE_GS_SET_TRXREG(w, h);
    pkt[4] = SCE_GS_SET_TRXPOS(0, 0, 0, 0, 0);
    pkt[8] = SCE_GS_SET_TRXDIR(0);
    func_00109EE8(pkt, 6);
    func_00109EE8(data, qsize);
    D_001D3C2C += qsize * 16;
    D_001D3C28++;
}

int func_0010C010(TexInfo *info, int now)
{
    unsigned int addr;
    int r;
    int tbp;
    void *pkt;

    info->stat |= TEXSTAT_LOCK;
    func_0010C208(info);
    r = func_0010C8C8(info, &addr);
    if (r != 0) {
        if (r == 1) {
            func_00142B40(now);
            func_0010BE70(addr, info->tw2, info->th2, info->tpsm, info->mPix);
        } else if (r == 2) {
            func_00142B40(now);
            func_0010BE70(D_00281BFC->addr, 0x40, 0x20, 0, info->mPix);
            func_0010BC68(addr, info->tw2, info->th2, info->tpsm, info->mPix);
        } else {
#line 1567
            ASSERT(0);
        }
        tbp = addr >> 6;
        info->tex0.b.TBP0 = tbp;
        if (info->mip > 0) {
                info->miptbp1 = SCE_GS_SET_MIPTBP1(info->mipofs[0] + tbp, info->mipbw[0], info->mipofs[1] + tbp, info->mipbw[1], info->mipofs[2] + tbp, info->mipbw[2]);
                info->miptbp2 = SCE_GS_SET_MIPTBP1(info->mipofs[3] + tbp, info->mipbw[3], info->mipofs[4] + tbp, info->mipbw[4], info->mipofs[5] + tbp, info->mipbw[5]);
        }
    }
    if (now == 0) {
        pkt = func_0010A070(info->pktsize);
        func_001BCF94(pkt, info, info->pktsize);
        func_001095A8(pkt, info->pktsize >> 4);
    }
    return r;
}

void func_0010C208(TexInfo *info)
{
    unsigned int addr;

    if (!(info->stat & TEXSTAT_CLUT)) {
        return;
    }
    if (info->gClut != 0) {
        return;
    }
    info->gClut = func_0010C3C8(0x40, func_0018EA88(info->cw, info->ch, info->cpsm));
#line 1629
    ASSERT(info->gClut!=NULL);
    addr = info->gClut->addr;
    info->tex0.b.CBP = addr >> 6;
    func_0010BC68(addr, info->cw, info->ch, info->cpsm, info->mClut);
}

void func_0010C2E0(void)
{
    int i;
    GsMem *m;

    D_001D3C30[0].next = &D_001D3C30[1];
    D_001D3C30[0].addr = 0xC4000;
    D_001D3C30[0].next->addr = 0xD0000;
    D_00282208 = 0;
    D_001D3C30[1].prev = &D_001D3C30[0];
    m = &D_001D3C30[2];
    for (i = 0x2FF; i >= 0; i--) {
        func_0010C360(m++);
    }
    D_0028220C = 0;
}

void func_0010C360(GsMem *m)
{
    m->next = D_00282208;
    D_00282208 = m;
    D_0028220C--;
}

GsMem *func_0010C390(void)
{
    GsMem *m;

    m = D_00282208;
    if (m != 0) {
        D_00282208 = m->next;
        D_0028220C++;
    }
    return m;
}
