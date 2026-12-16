#define EVA2_NO_HHMODEL /* header block is the warning only */
#include "common.h"
#include "hahig/hhobject.h"

/* Glyph table entry: character code, advance width, image. */
typedef struct HHFontGlyph {
    unsigned short code;
    unsigned short width;
    void *image;
} HHFontGlyph;

/* Character slot: reference counted (refcount at +2). */
typedef struct HHFontChar {
    unsigned short i0;          /* character code (0xFFFF: unused) */
    short refcount;
} HHFontChar;

/* Font (0x30 bytes). */
typedef struct HHFontSet {
    HHFontChar *fchar;          /* +0x00 */
    void *tex[2];               /* +0x04 font texture */
    int aC[2];                  /* +0x0C texture dirty (per buffer) */
    int i14;
    int nchar;                  /* +0x18 character cells per texture */
    unsigned char *chardata;    /* +0x1C glyph images after the code map */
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
extern const char D_001FF3E0[];                                 /* "../hahig/hhfont.c" */

/* HH_ASSERTMSG with the file name as a symbol: its first user (FontLinkTex) is still asm. */
#define HHFONT_ASSERT_FN(e, fn, msg)                                                             \
    ((e) ? 0 : (D_00215848 = #e, D_00215844 = fn, D_0021583C = D_001FF3E0,                      \
                D_00215840 = __LINE__, func_00134B58 msg))
#define HHFONT_ASSERT_S(e, es, msg)                                                              \
    ((e) ? 0 : (D_00215848 = es, D_00215844 = __FUNCTION__, D_0021583C = D_001FF3E0,             \
                D_00215840 = __LINE__, func_00134B58 msg))
#define HHFONT_ASSERT(e, msg)                                                                    \
    ((e) ? 0 : (D_00215848 = #e, D_00215844 = __FUNCTION__, D_0021583C = D_001FF3E0,            \
                D_00215840 = __LINE__, func_00134B58 msg))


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

extern int hhFileSizeGet(int fh);
extern int func_001143F0(int fh, void *dst, int size);         /* read an open file */
extern void *func_001306D8(void);                               /* texture create */
extern void func_00130E38(void *tex, int w, int h, int psm);    /* texture image setup */
extern int *func_00130EE8(void *tex);                           /* texture CLUT */
extern void func_00130D48(void *tex, int n);                    /* texture cell count */
extern void func_00130DC8(void *tex, int i, int x, int y, int w, int h); /* texture cell rect */

/* Read a font file. Double-buffered fonts (info[5] == 1) build two 256x512 cell textures;
 * others load their texture by the ID that follows the code map. */
void func_00115E20(HHFontSet *self, int fh)
{
    unsigned char *info;
    unsigned short *id;
    int k, i;
    int width;

    if (self->info != 0)
        hhMemFreePtr((void **)&self->info);
    func_001191C0((void **)&self->info, hhFileSizeGet(fh));
    hhMemCommentSet(self->info, D_001FF378);
    func_001143F0(fh, self->info, 0);
    if (self->info[5] == 1) {
        self->nchar = (0x100 / self->info[6]) * (0x200 / self->info[7]);
        func_001191C0((void **)&self->fchar, self->nchar * 4);
        hhMemCommentSet(self->info, "Font Char Buffer");
        for (k = 0; k < 2; k++) {
            int *clut;

            self->tex[k] = func_001306D8();
            func_00130E38(self->tex[k], 0x100, 0x200, 0x14);
            clut = func_00130EE8(self->tex[k]);
            clut[0] = 0;
            clut[15] = 0x80808080;
            func_00130D48(self->tex[k], self->nchar);
            for (i = 0; i < self->nchar; i++) {
                self->fchar[i].refcount = 0;
                self->fchar[i].i0 = -1;
                width = 0x100;
                func_00130DC8(self->tex[k], i, i % (width / self->info[6]) * self->info[6],
                              i / (width / self->info[7]) * self->info[7], self->info[6] - 1, self->info[7] - 1);
            }
        }
        info = self->info;
        self->chardata = info + *(unsigned short *)(info + 8) * 4 + 10;
    } else {
        info = self->info;
        id = (unsigned short *)(info + *(unsigned short *)(info + 8) * 4 + 10);
        self->tex[0] = func_00130A98(id[0] | (id[1] << 16), 1);
    }
}

/* Shift-JIS range: codes lo..hi-1 map to glyphs from base * 32 (low byte 0x40..0xFC). */
typedef struct HHSjisRange {
    unsigned short lo;
    unsigned short hi;
    unsigned short base;
} HHSjisRange;

extern unsigned short D_001D7DD0[];                             /* half-width kana remap */
extern HHSjisRange D_001D7DB0[5];

typedef struct HHFontMap {
    unsigned short code;
    unsigned short index;
} HHFontMap;

#ifdef NON_MATCHING /* map loop: the original computes i*4 in the loop and adds the map base on the found path (ours keeps &map[i] as a reduced giv) */
/* Glyph index for a character code; unknown codes fall back to 0x81A1. */
int func_00116068(HHFontSet *font, unsigned short code)
{
    unsigned char *info = font->info;
    HHFontMap *map;
    HHSjisRange *r;
    int i, n, d;

    if ((unsigned short)(code - 0xA0) < 0x40)
        code = D_001D7DD0[code];
    n = *(unsigned short *)(info + 8);
    map = (HHFontMap *)(info + 0xA);
    for (i = 0; i < n; i++) {
        if (code == map[i].code)
            goto found;
    }
    for (;;) {
        for (r = D_001D7DB0; r < D_001D7DB0 + 5; r++) {
            if (code < r->lo) {
                do { } while (0);
                break;
            }
            if (code < r->hi)
                goto range;
        }
        code = 0x81A1;
    }
found:
    return map[i].index;
range:
    d = code - r->lo;
    return r->base * 32 + d - (d + 0x40) / 256 * 64;
}
#else
INCLUDE_ASM("asm/nonmatchings/hahig/hhfont", func_00116068);
#endif

extern int D_00215828;                                          /* frame parity (0/1) */
extern void *func_00130ED8(void *tex);                          /* texture image data */
extern void func_00130A80(void *tex);                           /* texture upload */

typedef struct HHFontImage {
    char data[0x10000];
} HHFontImage;

/* Draw glyph `glyph` (1 bit per pixel) into cell `cell` of the current font texture
 * (4 bits per pixel, 128 bytes per row), then upload it and mark the other buffer dirty. */
void func_00116180(HHFontSet *self, int cell, int glyph)
{
    unsigned char *dst, *src;
    int col, row;
    unsigned int mask;
    int x, y, pitch, width, height;
#ifdef __R5900__
    register unsigned char *dims __asm__("$7");
#else
    unsigned char *dims;
#endif
    unsigned char *info;

    if (self->aC[D_00215828])
        *(HHFontImage *)func_00130ED8(self->tex[D_00215828]) =
            *(HHFontImage *)func_00130ED8(self->tex[1 - D_00215828]);
    row = cell / (0x100 / self->info[6]);
    col = cell % (0x100 / self->info[6]);
    dst = func_00130ED8(self->tex[D_00215828]);
    pitch = 128;
    info = self->info;
    dims = info;
    src = self->chardata + glyph * ((dims[6] * dims[7] + 7) >> 3);
    dst += (row * dims[7] << 7) + col * dims[6] / 2;
    mask = 0x80;
    height = dims[7];
    for (y = 0; y < height;) {
        if (dims[6]) {
            x = 0;
            do {
#ifdef __R5900__
                register int v __asm__("$4") = 0xF;
#else
                int v = 0xF;
#endif
                int bit;

                if (!(*src & mask))
                    v = 0;
                mask >>= 1;
                bit = *src & mask;
                if (!bit)
                    v = (unsigned char)v;
                else
                    v |= 0xF0;
                mask >>= 1;
                if (mask == 0) {
                    src++;
                    mask = 0x80;
                }
                *dst++ = v;
                info = self->info;
            } while ((x += 2) < info[6]);
        }
#ifdef __R5900__
        /* Reload the dimensions after writing the row. */
        __asm__ volatile ("" : "+r"(info));
#endif
        width = info[6];
        dims = info;
        height = dims[7];
        y++;
        width = pitch - (unsigned int)width / 2;
        dst += width;
    }
    func_00130A80(self->tex[D_00215828]);
    self->aC[D_00215828] = 0;
    self->aC[1 - D_00215828] = 1;
}

#define FONTLINKTEXMAX 64
extern const char D_001FF3F8[];
extern void func_001306C0(void *tex);                           /* texture add reference */

/* hhFontLinkTexSet: bind a texture as the glyph for a character code (replacing an old one). */
void FontLinkTex(HHFontSet *self, int code, void *tex, int width)
{
    int ltid, i;

    if (self->glyphs == 0) {
        func_001191C0((void **)&self->glyphs, 0x200);
        hhMemCommentSet(self->glyphs, "FontLinkTex");
        self->count = 0;
    }
    ltid = self->count;
    for (i = 0; i < ltid; i++) {
        if (self->glyphs[i].code == code) {
            func_00130728(self->glyphs[i].image);
            ltid = i;
            break;
        }
    }
#line 337
    HHFONT_ASSERT_FN(ltid < FONTLINKTEXMAX, "hhFontLinkTexSet", (D_001FF3F8, FONTLINKTEXMAX));
    self->glyphs[ltid].code = code;
    self->glyphs[ltid].image = tex;
    func_001306C0(tex);
    self->glyphs[ltid].width = width;
    if (ltid == self->count)
        self->count = ltid + 1;
}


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
void hhFontLoadByID(HHFontSet *font, int id);
void hhFontLoadByName(HHFontSet *font, const char *name);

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

extern int func_00114680(const char *name);                     /* file open by name */
extern int func_00114700(int id);                               /* file open by ID */
extern void hhFileClose(int fh);
void func_00115E20(HHFontSet *font, int fh);

void hhFontLoadByID(HHFontSet *self, int id)
{
    int fh = func_00114700((id & 0xFFFFFF) | 0x13000000);

#line 473
    HHFONT_ASSERT(fh != -1, ("指定したフォントID=%xが見つかりません。", id));
    func_00115E20(self, fh);
    hhFileClose(fh);
}

void hhFontLoadByName(HHFontSet *self, const char *name)
{
    int f = func_00114680(name);

#line 491
    HHFONT_ASSERT(f != -1, ("指定したフォント%sが見つかりません。", name));
    func_00115E20(self, f);
    hhFileClose(f);
}

extern void *func_0014A420(int size);                           /* packet buffer allocation */

/* Allocate an empty font. */
HHFontSet *func_00116920(void)
{
    HHFontSet *font = func_0014A420(sizeof(HHFontSet));
    int i;

    font->fchar = 0;
    font->info = 0;
    for (i = 0; i < 2; i++) {
        font->tex[i] = 0;
        font->aC[i] = 0;
    }
    font->glyphs = 0;
    font->count = 0;
    return font;
}

void func_00116980(void) {
}

void func_00116988(void) {
}

extern const char D_001FF4F0[];                                 /* bad reference count */
extern const char D_001FF518[];                                 /* buffer dump line */
extern const char D_001FF540[];                                 /* "freeidx != -1" */
extern const char D_001FF550[];                                 /* buffer full */
extern int D_001D7FD0;                                          /* last allocated cell */
extern int func_001433A8(const char *fmt, ...);                 /* printf */
int func_00116068(HHFontSet *font, unsigned short code);
void func_00116180(HHFontSet *self, int cell, int glyph);

/* Glyph cell for a character code. Double-buffered fonts share a cell per code (reference
 * counted) and draw new codes into the next free cell; fixed fonts map digits or ASCII. */
int hhFontCharMake(HHFontSet *self, unsigned short code)
{
    int i, freeidx;

    if (self->info[5] == 1) {
        freeidx = -1;
        for (i = 0; i < self->nchar; i++) {
            if (self->fchar[i].i0 == code) {
#line 568
                HHFONT_ASSERT(self->fchar[i].refcount >= 0, (D_001FF4F0, self->fchar[i].refcount));
                self->fchar[i].refcount++;
                return i;
            }
        }
        for (i = 0; i < self->nchar; i++) {
            int j = (i + D_001D7FD0 + 1) % self->nchar;

            if (freeidx == -1 && self->fchar[j].refcount == 0) {
                freeidx = j;
                D_001D7FD0 = j;
                break;
            }
        }
        if (freeidx < 0) {
            for (i = 0; i < self->nchar; i++) {
                char s[3];

                if (self->fchar[i].i0 > 0x100) {
                    s[0] = self->fchar[i].i0 >> 8;
                    s[1] = self->fchar[i].i0;
                    s[2] = 0;
                } else {
                    s[0] = self->fchar[i].i0;
                    s[1] = 0;
                }
                func_001433A8(D_001FF518, i, self->nchar, s, self->fchar[i].refcount);
            }
        }
#line 605
        HHFONT_ASSERT_S(freeidx != -1, D_001FF540, (D_001FF550));
        func_00116180(self, freeidx, func_00116068(self, code));
        self->fchar[freeidx].i0 = code;
        self->fchar[freeidx].refcount = 1;
        return freeidx;
    }
    if (self->info[4] == 3) {
        if (code >= '0' && code <= '9')
            return code - '0';
        return 10;
    }
    return code - ' ';
}

INCLUDE_RODATA("asm/nonmatchings/hahig/hhfont", D_001FF4F0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhfont", D_001FF518);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhfont", D_001FF540);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhfont", D_001FF550);


/* Drop a reference to a character slot (reference-counted fonts only). */
void hhFontCharFree(HHFontSet *self, int idx)
{
    if (self->info[5] == 1) {
#line 635
        HHFONT_ASSERT(self->fchar[idx].refcount >= 0, (D_001FF4F0, self->fchar[idx].refcount));
        self->fchar[idx].refcount--;
    }
}


/* Current font texture. Double-buffered fonts (info[5] == 1) first refresh a dirty buffer
 * from the other one and upload it. */
void *func_00116D00(HHFontSet *self)
{
    if (self->info[5] == 1) {
        if (self->aC[D_00215828]) {
            HHFontImage *dst = func_00130ED8(self->tex[D_00215828]);

            *dst = *(HHFontImage *)func_00130ED8(self->tex[1 - D_00215828]);
            self->aC[D_00215828] = 0;
            func_00130A80(self->tex[D_00215828]);
        }
        return self->tex[D_00215828];
    }
    return self->tex[0];
}

extern void  func_00115D78(HHFont *self, int a, int b, int c, int d);
extern void *func_00130BF8(int a, int b);

void func_00116E98(HHFont *self, int name, int a, int b, int c)
{
    if (self->tex[0])
        func_00130728(self->tex[0]);
    func_00115D78(self, a, b, c, 0);
    self->tex[0] = func_00130BF8(name, 1);
}

extern void *func_00130A98(int id, int a);

/* As func_00116E98, with the texture loaded by ID. */
void func_00116F28(HHFont *self, int id, int a, int b, int c)
{
    if (self->tex[0])
        func_00130728(self->tex[0]);
    func_00115D78(self, a, b, c, 0);
    self->tex[0] = func_00130A98(id, 1);
}

/* Texture header: sub-image count at +0x28. */
typedef struct HHTexture {
    char pad[0x28];
    int count;
} HHTexture;

extern int func_00130DE8(void *tex, int i);
extern int func_00130E10(void *tex, int i);
extern void func_00130FC0(void *tex, short *info, int i);
extern void *func_00130BF8(int a, int b);
extern void *func_00130A98(int id, int a);

/* Load the font texture by name; the parameter block records whether the sub-images differ. */
void func_00116FB8(HHFont *self, int name)
{
    short info[8];
    int i, varied, a, b;

    if (self->tex[0])
        func_00130728(self->tex[0]);
    i = 1;
    varied = 0;
    self->tex[0] = func_00130BF8(name, 1);
    a = func_00130DE8(self->tex[0], 0);
    b = func_00130E10(self->tex[0], 0);
    for (; i < ((HHTexture *)self->tex[0])->count; i++) {
        if (a != func_00130DE8(self->tex[0], i) || b != func_00130E10(self->tex[0], i)) {
            varied = 1;
            break;
        }
    }
    func_00130FC0(self->tex[0], info, 0);
    if (varied)
        func_00115D78(self, info[2], info[3], 3, 2);
    else
        func_00115D78(self, info[2], info[3], 3, 0);
}

/* As func_00116FB8, by ID. */
void func_001170D0(HHFont *self, int id)
{
    short info[8];
    int i, varied, a, b;

    if (self->tex[0])
        func_00130728(self->tex[0]);
    i = 1;
    varied = 0;
    self->tex[0] = func_00130A98(id, 1);
    a = func_00130DE8(self->tex[0], 0);
    b = func_00130E10(self->tex[0], 0);
    for (; i < ((HHTexture *)self->tex[0])->count; i++) {
        if (a != func_00130DE8(self->tex[0], i) || b != func_00130E10(self->tex[0], i)) {
            varied = 1;
            break;
        }
    }
    func_00130FC0(self->tex[0], info, 0);
    if (varied)
        func_00115D78(self, info[2], info[3], 3, 2);
    else
        func_00115D78(self, info[2], info[3], 3, 0);
}

void func_001171E8(void) {
}

void func_001171F0(void) {
}

HHObject *hhObjectCreate(void);
void func_00122880(HHObject *self, void (*on)(HHObject *, void *));

/* Create a font object ('BJ'). */
HHObject *func_001171F8(void (*func)(HHObject *, void *), void (*free_func)(HHObject *, void *), void *work)
{
    HHObject *o = hhObjectCreate();

    o->objtype = 0x4A42;
    func_00122880(o, func);
    o->free_func = free_func;
    o->userparam = work;
    o->work = work;
    return o;
}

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

void hhLightDirectionSet(HHObject *self, float *dir);
void hhLightColorSet(HHObject *self, float *col);

typedef struct HHVec3P {
    float x, y, z;
} __attribute__((packed)) HHVec3P;

/* Light direction key (14 bytes, unaligned vector). */
typedef struct HHDirKey {
    short frame;
    HHVec3P dir;
} HHDirKey;

typedef struct HHColVal {
    unsigned short rg;      /* red in the low byte, green in the high byte */
    unsigned char b;
} HHColVal;

/* Light colour key (6 bytes). */
typedef struct HHColKey {
    short frame;
    HHColVal color;
} HHColKey;

/* The seek-back store goes through a union; the forward store is plain, so loop.c can hoist the frame and clip loads (the copies before the loop). */
typedef union HHDirKeyCursor { HHDirKey *k; void *v; } HHDirKeyCursor;

/* Track 0x2D: light direction (step keys). */
void func_001172E8(HHObject *self, int type, HHDirKey **keyp)
{
    HHDirKeyCursor *cursor = (HHDirKeyCursor *)keyp;
    HHDirKey *k = cursor->k;
    HHMotionData *m = self->motion;
    int frame = m->frame.part.whole;
    HHDirKey *p, *q;
    int next, f;
    short nx;
    HHVec3P dir;

    q = k;
    if (frame < k->frame) {
        do {
            p = q - 1;
            q = p;
        } while (m->frame.part.whole < p->frame);
        k = p;
        cursor->k = k;
    }
    {
        HHDirKey *s = k, *t;        /* the forward loop's own key copy, made before the tests */

    next = k[1].frame;
    f = ((short *)&m->frame)[1];
    if (f >= next) {
        if (next != m->clip->end) {
            do {
                nx = s[2].frame;
                do {                /* permuter: the empty loop orders the key copy before the store */
                    next = nx;
                    t = s + 1;
                } while (0);
                s = t;
                *keyp = t;
            } while (((short *)&m->frame)[1] >= next && next != m->clip->end);
            k = t;
        }
    }
    }
    dir = k->dir;
    hhLightDirectionSet(self, (float *)&dir);
}

typedef union HHColKeyCursor { HHColKey *k; void *v; } HHColKeyCursor;

/* The packed pair is loaded unsigned and passed as a signed halfword. */
static inline void hh_font_col_set(float *col, short rg, unsigned char b)
{
    int x = rg;

    col[0] = (x & 0xFF) / 255.0f;
    col[1] = (unsigned char)(x >> 8) / 255.0f;
    col[2] = b / 255.0f;
}

/* Track 0x23: light colour (step keys, 8-bit channels). */
void func_001173B8(HHObject *self, int type, HHColKey **keyp)
{
    HHColKeyCursor *cursor = (HHColKeyCursor *)keyp;
    HHColKey *k = cursor->k;
    HHMotionData *m = self->motion;
    int frame = m->frame.part.whole;
    HHColKey *p, *q;
    int next, f;
    short nx;
    float col[4];

    q = k;
    if (frame < k->frame) {
        do {
            p = q - 1;
            q = p;
        } while (m->frame.part.whole < p->frame);
        k = p;
        cursor->k = k;
    }
    {
        HHColKey *s = k, *t;        /* the forward loop's own key copy, made before the tests */

        next = k[1].frame;
        f = ((short *)&m->frame)[1];
        if (f >= next) {
            if (next != m->clip->end) {
                do {
                    nx = s[2].frame;
                    do {        /* the empty loop orders the key copy before the store */
                        next = nx;
                        t = s + 1;
                    } while (0);
                    s = t;
                    *keyp = t;
                } while (((short *)&m->frame)[1] >= next && next != m->clip->end);
                k = t;
            }
        }
    }
    {
        HHColVal *c = &k->color;

        hh_font_col_set(col, c->rg, c->b);
    }
    hhLightColorSet(self, col);
}

typedef union HHKeyCursor { short *s; void *v; } HHKeyCursor;

/* hhobject's key seek (hh_object_motion_seek). */
static inline short *hh_font_motion_seek(HHMotionData *motion, short **cur, int stride)
{
    HHKeyCursor *cursor = (HHKeyCursor *)cur;
    short *key = cursor->s;
    int frame = motion->frame.part.whole;
    short *p, *q;
    int next, f;
    short nx;

    q = key;
    if (frame < key[0]) {
        do {
            p = q - stride;
            q = p;
        } while (motion->frame.part.whole < p[0]);
        cursor->s = p;
        key = p;
    }
    {
        short *s = key, *t;     /* the forward loop's own key copy, made before the tests */

        next = key[stride];
        f = ((short *)&motion->frame)[1];
        if (f >= next) {
            if (next != motion->clip->end) {
                do {
                    nx = s[stride * 2];
                    do {        /* the empty loop orders the key copy before the store */
                        next = nx;
                        t = s + stride;
                    } while (0);
                    s = t;
                    *cur = t;
                } while (((short *)&motion->frame)[1] >= next && next != motion->clip->end);
                key = t;
            }
        }
    }
    return key;
}

/* Track 0x48: light colour, four unaligned floats per key, interpolated. */
void func_001174D0(HHObject *self, int type, void *keyp)
{
    short **cursor = keyp;
    HHMotionData *m = self->motion;
    short *key = hh_font_motion_seek(m, cursor, 9);
    float col[4];
    float a0, b0, a1, b1, a2, b2, a3, b3;
    float t;

    if (key[0] == key[9])
        t = key[0];
    else
        t = (m->frame.fixed * (1.0f / 65536.0f) - key[0]) / (key[9] - key[0]);
    __builtin_memcpy(&a0, (char *)key + 2, 4);
    __builtin_memcpy(&b0, (char *)*cursor + 0x14, 4);
    col[0] = t * (b0 - a0) + a0;
    __builtin_memcpy(&a1, (char *)*cursor + 6, 4);
    __builtin_memcpy(&b1, (char *)*cursor + 0x18, 4);
    col[1] = t * (b1 - a1) + a1;
    __builtin_memcpy(&a2, (char *)*cursor + 10, 4);
    __builtin_memcpy(&b2, (char *)*cursor + 0x1C, 4);
    col[2] = t * (b2 - a2) + a2;
    __builtin_memcpy(&a3, (char *)*cursor + 14, 4);
    __builtin_memcpy(&b3, (char *)*cursor + 0x20, 4);
    col[3] = t * (b3 - a3) + a3;
    hhLightColorSet(self, col);
}

typedef struct HHVec4P {
    float v[4];
} __attribute__((packed)) HHVec4P;

typedef struct HHFloatP {
    float v;
} __attribute__((packed)) HHFloatP;

/* Scene light slots follow the camera. */
typedef struct HHSceneLights {
    HHObject *camera;
    HHObject *light[1];
} HHSceneLights;

extern HHSceneLights *func_00139138(void);
extern void func_00117DB0(HHObject *self, float f);
extern int func_00117E70(); /* called with no arguments: a0-a2 still hold the message */

/* Light object message handler. */
int func_001176C0(HHObject *self, int msg, void *data)
{
    HHVec4P col;
    HHVec3P dir;
    HHFloatP f;
    int r = 0;

    switch (msg) {
    case 0x10001:
        r = func_00117E70();
        break;
    case 0x2C:
        f = *(HHFloatP *)data;
        func_00117DB0(self, f.v);
        break;
    case 0x2D:
        dir = *(HHVec3P *)data;
        hhLightDirectionSet(self, (float *)&dir);
        break;
    case 0x23:
        {
            HHColVal *c = data;
            /* Match the message handler's register allocation for the packed colour. */
#ifdef __R5900__
            register int blue __asm__("$7");
            register float scale __asm__("$f3");
            register float red __asm__("$f0");
#else
            int blue;
            float scale, red;
#endif
            int rg = (short)c->rg;

            blue = c->b;
            scale = 255.0f;
            red = rg & 0xFF;
            col.v[0] = red / scale;
            col.v[1] = (unsigned char)(rg >> 8) / scale;
            col.v[2] = blue / scale;
        }
        hhLightColorSet(self, col.v);
        break;
    case 0x35:
        col = *(HHVec4P *)data;
        hhLightColorSet(self, col.v);
        break;
    case 0x2F: {
        int slot = *(short *)data;

        func_00139138()->light[slot] = self;
        break;
    }
    }
    return r;
}

typedef void (*HHFontTrackFunc)(HHObject *self, int type, void *key);
void func_001172E8();
void func_001173B8();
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
