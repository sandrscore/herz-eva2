/* evseq.c: the event sequencer. Expands the $ codes in event text, picks the event
 * target and partner, runs an event script step by step (with a debug start-point and
 * step menu), and cross-fades the face windows the script shows. */
#include "common.h"
#include "game_assert.h"
#include "desktop_place.h"
#include "desktop_pointer.h"
#ifdef EVA2_DESKTOP
#include "desktop_notice.h"
#endif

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
    void (**cb)(struct MsgArg *);            /* +0x0C */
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
    void *unk4;
    int arc;                        /* +0x08 script archive, -1 when none */
    void *buf;                      /* +0x0C */
    int unk10;
    int count;                      /* +0x14 steps */
    void *unk18;                    /* +0x18 the first step */
    HHObject *obj;                  /* +0x1C */
    int pos;                        /* +0x20 */
    int unk24;
    int unk28;                      /* +0x28 */
    int spr;                        /* +0x2C background sprite */
    int unk30, unk34, unk38;
    int stop;                       /* +0x3C */
    void *unk40;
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

#include "game/evscript.h"

/* evseq's own view of the running script (game/evscript.h's EvCtx, other field names) */
#define EVSEQ ((EvSeq *)D_001DE41C)
extern EvRun D_0031E710;
extern const char D_0020DC80[];                                 /* "event/" */
extern const char D_0020DC88[];                                 /* ".EVS" */
extern const EvJump D_0020DDD8[8];
extern const char D_0020DE58[];                                 /* "イベント終了" banner */
extern int func_00168018(int cid);
extern void func_00155B40(int cid);
extern int func_0010CC00(int n);                                /* random below n */
extern const int D_0020DC68[];                                  /* partner candidates */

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
extern int func_0016DAD0(void);
extern int func_0016DBA8(void);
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

/* The file starts at 0x16D9A8: the load counter, then the script helpers (script position,
 * message and picture commands). func_00170680 needs func_0016DB68 compiled earlier in this
 * file: a call to a function the compiler has already seen gets a nothrow REG_EH_REGION note,
 * which changes its delay slot. */
typedef struct Gauge {
    int val;                        /* +0x0 */
    int rate;                       /* +0x4 */
    int acc;                        /* +0x8 hundredths */
} Gauge;

typedef struct Gauges {
    Gauge a;                        /* +0x00 */
    Gauge b;                        /* +0x0C */
} Gauges;

#include "game/evscript.h"


extern struct PadWork D_00215800;
#define PAD_TRIG_B (((unsigned char *)&D_00215800)[4])

extern int D_001DE408[5];                                       /* Eva unit IDs */
extern int D_0031D700;

extern int func_001433A8(const char *fmt, ...);                 /* debug print */
extern int func_0010CC00(int n);                                /* random below n */
extern int func_0015AFC0(void);
extern int func_0015AFE0(void);
extern int func_0015B000(void);
extern int func_0015B040(void);
extern int func_0015B060(void);                                 /* year */
extern Gauges *func_0015CA08(void);
extern int func_0015C830(void);
extern int func_0015CFF0(int uid);
extern int func_0015D150(int uid);
extern int func_0015D170(int uid);
extern void func_0015D1E0(int uid, int n);
extern char *func_001527C8(int v);
extern int func_00165A38(int id, int sno);
extern int func_00167FA0(int cid);
extern int func_0016CCF8(void);
extern int func_0016CD80(void);
extern void func_0016CD48(int n);
extern void func_0016CE00(int n);
extern void func_0016CED8(void);
extern void func_0016CFC8(void);
extern int func_0017F890(void);
extern void func_0017F840(int n);
extern int func_00139138();
extern void func_001391E0(int cam, float v);
extern char *func_00150308(void);
extern void func_00150350(char *p);
extern void hhTaskTrans(void);
extern int func_0012A390(int port);                             /* pad held bits */
extern int func_0015C928(void);
extern int func_0015C948(void);
extern int func_00164CA0(int id);                               /* event flag */
extern void func_0014C268(int win, int a, int b);
extern void func_00148FD0(int se);
extern void func_00164AE0(int win);
extern void func_00164B18(int win);
extern void func_00162F38(int win);
extern void func_00162F68(int win);
int func_0016E790(int face);
typedef struct FacePltParam {
    int cid;                        /* +0x00 */
    int kao;                        /* +0x04 */
    int pos;                        /* +0x08 */
    int noarc;                      /* +0x0C parts already loaded */
    int side;                       /* +0x10 */
} FacePltParam;
extern void *func_001BD148(void *p, int c, unsigned int n);    /* memset */
extern int func_00164B50(int i);
extern int func_00164B70(int i, int cid);
extern int func_00164BB0(int i, int cid, int kao);
extern int func_00164978(int i, FacePltParam *param, int n);
extern void func_00164910(int i, int n);
extern void func_00164758(int i);
extern int func_001646E0(FacePltParam *param);                  /* face plate open */
extern void func_00164790(int i, int n);
extern int func_001647E0(int i);
extern void func_00164890(int i, int n);
extern int func_001648E0(int i);
extern void func_00171020(int slot, int n);
extern int func_00162628(int slot, int chara, int expr);
extern int func_001710F0(int slot, int chara, int expr, int x, int y, int type, int n);
extern void func_0014B988(int spr);                             /* delete */
extern void func_00138758(int id, int lev, unsigned int color);
extern void func_001387A8(int id, int n, unsigned int color);
extern void func_001387F0(int id, int n, unsigned int color);
extern void func_00138838(int id);
extern struct HHObject *hhPrimCreate(int prio);
extern void hhObjectDestroy(struct HHObject *obj);
extern void func_0012B7A0(struct HHObject *prim);               /* primitive begin */
extern void func_0012B4A8(struct HHObject *prim);               /* primitive end */
extern void hhPrimAddFRect(struct HHObject *prim, short *rect, unsigned int col);
extern void func_001213D8(struct HHObject *obj, int show);
extern void func_0017A5B8(short *p, short a, short b, short c, short d);
int func_0016E378(int id);
void func_0016E870(int fade);
void func_0016E8A8(int fade);
void func_0016E910(void);
void func_0016E958(void);
void func_0016E9B0(void);
void func_0016E9F8(void);
void func_0016EA58(unsigned int col, int in);

