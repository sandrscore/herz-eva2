/* evseq.c: the event sequencer. Expands the $ codes in event text, picks the event
 * target and partner, runs an event script step by step (with a debug start-point and
 * step menu), and cross-fades the face windows the script shows. */
#include "common.h"
#include "game_assert.h"

#define NULL 0
#define FALSE 0

typedef struct GmDate {
    int year;                       /* +0x00 */
    int month;                      /* +0x04 */
    int day;                        /* +0x08 */
    int hour;                       /* +0x0C */
    int min;                        /* +0x10 */
    int wday;                       /* +0x14 */
    int pad[2];
} GmDate;

/* The event being run (0x74 bytes, copied by value). */
typedef struct Event {
    enum EvType { EV_FREE } type;   /* +0x00 0 free event */
    int id;                         /* +0x04 */
    int unk8;
    void (**cb)(void);              /* +0x0C */
    int partner;                    /* +0x10 */
    int pilot;                      /* +0x14 */
    int uid;                        /* +0x18 */
    int unk1C[4];
    int place;                      /* +0x2C */
    int unk30;
    unsigned char room;             /* +0x34 */
    unsigned char unk35[3];
    int name38;                     /* +0x38 */
    int name3C;                     /* +0x3C */
    int name40;                     /* +0x40 */
    int name44;                     /* +0x44 */
    int unk48[3];
    int run;                        /* +0x54 */
    int tod;                        /* +0x58 time of day */
    int unk5C[2];
    int name64;                     /* +0x64 */
    int unk68[3];
} Event;

/* What a finished script asks for (0x1C bytes). */
typedef struct EvRes {
    int kind;                       /* +0x00 12: go on with another event */
    int unk4;
    unsigned int type;              /* +0x08 the next event */
    int id;                         /* +0x0C */
    int unk10[3];
} EvRes;

/* A follow-up event allowed after an exit (D_0020DDD8). */
typedef struct EvJump {
    unsigned int type;
    int id;
    unsigned int next;
    int nextid;
} EvJump;

/* State kept while an event (and its follow-ups) runs. */
typedef struct EvRun {
    int arc;                        /* +0x00 faces archive, -1 when none */
    int n;                          /* +0x04 follow-up count */
    int pad[14];
} EvRun;

typedef struct EvSeq {
    Event *ev;                      /* +0x00 */
    int unk4;
    int arc;                        /* +0x08 script archive, -1 when none */
    void *buf;                      /* +0x0C */
    int unk10;
    int count;                      /* +0x14 steps */
    int unk18;
    HHObject *obj;                  /* +0x1C */
    int pos;                        /* +0x20 */
    int unk24;
    int unk28;                      /* +0x28 */
    int spr;                        /* +0x2C background sprite */
    int unk30, unk34, unk38;
    int stop;                       /* +0x3C */
    int unk40;
    HHObject *model;                /* +0x44 */
    int unk48[7];
    unsigned char flags;            /* +0x64 1 debug stepping */
    unsigned char unk65;
    unsigned char unk66;            /* +0x66 */
    unsigned char unk67;
    int unk68[15];
} EvSeq;

typedef struct NameList {
    char name[8][0x6C];
    int n;                          /* +0x360 */
} NameList;

extern EvSeq *D_001DE41C;
extern EvRun D_0031E710;
extern const EvJump D_0020DDD8[8];
extern const char D_0020DE58[];                                 /* "イベント終了" banner */
extern int func_00168018(int cid);
extern void func_00155B40(int cid);
extern int func_0010CC00(int n);                                /* random below n */
extern const int D_0020DC68[];                                  /* partner candidates */

extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern char *func_001BED68(char *d, const char *s, int n);      /* strncpy */
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern int func_001BE7EC(const char *s);                        /* strlen */
extern int func_001433A8(const char *fmt, ...);                 /* debug print */
extern char *func_0017A500(const char *s);                      /* next character */
extern int func_0017A528(const char *s);                        /* character code */
extern char *func_0017A550(const char *s, int c);               /* find character */
extern int func_00158B68(int cid, int *id, int sel, int k);
extern int func_00159D20(void);                                 /* the stat player */
extern int func_00152CB0(int id, int i);
extern int func_00165A38(int id, int sno);
extern int func_00167FF0(int cid);
extern int func_001680F8(int cid);
extern void func_0015AE90(GmDate *d);
extern char *func_001695D8(int person, int which);              /* name */
extern const char *func_001697A8(int cid);
extern const char *func_0015D7F8(int uid);
extern char *func_001527C8(int v);
extern unsigned short *func_0016DAA8(void);
extern int func_0016DAD0(void);
extern int func_0016DBA8(void);
extern int func_0016DB08(int slot, int n, int a, int b);
extern int func_0014C5D0(int x, int y, int cols, int rows, int color);  /* window create */
extern void func_0014C6B0(int win, const char *fmt, ...);       /* window printf */
extern void func_0014C610(int win);                             /* window delete */
extern char *func_001507C8(char *d, const char *fmt, ...);      /* sprintf, returns the end */
extern int func_0014F9D8(int x, int y, int a, int b, int max, int c, int d, int e);
extern int func_0012A358(int port);                             /* pad trigger bits */
extern HHObject *func_00152B40(int prio, int h);
extern void func_001213D8(HHObject *obj, int show);
extern void hhObjectDestroy(HHObject *obj);
extern int func_00163098(int chara, int expr);
extern void func_00163368(int slot);
extern void func_00163448(int slot);
extern void func_00162EC8(int slot);
extern void func_00163508(int slot, int t, int n);
extern void func_00163548(int slot, int t, int n);
extern void func_00162E38(int slot);
extern void func_00162E98(int slot);
extern void func_00163488(int slot);
extern void func_001631F0(int sno);
extern int func_00162628(int slot, int chara, int expr);
extern void func_00162E68(int slot);
extern void func_00163620(int slot, float scale);
extern void func_00163980(int slot, int x, int y);
extern void func_00138758(int id, int lev, unsigned int color);
extern void func_00138838(int id);
extern void func_0016D9C0(void);
extern void func_0016D9F0(int n, int d);
extern void func_0016D9D8(void);
extern void hhTaskTrans(void);
extern void hhTaskSleep(int n);
extern void func_0016E120(void);
extern void func_0017A9B0(int n);
extern void func_0016E7A0(int a);
extern void func_0016E8E0(void);
extern void func_001172A0(HHObject *self);
extern int func_00163900(void);
extern int func_0016DB68(void);
extern int func_0014FAA0(int from, int to, int t, int n);       /* interpolate */
extern void func_0014B6C8(int no, int v);
extern void func_0016E958(void);
extern void func_0017A260(void);
extern void func_00114F88(int arc);                             /* archive free */
extern void func_0014A530(void *p);                             /* debug free */
void func_0016FDC8();
extern void func_0017A120(unsigned int mode, int scene);
extern int func_0017A5D0(const char *name);
extern int hhFileArchiveLoad(const char *name);
extern int func_00114A30(const char *name);                     /* file size */
extern void *func_0014A420(int size);                           /* malloc */
extern void hhFileLoadByName(const char *name, void *dst);
extern int func_001BCF00(const void *a, const void *b, int n);  /* memcmp */
void func_00170850(void);
void func_00170888(void);
extern int func_001713D8(unsigned int op);
int func_0016FA48(void);
int func_0016FC48(void);
int func_0016FC28(void);
int func_0016F708(void);
int func_0016FBA8(int who);
int func_00170390(Event *ev, void *a, void *b);
int func_001708D0(void);
void func_00170680(void);
void func_00170958(void);
void func_00170A28(void);
int func_00171388(unsigned int op);
int func_00171278(int slot, int x, int y, int type);

INCLUDE_RODATA("asm/nonmatchings/evseq", D_0020DC68);

INCLUDE_RODATA("asm/nonmatchings/evseq", D_0020DC80);

INCLUDE_RODATA("asm/nonmatchings/evseq", D_0020DC88);

