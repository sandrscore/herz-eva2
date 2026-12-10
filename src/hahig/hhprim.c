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
    int i10, i14;
    int i18;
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
extern void func_0012A5C8(HHObject *self);                      /* depth bias from the draw priority */
extern void func_0012A5F0(HHObject *self);

HHObject *hhPrimCreate(int prio);
void func_0012A8B8(HHObject *self, HHPrim *pd);
void func_0012B410(HHObject *self, HHPrim *pd);
void func_0012B458(HHObject *self);
void func_0012B4A8(HHObject *self);
void func_0012B7A0(HHObject *self);
void hhPrimAddGRect(HHObject *self, short *rect, int *col);
void hhPrimAddFLine(HHObject *self, short x0, short y0, short x1, short y1, int col);
void hhPrimAddFLines(HHObject *self, short *pts, int col, int n);
void func_0012C9F8(HHObject *self, short *pts, int *col, int n);
extern const char D_00201608[];     /* "Beginを実行せずにプリミティブ追加を行いました。" (first used by the hlprim.h inlines) */

#define PRIM_START_ADR D_001D81F0
#define PRIM_END_ADR (D_001D81F0 + 0x10000)
#define PRIM_POS_ADR (D_001D81F0 + 0x10000)
#define PRIM_COL_ADR (D_001D81F0 + 0x11000)
typedef unsigned int uint32;

__asm__(".section .rodata\n\t.align 4\n\t.previous");
INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201570);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201580);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002015E0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002015F0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201608);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201638);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201660);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201670);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002016A0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002016C0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002016F0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201700);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201710);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201720);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201730);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201740);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201750);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201760);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201770);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201790);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002017A8);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002017C0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002017D0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002017E0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002017F0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201800);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201810);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201820);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201830);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201848);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201860);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201870);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201880);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201890);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002018A0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002018B0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002018C8);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002018F0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201900);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201910);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201928);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201938);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201950);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201960);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201970);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201990);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002019A0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002019B0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002019D0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002019E0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_002019F0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhprim", D_00201A08);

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

INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", func_0012A8B8);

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
    HHPR_ASSERT_STMT(((uint32)spd->prim >= (uint32)PRIM_START_ADR ) && (uint32)spd->prim < (uint32)PRIM_END_ADR, (D_00201608));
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
    pd->i18 = 0;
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

INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", hhPrimAddGRect);

INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", hhPrimAddFRect);

INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", hhPrimAddFTri);

INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", func_0012C318);

INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", func_0012C528);

INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", func_0012C7E8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", func_0012C9F8);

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

INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", hhPrimAddFLines);

INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", hhPrimAddFLine);

INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", hhPrimAddTRect);

INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", hhPrimAddGTRect);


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

INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", func_0012D878);

void func_0012DBF0(HHObject *self, int z)
{
    HHPrim *pd = self->work;

    pd->z = z;
    pd->prio = self->drawprio;
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", func_0012DC08);

INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", func_0012DCC0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhprim", hhPrimAddGTrifan);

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