void func_0016D5E8(void);
void func_0016D778(void);

void func_0016D9A8(void)
{
    D_0031D700 = 0;
}

void func_0016D9B8(void) {
}

void func_0016D9C0(void)
{
    D_0031D700++;
}

void func_0016D9D8(void)
{
    D_0031D700--;
}

void func_0016D9F0(int n, int max)
{
    if (D_0031D700 == 1) {
        func_001391E0(func_00139138(), 3.0f / (float)max * (float)n);
    }
}

char *func_0016DA78(void)
{
    return func_00150308();
}

void func_0016DA90(char *buf)
{
    func_00150350(buf);
}

EvCmd *func_0016DAA8(void)
{
    return (EvCmd *)(D_001DE41C->code + D_001DE41C->ofs[D_001DE41C->pc]);
}

int func_0016DAD0(void)
{
    int r = 0;

    if (D_001DE41C->skip != 0 || D_001DE41C->pc >= D_001DE41C->n) {
        r = 1;
    }
    return r;
}

int func_0016DB08()                     /* takes no arguments: a2 = 1 and a3 = 4 at its evseq calls are the switch constants */
{
    EvCtx *c = D_001DE41C;

    if (c->prim != 0) {
        return 1;
    }
    if (c->pic >= 0) {
        return 1;
    }
    if (c->bg >= 0) {
        return 1;
    }
    if (c->cutin >= 0) {
        return 1;
    }
    if (c->alerttask != 0 && c->alert.mode == 1) {
        return 1;
    }
    return 0;
}

/* Skipping: auto-skip, or a skip button held. */
int func_0016DB68(void)
{
    int r = 0;

    if (D_001DE41C->obj->autoskip) {
        r = (func_0012A390(0) & 0x43) != 0;
    }
    return r;
}

int func_0016DBA8(void)
{
    return func_0016DAA8()->op == 1;
}

int func_0016DBD0(void)
{
    return func_0016DAA8()->op == 0x8C;
}

int func_0016DBF8(void)
{
    return func_0016DAA8()->op == 0x8D;
}

int func_0016DC20(void)
{
    return func_0016DAA8()->op == 0x92;
}

int func_0016DC48(void)
{
    return func_0016DAA8()->op == 0x91;
}

int func_0016DC70(void)
{
    return func_0016DAA8()->op == 0x90;
}

int func_0016DC98(void)
{
    int m;

    m = func_0015C928();
    if ((m == 1 || m == 5) && D_001DE41C->obj->face == 3 && func_0015C948() < 3) {
        return 1;
    }
    return 0;
}

int func_0016DD00(int uid)
{
    if (func_00164CA0(0xA25)) {
        if (uid == 2) {
            return 0;
        }
        if (uid == 0x24) {
            uid = 2;
        }
    } else if (uid == 0x24) {
        return 0;
    }
    return func_0015CFF0(uid);
}

int func_0016DD70(void)
{
    return D_0031E710.arc != -1;
}

int func_0016DD88(void)
{
    return func_0016DAA8()->arg;
}

/* Picture placement from the command flags. */
void func_0016DDA8(int f, int *type, int *x, int *y)
{
    *type = 2;
    *y = 0;
    *x = 0;
    if (f & 0x100) {
        *type = 1;
        if (f & 0x400) {
            *x = -0x40;
            *y = 0;
            return;
        }
        if (f & 0x800) {
            *x = 0x40;
            *y = 0;
            return;
        }
        *x = 0;
        *y = 0;
        return;
    }
    if (f & 0x200) {
        *type = 3;
        if (f & 0x400) {
            *x = -0xA0;
            *y = 0x3C;
            return;
        }
        if (f & 0x800) {
            *x = 0xA0;
            *y = 0x3C;
            return;
        }
        *x = 0;
        *y = 0x3C;
        return;
    }
    *type = 2;
    if (f & 0x400) {
        *x = -0x80;
        *y = 0;
        return;
    }
    if (f & 0x800) {
        *x = 0x80;
        *y = 0;
        return;
    }
    *x = 0;
    *y = 0;
}

