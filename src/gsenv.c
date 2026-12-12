#define EVA2_NO_HEADER_STRINGS /* this TU has no header block */
#include "common.h"

/* GS drawing environment, kept as register values with a mask of the ones changed (bit n:
 * register n below). The general registers and the context-1 registers are two blocks; each
 * has a saved copy, and the send functions write the changed registers as A+D data. */
typedef unsigned long u_long;       /* EE: 64-bit */
typedef struct GsQword { u_long lo, hi; } GsQword;

typedef struct GsEnvGen {           /* 0xA0, registers in D_001D84B0 order */
    u_long mask;
    u_long colclamp;                /* +0x08 */
    u_long dimx;                    /* +0x10 */
    u_long dthe;                    /* +0x18 */
    u_long fog;                     /* +0x20 */
    u_long fogcol;                  /* +0x28 */
    u_long pabe;                    /* +0x30 */
    u_long texa;                    /* +0x38 */
    u_long prmode;                  /* +0x40 */
    u_long prmodecont;              /* +0x48 */
    u_long texclut;                 /* +0x50 */
    u_long scanmsk;
    u_long texflush;
    u_long bitbltbuf;
    u_long trxpos;
    u_long trxreg;
    u_long trxdir;
    u_long signal;
    u_long finish;
    u_long label;
} GsEnvGen;

typedef struct GsEnvCtx {           /* 0x70, context 1, registers in D_001D84C8 order */
    u_long mask;
    u_long frame;                   /* +0x08 */
    u_long zbuf;                    /* +0x10 */
    u_long tex0;                    /* +0x18 */
    u_long tex1;                    /* +0x20 */
    u_long tex2;                    /* +0x28 */
    u_long miptbp1;                 /* +0x30 */
    u_long miptbp2;                 /* +0x38 */
    u_long clamp;                   /* +0x40 */
    u_long test;                    /* +0x48 */
    u_long alpha;                   /* +0x50 */
    u_long xyoffset;                /* +0x58 */
    u_long scissor;                 /* +0x60 */
    u_long fba;                     /* +0x68 */
} GsEnvCtx;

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

/* The GIF tag template is copied as 32-bit words: it does not alias the u_long registers. */
typedef struct GsTagW { unsigned int w[4]; } __attribute__((aligned(16))) GsTagW;

typedef struct GsPacketRef {        /* an A+D packet: its GIF tag and its first data quadword */
    GsQword *tag;
    GsQword *data;
} GsPacketRef;

/* Screenshot state (shared with the save code in unk_203c60). */
typedef struct GsScreenShot {
    int unk0;
    int unk4;
    unsigned char *image;           /* +0x08 512x448 RGBA from GS memory */
    unsigned char *bmp;             /* +0x0C BMP file image */
} GsScreenShot;
typedef struct GsRgba { unsigned char r, g, b, a; } GsRgba;
typedef struct GsBmpHeader {        /* BITMAPFILEHEADER + BITMAPINFOHEADER, unaligned */
    unsigned char type[2];
    unsigned int size __attribute__((packed));
    unsigned short reserved1 __attribute__((packed));
    unsigned short reserved2 __attribute__((packed));
    unsigned int offbits __attribute__((packed));
    unsigned int hsize __attribute__((packed));
    int width __attribute__((packed));
    int height __attribute__((packed));
    unsigned short planes __attribute__((packed));
    unsigned short bitcount __attribute__((packed));
    unsigned int compression __attribute__((packed));
    unsigned int sizeimage __attribute__((packed));
    int xppm __attribute__((packed));
    int yppm __attribute__((packed));
    unsigned int clrused __attribute__((packed));
    unsigned int clrimportant __attribute__((packed));
} __attribute__((packed)) GsBmpHeader;
typedef struct GsStoreImage { u_long v[14]; } __attribute__((aligned(16))) GsStoreImage;  /* sceGsStoreImage */

#include "game_assert.h"

extern GsEnvCtx D_00333800;                                     /* current context registers */
extern GsEnvCtx D_00333870;                                     /* saved */
extern GsEnvGen D_003338E0;                                     /* current general registers */
extern GsEnvGen D_00333980;                                     /* saved */
extern signed char D_001D84B0[19];                              /* general register addresses */
extern signed char D_001D84C8[13];                              /* context register addresses */
extern GsTagW D_001D84E0;                                      /* A+D GIF tag template */
extern GsScreenShot D_002C77D8;
extern void func_00197DC0(GsStoreImage *gp, int sbp, int sbw, int spsm, int x, int y, int w, int h);
extern void FlushCache(int mode);
extern void sceGsExecStoreImage(GsStoreImage *gp, void *dst);
extern void sceGsSyncPath(int a, int b);
extern void func_00105160(const char *fmt, ...);                /* printf */
extern void func_0013F070(void);                                /* gsprim.c: counted packet begin */
extern void func_0013F0C0(void);                                /* send */
extern void func_0013F120(u_long reg, u_long data);             /* gsprim2.c: A+D add */
int func_0013F8D8(GsEnvGen *gen, GsEnvCtx *ctx, GsQword *p);
void func_0013F660(GsEnvGen *gen, GsEnvCtx *ctx);

