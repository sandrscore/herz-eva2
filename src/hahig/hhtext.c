#define EVA2_NO_HHMODEL /* header block is the warning only */
#include "common.h"
#include "hahig/hhobject.h"

typedef struct HHFontSet HHFontSet;

/* Text window work block (HHObject.work of a text object). */
typedef struct HHTextWork {
    char pad0[8];
    short char_w;               /* +0x08 cell advance */
    short char_h;               /* +0x0A line advance */
    char padC[4];
    int i10;                    /* +0x10 */
    union {
        int i14;                /* +0x14 */
        unsigned char rgb[4];   /* +0x14 colour, +0x17 alpha */
    } col;
    char pad18[2];
    short nline;                /* +0x1A lines (or characters) placed */
    short ndrawn;               /* +0x1C of those, already in the primitive */
    short size;                 /* +0x1E character size */
    struct HHTextFont *font;    /* +0x20 */
    HHObject *prim;             /* +0x24 sprite primitive object */
    int i28;
    void (*prim_draw)(HHObject *obj, void *work);  /* +0x2C */
    HHObject *back;             /* +0x30 optional background object */
    void (*back_draw)(HHObject *obj, void *work);  /* +0x34 */
    char pad38[8];
    struct {
        char pad0[4];
        int col;                /* +0x04 colour (RGBA bytes) */
        char pad8[8];
    } line[1];                  /* +0x40 */
} HHTextWork;

typedef struct HHTextFont {
    char pad0[0x20];
    unsigned char *info;        /* +0x20 font parameter block */
} HHTextFont;

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00131178);

extern unsigned char *func_00148ED0(void);

/* Next 32-bit little-endian word from the current stream. */
int func_00131408(void)
{
    unsigned char *p = func_00148ED0();

    return p[3] << 24 | p[2] << 16 | p[1] << 8 | p[0];
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00131450);

extern void *func_00116D00(void *font);                        /* current font texture */
extern void func_00133F08(void *mat, void *tex);                /* material texture set */
extern void hhObjectDrawPrioSet(void *obj, int prio);
extern void func_0012B7A0(HHObject *prim);                      /* primitive begin */
extern void func_0012B4A8(HHObject *prim);                      /* primitive end */
extern void func_0012B458(HHObject *prim);                      /* primitive reset */
void func_00131450(HHObject *self, int i);

/* Add the characters placed since the last refresh to the sprite primitive. */
void func_00131768(HHObject *self)
{
    HHTextWork *w = self->work;
    int i;

    if (w->ndrawn < w->nline) {
        func_00133F08(*(void **)w->prim->work, func_00116D00(w->font));
        hhObjectDrawPrioSet(w->prim, self->drawprio);
        func_0012B7A0(w->prim);
        for (i = w->ndrawn; i < w->nline; i++)
            func_00131450(self, i);
        func_0012B4A8(w->prim);
        w->ndrawn = w->nline;
    }
}

/* Rebuild the sprite primitive from all placed characters. */
void func_00131818(HHObject *self)
{
    HHTextWork *w = self->work;

    func_0012B458(w->prim);
    w->ndrawn = 0;
    func_00131768(self);
}

INCLUDE_RODATA("asm/nonmatchings/hahig/hhtext", D_002021D0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhtext", D_002021D8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00131858);

/* Track-handler lookup for text objects: none. */
int func_00131AF0(void)
{
    return 0;
}

/* Draw callback. */
void func_00131AF8(HHObject *self, HHTextWork *w)
{
    if (w->nline != 0) {
        func_00131768(self);
        func_00133F08(*(void **)w->prim->work, func_00116D00(w->font));
        w->prim_draw(w->prim, w->prim->work);
    }
    if (w->back != 0)
        w->back_draw(w->back, w->back->work);
}

extern void hhObjectDestroy(HHObject *obj);
void hhTextCls(HHObject *self);
extern void func_0014A530(void *p);                             /* free */

/* Free callback. */
void func_00131B70(HHObject *self, HHTextWork *w)
{
    hhObjectDestroy(w->prim);
    hhTextCls(self);
    if (w->back != 0)
        hhObjectDestroy(w->back);
    func_0014A530(w);
}

extern int D_002C06C4;

void func_00131BC8(int v)
{
    D_002C06C4 = v;
}

int func_00131BD8(void)
{
    return D_002C06C4;
}

INCLUDE_RODATA("asm/nonmatchings/hahig/hhtext", D_00202200);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhtext", D_00202210);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhtext", D_00202218);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", hhTextLinkTexAdd);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhtext", D_00202250);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", hhTextPutc);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhtext", D_00202288);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", hhTextPuts);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhtext", D_002022B8);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhtext", jtbl_002022E0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", hhTextPrintf);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00132288);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00132330);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", hhTextAddCR);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", hhTextCls);

