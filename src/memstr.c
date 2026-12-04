#include "common.h"
#include "game_assert.h"

#define NULL 0
#define Arraysize(a) (sizeof(a) / sizeof((a)[0]))

/* memstr.c: turns a character's memory into a sentence. Each character has a word file
 * (game/mw%03d.dat) of word categories; a memory picks one word per part (prefix, when,
 * where, who, ...) at random among the category's choices and the parts are concatenated. */

typedef struct Mem {
    unsigned int time;              /* +0x00 */
    int who;                        /* +0x04 */
    int what;                       /* +0x08 */
    unsigned char type;             /* +0x0C */
    unsigned char sub;              /* +0x0D place */
    unsigned short tag;             /* +0x0E action */
    unsigned char kind;             /* +0x10 */
    unsigned char rate;             /* +0x11 */
    unsigned short power;           /* +0x12 */
} Mem;

typedef struct Chara {
    char pad0[0x23C];
    Mem *mem;                       /* +0x23C */
} Chara;

/* Word file: three offsets into data[]: the category list, the per-category index tables
 * and the text. Each choice list is a run of strings ending in "\1". */
typedef struct MwData {
    int cats;
    int index;
    int text;
    char data[1];
} MwData;

typedef struct MwCat {
    int cat;
    int off;
} MwCat;

typedef struct MemStr {
    unsigned int flags;             /* +0x00 parts to build */
    int cond;                       /* +0x04 */
    int cid;                        /* +0x08 the character remembering */
    int other;                      /* +0x0C */
    Mem *mem;                       /* +0x10 */
    MwData *words;                  /* +0x14 */
    char *prefix;                   /* +0x18 */
    char *when;                     /* +0x1C */
    char *where;                    /* +0x20 */
    char *whereconj;                /* +0x24 */
    char *who;                      /* +0x28 */
    char *whoconj;                  /* +0x2C */
    char *whom;                     /* +0x30 */
    char *whomconj;                 /* +0x34 */
    char *item;                     /* +0x38 */
    char *action;                   /* +0x3C */
    char *suffix;                   /* +0x40 */
    char *impress;                  /* +0x44 */
} MemStr;

/* How long ago: below `limit` minutes, handler `kind` picks the word. */
typedef struct MwWhen {
    int limit;
    short idx;
    short kind;
} MwWhen;

typedef struct GmDate {
    int year, month, day, hour, min, wday;
} GmDate;

extern int func_001433A8(const char *fmt, ...);                 /* debug print */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern char *func_001BEA00(char *dst, const char *src, int n);  /* strncat */
extern int func_001BE7EC(const char *s);                        /* strlen */
extern int func_00114A30(const char *name);                     /* file size */
extern void *func_0014A420(int size);                           /* alloc */
extern void func_0014A530(void *p);                             /* free */
extern void hhFileLoadByName(const char *name, void *dst);
extern int func_0010CC00(int n);                                /* random below n */
extern Chara *func_001596F8(int cid);
extern int func_00158108(int cid);                              /* memory slots */
extern int func_00159538(int cid);                              /* place */
extern int func_001595B0(unsigned int bits);
extern unsigned int func_0015ABD0(void);                        /* now */
extern void func_0015AC18(int *hm, unsigned int t);
extern int func_0015AC50(GmDate *a, GmDate *b);
extern void func_0015ACB0(GmDate *d, unsigned int t);
extern char *func_001697C8(int cid, int who);

extern Mem *(*D_001DCC00[11])(int cid, int arg);    /* memorysearchlist */
extern unsigned int D_001DCBE0[];       /* parts built for each sentence kind */
extern signed char D_001DC9A8[17][17];  /* familiarity of each character toward another */
extern GmDate D_001DCAD0[2];
extern MwWhen D_001DCB08[22];
extern void (*D_001DCC30[])(MemStr *ms, MwWhen *w, int dt);
extern signed char D_001DCC40[], D_001DCC58[], D_001DCC70[];
extern signed char D_001DCBB8[];        /* area of each place */
extern char D_0031BB48[0x80];

/* gcc 2.96 drops every sibling call in a function that takes a local's address. */
#define GM_NO_SIBCALL(v) { void *no_sibcall_ = &(v); }

#define memorysearchlist D_001DCC00