int func_0016DE80(void)
{
    int r = 0;

    if (D_001DE41C->obj->type == 9) {
        r = D_001DE41C->skip != 0;
    }
    return r;
}

int func_0016DEB0(int a, int b)
{
    EvClass *cls = D_001DE41C->obj->cls;
    int r = 0;

    if (cls->f20 != NULL) {
        cls->f20(a, b);
        r = 1;
    }
    return r;
}

int func_0016DEF0(void)
{
    EvClass *cls = D_001DE41C->obj->cls;
    int r = 0;

    if (cls->f2C != NULL) {
        cls->f2C(cls);
        r = 1;
    }
    return r;
}

void func_0016DF30(int a, int b, int c)
{
    EvObj *obj = D_001DE41C->obj;

    if (obj->cls->f30 != NULL) {
        obj->cls->f30(a, b, c);
    }
}

void func_0016DF68(int a)
{
    EvObj *obj = D_001DE41C->obj;

    if (obj->cls->f34 != NULL) {
        obj->cls->f34(a);
    }
}

/* Message wait: wait for a button (or skipping), then close. */
void func_0016DFA0(int win)
{
    if (win != -1) {
        func_0014C268(win, 4, 1);
        do {
            hhTaskTrans();
            DESKTOP_NEXT();
        } while (!func_0016DB68() && PAD_TRIG_B == 0);
        func_0014C268(win, 4, 0);
        func_00148FD0(0x4E);
    }
}

void func_0016E030(int win)
{
    func_00164AE0(win);
}

void func_0016E048(int win)
{
    func_00164B18(win);
}

void func_0016E060(int win)
{
    func_00162F38(win);
}

void func_0016E078(int win)
{
    func_00162F68(win);
}

void func_0016E090(int win, int face, int open)
{
    void (*f)(int);

    if (win != -1) {
        if (func_0016E790(face & 0xFF)) {
            if (open) {
                f = func_0016E030;
            } else {
                f = func_0016E048;
            }
        } else if (open) {
            f = func_0016E060;
        } else {
            f = func_0016E078;
        }
        f(win);
    }
}

typedef struct MsgLines {
    int n;
    char line[1][0x100];
} MsgLines;

extern MsgLines D_0031D708;
extern void func_00161830(int win);
extern void func_00161928(void);
extern void func_00161BD0(void);
extern void func_00161C08(int speed);
extern void func_00162210(int win, int a, int b, int c, char *s, int speed);
extern void func_00162528(void (*wait)(int));
extern void func_00162548(int win, void (*open)(int), void (*close)(int));
extern int func_0017C548(int type);                             /* option setting */
extern int func_00142B08(int c);                                /* Shift-JIS lead byte */
extern void func_0016F318(const char *s, const char *end, char *d, int size);
MsgLines *func_0016E280(char *s);

/* Message command: print the text a line at a time ("$n" breaks lines). */
void func_0016E120(MsgArg *m)
{
    MsgLines *l;
    int win;
    int speed;
    int fw;
    int kao;
    int i;

    win = m->win;
    speed = m->speed;
    fw = m->facewin;
    kao = m->kao;
    l = func_0016E280(m->text);
    if (func_0017C548(3) == 1) {
        speed = 0;
    }
    if (EVSEQ->obj)
        PLACE(LOWER);                   /* no bar below it in a wider picture, and no gauges either */
    func_00161830(win);
    PLACE(MIDDLE);
    func_00162528(func_0016DFA0);
    if (fw != -1 && speed > 0) {
        if (func_0016E790(kao & 0xFF)) {
            func_00162548(fw, func_0016E030, func_0016E048);
        } else {
            func_00162548(fw, func_0016E060, func_0016E078);
        }
    } else {
        func_00162548(-1, NULL, NULL);
    }
    if (!func_0016DB68()) {
        func_00161C08(speed);
    }
    for (i = 0; i < l->n; i++) {
        func_00161BD0();
        func_00162210(win, 0, 0, 0, l->line[i], func_0016DB68() ? 0 : speed);
        speed += speed > 0;
    }
    func_00161928();
}

MsgLines *func_0016E280(char *s)
{
    char *d;
    char c;
    char c2;
    MsgLines *l = &D_0031D708;

    l->n = 0;
    d = l->line[0];
    c = *s++;
    while (c != 0) {
        if (c == '$') {
            c2 = *s++;
            if (c2 == 'n') {
                *d = 0;
                l->n++;
                d = l->line[l->n];
                if (*s == '\n') {
                    s++;
                }
            } else {
                *d = c;
                d++;
                *d = c2;
                d++;
            }
        } else {
            *d = c;
            d++;
        }
        c = *s++;
    }
    *d = 0;
    l->n++;
    return l;
}

