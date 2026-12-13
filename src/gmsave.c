#include "common.h"


#include "game_assert.h"

#ifndef NULL
#define NULL 0
#endif

/* gmsave.c: save data. A save is a run of chunks; each chunk type has a loader. */
typedef struct SaveHeader {
    unsigned short type;            /* +0x0 0 ends the run */
    unsigned short cid;             /* +0x2 */
    int size;                       /* +0x4 data bytes */
} SaveHeader;

typedef struct SaveChunk {
    SaveHeader header;
    union {
        int i[1];
        short s[1];
        signed char b[1];
        unsigned char ub[1];
    } d;                            /* +0x8 */
} SaveChunk;

/* The handlers do not tail-call. gcc 2.96 drops every sibling call in a function that takes
 * a local's address (current_function_uses_addressof); this does the same without changing
 * the argument order, which a do { } while (0) around the call would. */
#define GM_NO_SIBCALL(v) { void *no_sibcall_ = &(v); }
#define Arraysize(a) (sizeof(a) / sizeof((a)[0]))
#define datainitalfunclist D_001DBE00
#define SAVE_NEXT(ch) ((SaveChunk *)((char *)(ch) + (((ch)->header.size + 3) / 4) * 4 + sizeof(SaveHeader)))

/* A date, as the save stores it. */
typedef struct GmDate {
    int year;                       /* +0x00 */
    int month;                      /* +0x04 1..12 */
    int day;                        /* +0x08 1.. */
    int hour;                       /* +0x0C */
    int min;                        /* +0x10 */
    int wday;                       /* +0x14 */
} GmDate;

/* The save chunk stores the date fields as signed halfwords. */
typedef struct GmSavedDateChunk {
    SaveHeader header;
    struct {
        short year, month, day, hour, min;
    } date;
} GmSavedDateChunk;

/* Timers run off the game clock (minutes). */
typedef struct GmTimer {
    unsigned short kind;            /* +0x00 0 free, 1 periodic, 2 once */
    short pad;
    unsigned int mask;              /* +0x04 runs while (mask & D_003176DC) */
    void (*fn)(void);               /* +0x08 */
    unsigned int start;             /* +0x0C */
    unsigned int period;            /* +0x10 for kind 2: the time to run at */
} GmTimer;

typedef struct GmFlag8 {
    unsigned char b[4];
    signed char tag;
    char pad[3];
} GmFlag8;

typedef struct Blk64 {
    int w[16];
} Blk64;

typedef struct Blk12 {
    int w[3];
} Blk12;


extern void (*D_001DBE00[43])(SaveChunk *chank);
extern char D_00333A78[0x66EA0];
typedef struct GmSave {
    char pad0[0x5869C];
    GmFlag8 flag[16];               /* +0x5869C */
} GmSave;

extern GmSave D_00333A30;
extern short D_001DBEB0[];                                      /* days before each month */
extern signed char D_001DBED0[];                                /* month lengths from March */
extern short D_001DBEDE[];                                      /* days before each month */
extern int D_003846C4;                                          /* minutes per tick */
extern int D_003846C8;                                          /* stat player */
extern int D_003176D8;                                          /* clock stopped */
extern int D_003176DC;
extern int D_003176E0;                                          /* frames this minute */
extern GmTimer D_003176E8[64];

extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern void func_001433A8(const char *fmt, ...);                /* debug print */
extern void func_0015CB78(void);
extern void func_00152ED8(int cid);
extern void func_00153D80(int cid);
extern void func_001801C8(int cid, int v);
extern void func_00159AD8(void);
extern void func_00157BE8(int cid, void *src, int size);
extern void func_00180330(int cid, int k, int v);
extern void func_00165A88(int cid, int k, int v);
extern void func_001581C0(int cid, int emo, int n);
extern void func_00165810(int cid, int v);
extern void func_00165E08(int cid, int v);
extern void func_00167170(int cid, int k, int v);
extern void func_00167F00(int v);
extern void func_00166BA0(int cid, int v);
extern void func_00166BE8(int cid, int v);
extern void func_00166CE8(int cid, int v);
extern void func_00166E10(int cid, int v);
extern int func_00114A30(const char *name);                     /* file size */
extern void *func_0014A420(int size);                           /* debug alloc */
extern void func_0014A530(void *p);                             /* debug free */
extern void hhFileLoadByName(const char *name, void *dst);
void func_00159DA8(SaveChunk *chank);
extern void func_0015C938(int v);
extern void func_0015C958(int v);
extern void func_0015CA28(int v);
extern void func_0015CF78(int v);
extern void func_0015D338(int v);
extern void func_0015D218(int v);
extern void func_0015D788(int v, int w);
extern void func_0017F970(int v);
extern void func_00164C18(int flag, int v);
extern void func_0016CD18(int v);
extern void func_0016CDD0(int v);
extern void func_0015C8B0(int v);
extern void func_00165670(int v);
extern int func_0017AE78(void);
extern void func_0017AE88(int v);
extern void func_001674D8(int cid, int v);
extern void func_00152EB0(int cid, int v);
extern void func_001655F0(int v);
extern void func_001677E8(int cid, int a, int b);
extern void func_0017AEB0(int k, int v);
extern void func_0016D538(int v);
extern void func_0016D5A0(int v);
extern void func_0015CA98(int v);
extern void func_0017B2F8(Blk64 *p);
extern void func_0017B438(int v);
extern void func_0017B488(Blk12 *p);
extern void func_0015CAE8(unsigned int t);
extern unsigned int func_0015CAD8(void);
extern void func_0015B080(void);
extern void func_0017C438(int v);
void func_00159E88(void);
void func_00159EB0(void);
void func_00159F08(SaveChunk *ch);
void func_0015AAB8(unsigned int t);
void func_0015AB40(int n);
unsigned int func_0015ABD0(void);
void func_0015ABB8(void);
void func_0015AC18(int *hm, unsigned int t);
void func_0015ACB0(GmDate *d, unsigned int t);
void func_0015AE90(GmDate *d);
void func_0015B0B0(GmTimer *t, int n);
GmTimer *func_0015B270(void);

int func_00159D20(void)
{
    return D_003846C8;
}

/* who: the caller's name, unused */
void func_00159D30(int cid, const char *who)
{
    D_003846C8 = cid;
}

void func_00159D40(const char *name)
{
    int size;
    void *p;

    size = func_00114A30(name);
    if (size > 0) {
        p = func_0014A420(size);
        if (p != NULL) {
            hhFileLoadByName(name, p);
            func_00159DA8(p);
            do {
                func_0014A530(p);
            } while (0);
        }
    }
}

/* Load a save: clear the state, then run each chunk's loader (a goto loop: gcse hoists only
 * the table's %hi, not the assert strings; the chunk pointer is a copy of the argument). */
void func_00159DA8(SaveChunk *data)
{
    SaveChunk *chank;
    void (*f)(SaveChunk *);

    GM_NO_SIBCALL(f);
    func_001BD148(D_00333A78, 0, sizeof(D_00333A78));
    chank = data;
    func_00159E88();
    if (chank->header.type != 0) {
loop:
#line 309 "gmsave.c"
        ASSERT(chank->header.type < Arraysize(datainitalfunclist));
        f = datainitalfunclist[chank->header.type];
        if (f != NULL)
            f(chank);
        chank = SAVE_NEXT(chank);
        if (chank->header.type != 0)
            goto loop;
    }
    func_00159EB0();
}

void func_00159E88(void)
{
    func_0015CB78();
    do {
        func_0015ABB8();
    } while (0);
}

void func_00159EB0(void)
{
    int cid;

    for (cid = 1; cid < 17; cid++) {
        func_00152ED8(cid);
        func_00153D80(cid);
        func_001801C8(cid, 16);
    }
    do {
        func_00159AD8();
    } while (0);
}