void func_0015DF38(MemStr *ms);
int func_0015DF58(MemStr *ms);
int func_0015DDE8(int cid, Mem *mem, int cond, char *buf, int size);
int func_0015E038(MemStr *ms, char *buf, int size);
void func_0015E160(MemStr *ms, int level);
void func_0015E1F8(MemStr *ms);
void func_0015E260(MemStr *ms);
void func_0015E488(MemStr *ms);
void func_0015E5A0(MemStr *ms);
void func_0015E650(MemStr *ms);
char *func_0015E558(MwData *words, int cid, int who);
void func_0015E658(MemStr *ms);
void func_0015E698(MemStr *ms);
void func_0015E700(MemStr *ms);
char *func_0015E7A8(MwData *d, int cat, int idx);

/* Debug: print every word of each of a character's memories. */
void func_0015DB88(int cid)
{
    char buf[0x80];
    MemStr ms;
    MwData *words;
    Chara *c;
    int size, i, n;

    func_001BE248(buf, "game/mw%03d.dat", cid);
    size = func_00114A30(buf);
    func_001433A8("filesize %d\n", size);
    words = func_0014A420(size);
    hhFileLoadByName(buf, words);
    c = func_001596F8(cid);
    n = func_00158108(cid);
    for (i = 0; i < n; i++) {
        Mem *m = &c->mem[i];

        if (m->type != 0) {
            func_0015DF38(&ms);
            ms.flags = 0xFF;
            ms.mem = m;
            ms.words = words;
            ms.cond = 0;
            ms.cid = cid;
            buf[0] = 0;
            func_0015DF58(&ms);
            func_0015E038(&ms, buf, sizeof(buf));
        }
    }
    func_0014A530(words);
}

/* Find a memory with search `condition` and write its sentence of kind `kind`; -1 if none. */
int func_0015DCB8(int cid, int arg, int condition, int kind, char *buf, int size)
{
    Mem *mem;

#line 393 "memstr.c"
    ASSERT(condition >= 0 && condition < Arraysize(memorysearchlist));
    if (memorysearchlist[condition] == NULL)
        return -1;
    mem = memorysearchlist[condition](cid, arg);
    if (mem == NULL)
        return -1;
    return func_0015DDE8(cid, mem, kind, buf, size);
}

const char *func_0015DDA0(int cid, int arg, int condition, int kind)
{
    if (func_0015DCB8(cid, arg, condition, kind, D_0031BB48, sizeof(D_0031BB48)) == -1)
        return "………";
    return D_0031BB48;
}

/* Build the sentence for one memory; parts are dropped (func_0015E160) until it fits. */
int func_0015DDE8(int cid, Mem *mem, int cond, char *buf, int size)
{
    char name[0x20];
    MemStr ms;
    MwData *words;
    int len, i;

    func_001BE248(name, "game/mw%03d.dat", cid);
    words = func_0014A420(func_00114A30(name));
    hhFileLoadByName(name, words);
    func_0015DF38(&ms);
    ms.cond = cond;
    ms.flags = D_001DCBE0[cond];
    buf[0] = 0;
    ms.mem = mem;
    ms.cid = cid;
    ms.words = words;
    func_0015DF58(&ms);
    len = func_0015E038(&ms, buf, size);
    if (len > 96) {
        for (i = 0; i < 4; i++) {
            func_0015E160(&ms, i);
            buf[0] = 0;
            len = func_0015E038(&ms, buf, size);
            if (len < 96)
                break;
        }
        if (i == 4)
            len = -1;
    }
    func_0014A530(words);
    return len;
}

void func_0015DF38(MemStr *ms)
{
    GM_NO_SIBCALL(ms);
    func_001BD148(ms, 0, sizeof(*ms));
}

int func_0015DF58(MemStr *ms)
{
    if (ms->flags & 0x01)
        func_0015E1F8(ms);
    if (ms->flags & 0x02)
        func_0015E260(ms);
    if (ms->flags & 0x04)
        func_0015E488(ms);
    if (ms->flags & 0x08)
        func_0015E5A0(ms);
    if (ms->flags & 0x10)
        func_0015E650(ms);
    if (ms->flags & 0x20)
        func_0015E658(ms);
    if (ms->flags & 0x40)
        func_0015E698(ms);
    if (ms->flags & 0x80)
        func_0015E700(ms);
}

