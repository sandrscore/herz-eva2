#include "common.h"

#include "game_assert.h"

#ifndef NULL
#define NULL 0
#endif

/* text.c: word substitution in the keyed tables of unk_204b60, the two debug fonts
 * (gothic and mincho) with their spacing, and message records whose %-words are
 * replaced by per-message values. */
#define MAXWORD 36

typedef struct Word {
    char *str[2];                   /* +0x0 the word, its replacement */
    int len[2];                     /* +0x8 */
} Word;

typedef struct KeyEnt {
    unsigned char a;                /* +0x0 */
    unsigned char key;              /* +0x1 */
    unsigned char b;                /* +0x2 */
    unsigned char pad;
    int off;                        /* +0x4 from the table start */
} KeyEnt;

typedef struct KeyHdr {
    int magic;                      /* +0x0 */
    int count;                      /* +0x4 */
    int off;                        /* +0x8 entries */
} KeyHdr;

typedef struct TextEv {
    int key;                        /* +0x00 */
    int pad[2];
    int a, k, b;                    /* +0x0C the entry's bytes */
    int stop;                       /* +0x18 set by the callback to stop */
    void (*func)(struct TextEv *ev);    /* +0x1C */
    char *data;                     /* +0x20 */
} TextEv;

typedef struct KeyTbl {             /* unk_204b60 */
    KeyHdr *data;                   /* +0x000 */
    void *buf;                      /* +0x004 */
    Word words[MAXWORD];            /* +0x008 */
    int nword;                      /* +0x248 */
} KeyTbl;

typedef struct HHFontSet {
    char pad[0x20];
    unsigned char *info;            /* +0x20 (+6, +7: default spacing) */
} HHFontSet;

typedef struct FontSlot {
    HHFontSet *font;                /* +0x00 */
    int sx, sy;                     /* +0x04 spacing */
    int cw, ch;                     /* +0x0C character size */
    int ref;                        /* +0x14 */
} FontSlot;

typedef struct Fonts {
    FontSlot slot[2];               /* +0x00 gothic, mincho */
    int cur;                        /* +0x30 */
} Fonts;

typedef struct TextRect {
    int x, y;                       /* +0x0 */
    int w, h;                       /* +0x8 */
} TextRect;

typedef struct MsgRec {
    unsigned short count;           /* +0x0 */
    unsigned short pad;
    int a, b;
} MsgRec;

typedef struct MsgHdr {
    int magic;                      /* +0x0 */
    int pad;                        /* +0x4 */
    unsigned short off0;            /* +0x8 */
    unsigned short pad0a;
    unsigned short off1;            /* +0xC */
    unsigned short pad0e;
} MsgHdr;

typedef struct Msg {
    int state;                      /* +0x00 */
    MsgHdr *data;                   /* +0x04 */
    MsgHdr *base;                   /* +0x08 */
    char *p0;                       /* +0x0C */
    char *p1;                       /* +0x10 */
    char pad14[0x14];
    struct MsgState {
        int id;                     /* +0x28 */
        int sel;                    /* +0x2C */
        int pad30;
        int word[46];               /* +0x34 (codes 0x8000..0x8023) */
    } st;
} Msg;

typedef struct Msgs {
    MsgRec *rec;                    /* +0x00 */
    int pad;
    Msg *slot[32];                  /* +0x08 */
} Msgs;

extern KeyTbl *D_002CA828[4];
extern Fonts D_002CA838;
extern Msgs D_002CA870;
extern const char *D_001DA278[2];                               /* font file names */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern void *func_0014A420(int size);                           /* debug alloc */
extern int func_001BE594(const char *a, const char *b);         /* strcmp */
extern int func_001BEBB0(const char *a, const char *b, int n);  /* strncmp */
extern char *func_001BED68(char *d, const char *s, int n);      /* strncpy */
extern int func_001BE7EC(const char *s);                        /* strlen */
extern HHFontSet *func_00116920(void);
extern void func_00116708(HHFontSet *font);
extern void hhFontLoadByName(HHFontSet *font, const char *name);
extern void func_00131BC8(HHFontSet *font);                     /* current font */
extern HHFontSet *func_00131BD8(void);
extern int func_0014FBE8(int x, int w);                         /* align x */
extern int func_0014FC10(int y, int h);                         /* align y */
void func_00147A20(int i, int w, int h);
void func_00147A70(int i, int x, int y);
void func_00147DE8(int i);
void func_00147ED8(int i);
int func_00147E90(void);

