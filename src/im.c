/* im.c: inner-monologue events (im%04d). An event runs a script from game/imcode.bin with
 * its texts from game/imtext.bin, shows face plates, and leaves memories. */
#include "common.h"
#include "game_assert.h"

#define NULL 0

typedef __builtin_va_list hh_va_list;

typedef struct ImCode {
    int handle;                     /* script slot, -1 when none */
    int number;
    char *buffer;
} ImCode;

typedef struct ImText {
    int handle;                     /* text table, -1 when none */
    int number;
    void *buffer;
} ImText;

typedef struct ImFace {
    int slot;                       /* +0x58 face plate, -1 when none */
    int chara;                      /* +0x5C */
    int expr;                       /* +0x60 */
    int size;                       /* +0x64 */
    int ofs;                        /* +0x68 expression set */
} ImFace;

typedef struct Im {
    short number;                   /* +0x00 */
    short pad2[7];
    short list[32];                 /* +0x10 */
    unsigned char count;            /* +0x50 entries in list */
    unsigned char busy;             /* +0x51 */
    unsigned char pad52[2];
    unsigned char act;              /* +0x54 the acting person */
    unsigned char pas;              /* +0x55 the person acted on */
    unsigned char x56, x57;         /* +0x56 */
    ImFace face;                    /* +0x58 */
    char pad6c[0x20];
    ImCode code;                    /* +0x8C */
    ImText text;                    /* +0x98 */
    char padA4[0x10];
    int kind;                       /* +0xB4 */
} Im;

typedef struct ImInfo {
    char pad0[5];
    unsigned char x5;               /* +0x05 */
    unsigned char emo;              /* +0x06 */
    unsigned char emon;             /* +0x07 */
    char pad8[0x10];
    unsigned char bits;             /* +0x18 */
    unsigned char x19;              /* +0x19 */
    unsigned char fa, fb;           /* +0x1A memory callbacks for act and pas */
    char pa[8];                     /* +0x1C their parameters */
    char pb[8];                     /* +0x24 */
} ImInfo;

typedef struct ImMemParam {
    unsigned char kind;
    unsigned char x1;
    unsigned short power;
} ImMemParam;

typedef struct ImMoodParam {
    unsigned char pos, neg;         /* memory kinds for a good and a bad mood */
    short w[3];                     /* weights of the three relations */
} ImMoodParam;

/* A text event (text.c): plays message number from the event texts. */
typedef struct ImTextEv {
    int x0;
    int number;
} ImTextEv;

typedef void (*ImMemFunc)(int a, int b, Im *im, void *param);

typedef struct ImFiles {
    int code;                       /* archive of game/imcode.bin */
    int text;                       /* game/imtext.bin */
    char buf[0x800];                /* the last message */
} ImFiles;

extern ImFiles D_0031C420;
extern const char *D_001DD6C8[];                                /* the script's start labels */
extern int D_001D3910;                                          /* debug switches */
extern int D_0038EA94[1000][4];                                 /* run counts by kind */
extern int D_0038DAF4[1000];                                    /* per-event bits */
extern ImMemFunc D_001DD6D8[7];

