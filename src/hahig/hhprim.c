/* 2D primitive object ("PR"): lines, rectangles, triangles and fans written as GIF packets into a
 * shared work buffer (PRIM_START_ADR) and copied out to a per-object allocation when closed. The
 * packet writers are the hl* inlines of ../hahig/ps2/hlprim.h and friends. */
#include "common.h"
#include "hahig/hhobject.h"

#define HHPR_OBJTYPE 0x5250
#ifndef NULL
#define NULL 0
#endif

/* hhprim.c was built from the hahig directory, so its own asserts name "hhprim.c". */
#define HHPR_ASSERT_STMT(e, msg)                                                                  \
    if (!(e)) {                                                                                   \
        D_00215848 = #e;                                                                          \
        D_00215844 = __FUNCTION__;                                                                \
        D_0021583C = "hhprim.c";                                                                  \
        D_00215840 = __LINE__;                                                                    \
        func_00134B58 msg;                                                                        \
    }

typedef struct HHPrim {             /* 0x34, object work */
    void *mat;                      /* +0x00 material */
    int i04;
    int size;                       /* +0x08 packet words */
    unsigned int *prim;             /* +0x0C packet (the work buffer while open) */
    float x, y;                     /* +0x10 bounding circle centre (object space) */
    float r;                        /* +0x18 bounding radius; 0: computed on demand */
    int z;                          /* +0x1C */
    int poscount;                   /* +0x20 */
    int colcount;                   /* +0x24 */
    unsigned short *pos;            /* +0x28 position word indices */
    unsigned short *col;            /* +0x2C colour word indices */
    int prio;                       /* +0x30 draw priority the packet was built for */
} HHPrim;

extern char *D_001D81F0;            /* PRIM_START_ADR: work buffer, positions at +0x10000, colours at +0x11000 */
extern void *D_002C023C;            /* work pool */
extern int D_002C0240;
extern int D_002C0244;
extern int D_002C0248;

extern void func_00134060(void *mat, int a, int b);
extern void func_00122A40(HHObject *self, int layer);
extern void func_001236D8(HHObject *self, const char *name);    /* object name */
extern int hhObjectDrawPrioSet(HHObject *obj, int prio);
extern void func_00120FF8(int type, void *msg, void *lookup);  /* register object class */
extern void *func_001191C0(void *adi, int size);                /* hhMemAlloc into *adi */
extern void hhMemCommentSet(void *p, const char *comment);
extern void hhMemFreePtr(void *pp);                            /* free *pp, clear it */
extern void *func_00119868(int a, int size);                    /* create work pool */
extern void func_00119C70(void *pool, const char *name);
extern void func_00119CB8(void *pool);
extern void hhMemPoolFree(void *pool, void *p);
extern void *hhMemPoolAlloc(void *pool);
extern HHObject *hhObjectCreate(void);
extern void func_00122820(HHObject *obj, void *draw);           /* draw callback set */
extern void *func_0014A420(unsigned int n);                     /* malloc */
extern void func_0014A530(void *p);                             /* free */
extern void *func_001BCF94(void *d, const void *s, int n);      /* memcpy */
extern void func_00133C78(void *mat);                           /* material release */
extern void *func_00133C10(void);                               /* material create */
extern int func_001433A8(const char *fmt, ...);                 /* debug print */

HHObject *hhPrimCreate(int prio);
void func_0012A8B8(HHObject *self, HHPrim *pd);
void func_0012B410(HHObject *self, HHPrim *pd);
void func_0012B458(HHObject *self);
void func_0012B4A8(HHObject *self);
void func_0012B7A0(HHObject *self);
void hhPrimAddGRect(HHObject *self, short *rect, int *col);
void hhPrimAddFLine(HHObject *self, int x0, int y0, int x1, int y1, int col);
void hhPrimAddFLines(HHObject *self, short *pts, int col, int n);
void func_0012C9F8(HHObject *self, short *pts, int *col, int n);

#define PRIM_START_ADR D_001D81F0
#define PRIM_END_ADR (D_001D81F0 + 0x10000)
#define PRIM_POS_ADR (D_001D81F0 + 0x10000)
#define PRIM_COL_ADR (D_001D81F0 + 0x11000)
typedef unsigned int uint32;
typedef unsigned long u_long;       /* EE: 64-bit */
typedef unsigned int u_int;
typedef struct {
    u_long NLOOP:15; u_long EOP:1; u_long pad16:16; u_long id:14; u_long PRE:1;
    u_long PRIM:11; u_long FLG:2; u_long NREG:4; u_long REGS0:4; u_long REGS1:4;
    u_long REGS2:4; u_long REGS3:4; u_long REGS4:4; u_long REGS5:4; u_long REGS6:4;
    u_long REGS7:4; u_long REGS8:4; u_long REGS9:4; u_long REGS10:4; u_long REGS11:4;
    u_long REGS12:4; u_long REGS13:4; u_long REGS14:4; u_long REGS15:4;
} sceGifTag;

#define MAXPRIMBUF 0x10000
#define MAXPOSCOUNT 0x800
/* GS XYZ2: 12.4 fixed point x/y, z in the high word. */
#define HL_XY(x, y) ((u_int)((((x) << 4) & 0xFFFF) | ((((y) << 4) & 0xFFFF) << 16)))

/* hl*.h asserts: the range check names the hh function, the rest their own inline. */
#define HL_ASSERT_FN(e, fn, msg)                                                                  \
    if (!(e)) {                                                                                   \
        D_00215848 = #e;                                                                          \
        D_00215844 = fn;                                                                          \
        D_0021583C = __FILE__;                                                                    \
        D_00215840 = __LINE__;                                                                    \
        func_00134B58 msg;                                                                        \
    }
/* Defined directly so that #e keeps MAXPRIMBUF and MAXPOSCOUNT unexpanded. */
#define HL_ASSERT(e, msg)                                                                         \
    if (!(e)) {                                                                                   \
        D_00215848 = #e;                                                                          \
        D_00215844 = __FUNCTION__;                                                                \
        D_0021583C = __FILE__;                                                                    \
        D_00215840 = __LINE__;                                                                    \
        func_00134B58 msg;                                                                        \
    }

#line 380 "../hahig/ps2/hlprim.h"
/* Gradient rectangle: a 4-vertex Gouraud strip. */
static inline void hlPrimAddGRect(HHPrim *pd, short *r, int *col)
{
    static const u_long giftag[2] __attribute__((aligned(16))) = {
        0x9400000000008001, 0x0000000515151510
    };
    u_long *p;
    u_long z;

#line 406
    HL_ASSERT_FN(((uint32)pd->prim >= (uint32)PRIM_START_ADR ) && (uint32)pd->prim < (uint32)PRIM_END_ADR, "hhPrimAddGRect", ("Beginを実行せずにプリミティブ追加を行いました。"));
    p = (u_long *)(pd->prim + pd->size);
    z = (u_long)(u_int)pd->z << 32;
    p[0] = giftag[0];
    p[1] = giftag[1];
    p[2] = 0x4C;
    p[3] = (u_int)col[0];
    p[4] = HL_XY(r[0], r[1]) | z;
    p[5] = (u_int)col[1];
    p[6] = HL_XY(r[2], r[1]) | z;
    p[7] = (u_int)col[2];
    p[8] = HL_XY(r[0], r[3]) | z;
    p[9] = (u_int)col[3];
    p[10] = HL_XY(r[2], r[3]) | z;
    pd->pos[pd->poscount++] = pd->size + 8;
    pd->pos[pd->poscount++] = pd->size + 12;
    pd->pos[pd->poscount++] = pd->size + 16;
    pd->pos[pd->poscount++] = pd->size + 20;
    pd->col[pd->colcount++] = pd->size + 6;
    pd->col[pd->colcount++] = pd->size + 10;
    pd->col[pd->colcount++] = pd->size + 14;
    pd->col[pd->colcount++] = pd->size + 18;
    pd->size += 24;
#line 448
    HL_ASSERT(pd->size*sizeof( uint32 ) < MAXPRIMBUF, ("プリミティブバッファの空きが無くなりました。"));
#line 450
    HL_ASSERT(pd->colcount < MAXPOSCOUNT, ("座標バッファの空きが無くなりました。"));
}