void func_00159F08(SaveChunk *ch)
{
    func_00157BE8(ch->header.cid, &ch->d, ch->header.size);
}

void func_00159F28(SaveChunk *ch)
{
    int k;

    for (k = 1; k < 6; k++)
        func_00180330(ch->header.cid, k, ch->d.s[k - 1]);
}

void func_00159F88(SaveChunk *ch)
{
    int k;

    for (k = 1; k < 5; k++)
        func_00165A88(ch->header.cid, k, ch->d.s[k - 1]);
}

void func_00159FE8(SaveChunk *ch)
{
    signed char *p = ch->d.b;
    int i;

    for (i = 31; i >= 0; i--)
        func_001581C0(ch->header.cid, *p++, 1);
}

void func_0015A048(SaveChunk *ch)
{
    GM_NO_SIBCALL(ch);
    func_00165810(ch->header.cid, ch->d.i[0]);
}

void func_0015A068(SaveChunk *ch)
{
    signed char *p = ch->d.b;
    int i;

    for (i = 15; i >= 0; i--) {
        if (*p != 0)
            func_00165E08(ch->header.cid, *p);
        p++;
    }
}

void func_0015A0C8(SaveChunk *ch)
{
    int k;

    for (k = 1; k < 25; k++)
        func_00167170(ch->header.cid, k, ch->d.b[k - 1]);
}

void func_0015A128(SaveChunk *ch)
{
    const GmSavedDateChunk *saved = (const GmSavedDateChunk *)ch;
    GmDate d;
    int y, n;

    d.wday = 0;
    d.year = saved->date.year;
    d.month = saved->date.month;
    d.day = saved->date.day;
    d.hour = saved->date.hour;
    d.min = saved->date.min;
    y = d.year - 1600;
    n = d.day;
    n += D_001DBEB0[d.month];
    n += y * 365;
    n += y / 4;
    n -= y / 100;
    n += y / 400;
    func_0015AAB8(n * 1440 + d.hour * 60 + d.min);
}

void func_0015A200(SaveChunk *ch)
{
    GM_NO_SIBCALL(ch);
    func_00167F00(ch->d.i[0]);
}

func_0015A220(SaveChunk *ch)
{
    int a = ch->d.i[0];
    int b = ch->d.i[1];
    int c = ch->d.i[2];
    int d = ch->d.i[3];

    func_00166BA0(ch->header.cid, a);
    func_00166BE8(ch->header.cid, b);
    func_00166CE8(ch->header.cid, d);
    func_00166E10(ch->header.cid, c);
    if (a == 1 && c > 0) {
        func_00166BA0(ch->header.cid, 2);
        func_00166BE8(ch->header.cid, 1);
    }
}

void func_0015A2D0(SaveChunk *ch)
{
}

void func_0015A2D8(SaveChunk *ch)
{
    int cid = ch->d.i[0];

    GM_NO_SIBCALL(ch);
    if (cid >= 1 && cid < 17)
        func_00159D30(cid, "gm_savedata_initialize_statplayer");   /* this handler's name */
}

func_0015A310(SaveChunk *ch)
{
    int v = ch->d.i[0];

    if (v != 0) {
        func_0015C938(v);
        func_0015C958(1);
    }
}

void func_0015A340(SaveChunk *ch)
{
    GM_NO_SIBCALL(ch);
    func_0015CA28(ch->d.i[0]);
}

void func_0015A360(SaveChunk *ch)
{
    int x = ch->d.i[0];
    int mode = ch->d.i[1];
    int v = ch->d.i[2];

    switch (mode) {
    case 0:
        func_0015D338(x);
        return;
    case 1:
        func_0015D218(x);
        func_0015D788(x, v);
        return;
    case 2:
        func_0015CF78(x);
        break;
    }
}