/* Copies text from s to end into d (size bytes), expanding the $ codes. */
void func_0016F318(const char *s, const char *end, char *d, int size)
{
    char buf[32];
    int ids[20];
    char *dend = d + size;
    const char *p;
    int left, n, t;

    while (s < end && d < dend - 1) {
        if (*s != '$') {
            *d++ = *s++;
            continue;
        }
        s++;
        left = dend - d;
        p = NULL;
        switch (*s) {
        case 'a':
            p = func_001697A8(func_0016FA48());
            break;
        case 'b':
            p = func_001697A8(func_0016FC48());
            break;
        case 'p':
            p = func_001697A8(func_0016FC28());
            break;
        case 'c':
            if (func_00158B68(3, ids, 8, 3) > 0)
                p = func_001695D8(3, ids[0]);
            break;
        case 'd':
            p = func_001527C8(D_001DE41C->ev->place);
            break;
        case 'e':
            p = func_0015D7F8(D_001DE41C->ev->uid);
            break;
        case 'f': {
            char room[] = "Ａ";

            room[1] += D_001DE41C->ev->room;
            func_001BE248(buf, "%s−%s", room, func_001527C8(D_001DE41C->ev->name38));
            p = buf;
            break;
        }
        case 'g':
            p = func_001527C8(D_001DE41C->ev->name40);
            break;
        case 'h':
            p = func_001527C8(D_001DE41C->ev->name3C);
            break;
        case 'i':
        case 'j':
            p = func_001527C8(D_001DE41C->ev->name44);
            break;
        case 'k':
            p = func_001527C8(D_001DE41C->ev->name64);
            break;
        case 'l':
            p = func_001697A8(D_001DE41C->ev->pilot);
            break;
        case 'x':
            func_001BE248(buf, "%2.2d", D_001DE41C->ev->place);
            p = buf;
            break;
        case 'v':
            if (D_001DE41C->ev->tod == 1)
                __builtin_strcpy(buf, "a");
            else if (D_001DE41C->ev->tod == 2)
                __builtin_strcpy(buf, "e");
            else
                __builtin_strcpy(buf, "n");
            p = buf;
            break;
        case 'w':
            t = func_0016F708();
            if (t == 1)
                __builtin_strcpy(buf, "n");
            else if (t == 2)
                __builtin_strcpy(buf, "e");
            else
                __builtin_strcpy(buf, "a");
            p = buf;
            break;
        case 'y':
            if (D_001DE41C->ev->tod == 1)
                __builtin_strcpy(buf, "n");
            else
                __builtin_strcpy(buf, "a");
            p = buf;
            break;
        case 'z':
            if (D_001DE41C->ev->tod == 0)
                __builtin_strcpy(buf, "n");
            else
                __builtin_strcpy(buf, "a");
            p = buf;
            break;
        }
        if (p) {
            s++;
            n = func_001BE7EC(p);
            n = n < left ? n : left - 1;
            func_001BED68(d, p, n);
            d += n;
        }
    }
    *d = 0;
}

/* Compares d's time of day with hour:min (-1, 0 or 1). */
int func_0016F6C8(GmDate *d, int hour, int min)
{
    if (d->hour < hour)
        return -1;
    if (d->hour > hour)
        return 1;
    if (d->min < min)
        return -1;
    return d->min > min;
}

/* The time of day: 0 day, 2 evening, 1 night. */
int func_0016F708(void)
{
    GmDate d;

    func_0015AE90(&d);
    if (func_0016F6C8(&d, 5, 30) >= 0) {
        if (func_0016F6C8(&d, 17, 0) < 0)
            return 0;
        if (func_0016F6C8(&d, 19, 30) < 0)
            return 2;
    }
    return 1;
}