/* Face IDs 0x10000/0x10001 are the player's face (two expressions). */
int func_0016E330(int id)
{
    int r;

    switch (id) {
    case 0x10000:
        r = func_0016E378(0x7482);
        break;
    case 0x10001:
        r = func_0016E378(0x74A4);
        break;
    default:
        r = id;
        break;
    }
    return r;
}

int func_0016E378(int id)
{
    return id + D_001DE41C->obj->face - 3;
}

/* Expand "$x" codes in a message (a full-width comma pair becomes "$n"). */
void func_0016E398(unsigned char *s, char *d, int size)
{
    unsigned int c;
    unsigned int c2;
    char key[3];
    char buf[0x80];
    char *p;

    size--;
    c = *s++;
    if (c != 0) {
        do {
            if (func_00142B08(c)) {
                c2 = *s++;
                if (((c << 8) | c2) == 0x81A4) {
                    *d++ = '$';
                    *d = 'n';
                } else {
                    *d++ = c;
                    *d = c2;
                }
                size -= 2;
                d++;
                if (size == 0)
                    goto end;
            } else if (c == '$') {
                key[0] = c;
                key[1] = *s++;
                key[2] = 0;
                func_0016F318(key, key + 3, buf, 0x80);
                for (p = buf; *p != 0; ) {
                    size--;
                    *d++ = *p++;
                    if (size == 0) {
                        goto end;
                    }
                }
            } else {
                size--;
                *d++ = c;
                if (size == 0) {
                    goto end;
                }
            }
            c = *s++;
        } while (c != 0);
    }
end:
    *d = 0;
}

/* Show a face: a face plate for characters 0x1F..0x29, else a portrait window. */
void func_0016E4F8(int cid, int kao, int pos, int x, int y, int fade, int *h)
{
    FacePltParam prm;

    if (func_0016DB68()) {
        fade = 4;
    }
    if (func_0016E790(kao)) {
        if (*h >= 0 && !func_00164B50(*h)) {
            func_00171020(*h, fade);
            *h = -1;
        }
        func_001BD148(&prm, 0, sizeof(prm));
        prm.cid = cid;
        prm.kao = kao;
        if (pos < 0) {
            prm.pos = 1;
        } else if (pos > 0) {
            prm.pos = 2;
        } else {
            prm.pos = 0;
        }
        if (D_001DE41C->obj->type == 9) {
            prm.noarc = 1;
            prm.side = 1;
        }
        if (!func_00164BB0(*h, cid, kao)) {
            if (func_00164B70(*h, prm.cid)) {
                *h = func_00164978(*h, &prm, fade);
            } else {
                func_00164910(*h, fade);
                func_00164758(*h);
                *h = func_001646E0(&prm);
                func_00164790(*h, fade);
                while (func_001647E0(*h) && !func_0016DE80()) {
                    hhTaskTrans();
                }
            }
        }
    } else {
        if (func_00164B50(*h)) {
            func_00164910(*h, fade);
            func_00164758(*h);
            *h = -1;
        }
        if (!func_00162628(*h, cid, kao)) {
            *h = func_001710F0(*h, cid, kao, pos, x, y, fade);
        }
    }
}

int func_0016E720(int cid, int kao, int pos, int x, int y, int fade)
{
    func_0016E4F8(cid, kao, pos, x, y, fade, &D_001DE41C->voice[0]);
    return D_001DE41C->voice[0];
}

int func_0016E758(int cid, int kao, int pos, int x, int y, int fade)
{
    func_0016E4F8(cid, kao, pos, x, y, fade, &D_001DE41C->voice[1]);
    return D_001DE41C->voice[1];
}

int func_0016E790(int kao)
{
    return (unsigned int)(kao - 0x1F) < 0xB;
}

void func_0016E7A0(int fade)
{
    func_0016E870(fade);
    func_0016E8A8(fade);
}

/* Close a face. */
void func_0016E7C8(int fade, int *h)
{
    if (func_0016DB68()) {
        fade = 4;
    }
    if (func_00164B50(*h)) {
        func_00164890(*h, fade);
        while (func_001648E0(*h) && !func_0016DE80()) {
            hhTaskTrans();
        }
        func_00164758(*h);
    } else {
        func_00171020(*h, fade);
    }
    *h = -1;
}

void func_0016E870(int fade)
{
    if (D_001DE41C->voice[0] >= 0) {
        func_0016E7C8(fade, &D_001DE41C->voice[0]);
    }
}

void func_0016E8A8(int fade)
{
    if (D_001DE41C->voice[1] >= 0) {
        func_0016E7C8(fade, &D_001DE41C->voice[1]);
    }
}

void func_0016E8E0(void)
{
    func_0016E910();
    func_0016E958();
    func_0016E9B0();
    func_0016E9F8();
}

