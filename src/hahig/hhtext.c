#define EVA2_NO_HHMODEL /* header block is the warning only */
#include "common.h"
#include "hahig/hhobject.h"
#include "desktop_pointer.h"
#include "desktop_place.h"

typedef struct HHFontSet HHFontSet;

/* A placed character (16 bytes). */
typedef struct HHTextChar {
    short x, y;                 /* +0x00 */
    short cell;                 /* +0x04 font cell (hhFontCharMake) or linked texture */
    char pad6;
    signed char tex;            /* +0x07 nonzero: a linked texture, not a font cell */
    unsigned char r, g, b, a;   /* +0x08 colour */
    int padC;
} HHTextChar;

/* Text window work block ("td", HHObject.work of a text object). */
typedef struct HHTextWork {
    char pad0[4];
    short cols;                 /* +0x04 */
    short rows;                 /* +0x06 entries in slot[] */
    short cur_x;                /* +0x08 cursor */
    short cur_y;                /* +0x0A */
    signed char iC;
    char padD[3];
    int i10;                    /* +0x10 */
    union {
        int i14;
        unsigned char rgb[4];   /* alpha at [3] */
    } col;                      /* +0x14 current colour */
    short fput_max;             /* +0x18 character records */
    short fput_idx;             /* +0x1A characters placed */
    short ndrawn;               /* +0x1C of those, already in the primitive */
    short size;                 /* +0x1E character size */
    struct HHTextFont *font;    /* +0x20 */
    HHObject *prim;             /* +0x24 sprite primitive object */
    HHObject *owner;            /* +0x28 */
    void (*prim_draw)(HHObject *obj, void *work);  /* +0x2C */
    HHObject *back;             /* +0x30 optional background object */
    void (*back_draw)(HHObject *obj, void *work);  /* +0x34 */
    unsigned short *slot;       /* +0x38 per row */
    HHTextChar chr[1];          /* +0x3C placed characters (fput_max), then slot[rows] */
} HHTextWork;

#define HHTX_OBJTYPE 0x5854
extern const char D_002021D8[];                                 /* "../hahig/hhtext.c" */
extern const char D_00202288[];                                 /* "self->objtype == HHTX_OBJTYPE" */
extern const char D_002022B8[];                                 /* not a text object */

/* Assert with symbol strings (their first users are still asm). */
#define HHTX_ASSERT_S(e, es, fn, msg)                                                           \
    ((e) ? 0 : (D_00215848 = es, D_00215844 = fn, D_0021583C = D_002021D8,                    \
                D_00215840 = __LINE__, func_00134B58 msg))

/* The text object check every hhText call makes (strings shared with hhTextPutc, still asm). */
#define HHTX_ASSERT_OBJ_MSG(self, msg)                                                          \
    ((self)->objtype == HHTX_OBJTYPE                                                            \
         ? 0                                                                                    \
         : (D_00215848 = D_00202288, D_00215844 = __FUNCTION__, D_0021583C = D_002021D8,       \
            D_00215840 = __LINE__, func_00134B58(msg)))
#define HHTX_ASSERT_OBJ(self) HHTX_ASSERT_OBJ_MSG(self, D_002022B8)

typedef struct HHTextFont {
    char pad0[0x20];
    unsigned char *info;        /* +0x20 font parameter block */
} HHTextFont;

/* Declarations (hoisted so guarded drafts see them). */
extern int func_001433A8(const char *fmt, ...);                 /* printf */
typedef struct HHTextFontInfo {
    char pad0[4];
    unsigned int i4 : 8;
    unsigned int dbuf : 1;      /* +5 bit 0 */
    unsigned int prop : 1;      /* +5 bit 1: proportional */
} __attribute__((packed)) HHTextFontInfo;
/* stdarg.h is not shipped with the compiler; gcc 2.96 has the builtins. */
typedef __builtin_va_list hh_va_list;
int func_00131408(int idx);
void func_00131768(HHObject *self);
void func_00131818(HHObject *self);
void func_00131AF8(HHObject *self, struct HHTextWork *w);
void func_00131B70(HHObject *self, struct HHTextWork *w);
int func_00131AF0(void);
#ifdef EVA2_DESKTOP
extern int desktop_word_wrap;                                   /* playing a translation */
extern float (*func_00121C00(HHObject *self))[4];               /* world matrix */
extern int desktop_fade_over(int prio);                         /* hhfade.c */
#endif
void hhTextAddCR(HHObject *self);
extern unsigned char *func_00148ED0(int idx);
extern void *func_00116D00(void *font);                        /* current font texture */
extern void func_00133F08(void *mat, void *tex);                /* material texture set */
extern void hhObjectDrawPrioSet(void *obj, int prio);
extern void func_0012B7A0(HHObject *prim);                      /* primitive begin */
extern void func_0012B4A8(HHObject *prim);                      /* primitive end */
extern void func_0012B458(HHObject *prim);                      /* primitive reset */
void func_00131450(HHObject *self, int i);
extern void hhObjectDestroy(HHObject *obj);
void hhTextCls(HHObject *self);
extern void func_0014A530(void *p);                             /* free */
extern int D_002C06C4;
extern void *func_001165A8(struct HHTextFont *font, int code, int *width);  /* linked texture */
extern HHObject *func_00134698(int prio);                       /* background create */
extern int func_00130DE8(void *tex, int width);                 /* texture width in pixels */
extern void hhDrawLinkAdd(HHObject *back, HHObject *obj);
extern const char D_00202218[];                                 /* "td->fput_idx < td->fput_max" */
extern const char D_00202250[];                                 /* too many characters */
extern int hhFontCharMake();                                     /* (font, code); a2 is passed as 0 */
void hhTextPutc(HHObject *self, unsigned short c);
void hhTextLinkTexAdd(HHObject *self, int id);
void func_00132BC8(HHObject *self, int v);
void func_00132330(HHObject *self, const char *fmt, hh_va_list ap);      /* hhTextVprintf */
extern unsigned char D_00215281[];                              /* ctype table (+1) */
extern unsigned char D_00215280[];                              /* ctype table */
extern void hhFontCharFree(struct HHTextFont *font, int idx);
extern HHObject *func_00122A38(HHObject *self);                  /* next in group ring */
extern void hhObjectGroupMasterSet(HHObject *self, HHObject *master);
extern void func_001348A8(HHObject *back);                      /* background clear */
HHObject *func_00132968(struct HHTextFont *font, int cols, int rows, int prio);
extern void *func_0014A740(int type, int size);                 /* allocate */
extern void func_00122820(HHObject *obj, void *draw);           /* draw callback set */
extern void func_001214E0(HHObject *self, HHObject *parent);    /* parent set */
extern void func_00122A40(HHObject *self, int layer);
extern void func_001236D8(HHObject *self, const char *name);    /* object name */
extern HHObject *hhPrimCreate(int prio);
HHObject *hhObjectCreate(void);
extern const char D_002021D0[];                                 /* "" */
extern const char D_00202200[];                                 /* "td != NULL" */
extern const char D_00202210[];                                 /* "TEXT" */
extern void func_00120FF8(int type, void *msg, void *lookup);  /* register object class */
int func_00131858(HHObject *self, int msg, void *data);
extern void func_00134020(void *prim, int alpha);              /* primitive alpha */