void func_0015A410(SaveChunk *ch)
{
    int n = ch->d.i[0];

    GM_NO_SIBCALL(ch);
    if (n > 0) {
        if (n < 5)
            func_0017F970((n - 1) * 25);
    }
}

void func_0015A450(SaveChunk *ch)
{
    int n = ch->d.i[0];
    unsigned char *p = &ch->d.ub[4];
    int i;

    for (i = 0; i < n; i++) {
        int flag = i + 0xA00;

        if (p[i] != 0) {
            func_00164C18(flag, 1);
            if (flag == 0xA02) {
                func_00164C18(0xA22, 1);
                func_00164C18(0xA23, 1);
            }
        }
    }
}

void func_0015A4F0(SaveChunk *ch)
{
    GM_NO_SIBCALL(ch);
    func_0016CD18(ch->d.i[0]);
}

void func_0015A510(SaveChunk *ch)
{
    GM_NO_SIBCALL(ch);
    func_0016CDD0(ch->d.i[0]);
}

void func_0015A530(SaveChunk *ch)
{
    GM_NO_SIBCALL(ch);
    func_0015C8B0(ch->d.i[0]);
}

func_0015A550(SaveChunk *ch)
{
    int v = ch->d.i[0];

    if (ch->d.i[1] != 0) {
        func_00165670(v);
        if (v != 15 && v != 30)
            func_0017AE88(func_0017AE78() + 1);
    }
}

void func_0015A5A8(SaveChunk *ch)
{
    GM_NO_SIBCALL(ch);
    func_001674D8(ch->header.cid, ch->d.i[0]);
}

void func_0015A5C8(SaveChunk *ch)
{
    GM_NO_SIBCALL(ch);
    func_00152EB0(ch->header.cid, ch->d.i[0]);
}

void func_0015A5E8(SaveChunk *ch)
{
    int n = ch->d.i[0];
    unsigned char *p = &ch->d.ub[4];
    int i;

    for (i = 0; i < n; i++) {
        if (p[i] != 0)
            func_001655F0(i);
    }
}

void func_0015A650(SaveChunk *ch)
{
    int n = ch->d.i[0];
    unsigned char *p = &ch->d.ub[4];
    int i;

    if (n > 16)
        n = 16;
    for (i = 0; i < n; i++) {
        D_00333A30.flag[i].b[0] = p[0];
        D_00333A30.flag[i].b[1] = p[1];
        D_00333A30.flag[i].b[2] = p[2];
        D_00333A30.flag[i].b[3] = p[3];
        D_00333A30.flag[i].tag = -1;
        p += 4;
    }
}

void func_0015A6C8(SaveChunk *ch)
{
    int *d = ch->d.i;

    GM_NO_SIBCALL(ch);
    func_001677E8(ch->header.cid, d[0], d[1]);
}

void func_0015A6F0(SaveChunk *ch)
{
    int k;

    for (k = 1; k < 6; k++)
        func_0017AEB0(k, ch->d.i[k]);
}

void func_0015A740(SaveChunk *ch)
{
    GM_NO_SIBCALL(ch);
    func_00164C18(0xB21, ch->d.i[0]);
}

void func_0015A760(SaveChunk *ch)
{
    GM_NO_SIBCALL(ch);
    func_0015C958(ch->d.i[0]);
}

void func_0015A780(SaveChunk *ch)
{
    GM_NO_SIBCALL(ch);
    func_0016D538(ch->d.i[0]);
}

void func_0015A7A0(SaveChunk *ch)
{
    GM_NO_SIBCALL(ch);
    func_0016D5A0(ch->d.i[0]);
}

void func_0015A7C0(SaveChunk *ch)
{
    if (ch->d.i[0] != 0) {
        switch (ch->header.type) {
        case 35:
            func_0015CA98(1);
            break;
        case 36:
            func_0015CA98(2);
            break;
        case 37:
            func_0015CA98(3);
            break;
        case 38:
            func_0015CA98(4);
            break;
        }
    }
}