int func_0015E038(MemStr *ms, char *buf, int size)
{
    if (ms->prefix != NULL)
        func_001BEA00(buf, ms->prefix, size);
    if (ms->when != NULL)
        func_001BEA00(buf, ms->when, size);
    if (ms->where != NULL)
        func_001BEA00(buf, ms->where, size);
    if (ms->whereconj != NULL)
        func_001BEA00(buf, ms->whereconj, size);
    if (ms->who != NULL)
        func_001BEA00(buf, ms->who, size);
    if (ms->whoconj != NULL)
        func_001BEA00(buf, ms->whoconj, size);
    if (ms->whom != NULL)
        func_001BEA00(buf, ms->whom, size);
    if (ms->whomconj != NULL)
        func_001BEA00(buf, ms->whomconj, size);
    if (ms->item != NULL)
        func_001BEA00(buf, ms->item, size);
    if (ms->action != NULL)
        func_001BEA00(buf, ms->action, size);
    if (ms->suffix != NULL)
        func_001BEA00(buf, ms->suffix, size);
    if (ms->impress != NULL)
        func_001BEA00(buf, ms->impress, size);
    return func_001BE7EC(buf);
}

/* Shorten the sentence: drop more parts at each level. */
void func_0015E160(MemStr *ms, int level)
{
    func_001433A8("gm_memstr_lightly %d\n", level);
    switch (level) {
    case 0:
        ms->impress = NULL;
        break;
    case 1:
        ms->where = NULL;
        ms->whereconj = NULL;
        break;
    case 2:
        ms->when = NULL;
        break;
    case 3:
        ms->prefix = NULL;
        break;
    }
}

void func_0015E1F8(MemStr *ms)
{
    int cat;

    cat = 2;
    if (D_001DC9A8[ms->cid][ms->other])
        cat = 1;
    if (ms->cond == 6)
        cat = 1;
    ms->prefix = func_0015E7A8(ms->words, cat, ms->cond);
}