#line 470 "../hahig/ps2/hlprim.h"
/* Flat rectangle: a sprite. */
static inline void hlPrimAddFRect(HHPrim *pd, short *r, unsigned int col)
{
    static const u_long giftag[2] __attribute__((aligned(16))) = {
        0x4400000000008001, 0x0000000000005510
    };
    u_long *p;
    u_long z;

#line 489
    HL_ASSERT_FN(((uint32)pd->prim >= (uint32)PRIM_START_ADR ) && (uint32)pd->prim < (uint32)PRIM_END_ADR, "hhPrimAddFRect", ("Beginを実行せずにプリミティブ追加を行いました。"));
    p = (u_long *)(pd->prim + pd->size);
    z = (u_long)(u_int)pd->z << 32;
    p[0] = giftag[0];
    p[1] = giftag[1];
    p[2] = 0x46;
    p[3] = col;
    p[4] = HL_XY((unsigned short)r[0], (unsigned short)r[1]) | z;
    p[5] = HL_XY((unsigned short)r[2], (unsigned short)r[3]) | z;
    pd->pos[pd->poscount++] = pd->size + 8;
    pd->pos[pd->poscount++] = pd->size + 10;
    pd->col[pd->colcount++] = pd->size + 6;
    pd->size += 12;
#line 521
    HL_ASSERT(pd->size*sizeof( uint32 ) < MAXPRIMBUF, ("プリミティブバッファの空きが無くなりました。"));
#line 523
    HL_ASSERT(pd->colcount < MAXPOSCOUNT, ("座標バッファの空きが無くなりました。"));
}

#line 550
/* Flat triangle. */
static inline void hlPrimAddFTri(HHPrim *pd, short *v, unsigned int col)
{
    static const u_long giftag[2] __attribute__((aligned(16))) = {
        0x5400000000008001, 0x0000000000055510
    };
    u_long *p;
    u_long z;

#line 563
    HL_ASSERT_FN(((uint32)pd->prim >= (uint32)PRIM_START_ADR ) && (uint32)pd->prim < (uint32)PRIM_END_ADR, "hhPrimAddFTri", ("Beginを実行せずにプリミティブ追加を行いました。"));
    p = (u_long *)(pd->prim + pd->size);
    z = (u_long)(u_int)pd->z << 32;
    p[0] = giftag[0];
    p[1] = giftag[1];
    p[2] = 0x43;
    p[3] = col;
    p[4] = HL_XY((unsigned short)v[0], (unsigned short)v[1]) | z;
    p[5] = HL_XY((unsigned short)v[2], (unsigned short)v[3]) | z;
    p[6] = HL_XY((unsigned short)v[4], (unsigned short)v[5]) | z;
    p[7] = 0;
    pd->pos[pd->poscount++] = pd->size + 8;
    pd->pos[pd->poscount++] = pd->size + 10;
    pd->pos[pd->poscount++] = pd->size + 12;
    pd->col[pd->colcount++] = pd->size + 6;
    pd->size += 16;
#line 601
    HL_ASSERT(pd->size*sizeof( uint32 ) < MAXPRIMBUF, ("プリミティブバッファの空きが無くなりました。"));
#line 603
    HL_ASSERT(pd->colcount < MAXPOSCOUNT, ("座標バッファの空きが無くなりました。"));
}
#line 207 "hhprim.c"


__asm__(".section .rodata\n\t.align 4\n\t.previous");
INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201750);

__asm__(".section .rodata\n\t.align 4\n\t.previous");
INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201760);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201770);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201790);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002017A8);

#line 720 "../hahig/ps2/hlprim.h"
/* Flat line. */
static inline void hlPrimAddFLine(HHPrim *pd, int x0, int y0, int x1, int y1, int col)
{
    static const u_long giftag[2] __attribute__((aligned(16))) = {
        0x4400000000008001, 0x0000000000005510
    };
    u_long *p;
    u_long z;

#line 735
    HL_ASSERT_FN(((uint32)pd->prim >= (uint32)PRIM_START_ADR ) && (uint32)pd->prim < (uint32)PRIM_END_ADR, "hhPrimAddFLine", ("Beginを実行せずにプリミティブ追加を行いました。"));
    p = (u_long *)(pd->prim + pd->size);
    z = (u_long)(u_int)pd->z << 32;
    p[0] = giftag[0];
    p[1] = giftag[1];
    p[2] = 0x41;
    p[3] = (u_int)col;
    p[4] = HL_XY(x0, y0) | z;
    p[5] = HL_XY(x1, y1) | z;
    pd->pos[pd->poscount++] = pd->size + 8;
    pd->pos[pd->poscount++] = pd->size + 10;
    pd->col[pd->colcount++] = pd->size + 6;
    pd->size += 12;
#line 767
    HL_ASSERT(pd->size*sizeof( uint32 ) < MAXPRIMBUF, ("プリミティブバッファの空きが無くなりました。"));
#line 769
    HL_ASSERT(pd->colcount < MAXPOSCOUNT, ("座標バッファの空きが無くなりました。"));
}

extern void func_00133F68(void *mat, int uvset);               /* material UV set select */
extern void func_00134048(void *mat, short *uv);                /* material UV rectangle */

#line 800
/* Textured rectangle: a sprite with the material's UV rectangle (texel centres). */
static inline void hlPrimAddTRect(HHPrim *pd, int uvset, short *r, unsigned int col)
{
    static const u_long giftag[2] __attribute__((aligned(16))) = {
        0x6400000000008001, 0x0000000000535310
    };
    u_long *p;
    u_long z;
    short uv[4];
    int u, v;

#line 811
    HL_ASSERT_FN(((uint32)pd->prim >= (uint32)PRIM_START_ADR ) && (uint32)pd->prim < (uint32)PRIM_END_ADR, "hhPrimAddTRect", ("Beginを実行せずにプリミティブ追加を行いました。"));
    func_00133F68(pd->mat, uvset);
    func_00134048(pd->mat, uv);
    p = (u_long *)(pd->prim + pd->size);
    z = (u_long)(u_int)pd->z << 32;
    u = (uv[0] << 4) + 8;
    v = (uv[1] << 4) + 8;
    p[0] = giftag[0];
    p[1] = giftag[1];
    p[2] = 0x156;
    p[3] = col;
    p[4] = (u_long)u | ((u_long)v << 16);
    p[5] = HL_XY((unsigned short)r[0], (unsigned short)r[1]) | z;
    p[6] = (u_long)(u + (uv[2] << 4)) | ((u_long)(v + (uv[3] << 4)) << 16);
    p[7] = HL_XY((unsigned short)r[2], (unsigned short)r[3]) | z;
    pd->pos[pd->poscount++] = pd->size + 10;
    pd->pos[pd->poscount++] = pd->size + 14;
    pd->col[pd->colcount++] = pd->size + 6;
    pd->size += 16;
#line 880
    HL_ASSERT(pd->size*sizeof( uint32 ) < MAXPRIMBUF, ("プリミティブバッファの空きが無くなりました。"));
#line 882
    HL_ASSERT(pd->colcount < MAXPOSCOUNT, ("座標バッファの空きが無くなりました。"));
}