void func_0015A868(SaveChunk *ch)
{
    Blk64 b = *(Blk64 *)&ch->d;

    func_0017B2F8(&b);
}

void func_0015A908(SaveChunk *ch)
{
    int n = ch->d.i[0];
    GmFlag8 *p = (GmFlag8 *)&ch->d.i[1];
    int i;

    if (n > 16)
        n = 16;
    for (i = 0; i < n; i++)
        D_00333A30.flag[i] = *p++;
}

void func_0015A968(SaveChunk *ch)
{
    GM_NO_SIBCALL(ch);
    func_0017B438(ch->d.i[0]);
}

void func_0015A988(SaveChunk *ch)
{
    Blk12 b = *(Blk12 *)&ch->d;

    func_0017B488(&b);
    func_00164C18(0xB24, 1);
}

void func_0015A9C8(SaveChunk *ch)
{
    int more = 1;

    do {
        switch (ch->header.type) {
        case 0:
            more = 0;
            break;
        case 2:
            func_00159F08(ch);
            break;
        }
        ch = SAVE_NEXT(ch);
    } while (more);
}

void func_0015AA50(void)
{
    int i;

    D_003846C4 = 60;
    D_003176D8 = 0;
    D_003176DC = -1;
    D_003176E0 = 0;
    for (i = 0; i < 64; i++)
        D_003176E8[i].kind = 0;
}

void func_0015AAB0(void)
{
}

void func_0015AAB8(unsigned int t)
{
    func_0015CAE8(t);
}

void func_0015AAD0(int stop)
{
    D_003176D8 = stop;
}

int func_0015AAE0(void)
{
    return D_003176D8;
}

/* Count a frame; advance the clock a minute when enough have passed. */
func_0015AAF0(void)
{
    if (D_003176D8 == 0) {
        D_003176E0++;
        if (D_003846C4 < D_003176E0)
            func_0015AB40(1);
    }
}

void func_0015AB40(int n)
{
    for (; n > 0; n--) {
        func_0015CAE8(func_0015ABD0() + 1);
        func_0015B080();
    }
    D_003176E0 = 0;
}

int func_0015AB90(void)
{
    return D_003846C4;
}

void func_0015ABA0(int v)
{
    if (v <= 0)
        v = 1;
    D_003846C4 = v;
}

void func_0015ABB8(void)
{
    func_0017C438(1);
}

unsigned int func_0015ABD0(void)
{
    return func_0015CAD8();
}

void func_0015ABE8(int *hm)
{
    GM_NO_SIBCALL(hm);
    func_0015AC18(hm, func_0015ABD0());
}

/* Minutes to hour and minute of the day. */
void func_0015AC18(int *hm, unsigned int t)
{
    hm[1] = t % 60;
    hm[0] = t / 60 % 24;
}

/* Compare two times of day (year first); 0 when equal. */
int func_0015AC50(GmDate *a, GmDate *b)
{
    if (a->year != b->year)
        return a->year - b->year;
    if (a->month != b->month)
        return a->month - b->month;
    if (a->day != b->day)
        return a->day - b->day;
    if (a->hour != b->hour)
        return a->hour - b->hour;
    if (a->min != b->min)
        return a->min - b->min;
    return 0;
}

/* Day of the week (Zeller-style, 0 = Sunday) of a date with the year counted from 1600. */
static inline int GmWeekday(int y, int m, int day)
{
    if (m < 3) {
        m += 12;
        y--;
    }
    return (y + y / 4 - y / 100 + y / 400 + (13 * m + 8) / 5 + day) % 7;
}