/* Read an A+D packet back into the environment (the draw buffers' initial settings). */
void func_0013F228(GsPacketRef *pk, GsEnvGen *gen, GsEnvCtx *ctx)
{
    int n = pk->tag->lo & 0x7FFF;
    GsQword *p = pk->data;

    for (; n > 0; n--, p++) {
        switch ((unsigned char)p->hi) {
        case 0x4C: ctx->frame = p->lo; break;
        case 0x4E: ctx->zbuf = p->lo; break;
        case 0x14: ctx->tex1 = p->lo; break;
        case 0x08: ctx->clamp = p->lo; break;
        case 0x47: ctx->test = p->lo; break;
        case 0x42: ctx->alpha = p->lo; break;
        case 0x18: ctx->xyoffset = p->lo; break;
        case 0x40: ctx->scissor = p->lo; break;
        case 0x4A: ctx->fba = p->lo; break;
        case 0x46: gen->colclamp = p->lo; break;
        case 0x44: gen->dimx = p->lo; break;
        case 0x45: gen->dthe = p->lo; break;
        case 0x0A: gen->fog = p->lo; break;
        case 0x3D: gen->fogcol = p->lo; break;
        case 0x49: gen->pabe = p->lo; break;
        case 0x3B: gen->texa = p->lo; break;
        case 0x1B: gen->prmode = p->lo; break;
        case 0x1A: gen->prmodecont = p->lo; break;
        default:
            func_00105160("Unexpect addr: $%x\n", (unsigned char)p->hi);
#line 102
            ASSERT(0);
            break;
        }
    }
}

/* Send the whole first 11 general registers once and start with nothing changed. */
void func_0013F408(void)
{
    D_00333980 = D_003338E0;
    D_00333870 = D_00333800;
    D_003338E0.mask = 0;
    D_00333800.mask = 0;
    D_00333980.mask = 0x7FF;
    D_00333870.mask = 0;
    func_0013F660(&D_00333980, &D_00333870);
    D_00333980.mask = 0;
    D_00333870.mask = 0;
}

/* Send the changes made to the saved copy; they stay marked in the current set. */
void func_0013F500(void)
{
    func_0013F660(&D_00333980, &D_00333870);
    D_003338E0.mask |= D_00333980.mask;
    D_00333980.mask = 0;
    D_00333800.mask |= D_00333870.mask;
    D_00333870.mask = 0;
}

/* Send the current changes and save the result. */
void func_0013F578(void)
{
    func_0013F660(&D_003338E0, &D_00333800);
    D_003338E0.mask = 0;
    D_00333800.mask = 0;
    D_00333980 = D_003338E0;
    D_00333870 = D_00333800;
}

void func_0013F660(GsEnvGen *gen, GsEnvCtx *ctx)
{
    int i;
    u_long bit;

    if (gen->mask != 0 || ctx->mask != 0) {
        func_0013F070();
        if (gen->mask != 0) {
            for (i = 0, bit = 1; i < 19; i++, bit <<= 1) {
                if (gen->mask & bit)
                    func_0013F120(D_001D84B0[i], (&gen->colclamp)[i]);
            }
        }
        if (ctx->mask != 0) {
            for (bit = 1, i = 0; i < 13; i++, bit <<= 1) {
                if (ctx->mask & bit)
                    func_0013F120(D_001D84C8[i], (&ctx->frame)[i]);
            }
        }
        func_0013F0C0();
    }
}

int func_0013F768(GsQword *p)
{
    int n = func_0013F8D8(&D_00333980, &D_00333870, p);

    D_003338E0.mask |= D_00333980.mask;
    D_00333980.mask = 0;
    D_00333800.mask |= D_00333870.mask;
    D_00333870.mask = 0;
    return n;
}

int func_0013F7E8(GsQword *p)
{
    int n = func_0013F8D8(&D_003338E0, &D_00333800, p);

    D_003338E0.mask = 0;
    D_00333800.mask = 0;
    D_00333980 = D_003338E0;
    D_00333870 = D_00333800;
    return n;
}