#ifdef NON_MATCHING /* registers: the original keeps &range[1] and the handler table base live; ours keeps the range base */
void func_0015E260(MemStr *ms)
{
    GmDate d;
    MwWhen *w;
    int dt, i;

    func_0015ACB0(&d, ms->mem->time);
    if (func_0015AC50(&d, &D_001DCAD0[0]) >= 0 && func_0015AC50(&d, &D_001DCAD0[1]) <= 0) {
        ms->when = func_0015E7A8(ms->words, 17, 0);
        func_001433A8("%d %d\n", 17, 0);
        return;
    }
    dt = func_0015ABD0() - ms->mem->time;
    for (i = 0, w = D_001DCB08; i < 22; i++, w++) {
        if (dt < w->limit) {
            D_001DCC30[w->kind](ms, w, dt);
            return;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/memstr", func_0015E260);
#endif

void func_0015E360(MemStr *ms, MwWhen *w)
{
    ms->when = func_0015E7A8(ms->words, 3, w->idx);
}

void func_0015E398(MemStr *ms)
{
    int hm[2];

    func_0015AC18(hm, ms->mem->time);
    ms->when = func_0015E7A8(ms->words, 3, D_001DCC40[hm[0]]);
}

void func_0015E3E8(MemStr *ms)
{
    int hm[2];

    func_0015AC18(hm, ms->mem->time);
    ms->when = func_0015E7A8(ms->words, 3, D_001DCC58[hm[0]]);
}

void func_0015E438(MemStr *ms)
{
    int hm[2];

    func_0015AC18(hm, ms->mem->time);
    ms->when = func_0015E7A8(ms->words, 3, D_001DCC70[hm[0]]);
}

void func_0015E488(MemStr *ms)
{
    int cat, n;

    if (ms->mem->sub != 0) {
        cat = 4;
        if (ms->mem->sub <= 32)
            {
            int place = func_00159538(ms->cid);

            cat = D_001DCBB8[ms->mem->sub] == D_001DCBB8[place] ? 5 : 4;
        }
        ms->where = func_0015E7A8(ms->words, cat, ms->mem->sub - 1);
        n = 2;
        if (ms->cond != 6)
            n = D_001DC9A8[ms->cid][ms->other] != 0;
        ms->whereconj = func_0015E7A8(ms->words, 15, n);
    }
}

char *func_0015E558(MwData *words, int cid, int who)
{
    GM_NO_SIBCALL(words);
    if ((unsigned int)(who - 1) < 16)
        return func_001697C8(cid, who);
    return func_0015E7A8(words, 6, who - 1);
}

void func_0015E5A0(MemStr *ms)
{
    int who, whom;

    who = func_001595B0(ms->mem->who);
    if (who > 0 && who != ms->cid)
        ms->who = func_0015E558(ms->words, ms->cid, who);
    whom = func_001595B0(ms->mem->what);
    if (whom > 0 && (whom != ms->cid || who != whom))
        ms->whom = func_0015E558(ms->words, ms->cid, whom);
    if (ms->who != NULL)
        ms->whoconj = func_0015E7A8(ms->words, 16, 0);
}

void func_0015E650(MemStr *ms) {
}

void func_0015E658(MemStr *ms)
{
    if (ms->mem->tag != 0)
        ms->action = func_0015E7A8(ms->words, 8, ms->mem->tag);
}

void func_0015E698(MemStr *ms)
{
    int cat;

    cat = 10;
    if (D_001DC9A8[ms->cid][ms->other])
        cat = 9;
    if (ms->cond == 6 || ms->cond == 7)
        cat = 9;
    ms->suffix = func_0015E7A8(ms->words, cat, ms->cond);
}

__asm__(".align 3");             /* old-as bug: keeps the lui below from becoming lb */
void func_0015E700(MemStr *ms)
{
    Mem *m = ms->mem;
    int cat;

    cat = 14;
    if (m->power < 400) {
        cat = 13;
        if (D_001DC9A8[ms->cid][ms->other])
            cat = 11;
    } else if (D_001DC9A8[ms->cid][ms->other])
        cat = 12;
    ms->impress = func_0015E7A8(ms->words, cat, m->kind - 1);
}

#ifdef NON_MATCHING /* the word-index address is summed in a different order (idx*4 first) */
/* A random choice from word category `cat`, list `idx`; NULL if the file has no such category. */
char *func_0015E7A8(MwData *d, int cat, int idx)
{
    MwCat *e = (MwCat *)(d->data + d->cats);
    int off = -1;
    char *s, *pick;
    int n;

    for (; e->cat != 0; e++) {
        if (e->cat == cat) {
            off = e->off;
            break;
        }
    }
    if (off < 0)
        return NULL;
    s = d->data + d->text + *(int *)(d->data + e->off + d->index + idx * 4);
    n = 1;
    pick = NULL;
    while (*s != 1 || s[1] != 0) {
        if (func_0010CC00(n++) == 0)
            pick = s;
        s += func_001BE7EC(s) + 1;
    }
    return pick;
}
#else
INCLUDE_ASM("asm/nonmatchings/memstr", func_0015E7A8);
#endif

void func_0015E888(MemStr *ms)
{
    func_001433A8("--------------word(%p)\n", ms);
    if (ms->prefix != NULL)
        func_001433A8("%10s:%s\n", "prefix", ms->prefix);
    if (ms->when != NULL)
        func_001433A8("%10s:%s\n", "when", ms->when);
    if (ms->where != NULL)
        func_001433A8("%10s:%s\n", "where", ms->where);
    if (ms->whereconj != NULL)
        func_001433A8("%10s:%s\n", "whereconj", ms->whereconj);
    if (ms->who != NULL)
        func_001433A8("%10s:%s\n", "who", ms->who);
    if (ms->whoconj != NULL)
        func_001433A8("%10s:%s\n", "whoconj", ms->whoconj);
    if (ms->whom != NULL)
        func_001433A8("%10s:%s\n", "whom", ms->whom);
    if (ms->whomconj != NULL)
        func_001433A8("%10s:%s\n", "whomconj", ms->whomconj);
    if (ms->item != NULL)
        func_001433A8("%10s:%s\n", "item", ms->item);
    if (ms->action != NULL)
        func_001433A8("%10s:%s\n", "action", ms->action);
    if (ms->suffix != NULL)
        func_001433A8("%10s:%s\n", "suffix", ms->suffix);
    if (ms->impress != NULL)
        func_001433A8("%10s:%s\n", "impress", ms->impress);
}