/* Minutes since 1600-03-01 to a date (Gregorian, years starting in March). */
void func_0015ACB0(GmDate *d, unsigned int t)
{
    int days;
    int q400, q100, q4, q1;

    d->min = t % 60;
    d->hour = t / 60 % 24;
    days = t / 1440;
    q400 = days / 146097;
    days -= q400 * 146097;
    q100 = days / 36524;
    days -= q100 * 36524;
    q4 = days / 1461;
    days -= q4 * 1461;
    q1 = days / 365;
    days -= q1 * 365;
    d->year = q400 * 400 + q100 * 100 + q4 * 4 + q1;
    d->day = days;
    d->month = 0;
    while (d->day >= D_001DBED0[d->month]) {
        d->day -= D_001DBED0[d->month];
        d->month++;
    }
    d->month++;
    d->day++;
    d->wday = GmWeekday(d->year, d->month, d->day);
    d->year += 1600;
}

void func_0015AE90(GmDate *d)
{
    GM_NO_SIBCALL(d);
    func_0015ACB0(d, func_0015ABD0());
}

/* Set the clock to a date. */
void func_0015AEC0(GmDate *d)
{
    int y = d->year - 1600;
    int n;

    GM_NO_SIBCALL(d);
    n = d->day - 1;
    n += D_001DBEDE[d->month];
    n += y * 365;
    n += y / 4;
    n -= y / 100;
    n += y / 400;
    func_0015CAE8(n * 1440 + d->hour * 60 + d->min);
}

unsigned int func_0015AF80(void)
{
    return func_0015ABD0() % 1440;
}

int func_0015AFB0(void)
{
    return D_003176E0;
}

int func_0015AFC0(void)
{
    int hm[2];

    func_0015ABE8(hm);
    return hm[1];
}

int func_0015AFE0(void)
{
    int hm[2];

    func_0015ABE8(hm);
    return hm[0];
}

int func_0015B000(void)
{
    GmDate d;

    func_0015AE90(&d);
    return d.day;
}

int func_0015B020(void)
{
    GmDate d;

    func_0015AE90(&d);
    return d.wday;
}

int func_0015B040(void)
{
    GmDate d;

    func_0015AE90(&d);
    return d.month;
}

int func_0015B060(void)
{
    GmDate d;

    func_0015AE90(&d);
    return d.year;
}

/* A minute passed: run the timers. */
void func_0015B080(void)
{
    GmDate d;

    func_0015B0B0(D_003176E8, 64);
    func_0015AE90(&d);
}

void func_0015B0B0(GmTimer *t, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        if (t[i].kind != 0 && (t[i].mask & D_003176DC)) {
            if (t[i].kind == 2) {
                if (func_0015ABD0() < t[i].period)
                    continue;
            } else if ((func_0015ABD0() - t[i].start) % t[i].period != 0) {
                continue;
            }
            t[i].fn();
            if (t[i].kind == 2)
                t[i].kind = 0;
        }
    }
}

/* Run fn every period minutes from start. 0 on success. */
int func_0015B198(void (*fn)(void), unsigned int period, unsigned int start, unsigned int mask)
{
    GmTimer *t = func_0015B270();

    if (t != NULL) {
        t->kind = 1;
        t->mask = mask;
        t->fn = fn;
        t->start = start;
        t->period = period;
        return 0;
    }
    return 1;
}

/* Run fn once at a time. 0 on success. */
int func_0015B208(void (*fn)(void), unsigned int at, unsigned int mask)
{
    GmTimer *t = func_0015B270();

    if (t == NULL)
        return 1;
    t->kind = 2;
    t->mask = mask;
    t->fn = fn;
    t->start = 0;
    t->period = at;
    return 0;
}

GmTimer *func_0015B270(void)
{
    GmTimer *t = D_003176E8;
    int i;

    for (i = 0; i < 64; i++, t++) {
        if (t->kind == 0)
            return t;
    }
    return NULL;
}

void func_0015B2B0(unsigned int mask)
{
    int i;

    for (i = 0; i < 64; i++) {
        if (D_003176E8[i].mask >= mask)
            D_003176E8[i].kind = 0;
    }
}

void func_0015B2F0(int mask)
{
    D_003176DC &= ~mask;
}

void func_0015B310(int mask)
{
    D_003176DC |= mask;
}