extern int func_001433A8(const char *fmt, ...);                 /* debug print */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_0014FBD0(int v, int lo, int hi);                /* clamp */
extern int func_00146858(const char *name);                     /* archive open */
extern int func_00146A10(const char *filename);                 /* text archive open */
extern void func_001468F0(int fd);                              /* archive close */
extern char *func_001469B8(int sno, int n);
extern int func_00146988(int sno, int n);
extern void func_00146B30(int sno, int n, void *dst);
extern int func_00148000(void *data);                           /* code: load */
extern void func_001481B8(int sno);                             /* code: free */
extern void func_001485D8(int sno, int sel);
extern void func_00148600(int sno);
extern void func_00148570(int sno, const char *label, Im *im);  /* code: run from a label */
extern void func_00148668(int sno, const char *var, int v);     /* code: set a variable */
extern void *func_0014A420(int size);                           /* debug alloc */
extern void func_0014A530(void *p);                             /* debug free */
extern int func_00147218(void *data);                           /* text: load */
extern void func_00147338(int i);                               /* text: free */
extern char *func_00147398(int i, int key);
extern void func_00147668(int t, char *src, char *dst);
extern void func_001477F8(int t, void *ev);
extern void func_00162480(int person, int a, int b, int c, const char *fmt, int who, int voice);
extern void func_00163930(int size);
extern int func_00163278(int chara, int expr);
extern int func_00163798(int slot, int chara, int expr);
extern int func_00168560(Im *im);                               /* bumpu: which person is the player */
extern ImInfo *func_00181878(int n);
extern ImInfo *func_00181898(int n);
extern void func_001581C0(int cid, int emo, int n);
extern int func_00152C08(int a, int b);
extern int func_00152C40(int a, int b);
extern int func_00152C78(int a, int b);
extern int func_00169300(int v);
extern int func_001C0FA0(const char *fmt, hh_va_list ap);       /* vprintf */
extern void *func_001579A8(int cid, unsigned int time, unsigned char sub, int who, int what,
                           unsigned short tag, unsigned char kind, int power);

/* The script call trace every opcode file includes; unused here, so only its strings remain. */
static inline void im_trace(int on, const char *name, const char *fmt, ...)
{
    hh_va_list ap;

    if (on) {
        func_001433A8("%s(", name);
        __builtin_stdarg_start(ap, fmt);
        func_001C0FA0(fmt, ap);
        func_001433A8(")\n");
    }
}

ImInfo *func_00168FB8(int n);
int func_00169000(int n, int k);
void func_00168E20(Im *im, int chara, int expr);

/* $a, $b, $c: the three persons of the event. */
void func_001685B8(int sno, Im *im)
{
    func_00148668(sno, "$a", im->act);
    func_00148668(sno, "$b", im->pas);
    func_00148668(sno, "$c", im->x56);
}

void func_00168618(int t)
{
}

void func_00168620(void)
{
    func_001BD148(&D_0031C420, 0, sizeof(D_0031C420));
    D_0031C420.code = func_00146858("game/imcode.bin");
    D_0031C420.text = func_00146A10("game/imtext.bin");
}

void func_00168678(void)
{
    func_001468F0(D_0031C420.code);
    func_001468F0(D_0031C420.text);
    func_001BD148(&D_0031C420, 0, sizeof(D_0031C420));
}

void func_001686B8(Im *im)
{
    im->code.buffer = NULL;
    im->code.handle = -1;
    im->code.number = -1;
}

/* gmImCodeLoad */
int func_001686D0(Im *im, int number)
{
    ImCode *code = &im->code;

    if (code->buffer != NULL) {
        func_001433A8("gmImCodeLoad(%p) number:(%d) code->number:(%d)\n", im, im->number, code->number);
        func_001433A8("act(%d) pas(%d)\n", im->act, im->pas);
    }
#line 163
    ASSERT(code->buffer==NULL);
    ASSERT(code->handle==-1);
    code->buffer = func_001469B8(D_0031C420.code, number);
    code->handle = func_00148000(code->buffer);
    code->number = number;
    return code->handle;
}

/* gmImCodeFree */
void func_001687A8(Im *im)
{
    func_001433A8("gmImCodeFree(%p) num:(%d) act:(%d) pas:(%d)\n", im, im->number, im->act, im->pas);
    if (im->code.handle != -1)
        func_001481B8(im->code.handle);
    func_001686B8(im);
}

void func_00168800(Im *im)
{
    im->text.buffer = NULL;
    im->text.handle = -1;
    im->text.number = -1;
}

int func_00168818(Im *im, int number)
{
    ImText *text = &im->text;

    if (text->buffer != NULL)
        func_001433A8("text->number:(%d)\n", text->number);
#line 239
    ASSERT(text->buffer==NULL);
    ASSERT(text->handle==-1);
    text->buffer = func_0014A420(func_00146988(D_0031C420.text, number));
    func_00146B30(D_0031C420.text, number, text->buffer);
    text->handle = func_00147218(text->buffer);
    text->number = number;
    return text->handle;
}