#define tbls D_002CA828
#define fonts D_002CA838
#define msgs D_002CA870

/* Set (repl != NULL) or remove a substitution in table t. */
void func_001474A8(int t, char *word, char *repl)
{
    int i;
    int j;
    KeyTbl *q;
    int n;
    KeyTbl *p;

    if (t != -1) {
#line 258
        ASSERT(word!=NULL);
        for (i = 0; i < tbls[t]->nword; i++) {
            if (func_001BE594(word, tbls[t]->words[i].str[0]) == 0)
                break;
        }
#line 264
        ASSERT(i<MAXWORD);
        if (repl != NULL) {
            char *lengths, *strings, *last;
            char **replPtr;
            int *wordLen;
#ifdef __R5900__
            register int offset __asm__("$3");
#else
            int offset;
#endif
            int replacement, replacementLen;

            q = tbls[t];
            offset = i * sizeof(Word);
            /* On EE the replacement pointer and length share the same byte offset. */
            replacement = offset + sizeof(char *);
            replacementLen = offset + sizeof(int);
            lengths = (char *)q->words[0].len;
            strings = (char *)q->words[0].str;
            *(char **)(strings + offset) = word;
            wordLen = (int *)(lengths + offset);
            replPtr = (char **)(strings + replacement);
            *replPtr = repl;
            n = func_001BE7EC(word);
            *wordLen = n;
            last = (char *)tbls[t]->words[0].len;
            *(int *)(last + replacementLen) = func_001BE7EC(repl);
            if (i == tbls[t]->nword)
                tbls[t]->nword = i + 1;
        } else {
            if (i < tbls[t]->nword)
                tbls[t]->nword--;
            for (j = i; j < tbls[t]->nword; j++) {
                p = tbls[t];
                p->words[j].str[0] = p->words[j + 1].str[0];
                p->words[j].str[1] = p->words[j + 1].str[1];
                p->words[j].len[0] = p->words[j + 1].len[0];
                p->words[j].len[1] = p->words[j + 1].len[1];
            }
        }
    }
}

/* Copy src to dst with the substitutions of table t applied. */
void func_00147668(int t, char *src, char *dst)
{
    int i;
    Word *w;

    if (t != -1 && src != NULL) {
        for (i = 0; i < tbls[t]->nword; i++)
            w = &tbls[t]->words[i];
        while (*src != 0) {
            for (i = 0; i < tbls[t]->nword; i++) {
                w = &tbls[t]->words[i];
                if (func_001BEBB0(src, w->str[0], w->len[0]) == 0) {
                    func_001BED68(dst, w->str[1], w->len[1]);
                    src += w->len[0];
                    dst += w->len[1];
                    break;
                }
            }
            if (i == tbls[t]->nword)
                *dst++ = *src++;
        }
        *dst = 0;
    }
}

/* Call ev->func for each entry of table t with ev's key (once per distinct data). */
void func_001477F8(int t, TextEv *ev)
{
    KeyHdr *h;
    KeyEnt *e;
    int k, j;
    KeyTbl **init, **tp;
    KeyEnt *ek;
    KeyEnt *ep;

    if (t != -1) {
        init = &tbls[t];
        h = (*init)->data;
        e = (KeyEnt *)((char *)h + h->off);
        k = 0;
        if (k < h->count) {
            tp = init;
#ifdef __R5900__
            /* Keep the initial table lookup separate from the copy held across callbacks. */
            __asm__ volatile ("" : "+r"(init));
#endif
            do {
                ep = &e[k];
                ek = ep;
                if (ev->key == ek->key) {
                    for (j = 0; j < k && (ep = &e[j], ev->key != ep->key || e[k].off != ep->off); j++)
                        ;
                    if (k == j) {
                        ep = &e[k];
                        ev->a = ep->a;
                        ev->k = ep->key;
                        ev->b = ep->b;
                        ev->data = (char *)(*tp)->data + ep->off;
                        ev->func(ev);
                        if (ev->stop) {
                            ev->stop = 0;
                            return;
                        }
                    }
                }
                k++;
            } while (k < h->count);
        }
    }
}

/* Text size in characters (2 bytes each) and lines. */
void func_00147960(int *w, int *h, const char *s)
{
    int n = 0;

    *h = 1;
    *w = 1;
    while (*s != 0) {
        if (*s == '\n') {
            if (*w < n)
                *w = n;
            n = 0;
            (*h)++;
        } else {
            n++;
        }
        s++;
    }
    if (n > 0 && *w < n)
        *w = n;
    *w = (*w + 1) / 2;
}