void func_0016E910(void)
{
    if (D_001DE41C->cutin >= 0) {
        func_0014B988(D_001DE41C->cutin);
        D_001DE41C->cutin = -1;
    }
}

void func_0016E958(void)
{
    if (D_001DE41C->bg >= 0) {
        func_00138838(0x5F);
        func_0014B988(D_001DE41C->bg);
        D_001DE41C->bg = -1;
    }
}

void func_0016E9B0(void)
{
    if (D_001DE41C->pic >= 0) {
        func_0014B988(D_001DE41C->pic);
        D_001DE41C->pic = -1;
    }
}

void func_0016E9F8(void)
{
    if (D_001DE41C->prim != NULL) {
        hhObjectDestroy(D_001DE41C->prim);
        D_001DE41C->prim = NULL;
    }
}

void func_0016EA40(unsigned int col)
{
    func_0016EA58(col, 0);
}

/* Screen fade: out to a color (a full-screen rectangle), or back in. */
void func_0016EA58(unsigned int col, int in)
{
    short rect[4];
    int n;

    n = 0x60;
    if (func_0016DB68()) {
        n = 4;
    }
    if (in) {
        func_0016E7A0(0);
        func_0016E8E0();
        func_00138758(0x46, 0xFF, col);
        func_001387F0(0x46, n, col);
        func_00138838(0x46);
        return;
    }
    func_001387A8(0x46, n, col);
    func_0016E7A0(0);
    func_0016E8E0();
    D_001DE41C->prim = hhPrimCreate(0x46);
    func_0012B7A0(D_001DE41C->prim);
    func_0017A5B8(rect, 0, 0, 0x200, 0x1C0);
    hhPrimAddFRect(D_001DE41C->prim, rect, col);
    func_0012B4A8(D_001DE41C->prim);
    func_001213D8(D_001DE41C->prim, 1);
    func_00138838(0x46);
}

/* Fade length from the command flags. */
int func_0016EB70(int f)
{
    if (func_0016DB68()) {
        return 4;
    }
    if (f & 0x40) {
        return 6;
    }
    if (f & 0x10) {
        return 0x18;
    }
    return (f & 0x20) ? 0x60 : 0x30;
}

extern int func_0014B898(int name, int a, int b, int c);
extern int func_00163900(void);
extern void func_0017A9B0(int n);
extern void func_0017A968(int n);
extern int func_0017A9F8(int n);
extern void func_0014B410(int spr);                             /* show */
extern void func_0014B4A0(int spr, int x);
extern void func_0014B520(int spr, int y);
extern int func_0014BA18(int spr);                              /* height */
extern void func_0014B668(int spr, int prio);
extern void func_0014B6C8(int spr, int a);                      /* alpha */
extern void func_0014B738(int spr, int frames);                 /* fade in */
extern void func_0014B7B8(int spr, int frames);                 /* fade out */
extern int func_0014FAA0(int from, int to, int t, int n);       /* interpolate */
extern void func_00170850(void);
extern void func_00170888(void);
int func_0016EC40(int flags, int pic);
int func_0016ED58(int flags, int pic);
int func_0016EE40(int flags);
int func_0016F048(int flags);
void func_0016F2A0(int spr);

/* Picture command: show a picture, replacing or cross-fading the current one. */
int func_0016EBD0(int flags, int name)
{
    int id = -1;
    if (name)
        id = func_0014B898(name, 0, 0, 100);
    if (flags & 0x8000)
        return func_0016ED58(flags, id);
    return func_0016EC40(flags, id);
}

int func_0016EC40(int flags, int pic)
{
    int noeff;
    int n;

    noeff = flags & 2;
    n = func_0016EB70(flags);
    if (noeff != 0) {
        goto clear;
    }
    if (func_0016DB08()) {
        func_0017A9B0(n);
clear:
        func_0016E7A0(0);
    } else {
        func_0016E7A0(func_00163900());
    }
    func_0016E8E0();
    func_00138838(0x1F);
    D_001DE41C->pic = pic;
    if (pic < 0) {
        return 0;
    }
    func_0016F2A0(pic);
    if (noeff == 0) {
        func_0017A968(n);
    }
    if (!(flags & 4)) {
        D_001DE41C->pc++;
        if (!func_0016DC70()) {
            func_0017A9F8(1);
        }
        D_001DE41C->pc--;
    }
    return 1;
}

int func_0016ED58(int flags, int pic)
{
    int n;

    n = func_0016EB70(flags);
    if (D_001DE41C->pic >= 0) {
        func_0014B668(D_001DE41C->pic, 0x65);
    }
    if (pic < 0) {
        return 0;
    }
    func_0016F2A0(pic);
    if (!(flags & 2)) {
        func_0014B738(pic, n);
    }
    if (D_001DE41C->pic >= 0) {
        func_0014B988(D_001DE41C->pic);
    }
    D_001DE41C->pic = pic;
    if (!(flags & 4)) {
        D_001DE41C->pc++;
        if (!func_0016DC70()) {
            func_0017A9F8(1);
        }
        D_001DE41C->pc--;
    }
    return 1;
}