#ifdef NON_MATCHING /* prologue scheduling and the count register (s4 vs v0) differ */
/* Splits s at each character sep into up to n strings of size bytes. */
int func_0016F780(const char *s, unsigned short sep, char **dst, int size, int n, int flags)
{
    int i = 0;
    const char *e;
    int len;

    for (; i < n; dst++) {
        e = func_0017A550(s, sep);
        if (e == NULL)
            e = s + func_001BE7EC(s);
        if (flags & 2) {
            func_0016F318(s, e, *dst, size);
        } else {
            len = e - s;
            if (len >= size)
                len = size - 1;
            func_001BED68(*dst, s, len);
            (*dst)[len] = 0;
        }
        i++;
        if (*e == 0)
            return i;
        s = func_0017A500(e);
        if ((flags & 1) && func_0017A528(s) == '\n')
            s = func_0017A500(s);
    }
    return n;
}
#else
INCLUDE_ASM("asm/nonmatchings/evseq", func_0016F780);
#endif

/* Splits s at "、" into out's eight names. */
void func_0016F8D8(const char *s, NameList *out)
{
    char *p[8];
    int i;

    for (i = 0; i < 8; i++)
        p[i] = out->name[i];
    out->n = func_0016F780(s, 0x81A4, p, 0x6C, 8, 3);
}

/* Whether character id can take part in an event. */
int func_0016F940(int id)
{
    int r;

    switch (id) {
    case 1000:
        r = 0;
        if (!func_001680F8(13) && func_00167FF0(13))
            r = 1;
        break;
    case 1100:
        r = 0;
        if (func_001680F8(13) && func_00167FF0(13))
            r = 1;
        break;
    case 2000:
        r = 0;
        if (!func_001680F8(15) && func_00167FF0(15))
            r = 1;
        break;
    case 2100:
        r = 0;
        if (func_001680F8(15) && func_00167FF0(15))
            r = 1;
        break;
    default:
        r = 1;
        if ((unsigned int)(id - 1) < 16)
            r = func_00167FF0(id);
        break;
    }
    return r;
}

/* The target of the running free event. */
int func_0016FA48(void)
{
    Event *ev = D_001DE41C->ev;
    int ids[20];
    int n;

    if (ev->type != 0) {
#line 1821
        ASSERT(FALSE && "フリーイベント以外からの呼び出し");
        return 0;
    }
    switch (ev->id) {
    case 0x18: case 0x19: case 0x1A: case 0x1B: case 0x1C:
        n = func_00158B68(func_00159D20(), ids, 0, 8);
        if (n > 0) {
            if (ids[0] != 16)
                return ids[0];
            if (n >= 2)
                return ids[1];
        }
        return func_00159D20();
    case 0x3F: case 0x40: case 0x41: case 0x42:
    case 0x52: case 0x53: case 0x54: case 0x55:
        n = func_00158B68(5, ids, 3, 3);
        if (n > 0) {
            if (ids[0] != 16)
                return ids[0];
            if (n >= 2)
                return ids[1];
        }
        func_001433A8("暗殺対象がおらん\n");
        return 0;
    }
#line 1872
    ASSERT(FALSE && "未確認のイベントからの呼び出し");
    return 0;
}

int func_0016FBA8(int who)
{
    int ids[20];
    int r = 0;
    int n = func_00158B68(who, ids, 5, 3);
    Event *ev;

    if (n > 0)
        r = ids[0];
    ev = D_001DE41C->ev;
    if (ev->type == 0 && ev->id == 42 && r == 3 && n >= 2)
        r = ids[1];
    return r;
}

int func_0016FC28(void)
{
    return func_0016FBA8(func_00159D20());
}

/* The candidate the stat player likes best. */
int func_0016FC48(void)
{
    int i, id, v;
    int max = 0x80000000;
    int best = 0;

    for (i = 0; i < 5; i++) {
        id = D_0020DC68[i];
        if (!func_0016F940(id))
            continue;
        if (id == func_00159D20())
            return id;
        v = func_00152CB0(id, func_00159D20());
        if (v > max) {
            best = id;
            max = v;
        }
    }
    return best;
}

int func_0016FD00(int sno)
{
    int i, id, v;
    int max = 0x80000000;
    int best = 0;

    for (i = 0; i < 5; i++) {
        id = D_0020DC68[i];
        if (func_0016F940(id)) {
            v = func_00165A38(id, sno);
            if (v > max) {
                best = id;
                max = v;
            }
        }
    }
    return best;
}