/* Build the changed registers as an A+D packet at p; returns its size in quadwords. */
int func_0013F8D8(GsEnvGen *gen, GsEnvCtx *ctx, GsQword *p)
{
    GsQword *q = p + 1;
    int n = 0;
    int i;
    u_long bit;

    *(GsTagW *)p = D_001D84E0;
    if (gen->mask != 0) {
        for (bit = 1, i = 0; i < 19; i++, bit <<= 1) {
            if (gen->mask & bit) {
                n++;
                q->lo = (&gen->colclamp)[i];
                q->hi = D_001D84B0[i];
                q++;
            }
        }
    }
    if (ctx->mask != 0) {
        for (bit = 1, i = 0; i < 13; i++, bit <<= 1) {
            if (ctx->mask & bit) {
                n++;
                q->lo = (&ctx->frame)[i];
                q->hi = D_001D84C8[i];
                q++;
            }
        }
    }
    ((GsGifTagLo *)&p->lo)->NLOOP = n;
    return n + 1;
}

void func_0013F9C8(GsEnvCtx *env, int a, int b, int c, int d, int fix)
{
    env->alpha = (u_long)a | ((u_long)b << 2) | ((u_long)c << 4) | ((u_long)d << 6) | ((u_long)fix << 32);
    env->mask |= 0x200;
}

void func_0013FA00(GsEnvCtx *env, int wms, int wmt, int minu, int maxu, int minv, int maxv)
{
    env->mask |= 0x80;
    env->clamp = (u_long)wms | ((u_long)wmt << 2) | ((u_long)minu << 4) | ((u_long)maxu << 14) |
        ((u_long)minv << 24) | ((u_long)maxv << 34);
}

void func_0013FA40(GsEnvCtx *env, u_long v)
{
    env->fba = v;
    env->mask |= 0x1000;
}

void func_0013FA58(GsEnvCtx *env, int tbp1, int tbw1, int tbp2, int tbw2, int tbp3, int tbw3)
{
    env->mask |= 0x20;
    env->miptbp1 = (u_long)tbp1 | ((u_long)tbw1 << 14) | ((u_long)tbp2 << 20) | ((u_long)tbw2 << 34) |
        ((u_long)tbp3 << 40) | ((u_long)tbw3 << 54);
}

void func_0013FA98(GsEnvCtx *env, int tbp4, int tbw4, int tbp5, int tbw5, int tbp6, int tbw6)
{
    env->mask |= 0x40;
    env->miptbp2 = (u_long)tbp4 | ((u_long)tbw4 << 14) | ((u_long)tbp5 << 20) | ((u_long)tbw5 << 34) |
        ((u_long)tbp6 << 40) | ((u_long)tbw6 << 54);
}

void func_0013FAD8(GsEnvCtx *env, int ate, int atst, int aref, int afail, int date, int datm, int zte, int ztst)
{
    env->mask |= 0x100;
    env->test = (u_long)ate | ((u_long)atst << 1) | ((u_long)aref << 4) | ((u_long)afail << 12) |
        ((u_long)date << 14) | ((u_long)datm << 15) | ((u_long)zte << 16) | ((u_long)ztst << 17);
}

void func_0013FB30(GsEnvCtx *env, int tbp0, int tbw, int psm, int tw, int th, int tcc, int tfx, int cbp,
                   int cpsm, int csm, int csa, int cld)
{
    env->mask |= 4;
    env->tex0 = (u_long)tbp0 | ((u_long)tbw << 14) | ((u_long)psm << 20) | ((u_long)tw << 26) |
        ((u_long)th << 30) | ((u_long)tcc << 34) | ((u_long)tfx << 35) | ((u_long)cbp << 37) |
        ((u_long)cpsm << 51) | ((u_long)csm << 55) | ((u_long)csa << 56) | ((u_long)cld << 61);
}

void func_0013FBB8(GsEnvCtx *env, int lcm, int mxl, int mmag, int mmin, int mtba, int l, int k)
{
    env->tex1 = (u_long)lcm | ((u_long)mxl << 2) | ((u_long)mmag << 5) | ((u_long)mmin << 6) |
        ((u_long)mtba << 9) | ((u_long)l << 19) | ((u_long)k << 32);
    env->mask |= 8;
}

void func_0013FC00(GsEnvCtx *env, int ofx, int ofy)
{
    env->xyoffset = (u_long)ofx | ((u_long)ofy << 32);
    env->mask |= 0x400;
}

void func_0013FC20(GsEnvCtx *env, int zbp, int psm, int zmsk)
{
    env->zbuf = (u_long)zbp | ((u_long)psm << 24) | ((u_long)zmsk << 32);
    env->mask |= 2;
}

void func_0013FC48(GsEnvGen *env, u_long v)
{
    env->colclamp = v;
    env->mask |= 1;
}