int *func_001479F8(void)
{
    return &fonts.slot[fonts.cur].cw;
}

void func_00147A20(int i, int w, int h)
{
    fonts.slot[i].cw = w;
    (&fonts.slot[i].cw)[1] = h;}

int *func_00147A48(void)
{
    return &fonts.slot[fonts.cur].sx;
}

void func_00147A70(int i, int x, int y)
{
    fonts.slot[i].sx = x;
    fonts.slot[i].sy = y;
}

void func_00147A98(int i, HHFontSet *font)
{
    func_00147A70(i, font->info[6], font->info[7]);
    func_00147A20(i, 0, 2);
}

void func_00147AD8(void)
{
    func_001BD148(&fonts, 0, sizeof(fonts));
}

void func_00147B00(void)
{
}

void func_00147B08(void)
{
    fonts.cur = 0;
    fonts.slot[fonts.cur].font = func_00131BD8();
    fonts.slot[fonts.cur].ref = 1;
    func_00147A98(fonts.cur, fonts.slot[fonts.cur].font);
}

void func_00147B78(TextRect *r, int x, int y, int cols, int rows)
{
    r->w = (fonts.slot[fonts.cur].sx + fonts.slot[fonts.cur].cw) * cols;
    r->x = func_0014FBE8(x, r->w);
    /* ch read as the second of the cw/ch pair (func_001479F8 hands the pair out) */
    r->h = (fonts.slot[fonts.cur].sy + (&fonts.slot[fonts.cur].cw)[1]) * rows;
    r->h -= (&fonts.slot[fonts.cur].cw)[1];
    r->y = func_0014FC10(y, r->h);
}

int func_00147C58(void)
{
    return *func_00147A48() + *func_001479F8();
}

int func_00147C90(void)
{
    return func_00147A48()[1] + func_001479F8()[1];
}

void func_00147CC8(int i)
{
    if (++fonts.slot[i].ref == 1) {
        fonts.slot[i].font = func_00116920();
        hhFontLoadByName(fonts.slot[i].font, D_001DA278[i]);
        func_00147A98(i, fonts.slot[i].font);
        func_00147DE8(i);
    }
}

void func_00147D70(int i)
{
    if (--fonts.slot[i].ref == 0) {
        func_00116708(fonts.slot[i].font);
        func_001BD148(&fonts.slot[i], 0, sizeof(FontSlot));
        func_00147DE8(0);
    }
}

void func_00147DE8(int i)
{
    if (fonts.slot[i].ref > 0) {
        fonts.cur = i;
        func_00131BC8(fonts.slot[i].font);
    }
}

void func_00147E38(TextRect *r, const char *s)
{
    int w, h;
    int z = 0;                  /* (permuter) a once-only loop keeps the stores after ra's restore */

    func_00147960(&w, &h, s);
    func_00147B78(r, 0x4000, 0x4000, w, h);
    do {
        r->w = w;
        r->h = h;
    } while (z);
}

int func_00147E90(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (msgs.slot[i] == NULL)
            return i;
    }
    return -1;
}

__asm__(".align 3");             /* old-as bug: keeps the lui below from becoming lw */
void func_00147ED8(int i)
{
    struct MsgState *st = &msgs.slot[i]->st;

    func_001BD148(st, 0, sizeof(*st));
    st->id = i;
    st->sel = -1;
}

/* Replace the word codes 0x8000..0x8023 in record n's text with message i's values. */
void func_00147F30(int i, int n, short *s)
{
    int c;

    for (c = msgs.rec[n].count; c != 0; c--, s++) {
        if (*s < 0 && (unsigned short)*s <= 0x8023)
            *s = msgs.slot[i]->st.word[(unsigned short)*s - 0x8000U];
    }
}

void func_00147FB0(void)
{
    func_001BD148(&msgs, 0, sizeof(msgs));
}

void func_00147FD8(void)
{
    func_001BD148(&msgs, 0, sizeof(msgs));
}

int func_00148000(MsgHdr *data)
{
    int i;

    i = func_00147E90();
    if (i != -1) {
        msgs.slot[i] = func_0014A420(sizeof(Msg));
        func_001BD148(msgs.slot[i], 0, sizeof(Msg));
        msgs.slot[i]->state = 0;
        msgs.slot[i]->p0 = (char *)data + data->off0;
        msgs.slot[i]->data = data;
        msgs.slot[i]->base = data;
        msgs.slot[i]->p1 = (char *)data + data->off1;
        func_00147ED8(i);
    }
    return i;
}