int func_0016EE40(int flags)
{
    if (func_0016DB68()) {
        return 4;
    }
    if (flags & 0x10) {
        return 0x18;
    }
    return (flags & 0x20) ? 0x60 : 0x30;
}

/* Background command (a picture behind a fading screen tint). */
int func_0016EE90(int flags, int name)
{
    int pic;
    int n;
    int noeff;
    int i;
    int k;

    pic = -1;
    n = func_0016EE40(flags);
    if (name) {
        pic = func_0014B898(name, 0, 0, 0x5E);
    }
    noeff = flags & 2;
    if (noeff) {
        func_0016E7A0(0);
        func_0016E958();
    } else {
        func_0016E7A0(func_00163900());
        if (D_001DE41C->bg >= 0) {
            func_0016E958();
        }
    }
    D_001DE41C->bg = pic;
    if (pic < 0) {
        return 0;
    }
    func_0016F2A0(pic);
    if (noeff || (flags & 0x40)) {
        func_00138758(0x5F, 0xA0, 0xFF000000);
    } else {
        i = 1;
        if (n > 0) {
            k = 0xA0;
            do {
                func_00138758(0x5F, k / n, 0xFF000000);
                func_0014B6C8(D_001DE41C->bg, func_0014FAA0(0, 0x80, i, n));
                hhTaskTrans();
                i++;
                k += 0xA0;
            } while (i <= n);
        }
        hhTaskTrans();
    }
    if (!(flags & 4)) {
        D_001DE41C->pc++;
        if (!func_0016DC70()) {
            func_0017A9F8(1);
        }
        D_001DE41C->pc--;
    }
    return 1;
}

int func_0016F048(int flags)
{
    if (func_0016DB68()) {
        return 4;
    }
    if (flags & 0x10) {
        return 0x18;
    }
    return (flags & 0x20) ? 0x60 : 0x30;
}

/* Cut-in command (0x8000: show for a while and remove). */
int func_0016F098(int flags, int name)
{
    int pic;
    int n;
    int once;

    pic = -1;
    n = func_0016F048(flags);
    if (name) {
        pic = func_0014B898(name, 0, 0, 0x5C);
    }
    once = flags & 0x8000;
    if (once) {
        func_0016E910();
    } else {
        if (flags & 2) {
            if (func_0016DB08()) {
                func_0017A9B0(n);
                func_0016E7A0(0);
            } else {
                func_0016E7A0(func_00163900());
            }
        } else {
            func_0016E7A0(0);
        }
        func_0016E8E0();
    }
    func_00138838(0x1F);
    D_001DE41C->cutin = pic;
    if (pic < 0) {
        if (flags & 0x40) {
            func_00170850();
        }
        return 0;
    }
    func_0016F2A0(pic);
    if (once) {
        if (flags & 0x40) {
            func_00170888();
        }
        if (flags & 2) {
            func_0014B738(D_001DE41C->cutin, n);
            func_0017A9F8(0x78);
            func_0014B7B8(D_001DE41C->cutin, n);
        } else {
            func_0017A9F8(0x78);
        }
        func_0016E910();
        if (flags & 0x40) {
            func_00170850();
        }
    } else {
        if (flags & 0x40) {
            func_00170888();
        }
        if (flags & 2) {
            func_0017A968(n);
        }
        if (!(flags & 4)) {
            D_001DE41C->pc++;
            if (!func_0016DC70()) {
                func_0017A9F8(0x78);
            }
            D_001DE41C->pc--;
        }
    }
    return 1;
}

/* Centre a picture: x centred, y centred above the message window when it fits. */
void func_0016F2A0(int spr)
{
    int h;
    int y;

    h = func_0014BA18(spr);
    if (h < 0x101) {
        y = (0x1C0 - h) / 2 - 0x18;
    } else {
        y = 0x4000;
    }
    func_0014B4A0(spr, 0x4000);
    func_0014B520(spr, y);
    func_0014B410(spr);
}

INCLUDE_RODATA("asm/nonmatchings/evseq", D_0020DC68);

INCLUDE_RODATA("asm/nonmatchings/evseq", D_0020DC80);

INCLUDE_RODATA("asm/nonmatchings/evseq", D_0020DC88);