extern char *D_002C06C0;                                        /* vprintf output pointer */
extern char D_002C0290[];                                       /* digit buffer */

extern int func_001BE7EC(const char *s);                        /* strlen */
extern unsigned short D_001D7DD0[];                             /* ASCII to Shift-JIS full width */

/* Emit one character for hhTextVprintf, as its Shift-JIS full-width form when the format
 * character is a 2-byte code. */
void func_00131018(char c, int fmt)
{
    int w;

    if (fmt < 0x100) {
        *D_002C06C0++ = c;
    } else {
        w = D_001D7DD0[(unsigned char)c];
        *D_002C06C0++ = w >> 8;
        *D_002C06C0++ = w;
    }
}

/* Emit a string for hhTextVprintf, right-aligned in width (left-aligned when negative). */
void func_00131088(const char *s, int width)
{
    int len = func_001BE7EC(s);
    int n;

    if (len < width) {
        for (n = width - len; n != 0; n--)
            *D_002C06C0++ = ' ';
    }
    while (*s != 0)
        *D_002C06C0++ = *s++;
    if (width < 0 && len < -width) {
        for (n = -width - len; n != 0; n--)
            *D_002C06C0++ = ' ';
    }
}

/* Format an integer for hhTextVprintf: fmt is d/x/X or a Shift-JIS full-width letter
 * (0x8263, 0x8284, 0x8278, 0x8298), pad is the fill character. */
void func_00131178(int val, int width, int fmt, int pad)
{
    unsigned int u = val;
    int base = 10;
    int alpha = 'A' - '0' - 10;
    int neg = 0;
    int i, d;

    switch (fmt) {
    default:
#line 142
        HHTX_ASSERT_S(0, "0", D_002021D0, (D_002021D0));
        break;
    case 'x':
    case 0x8298:
        alpha = 'a' - '0' - 10;
    case 'X':
    case 0x8278:
        base = 16;
    case 'd':
    case 'D':
    case 0x8263:
    case 0x8284:
        break;
    }
    if (base == 10 && val < 0) {
        u = -val;
        neg = 1;
    }
    i = 0;
    do {
        d = u % base;
        if (d >= 10)
            d += alpha;
        d += '0';
        D_002C0290[i++] = d;
        u /= base;
    } while (u != 0);
    if (neg && pad == '0') {
        *D_002C06C0++ = '-';
        for (; i + 1 < width; width--)
            func_00131018(pad, fmt);
    } else {
        if (neg)
            D_002C0290[i++] = '-';
        for (; i < width; width--)
            func_00131018(pad, fmt);
    }
    while (i > 0)
        func_00131018(D_002C0290[--i], fmt);
}


/* Colour `idx` of the current palette (32-bit little-endian entry). */
int func_00131408(int idx)
{
    unsigned char *p = func_00148ED0(idx);

    return p[3] << 24 | p[2] << 16 | p[1] << 8 | p[0];
}

extern int func_00130E10(void *tex, int cell);                  /* cell height in pixels */
extern void func_00130FC0(void *tex, short *rect, int width);   /* texture rect */
extern int func_00122AA0(HHObject *self);                       /* flags */
extern void func_001213D8(HHObject *obj, int show);
extern void hhPrimAddTRect(HHObject *prim, int cell, short *rect, int col);
extern void func_0012D878(HHObject *prim, int cell, short *rect, int col);

/* Add character i to the sprite primitive. Alignment by td->i10: 0 left, 1 right, otherwise
 * centred in its row. A linked texture redraws its own primitive object (id i) instead. */
void func_00131450(HHObject *self, int i)
{
    HHTextWork *td = self->work;
    HHObject *o;
    void *tex;
    short rect[4];
    short trect[4];
    int width;

    if (td->i10 == 0)
        rect[0] = td->chr[i].x;
    else if (td->i10 == 1)
        rect[0] = td->chr[i].x + (td->cols * td->font->info[6] - td->slot[td->chr[i].y / td->size]);
    else
        rect[0] = td->chr[i].x + (td->cols * td->font->info[6] - td->slot[td->chr[i].y / td->size]) / 2;
    if (td->chr[i].tex) {
        tex = func_001165A8(td->font, td->chr[i].cell, &width);
        if (tex == 0)
            return;
        rect[1] = td->chr[i].y;
        for (o = func_00122A38(td->prim); o != td->prim; o = func_00122A38(o)) {
            if (o->id == i) {
                func_0012B4A8(td->prim);
                func_00130FC0(tex, trect, width);
                rect[2] = rect[0] + trect[2];
                rect[3] = rect[1] + trect[3];
                func_0012B458(o);
                func_0012B7A0(o);
                hhPrimAddTRect(o, width, rect, 0x80808080);
                func_0012B4A8(o);
                func_001213D8(o, 1);
                func_0012B7A0(td->prim);
                return;
            }
        }
        return;
    }
    rect[2] = func_00130DE8(func_00116D00(td->font), td->chr[i].cell);
    if (td->chr[i].pad6)
        rect[2] = rect[2] / 2;
    rect[2] += rect[0];
    rect[1] = td->chr[i].y;
    rect[3] = td->chr[i].y + func_00130E10(func_00116D00(td->font), td->chr[i].cell);
    if ((func_00122AA0(self) & 0x100) && !(func_00122AA0(self) & 0x400))
        hhPrimAddTRect(td->prim, td->chr[i].cell, rect, *(int *)&td->chr[i].r);
    else
        func_0012D878(td->prim, td->chr[i].cell, rect, *(int *)&td->chr[i].r);
}