void func_001688F0(Im *im)
{
    ImText *text = &im->text;

    if (text->handle != -1)
        func_00147338(text->handle);
    if (text->buffer != NULL)
        func_0014A530(text->buffer);
    func_00168800(im);
}

void func_00168950(Im *im)
{
    func_001686B8(im);
    func_00168800(im);
}

void func_00168978(Im *im)
{
    func_001687A8(im);
    func_001688F0(im);
    im->busy = 0;
}

INCLUDE_RODATA("asm/nonmatchings/im", D_0020C820);

INCLUDE_RODATA("asm/nonmatchings/im", D_0020C828);

INCLUDE_RODATA("asm/nonmatchings/im", D_0020C830);

/* Run an event: from the start label for the player's part in it. */
void func_001689A8(Im *im)
{
    int r = func_00168560(im);
    int sno, t;

    if (r) {
        func_001433A8("im%04d.\n", im->number);
        sno = func_001686D0(im, im->number);
        t = func_00168818(im, im->number);
        func_00168618(t);
        func_001685B8(sno, im);
        func_001485D8(sno, t);
        func_00148600(sno);
        func_00148570(sno, D_001DD6C8[r], im);
        func_001687A8(im);
        func_001688F0(im);
    } else {
        sno = func_001686D0(im, im->number);
        func_001685B8(sno, im);
        func_00148570(sno, D_001DD6C8[0], im);
        func_001687A8(im);
    }
}

char *func_00168AC0(Im *im, int key)
{
    int t = im->text.handle;
    char *m = func_00147398(t, key);

    if (m == NULL)
        return NULL;
    func_00147668(t, m + 8, D_0031C420.buf);
    return D_0031C420.buf;
}

char *func_00168B18(Im *im, int key)
{
    char *m = func_00168AC0(im, key);

    if (m == NULL) {
        m = "……。";
        if (D_001D3910 & 1)
            m = "（メッセージがありません。）";
        func_001433A8("☆ メッセージが見つかりません。 number:(%08X)\n", key);
    }
    return m;
}

void func_00168B88(Im *im)
{
    int k;
    int n;

    switch (im->kind) {
    case 0:
        k = 0;
        break;
    case 1:
        k = 1;
        break;
    case 2:
        k = 2;
        break;
    default:
        k = 3;
        break;
    }
    n = func_0014FBD0(im->number, 0, 999);
    D_0038EA94[n][k]++;
}

int func_00168C10(Im *im, int key)
{
    int i;

    for (i = 0; i < im->count; i++) {
        func_001433A8("[%d]:(%d)\n", i, im->list[i]);
        if (key == im->list[i])
            return 1;
    }
    return 0;
}

/* A message key: a, plus b and c in the next bytes when on. */
int func_00168CA8(int on, int a, int b, int c)
{
    int r = a;

    if (on) {
        r = 16;                     /* permuter find: the shift count through r hoists a + (b << 8) */
        r = a + (b << 8) + (c << r);
    }
    return r;
}