#line 916
/* Textured rectangle as a 4-vertex fan (the sprite split for clipping). */
static inline void hlPrimAddDivTRect(HHPrim *pd, int uvset, short *r, unsigned int col)
{
    static const u_long giftag[2] __attribute__((aligned(16))) = {
        0xA400000000008001, 0x0000005353535310
    };
    u_long *p;
    u_long z;
    short uv[4];
    int u0, v0, u1, v1;

#line 927
    HL_ASSERT_FN(((uint32)pd->prim >= (uint32)PRIM_START_ADR ) && (uint32)pd->prim < (uint32)PRIM_END_ADR, "hhPrimAddDivTRect", ("Beginを実行せずにプリミティブ追加を行いました。"));
    func_00133F68(pd->mat, uvset);
    func_00134048(pd->mat, uv);
    p = (u_long *)(pd->prim + pd->size);
    z = (u_long)(u_int)pd->z << 32;
    u0 = (uv[0] << 4) + 8;
    v0 = (uv[1] << 4) + 8;
    u1 = u0 + (uv[2] << 4);
    v1 = v0 + (uv[3] << 4);
    p[0] = giftag[0];
    p[1] = giftag[1];
    p[2] = 0x155;
    p[3] = col;
    p[4] = (u_long)u0 | ((u_long)v0 << 16);
    p[5] = HL_XY((unsigned short)r[0], (unsigned short)r[1]) | z;
    p[6] = (u_long)u1 | ((u_long)v0 << 16);
    p[7] = HL_XY((unsigned short)r[2], (unsigned short)r[1]) | z;
    p[8] = (u_long)u1 | ((u_long)v1 << 16);
    p[9] = HL_XY((unsigned short)r[2], (unsigned short)r[3]) | z;
    p[10] = (u_long)u0 | ((u_long)v1 << 16);
    p[11] = HL_XY((unsigned short)r[0], (unsigned short)r[3]) | z;
    pd->pos[pd->poscount++] = pd->size + 10;
    pd->pos[pd->poscount++] = pd->size + 14;
    pd->pos[pd->poscount++] = pd->size + 18;
    pd->pos[pd->poscount++] = pd->size + 22;
    pd->col[pd->colcount++] = pd->size + 6;
    pd->size += 24;
#line 990
    HL_ASSERT(pd->size*sizeof( uint32 ) < MAXPRIMBUF, ("プリミティブバッファの空きが無くなりました。"));
#line 992
    HL_ASSERT(pd->colcount < MAXPOSCOUNT, ("座標バッファの空きが無くなりました。"));
}

#line 1030
/* Gouraud textured rectangle: a 4-vertex fan with one colour per corner. */
static inline void hlPrimAddGTRect(HHPrim *pd, int uvset, short *r, int *col)
{
    static const u_long giftag[2] __attribute__((aligned(16))) = {
        0xD400000000008001, 0x0005315315315310
    };
    u_long *p;
    u_long z;
    short uv[4];
    int u0, v0, u1, v1;

#line 1040
    HL_ASSERT_FN(((uint32)pd->prim >= (uint32)PRIM_START_ADR ) && (uint32)pd->prim < (uint32)PRIM_END_ADR, "hhPrimAddGTRect", ("Beginを実行せずにプリミティブ追加を行いました。"));
    func_00133F68(pd->mat, uvset);
    func_00134048(pd->mat, uv);
    p = (u_long *)(pd->prim + pd->size);
    z = (u_long)(u_int)pd->z << 32;
    u0 = (uv[0] << 4) + 8;
    v0 = (uv[1] << 4) + 8;
    u1 = u0 + (uv[2] << 4);
    v1 = v0 + (uv[3] << 4);
    p[0] = giftag[0];
    p[1] = giftag[1];
    p[2] = 0x15D;
    p[3] = (u_int)col[0];
    p[4] = (u_long)u0 | ((u_long)v0 << 16);
    p[5] = HL_XY((unsigned short)r[0], (unsigned short)r[1]) | z;
    p[6] = (u_int)col[1];
    p[7] = (u_long)u1 | ((u_long)v0 << 16);
    p[8] = HL_XY((unsigned short)r[2], (unsigned short)r[1]) | z;
    p[9] = (u_int)col[2];
    p[10] = (u_long)u1 | ((u_long)v1 << 16);
    p[11] = HL_XY((unsigned short)r[2], (unsigned short)r[3]) | z;
    p[12] = (u_int)col[3];
    p[13] = (u_long)u0 | ((u_long)v1 << 16);
    p[14] = HL_XY((unsigned short)r[0], (unsigned short)r[3]) | z;
    p[15] = 0;
    pd->pos[pd->poscount++] = pd->size + 10;
    pd->pos[pd->poscount++] = pd->size + 16;
    pd->pos[pd->poscount++] = pd->size + 22;
    pd->pos[pd->poscount++] = pd->size + 28;
    pd->col[pd->colcount++] = pd->size + 6;
    pd->col[pd->colcount++] = pd->size + 12;
    pd->col[pd->colcount++] = pd->size + 18;
    pd->col[pd->colcount++] = pd->size + 24;
    pd->size += 32;
#line 1094
    HL_ASSERT(pd->size*sizeof( uint32 ) < MAXPRIMBUF, ("プリミティブバッファの空きが無くなりました。"));
#line 1096
    HL_ASSERT(pd->colcount < MAXPOSCOUNT, ("座標バッファの空きが無くなりました。"));
}

__asm__(".section .rodata\n\t.align 4\n\t.previous");
INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201890);

__asm__(".section .rodata\n\t.align 4\n\t.previous");
INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002018A0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002018B0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002018C8);

__asm__(".section .rodata\n\t.align 4\n\t.previous");
INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002018F0);

__asm__(".section .rodata\n\t.align 4\n\t.previous");
INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201900);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201910);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201928);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201938);

__asm__(".section .rodata\n\t.align 4\n\t.previous");
INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201950);

__asm__(".section .rodata\n\t.align 4\n\t.previous");
INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201960);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201970);

__asm__(".section .rodata\n\t.align 4\n\t.previous");
INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201990);

__asm__(".section .rodata\n\t.align 4\n\t.previous");
INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002019A0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002019B0);

__asm__(".section .rodata\n\t.align 4\n\t.previous");
INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002019D0);

__asm__(".section .rodata\n\t.align 4\n\t.previous");
INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002019E0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002019F0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201A08);

/* Primitive depth bias from the draw priority. */
void func_0012A5C8(HHObject *self)
{
    HHPrim *pd = self->work;
    int prio = self->drawprio;

    if (prio < 0x80)
        pd->z = -(prio * 4);
    else
        pd->z = 0;
}