int func_0016FDB0(void)
{
    return func_0016FD00(4);
}

/* Debug print, compiled out (an empty unprototyped stub). */
void func_0016FDC8()
{
}

void func_0016FDD0(void)
{
    D_001DE41C->stop = 1;
}

int func_0016FE28(Event *ev0, EvRes *res, int flags);
int func_00170288(Event *ev, void *a, void *b, int flags, unsigned char x);

int func_0016FDE8(Event *ev, void *a)
{
    int r = func_0016FE28(ev, a, 0);

    func_001433A8("gmEventSequenceExecresult = %d\n", r);
    return r;
}

/* Runs an event; a script that ends with an exit to a listed follow-up event (the
 * jump table D_0020DDD8) runs that event next with the same settings. */
int func_0016FE28(Event *ev0, EvRes *res, int flags)
{
    Event ev;
    Event prev;
    int i;
    int k;
    int r;

    ev = *ev0;
    func_001BD148(&prev, 0, sizeof(Event));
    func_001BD148(&D_0031E710, 0, sizeof(EvRun));
    D_0031E710.arc = -1;
    D_0031E710.n = 0;
    switch (ev0->type) {
    case 0:
    case 1:
    case 6:
    case 7:
    case 8:
        D_0031E710.arc = hhFileArchiveLoad("game/faces.har");
        break;
    }
    for (i = 1; i < 17; i++) {
        if (func_00167FF0(i) || func_00168018(i))
            func_00155B40(i);
    }
    while ((r = func_00170288(&ev, res, &prev, flags, D_0031E710.n)) == 0) {
        if (res->kind != 12)
            goto end;
        for (k = 0; k < 8; k++) {
            if (ev.type == D_0020DDD8[k].type && ev.id == D_0020DDD8[k].id &&
                res->type == D_0020DDD8[k].next && res->id == D_0020DDD8[k].nextid)
                break;
            if (ev.type == 0 && ev.id == 0 &&
                res->type == D_0020DDD8[k].next && res->id == D_0020DDD8[k].nextid)
                break;
        }
        if (k >= 8)
            break;
        __builtin_memcpy(&prev, &ev, sizeof(Event));
        ev = *ev0;
        ev.type = res->type;
        ev.id = res->id;
        if (ev.type == 5 && ev.id == 13)
            ev.partner = func_0010CC00(2) ? 0x12 : 6;
        func_001BD148(res, 0, sizeof(EvRes));
        D_0031E710.n++;
    }
end:
    if (D_0031E710.arc != -1)
        func_00114F88(D_0031E710.arc);
    func_001433A8(D_0020DE58);
    return r;
}

void func_00170318(int flags, unsigned char x);

int func_00170288(Event *ev, void *a, void *b, int flags, unsigned char x)
{
    int r;

    if (*ev->cb == NULL)
        *ev->cb = func_0016E120;
    ev->run = 1;
    func_00170318(flags, x);
    if (!func_00170390(ev, a, b))
        return 1;
    r = func_001708D0();
    func_00170680();
    return r == 0;
}

void func_00170318(int flags, unsigned char x)
{
    func_001BD148(D_001DE41C, 0, sizeof(EvSeq));
    D_001DE41C->arc = -1;
    D_001DE41C->unk28 = -1;
    D_001DE41C->spr = -1;
    D_001DE41C->unk30 = -1;
    D_001DE41C->unk34 = -1;
    D_001DE41C->unk38 = -1;
    D_001DE41C->flags = flags;
    D_001DE41C->unk66 = x;
}

INCLUDE_RODATA("asm/nonmatchings/evseq", D_0020DDD8);

INCLUDE_RODATA("asm/nonmatchings/evseq", D_0020DE58);

#ifdef NON_MATCHING /* the per-case sprintf calls cross-jump into case 8's call instead of case 9's */
/* Loads the event's script: event/<prefix><id>.har (not for types 2 and 9) and
 * <prefix><id>.evs, which starts with ".EVS", the step count and the steps. */