/* DIMX from a 4x4 dither matrix (each entry 3 bits in a 4-bit field). */
void func_0013FC60(GsEnvGen *env, int *dm)
{
    env->mask |= 2;
    env->dimx = (u_long)dm[0] | ((u_long)dm[1] << 4) | ((u_long)dm[2] << 8) | ((u_long)dm[3] << 12) |
        ((u_long)dm[4] << 16) | ((u_long)dm[5] << 20) | ((u_long)dm[6] << 24) | ((u_long)dm[7] << 28) |
        ((u_long)dm[8] << 32) | ((u_long)dm[9] << 36) | ((u_long)dm[10] << 40) | ((u_long)dm[11] << 44) |
        ((u_long)dm[12] << 48) | ((u_long)dm[13] << 52) | ((u_long)dm[14] << 56) | ((u_long)dm[15] << 60);
}

void func_0013FD30(GsEnvGen *env, u_long v)
{
    env->dthe = v;
    env->mask |= 4;
}

void func_0013FD48(GsEnvGen *env, int v)
{
    env->fog = (u_long)v << 56;
    env->mask |= 8;
}

void func_0013FD68(GsEnvGen *env, int fcr, int fcg, int fcb)
{
    env->mask |= 0x10;
    env->fogcol = (u_long)fcr | ((u_long)fcg << 8) | ((u_long)fcb << 16);
}

void func_0013FD90(GsEnvGen *env, u_long v)
{
    env->pabe = v;
    env->mask |= 0x20;
}

void func_0013FDA8(GsEnvGen *env, int iip, int tme, int fge, int abe, int aa1, int fst, int ctxt, int fix)
{
    env->mask |= 0x80;
    env->prmode = ((u_long)iip << 3) | ((u_long)tme << 4) | ((u_long)fge << 5) | ((u_long)abe << 6) |
        ((u_long)aa1 << 7) | ((u_long)fst << 8) | ((u_long)ctxt << 9) | ((u_long)fix << 10);
}

void func_0013FE00(GsEnvGen *env, u_long v)
{
    env->prmodecont = v;
    env->mask |= 0x100;
}

void func_0013FE18(GsEnvGen *env, int ta0, int aem, int ta1)
{
    env->texa = (u_long)ta0 | ((u_long)aem << 15) | ((u_long)ta1 << 32);
    env->mask |= 0x40;
}

void func_0013FE40(GsEnvCtx *env, int scax0, int scax1, int scay0, int scay1)
{
    env->scissor = (u_long)scax0 | ((u_long)scax1 << 16) | ((u_long)scay0 << 32) | ((u_long)scay1 << 48);
    env->mask |= 0x800;
}

void func_0013FE70(GsEnvCtx *env, int fbp, int unused, int fbw, int psm, int fbmsk)
{
    env->mask |= 1;
    env->frame = (u_long)fbp | ((u_long)fbw << 16) | ((u_long)psm << 24) | ((u_long)fbmsk << 32);
}

/* Screenshot, step 1: read the 512x448 display back from GS memory into the image buffer. */
void func_0013FEA0(void)
{
    GsStoreImage gp;

    func_00197DC0(&gp, 0, 8, 0, 0, 0xE0, 512, 448);
    FlushCache(0);
    sceGsExecStoreImage(&gp, D_002C77D8.image);
    sceGsSyncPath(0, 0);
}

/* Step 2: the BMP header (24-bit, 512x448). */
void func_0013FF00(void)
{
    GsBmpHeader *h = (GsBmpHeader *)D_002C77D8.bmp;

    h->type[0] = 'B';
    h->type[1] = 'M';
    h->size = sizeof(GsBmpHeader) + 512 * 448 * 3;
    h->reserved1 = 0;
    h->reserved2 = 0;
    h->offbits = sizeof(GsBmpHeader);
    h->hsize = 0x28;
    h->width = 512;
    h->height = 448;
    h->planes = 1;
    h->bitcount = 24;
    h->compression = 0;
    h->sizeimage = 512 * 448 * 3;
    h->xppm = 0;
    h->yppm = 0;
    h->clrused = 0;
    h->clrimportant = 0;
}

/* Step 3: the pixels, RGBA top-down to BGR bottom-up. */
void func_0013FFC8(void)
{
    /* Addresses as integers: the original adds offset + base in that order. */
    int bmp = (int)D_002C77D8.bmp + sizeof(GsBmpHeader);
    int img = (int)D_002C77D8.image;
    int y, x, i, o;

    for (y = 0, i = 0, o = 447 * 512 * 3; y < 448; y++, i += 512, o -= 512 * 3) {
        GsRgba *src = (GsRgba *)(i * sizeof(GsRgba) + img);
        unsigned char *dst = (unsigned char *)(o + bmp);

        for (x = 511; x >= 0; x--) {
            dst[0] = src->b;
            dst[1] = src->g;
            dst[2] = src->r;
            src++;
            dst += 3;
        }
    }
}