/* Use the box centre and half the diagonal of the enclosing square.
 * Packed vertex coordinates are in sixteenths of a pixel. */
void func_0012A5F0(HHObject *self)
{
    HHPrim *pd = self->work;
    unsigned short *idx = pd->pos;
    short (*pt)[2] = (short (*)[2])pd->prim;
    int x0, y0, x1, y1;
    int w, h;
    int i;

    x0 = x1 = pt[idx[0]][0];
    y0 = y1 = pt[idx[0]][1];
    for (i = 0; i < pd->poscount; i++) {
        int x = pt[idx[i]][0];
        int y = pt[idx[i]][1];
        if (x < x0)
            x0 = x;
        if (y < y0)
            y0 = y;
        if (x1 < x)
            x1 = x;
        if (y1 < y)
            y1 = y;
    }
    w = x1 - x0;
    h = y1 - y0;
    pd->r = (h < w ? (float)w : (float)h) * 1.41421356237f * 0.5f * (1.0f / 16);
    pd->x = (w / 2 + x0) / 16;
    pd->y = (h / 2 + y0) / 16;
}

/* Class message handler. Message 0x26 is a short array: command (0 line, 1 gradient rectangle),
 * x0, y0, x1, y1, then colours as low/high halves. */
int func_0012A718(HHObject *self, int msg, void *param)
{
    HHObject *ret;
    short *p;
    short rect[4];
    int col[4];
    int i;

    ret = NULL;
    switch (msg) {
    case 0x10001:
        ret = hhPrimCreate(1);
        func_0012B7A0(ret);
        break;
    case 0x10002:
        func_0012B4A8(self);
        break;
    case 0x20:
        func_00134060(((HHPrim *)self->work)->mat, *(int *)param, 1);
        break;
    case 0x26:
        p = param;
        switch (p[0]) {
        case 0:
            hhPrimAddFLine(self, p[1], p[2], p[3], p[4], p[5] | (p[6] << 16));
            func_001433A8("prim fline\n");
            break;
        case 1:
            rect[0] = p[1];
            rect[1] = p[2];
            rect[2] = p[3];
            rect[3] = p[4];
            for (i = 0; i < 4; i++) {
                col[i] = p[i * 2 + 5] | (p[i * 2 + 6] << 16);
            }
            hhPrimAddGRect(self, rect, col);
            func_001433A8("prim grect\n");
            break;
        }
        break;
    }
    return (int)ret;
}
int func_0012A8B0(void)
{
    return 0;
}

typedef struct HHPrimTex { void *img; } HHPrimTex;
typedef struct HHPrimMat {
    char pad0[0x134];
    HHPrimTex *tex;                 /* +0x134 */
    int blend;                      /* +0x138 2, 3: additive passes */
} HHPrimMat;
typedef struct HHVec8 { float f[4]; } __attribute__((aligned(8))) HHVec8;
typedef struct HHRGBA { unsigned char r, g, b, a; } HHRGBA;
#define HH_ABS(x) ((x) < 0.0f ? -(x) : (x))
#define HH_MAX(a, b) ((a) < (b) ? (b) : (a))
#define HHPR_XY(buf, i) ((short *)((buf) + pd->pos[i]))

extern void func_0010A500(void *img);                           /* texture upload */
extern u_int *func_0010A070(int size);                          /* DMA packet space */
extern int func_001095A8(u_int *p, int qwc);                    /* DMA kick */
extern void func_00109130(void);
extern void func_00109148(void);
extern void func_0013F9C8(void *gs, int a, int b, int c, int d, int e);
extern char D_00333870[];
extern int func_00122AA0(HHObject *self);                       /* flags */
extern float (*func_00121C00(void *obj))[4];                    /* object world matrix */
extern HHObject *func_001234C8(HHObject *self);                 /* parent */
extern void func_001239C0(HHObject *self, sceVu0FMATRIX m);     /* object world matrix (copy) */
extern float (*func_00111B20(HHObject *camera))[4];             /* camera world-to-screen matrix */
extern float func_00112FF8(HHObject *camera);                   /* camera projection scale */
extern HHObject **func_00139138(void);                          /* scene: camera first */
extern unsigned int func_00134040(void *mat);                   /* material RGBA */
extern void sceVu0ApplyMatrix(float *v0, sceVu0FMATRIX m, float *v1); /* sceVu0ApplyMatrix */
extern void sceVu0MulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2); /* sceVu0MulMatrix */
extern void sceVu0MulVector(float *v0, float *v1, float *v2);     /* sceVu0MulVector */
static inline void hhVu0ApplyMatrix(float *v0, sceVu0FMATRIX m, float *v1) { sceVu0ApplyMatrix(v0, m, v1); }
static inline void hhVu0MulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2) { sceVu0MulMatrix(m0, m1, m2); }
static inline void hhVu0MulVector(float *v0, float *v1, float *v2) { sceVu0MulVector(v0, v1, v2); }

/* Draw callback: copy the packet out, move its vertices to the screen (screen-space, 2D or
 * projected through the camera, with bounding-circle culling), scale the colours by the
 * material colour, then kick it (with the additive passes). */