int func_00170390(Event *ev, void *a, void *b)
{
    char name[16];
    char path[48];
    int size;
    void *buf;
    int *h;

    D_001DE41C->unk4 = (int)b;
    D_001DE41C->ev = ev;
    func_0017A120(ev->type, ev->id);
    switch (ev->type) {
    default:
        goto fail;
    case 0:
        func_001BE248(name, "%s%3.3d", "f", ev->id);
        break;
    case 1:
        func_001BE248(name, "%s%3.3d", "bs", ev->id);
        break;
    case 2:
        func_001BE248(name, "%s%3.3d", "ba", ev->id);
        break;
    case 3:
        func_001BE248(name, "%s%3.3d", "bb", ev->id);
        break;
    case 4:
        func_001BE248(name, "%s%3.3d", "bk", ev->id);
        break;
    case 5:
        func_001BE248(name, "%s%3.3d", "n", ev->id);
        break;
    case 6:
        func_001BE248(name, "%s%3.3d", "a", ev->id);
        break;
    case 7:
        func_001BE248(name, "%s%3.3d", "s", ev->id);
        break;
    case 8:
        func_001BE248(name, "%s%3.3d", "e", ev->id);
        break;
    case 9:
        func_001BE248(name, "%s%3.3d", "d", ev->id);
        break;
    }
    func_001BE248(path, "%s%s.har", "event/", name);
    if (ev->type != 2 && ev->type != 9) {
        if (!func_0017A5D0(path))
            goto fail;
        D_001DE41C->arc = hhFileArchiveLoad(path);
    }
    func_001BE248(path, "%s.evs", name);
    size = func_00114A30(path);
    D_001DE41C->unk10 = size;
    if (size <= 0)
        goto fail;
    buf = func_0014A420(size);
    D_001DE41C->buf = buf;
    if (buf == NULL)
        goto fail;
    hhFileLoadByName(path, buf);
    h = D_001DE41C->buf;
    if (func_001BCF00(h, ".EVS", 4) != 0) {
fail:
        func_00170680();
        return 0;
    }
    switch (ev->type) {
    case 1:
        if (ev->id != 0x62)
            break;
    default:
        func_00170850();
        break;
    case 2:
    case 3:
    case 4:
    case 9:
        break;
    }
    D_001DE41C->unk40 = (int)a;
    D_001DE41C->count = h[1];
    D_001DE41C->unk18 = (int)(h + 2);
    D_001DE41C->pos = 0;
    func_0016FDC8("Create", h + 2);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/evseq", func_00170390);
#endif

void func_00170668(void)
{
    func_00170680();
}

#ifdef NON_MATCHING /* one bltz comes out as bltzl (reorg sees the &D_001DE41C copy as live on the fall-through) */
/* Ends the sequence: fades out and frees what it loaded. */
void func_00170680(void)
{
    int n, i;

    func_0016FDC8("Destroy");
    if (D_001DE41C->unk38 >= 0 || D_001DE41C->unk28 >= 0 || D_001DE41C->unk24 || D_001DE41C->model) {
        func_0017A9B0(0x30);
        func_0016E7A0(0);
        func_0016E8E0();
        if (D_001DE41C->model) {
            func_001172A0(D_001DE41C->model);
            hhTaskSleep(2);
        }
        hhTaskTrans();
        func_00138838(0x1F);
    } else {
        func_0016E7A0(func_00163900());
        if (D_001DE41C->spr >= 0) {
            n = func_0016DB68() ? 4 : 0x30;
            for (i = 1; i <= n; i++) {
                func_00138758(0x5F, (n - i) * 0xA0 / n, 0xFF000000);
                func_0014B6C8(D_001DE41C->spr, func_0014FAA0(0x80, 0, i, 0x30));
                hhTaskTrans();
            }
            hhTaskTrans();
            func_0016E958();
        }
    }
    func_00170888();
    if (D_001DE41C->buf) {
        func_0014A530(D_001DE41C->buf);
        D_001DE41C->buf = NULL;
    }
    if (D_001DE41C->arc >= 0) {
        func_00114F88(D_001DE41C->arc);
        D_001DE41C->arc = -1;
    }
    func_0017A260();
}
#else
INCLUDE_ASM("asm/nonmatchings/evseq", func_00170680);
#endif

void func_00170850(void)
{
    HHObject *obj = func_00152B40(4, 0x20);

    D_001DE41C->obj = obj;
    func_001213D8(obj, 1);
}

void func_00170888(void)
{
    if (D_001DE41C->obj) {
        hhObjectDestroy(D_001DE41C->obj);
        D_001DE41C->obj = NULL;
    }
}

/* Runs the script's operations until it ends. */
int func_001708D0(void)
{
    func_00170958();
    while (!func_0016DAD0()) {
        if (!func_00171388(*func_0016DAA8())) {
#line 2601
            ASSERT(FALSE && "Operation ID is invalid, or operation is failed...");
            return 0;
        }
        func_00170A28();
    }
    return 1;
}

/* Debug: asks where to start. */
void func_00170958(void)
{
    char buf[128];
    int win, n;

    if (D_001DE41C->flags & 1) {
        win = func_0014C5D0(0x4000, 0x50, 0x12, 1, 2);
        func_001507C8(buf, "開始場所の指定（０−%D）", D_001DE41C->count - 1);
        func_0014C6B0(win, buf);
        n = func_0014F9D8(0x4000, 0x78, 0, 0, D_001DE41C->count - 1, 3, 0, 0);
        if (n >= 0)
            D_001DE41C->pos = n;
        func_0014C610(win);
    }
}

/* Debug: steps back, replays, steps on or ends after each operation. */
void func_00170A28(void)
{
    int win, k;

    if (D_001DE41C->flags & 1) {
        D_001DE41C->pos--;
        if (func_0016DBA8()) {
            win = func_0014C5D0(0x4000, 0x4000, 3, 4, 2);
            func_0014C6B0(win, "%4i前\n%3i再\n%1i次\n%2i終了\n");
            hhTaskTrans();
            while (1) {
                k = func_0012A358(0);
                if (k & 0x20) {
                    D_001DE41C->pos++;
                    break;
                }
                if (k & 0x80)
                    break;
                if (k & 0x40) {
                    D_001DE41C->stop = 1;
                    break;
                }
                if (k & 0x10) {
                    while (D_001DE41C->pos != 0) {
                        D_001DE41C->pos--;
                        if (func_0016DBA8())
                            break;
                    }
                    break;
                }
                hhTaskTrans();
            }
            func_0014C610(win);
        } else {
            D_001DE41C->pos++;
        }
    }
}

/* Fades face slot in over n frames. */
void func_00170B78(int slot, int n)
{
    int i;

    if (n > 0) {
        for (i = 1; i <= n; i++) {
            func_00163508(slot, i, n);
            hhTaskTrans();
        }
        hhTaskTrans();
    }
}

/* Fades face slot out over n frames. */
void func_00170C00(int slot, int n)
{
    int i;

    if (n > 0) {
        for (i = 1; i <= n; i++) {
            func_00163548(slot, i, n);
            hhTaskTrans();
        }
        hhTaskTrans();
    }
}

/* Fades face slot in with the screen dimming. */
void func_00170C88(int slot, int n)
{
    int i;

    if (n > 0) {
        for (i = 1; i <= n; i++) {
            func_00163508(slot, i, n);
            func_00138758(0x49, i * 0x60 / n, 0x80000000);
            hhTaskTrans();
        }
        hhTaskTrans();
        return;
    }
    func_00138758(0x49, 0x60, 0x80000000);
}

void func_00170D48(int slot, int n)
{
    int i;

    if (n > 0) {
        for (i = 1; i <= n; i++) {
            func_00163548(slot, i, n);
            func_00138758(0x49, (n - i) * 0x60 / n, 0x80000000);
            hhTaskTrans();
        }
        hhTaskTrans();
    }
    func_00138838(0x49);
}

void func_00170DF8(int slot, int n)
{
    int i;

    func_0016D9C0();
    if (n > 0) {
        for (i = 1; i <= n; i++) {
            func_00163508(slot, i, n);
            func_0016D9F0(i, n);
            hhTaskTrans();
        }
        hhTaskTrans();
    } else {
        func_0016D9F0(1, 1);
    }
}

void func_00170E98(int slot, int n)
{
    int i;

    if (n > 0) {
        for (i = 1; i <= n; i++) {
            func_00163548(slot, i, n);
            func_0016D9F0(n - i, n);
            hhTaskTrans();
        }
        hhTaskTrans();
    } else {
        func_0016D9F0(0, 1);
    }
    func_0016D9D8();
}

#ifdef NON_MATCHING /* with the switch the arguments are set before the type tests; the original does not reload a3 = 4 for func_0016DB08 */
/* Shows a face and fades it in; returns its slot. */
int func_00170F30(int chara, int expr, int x, int y, int type, int n)
{
    int slot = func_00163098(chara, expr);

    if (slot != -1) {
        func_00171278(slot, x, y, type);
        func_00163448(slot);
        switch (D_001DE41C->ev->type) {
        case 1:
        case 4:
            func_00170C88(slot, n);
            break;
        default:
            if (func_0016DB08(slot, n, 1, 4))
                func_00170C88(slot, n);
            else
                func_00170DF8(slot, n);
            break;
        }
        func_00162E38(slot);
        func_00162E98(slot);
    }
    return slot;
}
#else
INCLUDE_ASM("asm/nonmatchings/evseq", func_00170F30);
#endif

#ifdef NON_MATCHING /* as func_00170F30 (switch form); scheduling around the func_0016DB08 call still differs */
/* Fades face slot out and closes it. */
void func_00171020(int slot, int n)
{
    if (slot != -1) {
        func_00162E68(slot);
        func_00162EC8(slot);
        switch (D_001DE41C->ev->type) {
        case 1:
        case 4:
            func_00170D48(slot, n);
            break;
        default:
            if (func_0016DB08(slot, n, 1, 4))
                func_00170D48(slot, n);
            else
                func_00170E98(slot, n);
            break;
        }
        func_00163488(slot);
        func_001631F0(slot);
        hhTaskSleep(2);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/evseq", func_00171020);
#endif

/* Cross-fades face slot to chara/expr; returns the new slot. */
int func_001710F0(int slot, int chara, int expr, int x, int y, int type, int n)
{
    int f, i;

    if (func_00162628(slot, chara, expr))
        return slot;
    if (slot == -1)
        return func_00170F30(chara, expr, x, y, type, n);
    f = func_00163098(chara, expr);
    if (f == -1) {
        func_00163368(slot);
        return -1;
    }
    func_00171278(f, x, y, type);
    func_00163448(f);
    func_00162EC8(slot);
    for (i = 1; i <= n; i++) {
        func_00163508(f, i, n);
        func_00163548(slot, i, n);
        hhTaskTrans();
    }
    hhTaskTrans();
    func_00162E38(f);
    func_00162E98(f);
    func_00163488(slot);
    func_001631F0(slot);
    return f;
}

/* Places face slot at size type 1, 2 or 3. */
func_00171278(int slot, int x, int y, int type)
{
    if (slot != -1) {
        switch (type) {
        case 1:
            func_00163620(slot, 1.3333333f);
            func_00163980(slot, x, y);
            return;
        case 2:
            func_00163620(slot, 1.0f);
            func_00163980(slot, x + 0x40, y);
            return;
        case 3:
            func_00163620(slot, 0.66666666f);
            func_00163980(slot, x + 0x80, y);
            break;
        }
    }
}

int func_00171388(unsigned int op)
{
    int r;

    if (op < 0x9D)
        r = func_001713D8(op);
    else
        r = 0;
    return r;
}

int func_001713B8(void)
{
    D_001DE41C->pos++;
    return 1;
}