extern void func_00132968(HHObject *self, int a, int b, int c);

/* func_00132968 on the default text object. */
void func_00132938(int a, int b, int c)
{
    func_00132968((HHObject *)D_002C06C4, a, b, c);
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00132968);

void func_00132B30(void) {
}

extern void func_00120FF8(int type, void *msg, void *lookup);  /* register object class */
int func_00131858(HHObject *self, int msg, void *data);

/* Register the text object class ('TX'). */
void func_00132B38(void)
{
    func_00120FF8(0x5854, func_00131858, func_00131AF0);
}

void func_00132B60(HHObject *self, int v)
{
    ((HHTextWork *)self->work)->i10 = v;
}

/* Grey level for the text colour. */
void func_00132B70(HHObject *self, int v)
{
    HHTextWork *w = self->work;

    w->col.rgb[2] = v;
    w->col.rgb[1] = v;
    w->col.rgb[0] = v;
}

/* Text opacity: 0 opaque .. 256 clear (alpha 0x80 .. 0). */
void func_00132B88(HHObject *self, int v)
{
    ((HHTextWork *)self->work)->col.rgb[3] = (0x100 - v) >> 1;
}

/* Character and line advance in units of the font cell. */
void func_00132BA0(HHObject *self, int x, int y)
{
    HHTextWork *w = self->work;

    w->char_w = w->font->info[6] * x;
    w->char_h = w->size * y;
}

void func_00132BC8(HHObject *self, int v)
{
    ((HHTextWork *)self->work)->col.i14 = v;
}

int func_00132BD8(HHObject *self)
{
    return ((HHTextWork *)self->work)->size;
}

/* Clear and set the character size. */
void func_00132BE8(HHObject *self, int size)
{
    hhTextCls(self);
    ((HHTextWork *)self->work)->size = size;
}

/* Set every placed character's colour and the text colour. The original re-reads
 * self->work everywhere (found with the permuter). */
void func_00132C20(HHObject *self, int color)
{
    HHTextWork *w;   /* unused, but its presence matters for register allocation (permuter) */
    int i;

    for (i = 0; i < ((HHTextWork *)self->work)->nline; i++)
        (*(((HHTextWork *)self->work)->line + i)).col = color;
    ((HHTextWork *)self->work)->col.i14 = color;
    func_00131818(self);
}

/* Grey level for the text colour, applied to every placed character too. */
void func_00132C70(HHObject *self, int v)
{
    HHTextWork *w = self->work;
    int i;

    /* The original addresses each character's colour as the header colour of a work block
     * starting one record earlier (base +0x30, offset +0x14). */
    for (i = 0; i < ((HHTextWork *)self->work)->nline; i++) {
        ((HHTextWork *)&w->line[i - 1])->col.rgb[2] = v;
        ((HHTextWork *)&w->line[i - 1])->col.rgb[1] = v;
        ((HHTextWork *)&w->line[i - 1])->col.rgb[0] = v;
    }
    w->col.rgb[2] = v;
    w->col.rgb[1] = v;
    w->col.rgb[0] = v;
    func_00131818(self);
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00132CD0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00132DC8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00132EC8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00133068);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_001331C8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_001331F0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00133230);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00133318);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_001333D8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00133690);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_001337C0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_001337D8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_001337F0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00133818);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00133840);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00133878);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00133898);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_001339E0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00133B80);

void func_00133C08(void) {
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00133C10);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00133C78);

void func_00133CB8(void) {
}

void func_00133CC0(void) {
}

void func_00133CC8(void) {
}