void func_0012A8B8(HHObject *self, HHPrim *pd)
{
    sceVu0FMATRIX m;
    sceVu0FVECTOR out;
    sceVu0FVECTOR in;
    HHVec8 sv;
    HHRGBA col;
    u_int *buf;
    int size;
    int i;
    float w, r;

    if (pd->prim == NULL)
        return;
    if (((HHPrimMat *)pd->mat)->tex != NULL)
        func_0010A500(((HHPrimMat *)pd->mat)->tex->img);
    size = (pd->size * 4 + 15) & ~15;
    buf = func_0010A070(size);
    if (pd->prio != self->drawprio) {
        func_0012A5C8(self);
        pd->prio = self->drawprio;
        for (i = 0; i < pd->poscount; i++)
            pd->prim[pd->pos[i] + 1] = pd->z;
    }
    func_001BCF94(buf, pd->prim, size);
    if ((func_00122AA0(self) & 0x140) == 0x140) {
        hhVu0MulMatrix(m, func_00111B20(*func_00139138()), self->world);
        if (*func_00139138() != NULL) {
            u_int off;

            w = 1.0f / m[3][3];
            off = ((u_int)(m[3][0] * w * 16.0f) & 0xFFFF) | ((u_int)(m[3][1] * w * 16.0f) << 16);

            for (i = 0; i < pd->poscount; i++)
                buf[pd->pos[i]] += off;
        }
    } else if (func_00122AA0(self) & 0x100) {
        float (*wm)[4] = func_00121C00(self);

        out[0] = wm[3][0];
        out[1] = wm[3][1];
        if (wm[0][0] == 1.0f && wm[1][1] == 1.0f && wm[1][0] == 0.0f && wm[0][1] == 0.0f) {
            u_int off;

            if ((self->flags >> 1) & 1) {
                float rr = pd->r;

                if (out[0] < -rr || rr + 512.0f < out[0] || out[1] < -rr * 512.0f / 448.0f ||
                    rr * 512.0f / 448.0f + 448.0f < out[1])
                    return;
            }
            off = ((u_int)(out[0] * 16.0f + 28672.0f) & 0xFFFF) | ((u_int)(out[1] * 16.0f + 29184.0f) << 16);
            for (i = 0; i < pd->poscount; i++)
                buf[pd->pos[i]] += off;
        } else {
            unsigned short ox = (int)(out[0] * 16.0f) + 0x7000;
            unsigned short oy = (int)(out[1] * 16.0f) + 0x7200;

            for (i = 0; i < pd->poscount; i++) {
                float x = HHPR_XY(buf, i)[0];
                float y = HHPR_XY(buf, i)[1];

                HHPR_XY(buf, i)[0] = ox + x * wm[0][0] + y * wm[1][0];
                HHPR_XY(buf, i)[1] = oy + (y * wm[1][1] + x * wm[0][1]);
            }
        }
    } else {
        float (*ws)[4] = func_00111B20(*func_00139138());

        func_001239C0(self, m);
        hhVu0MulMatrix(m, ws, m);
        if ((self->flags >> 1) & 1) {
            float rad;

            if (pd->r == 0.0f)
                func_0012A5F0(self);
            in[0] = pd->x;
            in[1] = pd->y;
            in[3] = 1.0f;
            in[2] = 0.0f;
            hhVu0ApplyMatrix(out, m, in);
            w = 1.0f / out[3];
            out[0] = out[0] * w - 2048.0f + 256.0f;
            out[1] = out[1] * w - 2048.0f + 224.0f;
            if (self->parent != NULL && self->parent->objtype == 0x5053)
                sv = *(HHVec8 *)self->parent->scale;
            else {
                sv = *(HHVec8 *)self->scale;
                if (func_001234C8(self) != NULL)
                    hhVu0MulVector(sv.f, sv.f, func_001234C8(self)->scale);
            }
            if (sv.f[0] < 0.0f)
                r = -sv.f[0];
            else
                r = sv.f[0];
            if (sv.f[1] < 0.0f) {
                if (r < -sv.f[1])
                    r = -sv.f[1];
            } else if (r < sv.f[1])
                r = sv.f[1];
            if (w < 0.0f)
                w = -w;
            rad = pd->r * r * w * func_00112FF8(*func_00139138());
            if (out[0] < -rad || rad + 512.0f < out[0] || out[1] < -rad * 448.0f * (1.0f / 512.0f) ||
                rad * 448.0f * (1.0f / 512.0f) + 448.0f < out[1] || out[3] < -pd->r * r)
                return;
        }
        if (*func_00139138() != NULL) {
            in[2] = 0.0f;
            in[3] = 1.0f;
            if (self->drawprio == 0x80) {
                for (i = 0; i < pd->poscount; i++) {
                    short *s = HHPR_XY(buf, i);

                    in[0] = (short)((unsigned short *)s)[0] >> 4;
                    in[1] = (short)((unsigned short *)s)[1] >> 4;
                    hhVu0ApplyMatrix(out, m, in);
                    w = 1.0f / out[3];
                    s[0] = out[0] * w * 16.0f;
                    s[1] = out[1] * w * 16.0f;
                    ((u_int *)s)[1] = out[2] * w;
                }
            } else {
                for (i = 0; i < pd->poscount; i++) {
                    short *s = HHPR_XY(buf, i);

                    in[0] = (short)((unsigned short *)s)[0] >> 4;
                    in[1] = (short)((unsigned short *)s)[1] >> 4;
                    hhVu0ApplyMatrix(out, m, in);
                    w = 1.0f / out[3];
                    s[0] = out[0] * w * 16.0f;
                    s[1] = out[1] * w * 16.0f;
                }
            }
        }
    }
    if (func_00134040(pd->mat) != 0x80808080) {
        *(u_int *)&col = func_00134040(pd->mat);
        for (i = 0; i < pd->colcount; i++) {
            HHRGBA *c = (HHRGBA *)(buf + pd->col[i]);
            int k;

            k = c->r * col.r >> 7;
            c->r = k < 256 ? k : 255;
            k = c->g * col.g >> 7;
            c->g = k < 256 ? k : 255;
            k = c->b * col.b >> 7;
            c->b = k < 256 ? k : 255;
            k = c->a * col.a >> 7;
            c->a = k < 256 ? k : 255;
        }
    }
    if (((HHPrimMat *)pd->mat)->blend == 2) {
        func_0013F9C8(D_00333870, 0, 2, 0, 1, 0);
        func_00109130();
    } else if (((HHPrimMat *)pd->mat)->blend == 3) {
        func_0013F9C8(D_00333870, 2, 0, 0, 1, 0);
        func_00109130();
    }
    func_001095A8(buf, size >> 4);
    if (((HHPrimMat *)pd->mat)->blend == 2)
        goto add;
    if (((HHPrimMat *)pd->mat)->blend == 3) {
    add:
        if (self->drawprio == 0x80) {
            func_0013F9C8(D_00333870, 0, 1, 0, 1, 0);
            func_00109130();
        } else
            func_00109148();
    }
}

void func_0012B410(HHObject *self, HHPrim *pd)
{
    func_0012B458(self);
    if (pd->mat != NULL) {
        func_00133C78(pd->mat);
    }
    hhMemPoolFree(D_002C023C, pd);
}

void func_0012B458(HHObject *self)
{
    HHPrim *pd = self->work;

    if (pd->prim != NULL) {
        func_0014A530(pd->prim);
        pd->prim = NULL;
        pd->pos = NULL;
        pd->col = NULL;
    }
    pd->size = 0;
    pd->poscount = 0;
    pd->colcount = 0;
}

/* End: copy the packet out of the work buffer into its own allocation. */
void func_0012B4A8(HHObject *self)
{
    HHPrim *pd = self->work;

    if (pd->size == 0) {
        pd->prim = NULL;
        return;
    }
    pd->prim = func_0014A420((pd->size * 2 + pd->poscount + pd->colcount) * 2);
    func_001BCF94(pd->prim, PRIM_START_ADR, pd->size * 4);
    pd->pos = (unsigned short *)(pd->prim + pd->size);
    pd->col = pd->pos + pd->poscount;
    func_001BCF94(pd->pos, PRIM_POS_ADR, pd->poscount * 2);
    func_001BCF94(pd->col, PRIM_COL_ADR, pd->colcount * 2);
    if ((self->flags >> 1) & 1) {
        func_0012A5F0(self);
    }
}

/* Appends src's packet to self's (both open). */
void hhPrimAddPrim(HHObject *self, HHObject *src)
{
    HHPrim *spd = self->work;
    HHPrim *pd = src->work;
    int i, n, base;

#line 556
    HHPR_ASSERT_STMT(((uint32)spd->prim >= (uint32)PRIM_START_ADR ) && (uint32)spd->prim < (uint32)PRIM_END_ADR, ("Beginを実行せずにプリミティブ追加を行いました。"));
    func_001BCF94((void *)(spd->size * 4 + (uint32)spd->prim), pd->prim, pd->size * 4);
    func_001BCF94((void *)(spd->poscount * 2 + (uint32)spd->pos), pd->pos, pd->poscount * 2);
    func_001BCF94((void *)(spd->colcount * 2 + (uint32)spd->col), pd->col, pd->colcount * 2);
    for (i = 0; i < pd->poscount; i++) {
        spd->pos[spd->poscount + i] += spd->size;
    }
    spd->poscount += pd->poscount;
    for (i = 0; i < pd->colcount; i++) {
        spd->col[spd->colcount + i] += spd->size;
    }
    spd->colcount += pd->colcount;
    spd->size += pd->size;
}

