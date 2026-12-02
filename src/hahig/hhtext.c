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
    char pad18[6];
    short size;                 /* +0x1E character size */
    struct HHTextFont *font;    /* +0x20 */
} HHTextWork;

typedef struct HHTextFont {
    char pad0[0x20];
    unsigned char *info;        /* +0x20 font parameter block */
} HHTextFont;

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00131178);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00131408);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00131450);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00131768);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00131818);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhtext", D_002021D0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhtext", D_002021D8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00131858);

/* Track-handler lookup for text objects: none. */
int func_00131AF0(void)
{
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00131AF8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00131B70);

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

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00132938);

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

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00132BE8);

typedef struct { int pad0; int v; char pad1[8]; } TextEnt;          /* 16 bytes */
typedef struct {
    char pad0[20]; int color;                                        /* +20 */
    short pad1; short count;                                         /* +26 */
    char pad2[64 - 28];
    TextEnt ent[1];                                                  /* +64 */
} TextWork;
typedef struct { char pad0[228]; TextWork *work; } TextObj;
extern int func_00131818(TextObj *self, int color);

/* Set every cell's colour. The original re-reads self->work everywhere (found with the permuter). */
int func_00132C20(TextObj *self, int color)
{
    TextWork *w;   /* unused, but its presence matters for register allocation (permuter) */
    int i;
    for (i = 0; i < self->work->count; i++)
        (*(self->work->ent + i)).v = color;
    self->work->color = color;
    return func_00131818(self, color);
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhtext", func_00132C70);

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
