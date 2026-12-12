/* Texture records (texture.c) and GS memory blocks (gsmem.c), with the sceGs register types they use. */
#ifndef GAME_TEXTURE_H
#define GAME_TEXTURE_H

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

/* One 2 KB slot of the GS texture area at 0xD0000 (gsmem.c, gsbuf.c); a texture spans n slots. */
typedef struct TexSlot {
    struct TexInfo *tex;
    unsigned short n;
    unsigned short lock;                  /* in use this frame */
} TexSlot;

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
    void *slot;                     /* +0x90 TexSlot managed by gsbuf.c */
    int size;                       /* +0x94 */
    int gsize;                      /* +0x98 */
    int pad9C;
} TexInfo;

int func_0010A5A8(TexInfo *info);   /* immediate upload, returns slot allocation status */

#endif