void hhPrimAddPoint(void)
{
#line 608
    HHPR_ASSERT_STMT(FALSE, ("まだ実装されてません。"));
}

/* Begin: move the packet back into the work buffer so it can be extended. */
void func_0012B7A0(HHObject *self)
{
    HHPrim *pd = self->work;

    if (pd->prim != NULL) {
        func_001BCF94(PRIM_START_ADR, pd->prim, pd->size * 4);
        func_001BCF94(PRIM_POS_ADR, pd->pos, pd->poscount * 2);
        func_001BCF94(PRIM_COL_ADR, pd->col, pd->colcount * 2);
        func_0014A530(pd->prim);
    } else {
        pd->size = 0;
        pd->poscount = 0;
        pd->colcount = 0;
    }
    pd->pos = (unsigned short *)PRIM_POS_ADR;
    pd->col = (unsigned short *)PRIM_COL_ADR;
    pd->prim = (unsigned int *)PRIM_START_ADR;
    if (pd->prio != self->drawprio) {
        func_0012A5C8(self);
        pd->prio = self->drawprio;
    }
}

HHObject *hhPrimCreate(int prio)
{
    HHObject *self;
    HHPrim *pd;

    self = hhObjectCreate();
    self->free_func = (void *)func_0012B410;
    pd = hhMemPoolAlloc(D_002C023C);
#line 677
    HHPR_ASSERT_STMT(pd != NULL, ("メモリが確保できませんでした。"));
    hhObjectDrawPrioSet(self, prio);
    func_00122820(self, func_0012A8B8);
    self->work = pd;
    self->objtype = HHPR_OBJTYPE;
    pd->size = 0;
    pd->prim = NULL;
    pd->pos = NULL;
    pd->col = NULL;
    pd->mat = func_00133C10();
    pd->r = 0;
    pd->prio = -1;
    func_00122A40(self, 0x700);
    func_001236D8(self, "Primitive");
    return self;
}

/* Rectangle outline. */
void func_0012B9B0(HHObject *self, short *r, int col)
{
    short p[10];

    p[0] = r[0];
    p[1] = r[1];
    p[2] = r[2];
    p[3] = r[1];
    p[4] = r[2];
    p[5] = r[3];
    p[6] = r[0];
    p[7] = r[3];
    p[8] = r[0];
    p[9] = r[1];
    hhPrimAddFLines(self, p, col, 5);
}