/* Add the characters placed since the last refresh to the sprite primitive. */
void func_00131768(HHObject *self)
{
    HHTextWork *w = self->work;
    int i;

    if (w->ndrawn < w->fput_idx) {
        func_00133F08(*(void **)w->prim->work, func_00116D00(w->font));
        hhObjectDrawPrioSet(w->prim, self->drawprio);
        func_0012B7A0(w->prim);
        for (i = w->ndrawn; i < w->fput_idx; i++)
            func_00131450(self, i);
        func_0012B4A8(w->prim);
        w->ndrawn = w->fput_idx;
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

/* The original pads the "0" literal of func_00131178 to 8 bytes. */
__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.balign 8\n# EVA2-ASM-END\n");
INCLUDE_RODATA("asm/nonmatchings/hahig/hhtext", D_002021D0);

INCLUDE_RODATA("asm/nonmatchings/hahig/hhtext", D_002021D8);

extern struct HHTextFont *D_002C02B0;                           /* loader: font */
extern int D_002C02B4;                                          /* loader: columns */
extern int D_002C02B8;                                          /* loader: rows */
extern struct HHTextFont *func_00116740(int id);               /* font by ID */

/* Text object message handler (object file loader): 0x10001 create, 0x24 size (columns,
 * rows), 0x25 font ID, 0x10002 build the work block. */
int func_00131858(HHObject *self, int msg, void *data)
{
    HHObject *r = 0;
    HHTextWork *td;
    int n, max;

    switch (msg) {
    case 0x10001:
        r = hhObjectCreate();
        D_002C02B0 = (struct HHTextFont *)D_002C06C4;
        D_002C02B4 = 10;
        D_002C02B8 = 10;
        r->objtype = HHTX_OBJTYPE;
        break;
    case 0x10002:
        func_001433A8("text end \n");
        self->free_func = (void *)func_00131B70;
        n = D_002C02B4 * D_002C02B8;
        max = n * 2;
        td = func_0014A740(1, (n * 16 + D_002C02B8) * 2 + 0x4C);
        func_00122820(self, func_00131AF8);
        self->work = td;
#line 379
        HHTX_ASSERT_S(td != 0, D_00202200, D_002021D0, (D_002021D0));
        td->cols = D_002C02B4;
        td->rows = D_002C02B8;
        td->fput_max = max;
        td->iC = -0x80;
        *(int *)&td->col = 0x80FFFFFF;     /* an int store, not the union member: it keeps its place in the schedule */
        td->font = D_002C02B0;
        td->cur_y = 0;
        td->cur_x = 0;
        td->fput_idx = 0;
        td->i10 = 0;
        td->prim = hhPrimCreate(self->drawprio);
        td->prim_draw = (void *)td->prim->draw_func;
        td->size = D_002C02B0->info[7];
        func_001214E0(td->prim, self);
        func_00122A40(self, 0x700);
        func_00122820(td->prim, 0);
        td->owner = self;
        td->slot = (unsigned short *)((char *)td + n * 32 + 0x4C);
        func_0012B458(td->prim);
        func_001236D8(self, D_00202210);
        break;
    case 0x24:
        D_002C02B4 = ((unsigned char *)data)[0];
        D_002C02B8 = ((unsigned char *)data)[1];
        break;
    case 0x25:
        D_002C02B0 = func_00116740(((short *)data)[0] | ((short *)data)[1] << 16);
        break;
    }
    return (int)r;
}

/* Track-handler lookup for text objects: none. */
int func_00131AF0(void)
{
    return 0;
}

/* Draw callback. */
void func_00131AF8(HHObject *self, HHTextWork *w)
{
    if (w->fput_idx != 0) {
        func_00131768(self);
        func_00133F08(*(void **)w->prim->work, func_00116D00(w->font));
        w->prim_draw(w->prim, w->prim->work);
    }
    if (w->back != 0)
        w->back_draw(w->back, w->back->work);
#ifdef EVA2_DESKTOP
    if (w->back != 0) {
        float (*m)[4] = func_00121C00(self);
        HHTextChar *c;
        int i, size = w->font->info[6], x, low = self->place == PLACE_LOWER && desktop_margin() > 0 ? LOWER_LINES : 0;

        for (i = 0; i < w->ndrawn; i++) {
            c = &w->chr[i];
            if (!c->tex || c->cell < 1 || c->cell > 4)
                continue;
            x = w->cols * size - w->slot[c->y / w->size];
            x = c->x + (w->i10 == 0 ? 0 : w->i10 == 1 ? x : x / 2);
            desktop_key(c->cell, (int) m[3][0] + x, (int) m[3][1] + c->y + low, 128 - desktop_fade_over(self->drawprio) / 2);
        }
    }
#endif
}


/* Free callback. */
void func_00131B70(HHObject *self, HHTextWork *w)
{
    hhObjectDestroy(w->prim);
    hhTextCls(self);
    if (w->back != 0)
        hhObjectDestroy(w->back);
    func_0014A530(w);
}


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


/* Place the texture linked to the font as character `id` (drawn by its own primitive in the
 * background object). */
void hhTextLinkTexAdd(HHObject *self, int id)
{
    HHTextWork *td = self->work;
    HHTextChar *c;
    HHObject *o;
    void *tex;
    int width, w;

    tex = func_001165A8(td->font, id, &width);
    if (tex == 0)
        return;
    if (td->back == 0) {
        td->back = func_00134698(self->drawprio);
        td->back_draw = (void *)td->back->draw_func;
        func_00122820(td->back, 0);
    }
    w = func_00130DE8(tex, width);
    if (td->cur_x + w > ((HHTextWork *)self->work)->cols * ((HHTextWork *)self->work)->font->info[6])
        hhTextAddCR(self);
#line 527
    HHTX_ASSERT_S(td->fput_idx < td->fput_max, D_00202218, __FUNCTION__, (D_00202250));
    c = &td->chr[td->fput_idx];
    c->x = td->cur_x;
    c->y = td->cur_y;
    c->cell = id;
    c->pad6 = 0;
    *(int *)&c->r = *(int *)&td->col;
    c->tex = 1;
#ifdef EVA2_DESKTOP
    if (desktop_word_wrap)
        td->slot[td->cur_y / td->size] = td->cur_x;
#endif
    td->slot[td->cur_y / td->size] += w;
    o = hhPrimCreate(self->drawprio);
#ifdef EVA2_DESKTOP
    o->place = self->place;
#endif
    func_001214E0(o, self);
    hhObjectGroupMasterSet(o, td->prim);
    func_00133F08(*(void **)o->work, tex);
    hhDrawLinkAdd(td->back, o);
    o->id = td->fput_idx;
    td->fput_idx++;
    td->cur_x += w;
}

INCLUDE_RODATA("asm/nonmatchings/hahig/hhtext", D_00202250);


#ifdef EVA2_DESKTOP
/* For a translation: break lines between words. The game breaks them at any character. */
const unsigned char *desktop_text_ahead;                        /* the text after the next character, if known */

/* Start a new line before a word that does not fit. True: drop c, a space at a line's end. */
static int desktop_wrap(HHObject *self, HHTextWork *td, int c)
{
    const unsigned char *s = desktop_text_ahead;
    HHTextChar *last = &td->chr[td->fput_idx - 1];
    int cell = td->font->info[6], half = td->font->info[4] == 0 ? cell / 2 : cell;
    int limit = td->cols * cell, w = c < 0x100 ? half : cell;

    desktop_text_ahead = 0;
    if (!desktop_word_wrap || td->cur_x <= 0 || ((HHTextFontInfo *)td->font->info)->prop)
        return 0;
    if (c == ' ' || c == 0x8140) {
        if (td->cur_x + w <= limit)
            return 0;
        if (s == 0 || *s != '\n')
            hhTextAddCR(self);
        return 1;
    }
    if (s == 0 || (td->fput_idx > 0 && last->y == td->cur_y && last->x + (last->pad6 ? half : cell) == td->cur_x))
        return 0;                                               /* not a word's first character */
    while (*s > ' ' && *s != '%' && w <= limit) {
        if ((*s >= 0x81 && *s < 0xA0) || *s >= 0xE0) {
            if (s[0] == 0x81 && s[1] == 0x40)
                break;
            w += cell;
            s += 2;
        } else {
            w += half;
            s++;
        }
    }
    if (td->cur_x + w > limit && w <= limit)
        hhTextAddCR(self);
    return 0;
}
#endif

/* Print one character (Shift-JIS codes above 0xFF). Proportional fonts (info[5] & 2) measure
 * the glyph; single-byte codes are half width unless the font is a fixed digit or ASCII font
 * (info[4] != 0). Spaces only advance the cursor. */
void hhTextPutc(HHObject *self, unsigned short c)
{
    HHTextWork *td = self->work;
    HHTextChar *ch;
    int w, cell;

#ifdef EVA2_DESKTOP
    if (desktop_wrap(self, td, c))
        return;
#endif
    if (func_00116D00(td->font) == 0 || !((HHTextFontInfo *)td->font->info)->prop) {
        w = td->font->info[6];
    } else if (c == ' ') {
        w = func_00130DE8(func_00116D00(td->font), 0);
    } else {
        cell = hhFontCharMake(td->font, c, 0);
        w = func_00130DE8(func_00116D00(td->font), cell);
        hhFontCharFree(td->font, cell);
    }
    if (c < 0x100 && td->font->info[4] == 0)
        w /= 2;
    if (((HHTextWork *)self->work)->cols * ((HHTextWork *)self->work)->font->info[6] < td->cur_x + w)
        hhTextAddCR(self);
    if (c != ' ' && c != 0x8140) {
#line 618
        HHTX_ASSERT_S(td->fput_idx < td->fput_max, D_00202218, __FUNCTION__, (D_00202250));
        ch = &td->chr[td->fput_idx];
        ch->x = td->cur_x;
        ch->y = td->cur_y;
        if (c < 0x100 && td->font->info[4] == 0)
            ch->pad6 = 1;
        else
            ch->pad6 = 0;
        cell = hhFontCharMake(td->font, c, 0);
        *(int *)&ch->r = td->col.i14;
        ch->cell = cell;
        ch->tex = 0;
#ifdef EVA2_DESKTOP
        if (desktop_word_wrap)                                  /* centred lines: count the spaces too */
            td->slot[td->cur_y / td->size] = td->cur_x;
#endif
        td->slot[td->cur_y / td->size] += w;
        td->fput_idx++;
    }
    td->cur_x += w;
}

INCLUDE_RODATA("asm/nonmatchings/hahig/hhtext", D_00202288);


/* Print a string. Control codes: 0x0A new line, 0x10 clear, 0x14 n colour from palette entry n,
 * 0x16 n linked texture n; other codes below 0x20 are skipped. Shift-JIS lead bytes take the
 * next byte. */
void hhTextPuts(HHObject *self, const unsigned char *s)
{
    unsigned short c;

    /* hhTextPuts is the message's first user: the literal emits it after __FUNCTION__ */
#line 655
    HHTX_ASSERT_OBJ_MSG(self, "テキストオブジェクト以外が渡されました");
next:
    c = *s++;
    {
        switch (c) {
        case 0:
            return;
        case 0x14:
            func_00132BC8(self, func_00131408(*s++));
            break;
        case 0x10:
            hhTextCls(self);
            break;
        case '\n':
            hhTextAddCR(self);
            break;
        case 0x16:
            hhTextLinkTexAdd(self, *s++);
            break;
        default:
            if (c < 0x20)
                break;
            if (c >= 0x80) {
                if (c < 0xA0)
                    goto lead;
                if (c >= 0xE0) {
                lead:
                    c = c << 8 | *s++;
                }
            }
#ifdef EVA2_DESKTOP
            desktop_text_ahead = s;
#endif
            hhTextPutc(self, c);
            break;
        }
    }
    goto next;
}


void hhTextPrintf(HHObject *self, const char *fmt, ...)
{
    hh_va_list ap;

#line 702
    HHTX_ASSERT_OBJ(self);
    __builtin_stdarg_start(ap, fmt);
    func_00132330(self, fmt, ap);
    __builtin_va_end(ap);
}


/* Parse a decimal integer with an optional '-'; returns the end of the digits. */
#define HH_ISDIGIT(c) ((D_00215280 + 1)[(int)(c)] & 4)

char *func_00132288(char *s, int *out)
{
    int neg = 0;

    if (*s == '-') {
        s++;
        neg = 1;
    }
    if (HH_ISDIGIT(*s)) {
        *out = 0;
        while (HH_ISDIGIT(*s)) {
            *out *= 10;
            *out += *s++ - '0';
        }
        if (neg)
            *out = -*out;
    }
    return s;
}

extern char D_002C02C0[];                                       /* vprintf buffer */
#define HHTX_BUFF_SIZE 0x400

static inline void hhTextEmitByte(char v)
{
    *D_002C06C0++ = v;
}

/* Format into the shared buffer, then print it. Besides d/x/X (and their Shift-JIS
 * full-width letters), c and s, the directives emit control codes: %k 0x11, %! 0x12,
 * %l 0x10, and with the width as a parameter byte %t 0x13 (at most 0xFF), %W 0x15,
 * %i 0x16, %p 0x14. */
void func_00132330(HHObject *self, const char *fmt, hh_va_list ap)
{
    int width;
    int c, pad;

    D_002C06C0 = D_002C02C0;
    while (*fmt != 0) {
        if (*fmt == '%') {
            width = 1;
            pad = fmt[1] == '0' ? '0' : ' ';
            fmt = (const char *)func_00132288((char *)fmt + 1, &width);
            c = *(unsigned char *)fmt++;
            if ((c >= 0x80 && c < 0xA0) || c >= 0xE0)
                c = (c << 8) + *(unsigned char *)fmt++;
            switch (c) {
            case 'd':
            case 'D':
            case 'x':
            case 'X':
            case 0x8263:
            case 0x8284:
            case 0x8277:
            case 0x8298:
                func_00131178(__builtin_va_arg(ap, int), width, c, pad);
                break;
            case 's':
                func_00131088(__builtin_va_arg(ap, char *), width);
                break;
            case 'c':
            {
                int ch = __builtin_va_arg(ap, int);
                *D_002C06C0++ = ch;
            }
                break;
            case 'p':
                hhTextEmitByte(0x14);
                hhTextEmitByte(*(volatile int *)&width);
                break;
            case 'k':
                hhTextEmitByte(0x11);
                break;
            case 'l':
                hhTextEmitByte(0x10);
                break;
            case '!':
                hhTextEmitByte(0x12);
                break;
            case 't':
                if (width >= 0x100)
                    width = 0xFF;
                hhTextEmitByte(0x13);
                hhTextEmitByte(*(volatile int *)&width);
                break;
            case 'W':
                hhTextEmitByte(0x15);
                hhTextEmitByte(*(volatile int *)&width);
                break;
            case 'i':
                hhTextEmitByte(0x16);
                hhTextEmitByte(*(volatile int *)&width);
                break;
            case '%':
                *D_002C06C0++ = c;
                break;
            }
        } else {
            hhTextEmitByte(*fmt++);
        }
    }
    *D_002C06C0++ = 0;
#line 827
    HHTX_ASSERT_S(D_002C06C0 - D_002C02C0 < HHTX_BUFF_SIZE, "ret<BUFF_SIZE", D_002021D0, (D_002021D0));
    hhTextPuts(self, D_002C02C0);
}

/* New line. */
void hhTextAddCR(HHObject *self)
{
    HHTextWork *w;

#line 840
    HHTX_ASSERT_OBJ(self);
    w = self->work;
    w->cur_y += w->size;
    w->cur_x = 0;
}


/* Clear the text: release the font cells, reset the cursor, destroy the objects grouped
 * with the primitive (unless kept, flag 0x8000) and clear the background. */
void hhTextCls(HHObject *self)
{
    HHTextWork *w;
    HHObject *o, *next;
    int i;

#line 863
    HHTX_ASSERT_OBJ(self);
    w = self->work;
    for (i = 0; i < w->fput_idx; i++) {
        if (w->chr[i].tex == 0)
            hhFontCharFree(w->font, w->chr[i].cell);
    }
    w->cur_x = 0;
    w->cur_y = 0;
    w->fput_idx = 0;
    w->ndrawn = 0;
    for (i = 0; i < w->rows; i++)
        w->slot[i] = 0;
    func_0012B458(w->prim);
    if (w->back != 0) {
        o = func_00122A38(w->prim);
        while (o != w->prim) {
            next = func_00122A38(o);
            if (!((o->flags >> 15) & 1)) {
                hhObjectGroupMasterSet(o, 0);
                hhObjectDestroy(o);
            }
            o = next;
        }
        func_001348A8(w->back);
    }
}


/* Text object with the default font. */
HHObject *func_00132938(int cols, int rows, int prio)
{
    return func_00132968((struct HHTextFont *)D_002C06C4, cols, rows, prio);
}


/* Text object: cols x rows characters (two records each) drawn with `font` at `prio`. */
HHObject *func_00132968(struct HHTextFont *font, int cols, int rows, int prio)
{
    HHObject *self;
    HHTextWork *td;
    int n = cols * rows;
    int max = n * 2;

    self = hhObjectCreate();
    self->objtype = HHTX_OBJTYPE;
    self->free_func = (void *)func_00131B70;
    td = func_0014A740(1, (n * 16 + rows) * 2 + 0x4C);
    hhObjectDrawPrioSet(self, prio);
    func_00122820(self, func_00131AF8);
    self->work = td;
#line 938
    HHTX_ASSERT_S(td != 0, D_00202200, D_002021D0, (D_002021D0));
    td->cols = cols;
    td->rows = rows;
    td->fput_max = max;
    td->cur_y = 0;
    td->cur_x = 0;
    td->fput_idx = 0;
    td->i10 = 0;
    td->iC = -0x80;
    td->col.i14 = func_00131408(1);
    td->font = font;
    td->prim = hhPrimCreate(prio);
    td->prim_draw = (void *)td->prim->draw_func;
    td->size = font->info[7];
    td->back = 0;
    td->back_draw = 0;
    func_001214E0(td->prim, self);
    func_00122A40(td->prim, 0x80);
    func_00122820(td->prim, 0);
    td->owner = self;
    td->slot = (unsigned short *)((char *)td + n * 32 + 0x4C);
    func_0012B458(td->prim);
    func_00122A40(self, 0x700);
    func_001236D8(self, D_00202210);
    return self;
}

void func_00132B30(void) {
}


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

/* Cursor position in character cells. */
void func_00132BA0(HHObject *self, int x, int y)
{
    HHTextWork *w = self->work;

    w->cur_x = w->font->info[6] * x;
    w->cur_y = w->size * y;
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

    for (i = 0; i < ((HHTextWork *)self->work)->fput_idx; i++)
        *(int *)&((HHTextWork *)self->work)->chr[i].r = color;
    ((HHTextWork *)self->work)->col.i14 = color;
    func_00131818(self);
}

/* Grey level for the text colour, applied to every placed character too. */
void func_00132C70(HHObject *self, int v)
{
    HHTextWork *w = self->work;
    int i;

    for (i = 0; i < ((HHTextWork *)self->work)->fput_idx; i++) {
        w->chr[i].b = v;
        w->chr[i].g = v;
        w->chr[i].r = v;
    }
    w->col.rgb[2] = v;
    w->col.rgb[1] = v;
    w->col.rgb[0] = v;
    func_00131818(self);
}


/* Text opacity (0 opaque .. 256 clear) for every placed character and the background's
 * primitives ('RP' objects grouped with the sprite primitive). */
void func_00132CD0(HHObject *self, int v)
{
    HHTextWork *w;
    HHObject *o;
    int i;

    for (i = 0; i < ((HHTextWork *)self->work)->fput_idx; i++)
        ((HHTextWork *)self->work)->chr[i].a = (0x100 - v) >> 1;
    ((HHTextWork *)self->work)->col.rgb[3] = (0x100 - v) >> 1;
    func_00131818(self);
    w = self->work;
    if (w->back != 0) {
        for (o = func_00122A38(w->prim); o != w->prim; o = func_00122A38(o)) {
            if (o->objtype == 0x5250)
                func_00134020(*(void **)o->work, v);
        }
    }
}

extern void sceVu0Normalize(float *out, float *in);              /* vector normalize */
extern void sceVu0OuterProduct(float *out, float *a, float *b);    /* outer product */
extern float sceVu0InnerProduct(float *a, float *b);               /* inner product */
float sqrtf(float x);
void func_00132EC8(float *q, int rx, int ry, int rz);

/* Shortest-arc rotation quaternion taking direction a onto b. */
void func_00132DC8(float *q, float *a, float *b)
{
    float n[4];
    float c[4];
    float s;

    sceVu0Normalize(n, a);
    sceVu0OuterProduct(c, b, n);
    s = sqrtf((sceVu0InnerProduct(b, n) + 1.0f) * 2);
    if (s == 0) {
        func_00132EC8(q, 0, 0, 0);
    } else {
        q[0] = c[0] / s;
        q[1] = c[1] / s;
        q[2] = c[2] / s;
        q[3] = s * 0.5f;
    }
}

extern float func_001B5010(float x);                           /* sinf */
extern float func_001B51E8(float x);                           /* cosf */

/* Quaternion from Euler angles in 16-bit units (0x8000 = pi). */
/* 16-bit angle (0x8000 = pi) to radians; an inline so each use keeps its own 0x8000 immediate. */
static inline float hhAngleToRad(int a) { return (((a + 0x8000) & 0xFFFF) - 0x8000) * 3.1415926f / 32768.0f; }

void func_00132EC8(float *q, int rx, int ry, int rz)
{
    float a, sx, cx, sy, cy, sz, cz;

    a = hhAngleToRad(rx / 2);
    sx = func_001B5010(a);
    cx = func_001B51E8(a);
    a = hhAngleToRad(ry / 2);
    sy = func_001B5010(a);
    cy = func_001B51E8(a);
    a = hhAngleToRad(rz / 2);
    sz = func_001B5010(a);
    cz = func_001B51E8(a);
    q[0] = cx * sy * sz - sx * cy * cz;
    q[1] = sx * cy * sz + cx * sy * cz;
    q[2] = sx * sy * cz - cx * cy * sz;
    q[3] = sx * sy * sz + cx * cy * cz;
}

/* Rotation matrix of a quaternion (x, y, z, w). */
void func_00133068(float m[4][4], float *q)
{
    m[0][0] = 1.0f - (q[1] * q[1] + q[2] * q[2]) * 2;
    m[1][0] = (q[0] * q[1] - q[3] * q[2]) * 2;
    m[2][0] = (q[0] * q[2] + q[3] * q[1]) * 2;
    m[3][0] = 0;
    m[0][1] = (q[0] * q[1] + q[3] * q[2]) * 2;
    m[1][1] = 1.0f - (q[0] * q[0] + q[2] * q[2]) * 2;
    m[2][1] = (q[1] * q[2] - q[3] * q[0]) * 2;
    m[3][1] = 0;
    m[0][2] = (q[0] * q[2] - q[3] * q[1]) * 2;
    m[1][2] = (q[1] * q[2] + q[3] * q[0]) * 2;
    m[2][2] = 1.0f - (q[0] * q[0] + q[1] * q[1]) * 2;
    m[3][2] = 0;
    m[0][3] = 0;
    m[1][3] = 0;
    m[2][3] = 0;
    m[3][3] = 1.0f;
}

#ifdef EVA2_DESKTOP
/* Run a VU0 micro program: the operands go to vf15.., the result comes from vf31. */
extern void desktop_vu0(int address, float *out, float (*in)[4], int count);
static inline void vu0_call(int address, float *out, float *a, float *b, float *c, float *d, float t, int scalar)
{
    float in[5][4];
    float *v[4];
    int i, n = 0;

    v[0] = a, v[1] = b, v[2] = c, v[3] = d;
    for (i = 0; i < 4 && v[i] != 0; i++, n++) {
        in[n][0] = v[i][0];
        in[n][1] = v[i][1];
        in[n][2] = v[i][2];
        in[n][3] = v[i][3];
    }
    if (scalar) {
        in[n][0] = t;
        in[n][1] = in[n][2] = in[n][3] = 0;
        n++;
    }
    desktop_vu0(address, out, in, n);
}
#endif

void func_001331C8(void *out, void *a, void *b, float t)
{
#ifdef EVA2_DESKTOP
    vu0_call(0x540, out, a, b, 0, 0, t, 1);
#else
    __asm__ __volatile__(
        "mfc1 $2, %3\n"
        "qmtc2.i $2, $vf17\n"
        "lq $2, 0x0(%2)\n"
        "qmtc2.i $2, $vf16\n"
        "lq $3, 0x0(%1)\n"
        "qmtc2.i $3, $vf15\n"
        "vcallms 0x540\n"
        "qmfc2.i $2, $vf31\n"
        "sq $2, 0x0(%0)"
        : : "r"(out), "r"(a), "r"(b), "f"(t) : "$2", "$3", "memory");
#endif
}

/* 4-component dot product. */
float func_001331F0(float *a, float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3];
}

/* Normalize a quaternion (zero stays zero). */
void func_00133230(float *out, float *q)
{
    float len = sqrtf(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);

    if (len == 0) {
        out[0] = 0;
        out[1] = 0;
        out[2] = 0;
        out[3] = 0;
    } else {
        out[0] = q[0] / len;
        out[1] = q[1] / len;
        out[2] = q[2] / len;
        out[3] = q[3] / len;
    }
}

extern float func_001B5360(float x);                           /* asinf */
extern float func_001B5378(float y, float x);                  /* atan2f */
void func_00133068(float m[4][4], float *q);

/* Quaternion to Euler angles (x, y, z) through its rotation matrix. */
void func_00133318(float *out, void *q)
{
    float m[4][4];
    float z;

    func_00133068(m, q);
    z = func_001B5360(m[0][1]);
    out[2] = z;
    if (z < 1.5707963f) {
        if (-1.5707963f < z) {
            out[1] = func_001B5378(-m[0][2], m[0][0]);
            out[0] = func_001B5378(-m[2][1], m[1][1]);
        } else {
            out[1] = -func_001B5378(m[1][2], m[2][2]);
            out[0] = 0;
        }
    } else {
        out[1] = func_001B5378(m[1][2], m[2][2]);
        out[0] = 0;
    }
}

/* Quaternion of a rotation matrix (trace form, or by the largest diagonal element). */
void func_001333D8(float *q, float m[4][4])
{
    float s;

    if (m[0][0] + m[1][1] + m[2][2] + m[3][3] >= 1.0f) {
        s = sqrtf(m[0][0] + m[1][1] + m[2][2] + m[3][3]) * 2;
        q[3] = s * 0.25f;
        q[0] = (m[1][2] - m[2][1]) / s;
        q[1] = (m[2][0] - m[0][2]) / s;
        q[2] = (m[0][1] - m[1][0]) / s;
    } else if (m[0][0] < m[2][2] && m[1][1] < m[2][2]) {
        s = sqrtf(m[2][2] - m[0][0] - m[1][1] + 1.0f) * 2;
        q[2] = s * 0.25f;
        q[0] = (m[2][0] + m[0][2]) / s;
        q[1] = (m[2][1] + m[1][2]) / s;
        q[3] = (m[0][1] - m[1][0]) / s;
    } else if (m[1][1] < m[0][0]) {
        s = sqrtf(m[0][0] - m[1][1] - m[2][2] + 1.0f) * 2;
        q[0] = s * 0.25f;
        q[1] = (m[0][1] + m[1][0]) / s;
        q[2] = (m[0][2] + m[2][0]) / s;
        q[3] = (m[1][2] - m[2][1]) / s;
    } else {
        s = sqrtf(m[1][1] - m[2][2] - m[0][0] + 1.0f) * 2;
        q[1] = s * 0.25f;
        q[2] = (m[1][2] + m[2][1]) / s;
        q[0] = (m[1][0] + m[0][1]) / s;
        q[3] = (m[2][0] - m[0][2]) / s;
    }
}

extern void sceVu0CopyVector(float *out, float *in);             /* vector copy */
static inline void hhVu0Normalize(float *v0, float *v1) { sceVu0Normalize(v0, v1); }
static inline void hhVu0OuterProduct(float *v0, float *v1, float *v2) { sceVu0OuterProduct(v0, v1, v2); }

/* Look-at rotation: rows x, y, z with z along (at - eye) (or at itself when eye is 0). */
void func_00133690(float m[4][4], float *eye, float *at, float *up)
{
    float z[4];
    float x[4];
    float u[4];
    float y[4];

    if (eye == 0) {
        sceVu0CopyVector(z, at);
    } else {
        z[0] = at[0] - eye[0];
        z[1] = at[1] - eye[1];
        z[2] = at[2] - eye[2];
        z[3] = 0;
    }
    hhVu0Normalize(z, z);
    hhVu0Normalize(u, up);
    hhVu0OuterProduct(x, u, z);
    hhVu0Normalize(x, x);
    hhVu0OuterProduct(y, z, x);
    m[0][0] = x[0];
    m[0][1] = x[1];
    m[0][2] = x[2];
    m[0][3] = 0;
    m[1][0] = y[0];
    m[1][1] = y[1];
    m[1][2] = y[2];
    m[1][3] = 0;
    m[2][0] = z[0];
    m[2][1] = z[1];
    m[2][2] = z[2];
    m[2][3] = 0;
    m[3][0] = 0;
    m[3][1] = 0;
    m[3][2] = 0;
    m[3][3] = 1.0f;
}

/* VU0 micro-subroutine wrappers: load the operands into vf15.., run the routine at the
 * given micro address, and store vf31. */
void func_001337C0(void *out, void *in)
{
#ifdef EVA2_DESKTOP
    vu0_call(0xF20, out, in, 0, 0, 0, 0, 0);
#else
    __asm__ __volatile__(
        "lq $2, 0(%1)\n"
        "qmtc2.i $2, $vf15\n"
        "vcallms 0xF20\n"
        "qmfc2.i $2, $vf31\n"
        "sq $2, 0(%0)"
        : : "r"(out), "r"(in) : "$2", "memory");
#endif
}

void func_001337D8(void *out, void *in)
{
#ifdef EVA2_DESKTOP
    vu0_call(0xEE8, out, in, 0, 0, 0, 0, 0);
#else
    __asm__ __volatile__(
        "lq $2, 0x0(%1)\n"
        "qmtc2.i $2, $vf15\n"
        "vcallms 0xEE8\n"
        "qmfc2.i $2, $vf31\n"
        "sq $2, 0x0(%0)"
        : : "r"(out), "r"(in) : "$2", "memory");
#endif
}

void func_001337F0(void *out, void *a, void *b, void *c)
{
#ifdef EVA2_DESKTOP
    vu0_call(0x960, out, a, b, c, 0, 0, 0);
#else
    __asm__ __volatile__(
        "lq $2, 0x0(%3)\n"
        "qmtc2.i $2, $vf17\n"
        "lq $3, 0x0(%2)\n"
        "qmtc2.i $3, $vf16\n"
        "lq $2, 0x0(%1)\n"
        "qmtc2.i $2, $vf15\n"
        "vcallms 0x960\n"
        "qmfc2.i $2, $vf31\n"
        "sq $2, 0x0(%0)"
        : : "r"(out), "r"(a), "r"(b), "r"(c) : "$2", "$3", "memory");
#endif
}

void func_00133818(void *out, void *a, void *b, float t)
{
#ifdef EVA2_DESKTOP
    vu0_call(0xE28, out, a, b, 0, 0, t, 1);
#else
    __asm__ __volatile__(
        "mfc1 $2, %3\n"
        "qmtc2.i $2, $vf17\n"
        "lq $2, 0x0(%2)\n"
        "qmtc2.i $2, $vf16\n"
        "lq $3, 0x0(%1)\n"
        "qmtc2.i $3, $vf15\n"
        "vcallms 0xE28\n"
        "qmfc2.i $2, $vf31\n"
        "sq $2, 0x0(%0)"
        : : "r"(out), "r"(a), "r"(b), "f"(t) : "$2", "$3", "memory");
#endif
}

void func_00133840(void *out, void *a, void *b, void *c, void *d, float t)
{
#ifdef EVA2_DESKTOP
    vu0_call(0xE60, out, a, b, c, d, t, 1);
#else
    __asm__ __volatile__(
        "mfc1 $2, %5\n"
        "qmtc2.i $2, $vf19\n"
        "lq $2, 0x0(%4)\n"
        "qmtc2.i $2, $vf18\n"
        "lq $3, 0x0(%3)\n"
        "qmtc2.i $3, $vf17\n"
        "lq $2, 0x0(%2)\n"
        "qmtc2.i $2, $vf16\n"
        "lq $3, 0x0(%1)\n"
        "qmtc2.i $3, $vf15\n"
        "vcallms 0xE60\n"
        "qmfc2.i $2, $vf31\n"
        "sq $2, 0x0(%0)"
        : : "r"(out), "r"(a), "r"(b), "r"(c), "r"(d), "f"(t) : "$2", "$3", "memory");
#endif
}

void func_00133878(void *out, void *a, void *b)
{
#ifdef EVA2_DESKTOP
    vu0_call(0xF58, out, a, b, 0, 0, 0, 0);
#else
    __asm__ __volatile__(
        "lq $2, 0x0(%2)\n"
        "qmtc2.i $2, $vf16\n"
        "lq $3, 0x0(%1)\n"
        "qmtc2.i $3, $vf15\n"
        "vcallms 0xF58\n"
        "qmfc2.i $2, $vf31\n"
        "sq $2, 0x0(%0)"
        : : "r"(out), "r"(a), "r"(b) : "$2", "$3", "memory");
#endif
}

/* Cubic Hermite interpolation between p1 and p2 at t, with Catmull-Rom tangents from the
 * neighbours p0 and p3 (x, y, z). */
void func_00133898(float *out, float *p1, float *p2, float *p0, float *p3, float t)
{
    float t2, t3, h1, h2, h3, h4, m0, m1, d;

    d = p2[0] - p1[0];
    t2 = t * t;
    t3 = t2 * t;
    h1 = t3 * 2 - t2 * 3 + 1.0f;
    h3 = t3 - t2 * 2 + t;
    h4 = t3 - t2;
    m0 = (p1[0] - p0[0] + p2[0] - p1[0]) * 0.5f;
    h2 = t3 * -2.0f + t2 * 3;
    m1 = (d + p3[0] - p2[0]) * 0.5f;
    out[0] = h1 * p1[0] + h3 * m0 + h4 * m1 + h2 * p2[0];
    m0 = (p1[1] - p0[1] + p2[1] - p1[1]) * 0.5f;
    m1 = (p2[1] - p1[1] + p3[1] - p2[1]) * 0.5f;
    out[1] = h1 * p1[1] + h3 * m0 + h4 * m1 + h2 * p2[1];
    m0 = (p1[2] - p0[2] + p2[2] - p1[2]) * 0.5f;
    m1 = (p2[2] - p1[2] + p3[2] - p2[2]) * 0.5f;
    out[2] = h1 * p1[2] + h3 * m0 + h4 * m1 + h2 * p2[2];
}

extern void sceVu0ScaleVector(float *v0, float *v1, float t);      /* sceVu0ScaleVector */
extern void sceVu0ApplyMatrix(float *v0, float m[4][4], float *v1); /* sceVu0ApplyMatrix */
static inline float hhVu0InnerProduct(float *v0, float *v1) { return sceVu0InnerProduct(v0, v1); }
static inline void hhVu0ScaleVector(float *v0, float *v1, float t) { sceVu0ScaleVector(v0, v1, t); }
static inline void hhVu0ApplyMatrix(float *v0, float m[4][4], float *v1) { sceVu0ApplyMatrix(v0, m, v1); }

/* Inverse of a rotation (any scale) plus translation matrix; left with zero rotation rows
 * when singular. */
void func_001339E0(float out[4][4], float m[4][4])
{
    float t[3][4];
    float det, s;

    hhVu0OuterProduct(t[0], m[1], m[2]);
    hhVu0OuterProduct(t[1], m[2], m[0]);
    hhVu0OuterProduct(t[2], m[0], m[1]);
    det = hhVu0InnerProduct(m[0], t[0]);
    out[0][0] = t[0][0];
    out[1][0] = t[0][1];
    out[2][0] = t[0][2];
    out[0][1] = t[1][0];
    out[1][1] = t[1][1];
    out[2][1] = t[1][2];
    out[0][2] = t[2][0];
    out[1][2] = t[2][1];
    out[2][2] = t[2][2];
    out[3][0] = 0;
    out[3][1] = out[3][0];
    out[3][2] = out[3][0];
    out[0][3] = out[3][0];
    out[1][3] = out[3][0];
    out[2][3] = out[3][0];
    out[3][3] = 1.0f;
    if (det == 0)
        return;
    s = 1.0f / det;
    hhVu0ScaleVector(out[0], out[0], s);
    out[0][3] = 0;
    hhVu0ScaleVector(out[1], out[1], s);
    out[1][3] = 0;
    hhVu0ScaleVector(out[2], out[2], s);
    out[2][3] = 0;
    hhVu0ApplyMatrix(out[3], out, m[3]);
    out[3][0] = -out[3][0];
    out[3][1] = -out[3][1];
    out[3][2] = -out[3][2];
    out[3][3] = 1.0f;
}

extern void *sceDmaGetChan(int ch);                             /* sceDmaGetChan */
extern void sceDmaSend(void *ch, void *tag);                 /* DMA send (chain) */
extern void sceDmaSync(void *ch, int mode, int timeout);     /* DMA sync */
extern char D_001C8450[];                                       /* VU0 microcode packet 1 */
extern char D_001C9410[];                                       /* VU0 microcode packet 2 */

/* Upload the VU0 micro programs over VIF0 (channel 0, tag transfer on). */
void func_00133B80(void)
{
    int *ch;

    ch = sceDmaGetChan(0);
    *ch |= 0x40;
    sceDmaSend(ch, D_001C8450);
    sceDmaSync(ch, 0, 0);
    ch = sceDmaGetChan(0);
    *ch |= 0x40;
    sceDmaSend(ch, D_001C9410);
    sceDmaSync(ch, 0, 0);
}

void func_00133C08(void) {
}

extern void *D_002C06C8;                                        /* material pool */
extern void *hhMemPoolAlloc(void *pool);
extern void hhMemPoolFree(void *pool, void *p);
extern void *func_001BD148(void *d, int c, int n);              /* memset */
extern void func_00130728(void *tex);                           /* texture release */

typedef struct HHMaterial {
    char pad0[0x130];
    int color;          /* +0x130 */
    void *tex;          /* +0x134 */
    int i138;
    int i13C;
    int i140;
    int i144;
    int i148;
    int i14C;
    int i150;
    char pad154[0xC];
} HHMaterial;

/* Allocate a cleared material: grey colour, no texture. */
HHMaterial *func_00133C10(void)
{
    HHMaterial *m = hhMemPoolAlloc(D_002C06C8);

    func_001BD148(m, 0, sizeof(HHMaterial));
    m->color = 0x80808080;
    m->i13C = -1;
    m->i148 = 0;
    m->i14C = 0;
    m->i150 = 0;
    return m;
}

/* Free a material and release its texture. */
void func_00133C78(HHMaterial *m)
{
    if (m->tex != 0)
        func_00130728(m->tex);
    hhMemPoolFree(D_002C06C8, m);
}

void func_00133CB8(void) {
}

void func_00133CC0(void) {
}

void func_00133CC8(void) {
}