#ifdef EVA2_DESKTOP
extern void desktop_ascii_numbers(char *text);                  /* for a translation */
extern char D_00314F08[];                                       /* what func_001527C8 returns */
#endif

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
            p = func_001527C8(EVSEQ->ev->place);
            break;
        case 'e':
            p = func_0015D7F8(EVSEQ->ev->uid);
            break;
        case 'f': {
            char room[] = "Ａ";

            room[1] += EVSEQ->ev->room;
            func_001BE248(buf, "%s−%s", room, func_001527C8(EVSEQ->ev->name38));
            p = buf;
            break;
        }
        case 'g':
            p = func_001527C8(EVSEQ->ev->name40);
            break;
        case 'h':
            p = func_001527C8(EVSEQ->ev->name3C);
            break;
        case 'i':
        case 'j':
            p = func_001527C8(EVSEQ->ev->name44);
            break;
        case 'k':
            p = func_001527C8(EVSEQ->ev->name64);
            break;
        case 'l':
            p = func_001697A8(EVSEQ->ev->pilot);
            break;
        case 'x':
            func_001BE248(buf, "%2.2d", EVSEQ->ev->place);
            p = buf;
            break;
        case 'v':
            if (EVSEQ->ev->tod == 1)
                __builtin_strcpy(buf, "a");
            else if (EVSEQ->ev->tod == 2)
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
            if (EVSEQ->ev->tod == 1)
                __builtin_strcpy(buf, "n");
            else
                __builtin_strcpy(buf, "a");
            p = buf;
            break;
        case 'z':
            if (EVSEQ->ev->tod == 0)
                __builtin_strcpy(buf, "n");
            else
                __builtin_strcpy(buf, "a");
            p = buf;
            break;
        }
        if (p) {
            s++;
#ifdef EVA2_DESKTOP
            if (p == buf || p == D_00314F08)
                desktop_ascii_numbers((char *)p);
#endif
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

/* Splits s at each character sep into up to n strings of size bytes. */
int func_0016F780(const char *s, unsigned short sep, char **dst, int size, int n, int flags)
{
    int i;
    const char *e;
    int len;

    for (i = 0; i < n; i++) {
        e = func_0017A550(s, sep);
        if (e == NULL)
            e = s + func_001BE7EC(s);
        if (flags & 2) {
            func_0016F318(s, e, dst[i], size);
        } else {
            len = e - s;
            if (len >= size)
                len = size - 1;
            func_001BED68(dst[i], s, len);
            dst[i][len] = 0;
        }
        if (*e == 0)
            return i + 1;
        s = func_0017A500(e);
        if ((flags & 1) && func_0017A528(s) == '\n')
            s = func_0017A500(s);
    }
    return n;
}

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
    Event *ev = EVSEQ->ev;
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
    ev = EVSEQ->ev;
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
    EVSEQ->stop = 1;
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
#ifdef EVA2_DESKTOP
    notice_scene_begins(ev0->type);
#endif
    while ((r = func_00170288(&ev, res, &prev, flags, D_0031E710.n)) == 0) {
#ifdef EVA2_DESKTOP
        notice_scene_over(ev.type, ev.id, res->kind, res->unk10[1]);
#endif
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
#ifdef EVA2_DESKTOP
    notice_scenes_end();
#endif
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
    EVSEQ->arc = -1;
    EVSEQ->unk28 = -1;
    EVSEQ->spr = -1;
    EVSEQ->unk30 = -1;
    EVSEQ->unk34 = -1;
    EVSEQ->unk38 = -1;
    EVSEQ->flags = flags;
    EVSEQ->unk66 = x;
}

INCLUDE_RODATA("asm/nonmatchings/evseq", D_0020DDD8);

INCLUDE_RODATA("asm/nonmatchings/evseq", D_0020DE58);

static inline int evseq_load_failed(void)
{
    func_00170680();
    return 0;
}

/* Loads the event's script: event/<prefix><id>.har (not for types 2 and 9) and
 * <prefix><id>.evs, which starts with ".EVS", the step count and the steps. */
int func_00170390(Event *ev, void *a, void *b)
{
    char name[16];
    char path[48];
    int size;
    void *buf;
    int *h;
    void *steps;

    EVSEQ->unk4 = b;
    EVSEQ->ev = ev;
    func_0017A120(ev->type, ev->id);
    switch (ev->type) {
#define EVENT_NAME_CASE(type, prefix) \
    case type: \
        func_001BE248(name, "%s%3.3d", prefix, ev->id); \
        break
    EVENT_NAME_CASE(0, "f");
    EVENT_NAME_CASE(1, "bs");
    EVENT_NAME_CASE(2, "ba");
    EVENT_NAME_CASE(3, "bb");
    EVENT_NAME_CASE(4, "bk");
    EVENT_NAME_CASE(5, "n");
    EVENT_NAME_CASE(6, "a");
    EVENT_NAME_CASE(7, "s");
    EVENT_NAME_CASE(8, "e");
    EVENT_NAME_CASE(9, "d");
#undef EVENT_NAME_CASE
    default:
        return evseq_load_failed();
    }
    func_001BE248(path, "%s%s.har", D_0020DC80, name);
    if (ev->type != 2 && ev->type != 9) {
        if (!func_0017A5D0(path))
            return evseq_load_failed();
        EVSEQ->arc = hhFileArchiveLoad(path);
    }
    func_001BE248(path, "%s.evs", name);
    size = func_00114A30(path);
    EVSEQ->unk10 = size;
    if (size <= 0)
        return evseq_load_failed();
    buf = func_0014A420(size);
    EVSEQ->buf = buf;
    if (buf == NULL)
        return evseq_load_failed();
    hhFileLoadByName(path, buf);
    h = EVSEQ->buf;
    if (func_001BCF00(h, D_0020DC88, 4) != 0)
        return evseq_load_failed();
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
    steps = h + 2;
    EVSEQ->unk40 = a;
    EVSEQ->count = h[1];
    EVSEQ->unk18 = steps;
    EVSEQ->pos = 0;
    func_0016FDC8("Create");
    return 1;
}

void func_00170668(void)
{
    func_00170680();
}

/* Ends the sequence: fades out and frees what it loaded. */
void func_00170680(void)
{
    int n, i;

    func_0016FDC8("Destroy");
    if (EVSEQ->unk38 >= 0 || EVSEQ->unk28 >= 0 || EVSEQ->unk24 || EVSEQ->model) {
        func_0017A9B0(0x30);
        func_0016E7A0(0);
        func_0016E8E0();
        if (EVSEQ->model) {
            func_001172A0(EVSEQ->model);
            hhTaskSleep(2);
        }
        hhTaskTrans();
        func_00138838(0x1F);
    } else {
        func_0016E7A0(func_00163900());
        if (EVSEQ->spr >= 0) {
            n = func_0016DB68() ? 4 : 0x30;
            for (i = 1; i <= n; i++) {
                func_00138758(0x5F, (n - i) * 0xA0 / n, 0xFF000000);
                func_0014B6C8(EVSEQ->spr, func_0014FAA0(0x80, 0, i, 0x30));
                hhTaskTrans();
            }
            hhTaskTrans();
            func_0016E958();
        }
    }
    func_00170888();
    if (EVSEQ->buf) {
        func_0014A530(EVSEQ->buf);
        EVSEQ->buf = NULL;
    }
    if (EVSEQ->arc >= 0) {
        func_00114F88(EVSEQ->arc);
        EVSEQ->arc = -1;
    }
    func_0017A260();
}

void func_00170850(void)
{
    HHObject *obj = func_00152B40(4, 0x20);

    PLACE_OBJECT(obj, NARROW);      /* the pictures fill a wider one */
    EVSEQ->obj = obj;
    func_001213D8(obj, 1);
}

void func_00170888(void)
{
    if (EVSEQ->obj) {
        hhObjectDestroy(EVSEQ->obj);
        EVSEQ->obj = NULL;
    }
}

/* Runs the script's operations until it ends. */
int func_001708D0(void)
{
    func_00170958();
    while (!func_0016DAD0()) {
        if (!func_00171388(func_0016DAA8()->op)) {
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

    if (EVSEQ->flags & 1) {
        win = func_0014C5D0(0x4000, 0x50, 0x12, 1, 2);
        func_001507C8(buf, "開始場所の指定（０−%D）", EVSEQ->count - 1);
        func_0014C6B0(win, buf);
        n = func_0014F9D8(0x4000, 0x78, 0, 0, EVSEQ->count - 1, 3, 0, 0);
        if (n >= 0)
            EVSEQ->pos = n;
        func_0014C610(win);
    }
}

/* Debug: steps back, replays, steps on or ends after each operation. */
void func_00170A28(void)
{
    int win, k;

    if (EVSEQ->flags & 1) {
        EVSEQ->pos--;
        if (func_0016DBA8()) {
            win = func_0014C5D0(0x4000, 0x4000, 3, 4, 2);
            func_0014C6B0(win, "%4i前\n%3i再\n%1i次\n%2i終了\n");
            hhTaskTrans();
            while (1) {
                k = func_0012A358(0);
                if (k & 0x20) {
                    EVSEQ->pos++;
                    break;
                }
                if (k & 0x80)
                    break;
                if (k & 0x40) {
                    EVSEQ->stop = 1;
                    break;
                }
                if (k & 0x10) {
                    while (EVSEQ->pos != 0) {
                        EVSEQ->pos--;
                        if (func_0016DBA8())
                            break;
                    }
                    break;
                }
                hhTaskTrans();
            }
            func_0014C610(win);
        } else {
            EVSEQ->pos++;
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

/* Shows a face and fades it in; returns its slot. */
int func_00170F30(int chara, int expr, int x, int y, int type, int n)
{
    int slot = func_00163098(chara, expr);

    if (slot != -1) {
        func_00171278(slot, x, y, type);
        func_00163448(slot);
        switch (EVSEQ->ev->type) {
        case 1:
        case 4:
            func_00170C88(slot, n);
            break;
        default:
            if (func_0016DB08())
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

/* Fades face slot out and closes it. */
void func_00171020(int slot, int n)
{
    if (slot != -1) {
        func_00162E68(slot);
        func_00162EC8(slot);
        switch (EVSEQ->ev->type) {
        case 1:
        case 4:
            func_00170D48(slot, n);
            break;
        default:
            if (func_0016DB08())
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
    EVSEQ->pos++;
    return 1;
}