#ifdef NON_MATCHING /* packet stores and registers scheduled differently (the index writes match) */
void hhPrimAddGRect(HHObject *self, short *rect, int *col)
{
    hlPrimAddGRect(self->work, rect, col);
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", hhPrimAddGRect);
#endif

#ifdef NON_MATCHING /* as hhPrimAddGRect: packet stores and registers scheduled differently */
void hhPrimAddFRect(HHObject *self, short *rect, unsigned int col)
{
    hlPrimAddFRect(self->work, rect, col);    { void *no_sibcall_ = &self; }    /* the original does not tail-call */
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", hhPrimAddFRect);
#endif

#ifdef NON_MATCHING /* as hhPrimAddFRect: packet stores scheduled differently, one saved register fewer */
void hhPrimAddFTri(HHObject *self, short *v, unsigned int col)
{
    hlPrimAddFTri(self->work, v, col);
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", hhPrimAddFTri);
#endif

extern void func_001051D0(const char *file, int line, const char *expr);  /* assert failure */
extern const char D_00201790[];                                 /* "hhPrimAddFTrifan" (copied code) */
extern const char D_00201770[];                                 /* "n>=3 && \"頂点数が足りない\"" */
extern const u_long D_00201990[2];                              /* hlftrif.h GIF tag: A+D colour */
extern const u_long D_002019A0[2];                              /* hlftrif.h GIF tag: positions (NLOOP set) */
extern const char D_002019B0[];                                 /* "../hahig/ps2/hlftrif.h" */
extern const u_long D_00201950[2];                              /* hlftris.h GIF tag: A+D colour */
extern const u_long D_00201960[2];                              /* hlftris.h GIF tag: positions (NLOOP set) */
extern const char D_00201970[];                                 /* "../hahig/ps2/hlftris.h" */

#ifdef NON_MATCHING /* as hhPrimAddFLines: register numbering only */
/* Flat triangle fan of n vertices (the hlftrif.h inline; its assert names hhPrimAddFTrifan). */
void func_0012C318(HHObject *self, short *pts, int col, int n)
{
    HHPrim *pd;
    u_long *p;
    int i;

    if (!(n >= 3))
        func_001051D0(D_002019B0, 60, D_00201770);
    pd = self->work;
    if (!(((uint32)pd->prim >= (uint32)PRIM_START_ADR ) && (uint32)pd->prim < (uint32)PRIM_END_ADR)) {
        D_00215848 = "((uint32)pd->prim >= (uint32)PRIM_START_ADR ) && (uint32)pd->prim < (uint32)PRIM_END_ADR";
        D_00215844 = D_00201790;
        D_0021583C = D_002019B0;
        D_00215840 = 64;
        func_00134B58("Beginを実行せずにプリミティブ追加を行いました。");
    }
    p = (u_long *)(pd->prim + pd->size);
    p[0] = D_00201990[0];
    p[1] = D_00201990[1];
    p[2] = (u_int)col;
    pd->col[pd->colcount++] = pd->size + 4;
    p[3] = 1;
    p[4] = D_002019A0[0];
    p[5] = D_002019A0[1];
    pd->size += 12;
    ((sceGifTag *)&p[4])->NLOOP = n;
    for (i = 0; i < n; i++) {
        p[6 + i] = (u_int)((((unsigned short)pts[0] << 4) & 0xFFFF) | (((unsigned short)pts[1] << 20) & 0xFFFF0000)) | ((u_long)(u_int)pd->z << 32);
        pd->pos[pd->poscount++] = pd->size;
        pd->size += 2;
        pts += 2;
    }
    if (n & 1)
        pd->size += 2;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", func_0012C318);
#endif

extern const u_long D_00201750[2];                              /* hlPrimAddGTristrip GIF tag: GS PRIM */
extern const u_long D_00201760[2];                              /* hlPrimAddGTristrip GIF tag: vertices (NLOOP set) */
extern const char D_002017A8[];                                 /* "hlPrimAddGTristrip" */

#ifdef NON_MATCHING /* register numbering; the Begin assert loads its string addresses before the globals' lui */
/* Gouraud strip of n vertices (the hlprim.h hlPrimAddGTristrip inline; its Begin assert
 * names hhPrimAddFTrifan). */
void func_0012C528(HHObject *self, short *pts, int *col, int n)
{
    HHPrim *pd;
    u_long *p;
    int i;

    if (!(n >= 3))
        func_001051D0("../hahig/ps2/hlprim.h", 659, D_00201770);
    pd = self->work;
    if (!(((uint32)pd->prim >= (uint32)PRIM_START_ADR ) && (uint32)pd->prim < (uint32)PRIM_END_ADR)) {
        D_00215848 = "((uint32)pd->prim >= (uint32)PRIM_START_ADR ) && (uint32)pd->prim < (uint32)PRIM_END_ADR";
        D_00215844 = D_00201790;
        D_0021583C = "../hahig/ps2/hlprim.h";
        D_00215840 = 663;
        func_00134B58("Beginを実行せずにプリミティブ追加を行いました。");
    }
    p = (u_long *)(pd->prim + pd->size);
    pd->size += 12;
    p[0] = D_00201750[0];
    p[1] = D_00201750[1];
    p[4] = (D_00201760[0] & ~0x7FFFUL) | (n & 0x7FFF);
    p[5] = D_00201760[1];
    for (i = 0; i < n; i++) {
        p[6] = (u_int)*col++;
        pd->col[pd->colcount++] = pd->size;
        pd->size += 2;
        p[7] = (u_int)((((unsigned short)pts[0] << 4) & 0xFFFF) | (((unsigned short)pts[1] << 20) & 0xFFFF0000)) | ((u_long)(u_int)pd->z << 32);
        pd->pos[pd->poscount++] = pd->size;
        pd->size += 2;
        pts += 2;
        p += 2;
    }
    if (!(pd->size * sizeof(uint32) < MAXPRIMBUF)) {
        D_00215848 = "pd->size*sizeof( uint32 ) < MAXPRIMBUF";
        D_00215844 = D_002017A8;
        D_0021583C = "../hahig/ps2/hlprim.h";
        D_00215840 = 689;
        func_00134B58("プリミティブバッファの空きが無くなりました。");
    }
    if (!(pd->colcount < MAXPOSCOUNT)) {
        D_00215848 = "pd->colcount < MAXPOSCOUNT";
        D_00215844 = D_002017A8;
        D_0021583C = "../hahig/ps2/hlprim.h";
        D_00215840 = 691;
        func_00134B58("座標バッファの空きが無くなりました。");
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", func_0012C528);
#endif

#ifdef NON_MATCHING /* as hhPrimAddFLines: register numbering only */
/* Flat triangles, n vertices (the hlftris.h inline, copied from the fan). */
void func_0012C7E8(HHObject *self, short *pts, int col, int n)
{
    HHPrim *pd;
    u_long *p;
    int i;

    if (!(n >= 3))
        func_001051D0(D_00201970, 60, D_00201770);
    pd = self->work;
    if (!(((uint32)pd->prim >= (uint32)PRIM_START_ADR ) && (uint32)pd->prim < (uint32)PRIM_END_ADR)) {
        D_00215848 = "((uint32)pd->prim >= (uint32)PRIM_START_ADR ) && (uint32)pd->prim < (uint32)PRIM_END_ADR";
        D_00215844 = D_00201790;
        D_0021583C = D_00201970;
        D_00215840 = 64;
        func_00134B58("Beginを実行せずにプリミティブ追加を行いました。");
    }
    p = (u_long *)(pd->prim + pd->size);
    p[0] = D_00201950[0];
    p[1] = D_00201950[1];
    p[2] = (u_int)col;
    pd->col[pd->colcount++] = pd->size + 4;
    p[3] = 1;
    p[4] = D_00201960[0];
    p[5] = D_00201960[1];
    pd->size += 12;
    ((sceGifTag *)&p[4])->NLOOP = n;
    for (i = 0; i < n; i++) {
        p[6 + i] = (u_int)((((unsigned short)pts[0] << 4) & 0xFFFF) | (((unsigned short)pts[1] << 20) & 0xFFFF0000)) | ((u_long)(u_int)pd->z << 32);
        pd->pos[pd->poscount++] = pd->size;
        pd->size += 2;
        pts += 2;
    }
    if (n & 1)
        pd->size += 2;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", func_0012C7E8);
#endif

extern const u_long D_00201890[2];                              /* hlglines.h GIF tag: GS PRIM */
extern const u_long D_002018A0[2];                              /* hlglines.h GIF tag: vertices (NLOOP set) */
extern const char D_002018B0[];                                 /* "../hahig/ps2/hlglines.h" */
extern const char D_002018C8[];                                 /* "n>=2 && \"頂点数が足りない\"" */

#ifdef NON_MATCHING /* registers as in hhPrimAddGTrifan: the vertex loop uses a copy of p, and the assert stores are scheduled around the call */
/* Gouraud line strip of n vertices (the hlglines.h inline; its tags and strings stay asm
 * rodata). */
void func_0012C9F8(HHObject *self, short *pts, int *col, int n)
{
    HHPrim *pd;
    u_long *p;
    int i;

    if (!(n >= 2))
        func_001051D0(D_002018B0, 58, D_002018C8);
    pd = self->work;
    if (!(((uint32)pd->prim >= (uint32)PRIM_START_ADR ) && (uint32)pd->prim < (uint32)PRIM_END_ADR)) {
        D_00215848 = "((uint32)pd->prim >= (uint32)PRIM_START_ADR ) && (uint32)pd->prim < (uint32)PRIM_END_ADR";
        D_00215844 = D_00201790;
        D_0021583C = D_002018B0;
        D_00215840 = 62;
        func_00134B58("Beginを実行せずにプリミティブ追加を行いました。");
    }
    p = (u_long *)(pd->prim + pd->size);
    pd->size += 12;
    p[0] = D_00201890[0];
    p[1] = D_00201890[1];
    p[4] = D_002018A0[0];
    p[5] = D_002018A0[1];
    ((sceGifTag *)&p[4])->NLOOP = n;
    for (i = 0; i < n; i++) {
        p[6] = (u_int)*col++;
        pd->col[pd->colcount++] = pd->size;
        pd->size += 2;
        p[7] = (u_int)((((unsigned short)pts[0] << 4) & 0xFFFF) | (((unsigned short)pts[1] << 20) & 0xFFFF0000)) | ((u_long)(u_int)pd->z << 32);
        pd->pos[pd->poscount++] = pd->size;
        pd->size += 2;
        pts += 2;
        p += 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", func_0012C9F8);
#endif

/* Gradient line. */
void func_0012CBF0(HHObject *self, short x0, short y0, short x1, short y1, int c0, int c1)
{
    short p[4];
    int col[2];

    p[0] = x0;
    p[1] = y0;
    p[2] = x1;
    col[0] = c0;
    p[3] = y1;
    col[1] = c1;
    func_0012C9F8(self, p, col, 2);
}

extern const u_long D_002018F0[2];                              /* hlflines.h GIF tag: A+D colour */
extern const u_long D_00201900[2];                              /* hlflines.h GIF tag: positions (NLOOP set) */
extern const char D_00201910[];                                 /* "../hahig/ps2/hlflines.h" */
extern const char D_00201928[];                                 /* "n>=2 && \"\"" */
extern const char D_00201938[];                                 /* "hhPrimAddFLines" */

#ifdef NON_MATCHING /* register numbering only: the original allocates one more temporary before the packet pointer */
/* Flat line strip of n vertices (the hlflines.h inline): one colour, then a position a
 * vertex, padded to a quadword. */
void hhPrimAddFLines(HHObject *self, short *pts, int col, int n)
{
    HHPrim *pd;
    u_long *p;
    int i;

    if (!(n >= 2))
        func_001051D0(D_00201910, 58, D_00201928);
    pd = self->work;
    if (!(((uint32)pd->prim >= (uint32)PRIM_START_ADR ) && (uint32)pd->prim < (uint32)PRIM_END_ADR)) {
        D_00215848 = "((uint32)pd->prim >= (uint32)PRIM_START_ADR ) && (uint32)pd->prim < (uint32)PRIM_END_ADR";
        D_00215844 = D_00201938;
        D_0021583C = D_00201910;
        D_00215840 = 62;
        func_00134B58("Beginを実行せずにプリミティブ追加を行いました。");
    }
    p = (u_long *)(pd->prim + pd->size);
    p[0] = D_002018F0[0];
    p[1] = D_002018F0[1];
    p[2] = (u_int)col;
    pd->col[pd->colcount++] = pd->size + 4;
    p[3] = 1;
    p[4] = D_00201900[0];
    p[5] = D_00201900[1];
    pd->size += 12;
    ((sceGifTag *)&p[4])->NLOOP = n;
    for (i = 0; i < n; i++) {
        p[6 + i] = (u_int)((((unsigned short)pts[0] << 4) & 0xFFFF) | (((unsigned short)pts[1] << 20) & 0xFFFF0000)) | ((u_long)(u_int)pd->z << 32);
        pd->pos[pd->poscount++] = pd->size;
        pd->size += 2;
        pts += 2;
    }
    if (n & 1)
        pd->size += 2;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", hhPrimAddFLines);
#endif

#ifdef NON_MATCHING /* one more saved register and different packet store scheduling */
void hhPrimAddFLine(HHObject *self, int x0, int y0, int x1, int y1, int col)
{
    hlPrimAddFLine(self->work, x0, y0, x1, y1, col);
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", hhPrimAddFLine);
#endif

#ifdef NON_MATCHING /* packet stores scheduled differently; the original spills &pd->colcount across the material calls */
void hhPrimAddTRect(HHObject *self, int uvset, short *rect, unsigned int col)
{
    hlPrimAddTRect(self->work, uvset, rect, col);
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", hhPrimAddTRect);
#endif

#ifdef NON_MATCHING /* as hhPrimAddTRect: packet stores and spills scheduled differently */
void hhPrimAddGTRect(HHObject *self, int uvset, short *rect, int *col)
{
    hlPrimAddGTRect(self->work, uvset, rect, col);
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", hhPrimAddGTRect);
#endif


void func_0012D7C8(void)
{
    func_00120FF8(HHPR_OBJTYPE, func_0012A718, func_0012A8B0);
    func_001191C0(&D_001D81F0, 0x12000);
    hhMemCommentSet(D_001D81F0, "Prim Temp");
    D_002C023C = func_00119868(0, sizeof(HHPrim));
    func_00119C70(D_002C023C, "Primitive");
}

void func_0012D848(void)
{
    func_00119CB8(D_002C023C);
    hhMemFreePtr(&D_001D81F0);
}

#ifdef NON_MATCHING /* as hhPrimAddTRect: packet stores and spills scheduled differently */
void func_0012D878(HHObject *self, int uvset, short *rect, unsigned int col)
{
    hlPrimAddDivTRect(self->work, uvset, rect, col);
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", func_0012D878);
#endif

void func_0012DBF0(HHObject *self, int z)
{
    HHPrim *pd = self->work;

    pd->z = z;
    pd->prio = self->drawprio;
}

extern int func_0013F768(void *p);                              /* GS environment changes into a packet */
extern int func_0013F7E8(void *p);                              /* GS environment reset into a packet */
extern const char D_00201830[];                                 /* "hhPrimAddDivTRect" (asm rodata) */

/* The range assert of these two names hhPrimAddDivTRect (copied code). */
#define HHPR_ASSERT_DIV(e, msg)                                                                   \
    if (!(e)) {                                                                                   \
        D_00215848 = #e;                                                                          \
        D_00215844 = D_00201830;                                                                  \
        D_0021583C = "hhprim.c";                                                                  \
        D_00215840 = __LINE__;                                                                    \
        func_00134B58 msg;                                                                        \
    }

/* Appends the pending GS environment changes to the open packet. */
void func_0012DC08(HHObject *self)
{
    HHPrim *pd = self->work;

#line 1265
    HHPR_ASSERT_DIV(((uint32)pd->prim >= (uint32)PRIM_START_ADR ) && (uint32)pd->prim < (uint32)PRIM_END_ADR, ("Beginを実行せずにプリミティブ追加を行いました。"));
    pd->size += func_0013F768(pd->prim + pd->size) * 4;
}

/* Appends the GS environment reset to the open packet. */
void func_0012DCC0(HHObject *self)
{
    HHPrim *pd = self->work;

#line 1277
    HHPR_ASSERT_DIV(((uint32)pd->prim >= (uint32)PRIM_START_ADR ) && (uint32)pd->prim < (uint32)PRIM_END_ADR, ("Beginを実行せずにプリミティブ追加を行いました。"));
    pd->size += func_0013F7E8(pd->prim + pd->size) * 4;
}

extern const u_long D_002019D0[2];                              /* hlgtrif.h GIF tag: GS PRIM */
extern const u_long D_002019E0[2];                              /* hlgtrif.h GIF tag: vertices (NLOOP set) */
extern const char D_002019F0[];                                 /* "../hahig/ps2/hlgtrif.h" */
extern const char D_00201A08[];                                 /* "hhPrimAddGTrifan" */

#ifdef NON_MATCHING /* registers: the original walks the vertices with a copy of p, and the assert's stores are scheduled around the call */
/* Gouraud triangle fan of n vertices (the hlgtrif.h inline; its tags and strings stay asm
 * rodata). */
void hhPrimAddGTrifan(HHObject *self, short *pts, int *col, int n)
{
    HHPrim *pd;
    u_long *p;
    int i;

    if (!(n >= 3))
        func_001051D0(D_002019F0, 60, D_00201770);
    pd = self->work;
    if (!(((uint32)pd->prim >= (uint32)PRIM_START_ADR ) && (uint32)pd->prim < (uint32)PRIM_END_ADR)) {
        D_00215848 = "((uint32)pd->prim >= (uint32)PRIM_START_ADR ) && (uint32)pd->prim < (uint32)PRIM_END_ADR";
        D_00215844 = D_00201A08;
        D_0021583C = D_002019F0;
        D_00215840 = 64;
        func_00134B58("Beginを実行せずにプリミティブ追加を行いました。");
    }
    p = (u_long *)(pd->prim + pd->size);
    pd->size += 12;
    p[0] = D_002019D0[0];
    p[1] = D_002019D0[1];
    p[4] = D_002019E0[0];
    p[5] = D_002019E0[1];
    ((sceGifTag *)&p[4])->NLOOP = n;
    for (i = 0; i < n; i++) {
        p[6] = (u_int)*col++;
        pd->col[pd->colcount++] = pd->size;
        pd->size += 2;
        p[7] = (u_int)((((unsigned short)pts[0] << 4) & 0xFFFF) | (((unsigned short)pts[1] << 20) & 0xFFFF0000)) | ((u_long)(u_int)pd->z << 32);
        pd->pos[pd->poscount++] = pd->size;
        pd->size += 2;
        pts += 2;
        p += 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", hhPrimAddGTrifan);
#endif

/* GIF DMA end handler: records the timer when the chain ends (tag ID end or refe). */
int func_0012DF70(void)
{
    int id;

    id = (*(volatile unsigned int *)0x10009000 >> 28) & 7;
    if (id == 7 || id == 4) {
        D_002C0248 = *(volatile int *)0x10000000 + D_002C0244 - D_002C0240;
    }
    __asm__ volatile("sync.l\n\tei");
    return -1;
}