#ifdef NON_MATCHING /* register allocation: the original keeps the text handle and the speaker in other saved registers */
/* Show message key as person's line. */
void func_00168CC8(Im *im, int person, int key)
{
    int t = im->text.handle;
    int *m = (int *)func_00147398(t, key);
    int who;

    if (m != NULL) {
        who = -1;
        func_00147668(t, (char *)(m + 2), D_0031C420.buf);
        func_00168E20(im, person, m[1]);
        if (person == im->face.chara)
            who = im->face.slot;
        func_00162480(person, im->act, im->pas, im->x56, D_0031C420.buf, who, m[0]);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/im", func_00168CC8);
#endif

void func_00168D98(ImTextEv *ev)
{
    void *buf = func_0014A420(func_00146988(D_0031C420.text, ev->number));
    int t;

    func_00146B30(D_0031C420.text, ev->number, buf);
    t = func_00147218(buf);
    func_001477F8(t, ev);
    func_00147338(t);
    func_0014A530(buf);
}

void func_00168E20(Im *im, int chara, int expr)
{
    ImFace *f = &im->face;

    if (f->chara && expr && f->size && !func_00169000(im->number, 4)) {
        if (f->slot == -1) {
            if (f->chara != chara) {
                expr = f->expr;
                chara = f->chara;
            }
            if (expr) {
                func_00163930(f->size);
                f->expr = expr + f->ofs * 9;
                f->slot = func_00163278(chara, f->expr);
            }
        } else if (f->chara == chara) {
            f->expr = expr + f->ofs * 9;
            f->slot = func_00163798(f->slot, chara, f->expr);
        }
    }
}

int func_00168F08(int k, int n)
{
    return (D_0038DAF4[func_0014FBD0(n, 0, 999)] >> k) & 1;
}

void func_00168F50(int k, int n)
{
    D_0038DAF4[func_0014FBD0(n, 0, 999)] |= 1 << k;
}

void func_00168FA8(void)
{
}

void func_00168FB0(void)
{
}

ImInfo *func_00168FB8(int n)
{
    return func_00181878(n);
}

ImInfo *func_00168FD0(int n)
{
    return func_00181878(n);
}

ImInfo *func_00168FE8(int n)
{
    return func_00181898(n);
}

int func_00169000(int n, int k)
{
    return (func_00168FB8(n)->bits >> k) & 1;
}

int func_00169030(int n)
{
    return func_00168FB8(n)->x5;
}

int func_00169050(int n)
{
    return func_00168FB8(n)->x19;
}

#ifdef NON_MATCHING /* only the first test differs: the original loads pas for the first callback in its delay slot (beq, not beql) */
/* Leave the event's memories with the acting and the acted-on person. */
void func_00169070(Im *im)
{
    ImInfo *info = func_00168FB8(im->number);

    if (im->act >= 1 && im->act <= 16 && info->fa < 7 && D_001DD6D8[info->fa] != NULL)
        D_001DD6D8[info->fa](im->act, im->pas, im, info->pa);
    if (im->pas >= 1 && im->pas <= 16 && info->fb < 7 && D_001DD6D8[info->fb] != NULL)
        D_001DD6D8[info->fb](im->pas, im->act, im, info->pb);
    if (info->emon)
        func_001581C0(im->act, info->emo, info->emon);
    { void *no_sibcall_ = &im; }    /* the original does not tail-call */
}
#else
INCLUDE_ASM("asm/nonmatchings/im", func_00169070);
#endif

void func_00169160(int a, int b, Im *im, ImMemParam *p)
{
    int what = 0;
    int b1 = im->pas;
    int b2 = im->x56;
    int b3 = im->x57;

    if (b1)
        what = 1 << b1;
    if (b2)
        what |= 1 << b2;
    if (b3)
        what |= 1 << b3;
    func_001579A8(a, -1, 0, 1 << im->act, what, im->number, p->kind, p->power);
    do { } while (0);
}

#ifdef NON_MATCHING /* the mood is divided into the argument register and the two outer shifts are computed before their tests */
void func_001691E0(int a, int b, Im *im, ImMoodParam *p)
{
    int v1, v2, v3, v, what, b1, b2, b3;
    unsigned char kind;

    v1 = func_00169300(func_00152C08(a, b)) * p->w[0];
    v2 = func_00169300(func_00152C40(a, b)) * p->w[1];
    v3 = func_00169300(func_00152C78(a, b)) * p->w[2];
    v = (v1 + v2 + v3) / 100;
    what = 0;
    if (v > 0) {
        kind = p->pos;
    } else {
        kind = p->neg;
        v = -v;
    }
    b1 = im->pas;
    b2 = im->x56;
    b3 = im->x57;
    if (b1)
        what = 1 << b1;
    if (b2)
        what |= 1 << b2;
    if (b3)
        what |= 1 << b3;
    func_001579A8(a, -1, 0, 1 << im->act, what, im->number, kind, v);
    do { } while (0);
}
#else
INCLUDE_ASM("asm/nonmatchings/im", func_001691E0);
#endif
