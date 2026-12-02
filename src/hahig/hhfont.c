#define EVA2_NO_HHMODEL /* header block is the warning only */
#include "common.h"
#include "hahig/hhobject.h"

/* Glyph table entry: character code, advance width, image. */
typedef struct HHFontGlyph {
    unsigned short code;
    unsigned short width;
    void *image;
} HHFontGlyph;

/* Font (0x30 bytes). */
typedef struct HHFontSet {
    int i0;
    void *tex;                  /* +0x04 font texture */
    int a8;
    int aC[2];
    char pad14[0xC];
    unsigned char *info;        /* +0x20 10-byte parameter block */
    int i24;
    int count;                  /* +0x28 glyph count */
    HHFontGlyph *glyphs;        /* +0x2C */
} HHFontSet;
typedef HHFontSet HHFont;

extern void func_00130728(void *tex);                           /* texture release */
extern void *func_001191C0(void **adi, int size);               /* hhMemAlloc into *adi */
void hhMemFreePtr(void **adi);
void hhMemCommentSet(void *p, const char *comment);
extern const char D_001FF378[];


/* (Re)allocate the font's parameter block. */
void func_00115D78(HHFont *self, int a, int b, int c, int d)
{
    if (self->info != 0)
        hhMemFreePtr((void **)&self->info);
    func_001191C0((void **)&self->info, 10);
    hhMemCommentSet(self->info, D_001FF378);
    self->info[6] = a;
    self->info[7] = b;
    self->info[4] = c;
    self->info[5] = d;
}

INCLUDE_RODATA("asm/nonmatchings/hahig/hhfont", D_001FF378);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_00115E20);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_00116068);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_00116180);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", FontLinkTex);


/* Find a glyph by character code: returns its image and stores its width, or returns 0. */
void *func_001165A8(HHFontSet *font, int code, int *width)
{
    HHFontGlyph *g;
    int i;

    for (i = 0; i < font->count; i++) {
        g = &font->glyphs[i];
        if (g->code == code) {
            *width = g->width;
            return g->image;
        }
    }
    return 0;
}

/* Remove the glyph with this code (the last glyph takes its slot). */
void func_001165F8(HHFontSet *font, int code)
{
    int i, n;

    for (i = 0; i < font->count; i++) {
        if (font->glyphs[i].code == code) {
            func_00130728(font->glyphs[i].image);
            n = font->count - 1;
            if (i != n)
                font->glyphs[i] = font->glyphs[font->count - 1];
            font->count = n;
            return;
        }
    }
}

/* Release every glyph image. */
void func_001166A0(HHFontSet *font)
{
    int i;

    for (i = 0; i < font->count; i++)
        func_00130728(font->glyphs[i].image);
    font->count = 0;
}

extern HHObject *func_001171F8(void (*func)(HHObject *, void *), void (*free_func)(HHObject *, void *), void *work);
extern void func_00115C88(HHObject *self, void *work);

/* Attach a font set to a new font object. */
void func_00116708(HHFontSet *font)
{
    func_001171F8(func_00115C88, 0, font);
    font->i24 = 0;
}

HHFontSet *func_00116920(void);
int hhFontLoadByID(HHFontSet *font, int id);
int hhFontLoadByName(HHFontSet *font, const char *name);

HHFontSet *func_00116740(int id)
{
    HHFontSet *font = func_00116920();

    hhFontLoadByID(font, id);
    return font;
}

HHFontSet *func_00116780(const char *name)
{
    HHFontSet *font = func_00116920();

    hhFontLoadByName(font, name);
    return font;
}

INCLUDE_RODATA("asm/nonmatchings/hahig/hhfont", D_001FF3E0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhfont", D_001FF3F8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", hhFontLoadByID);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", hhFontLoadByName);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_00116920);

void func_00116980(void) {
}

void func_00116988(void) {
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", hhFontCharMake);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhfont", D_001FF4F0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhfont", D_001FF518);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhfont", D_001FF540);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhfont", D_001FF550);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", hhFontCharFree);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_00116D00);

extern void  func_00115D78(HHFont *self, int a, int b, int c, int d);
extern void *func_00130BF8(int a, int b);

void func_00116E98(HHFont *self, int name, int a, int b, int c)
{
    if (self->tex)
        func_00130728(self->tex);
    func_00115D78(self, a, b, c, 0);
    self->tex = func_00130BF8(name, 1);
}

extern void *func_00130A98(int id, int a);

/* As func_00116E98, with the texture loaded by ID. */
void func_00116F28(HHFont *self, int id, int a, int b, int c)
{
    if (self->tex)
        func_00130728(self->tex);
    func_00115D78(self, a, b, c, 0);
    self->tex = func_00130A98(id, 1);
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_00116FB8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_001170D0);

void func_001171E8(void) {
}

void func_001171F0(void) {
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_001171F8);

void hhObjectUpdatePrioSet(HHObject *self, unsigned int prio);

HHObject *func_00117268(void (*func)(HHObject *, void *), void (*free_func)(HHObject *, void *), void *work)
{
    HHObject *o = func_001171F8(func, free_func, work);

    hhObjectUpdatePrioSet(o, 0xC0);
    return o;
}

void hhObjectDestroy(HHObject *self);

void func_001172A0(HHObject *self)
{
    hhObjectDestroy(self);
}

void func_001172B8(HHObject *self)
{
    self->flags |= 0x1000;
}

void func_001172C8(HHObject *self)
{
    self->flags &= ~0x1000;
}

int func_001172E0(void)
{
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_001172E8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_001173B8);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_001174D0);

INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_001176C0);

typedef void (*HHFontTrackFunc)(HHObject *self, int type, void *key);
void func_001172E8(HHObject *self, int type, void *key);
void func_001173B8(HHObject *self, int type, void *key);
void func_001174D0(HHObject *self, int type, void *key);

/* Track-handler lookup for font objects (motion track types 0x2D, 0x23, 0x35). */
HHFontTrackFunc func_00117888(int type)
{
    if (type == 0x2D)
        return func_001172E8;
    if (type == 0x23)
        return func_001173B8;
    if (type == 0x35)
        return func_001174D0;
    return 0;
}
