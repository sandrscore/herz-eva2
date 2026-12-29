#include "common.h"
#include "game_assert.h"

/* Save and load: the memory card screens, the save file (icon files and the game data), and
 * the slot list. */

typedef struct WinRect {
    int x, y, w, h;
} WinRect;



/* A memory card date (sceMcStDateTime). */
typedef struct McDate {
    unsigned char resv;
    unsigned char sec;              /* +1 */
    unsigned char min;              /* +2 */
    unsigned char hour;             /* +3 */
    unsigned char day;              /* +4 */
    unsigned char month;            /* +5 */
    unsigned short year;            /* +6 */
} McDate;

/* A memory card directory entry (sceMcTblGetDir). */
typedef struct McDir {
    McDate created;                 /* +0x00 */
    McDate modified;                /* +0x08 */
    unsigned int size;              /* +0x10 bytes */
    unsigned short attr;            /* +0x14 */
    unsigned short reserve1;
    unsigned int reserve2;
    unsigned int apl;
    char name[32];                  /* +0x20 */
} McDir;

#include "game/save_info.h"
#include "desktop_pointer.h"
#include "desktop_place.h"
#include "desktop_saves.h"
#include "desktop_start.h"

#ifdef EVA2_DESKTOP
static int menu_lit;                /* what is chosen is highlighted */
#else
#define menu_lit 1
#endif

/* The card icon description (icon.sys). */
typedef struct IconSys {
    char head[4];
    unsigned short reserve;
    unsigned short offs;            /* +0x06 start of the title's second line */
    char unk8[0xB8];
    char title[68];                 /* +0xC0 */
    char unk104[0x2C0];
} IconSys;

/* A slot's three sprites are an array in the original: an array starting 4 bytes into a
 * 16-byte unit gets its own base address (&D_0031E7C0 + 4), which the slot code keeps. */
enum { SL_SPR_FRAME, SL_SPR_CHARA, SL_SPR_FACE };

/* One of the 11 save slots shown in the list. */
typedef struct SaveSlot {
    SaveInfo info;                  /* +0x00 */
    int file;                       /* +0x44 index into list[], -1 when empty */
    int press;                      /* +0x48 1 saved, 2 no room, 3 room, 4 room to replace */
    int exist;                      /* +0x4C 1 good save, 2 broken */
    int mode;                       /* +0x50 0 good, 1 load list, 2 or 3 save list, 4 broken */
    int spr[3];                     /* +0x54 sprites, by SL_SPR_*: frame, picture, face */
    int text;                       /* +0x60 caption window */
} SaveSlot;

/* A list cursor. */
typedef struct SaveCursor {
    int port;                       /* +0x0 */
    int pos;                        /* +0x4 */
    int top;                        /* +0x8 first slot shown */
    int row;                        /* +0xC row of the cursor on screen */
} SaveCursor;

typedef struct SaveWork {
    McDir list[11];                 /* +0x000 the card's save directories */
    McDir dir[7];                   /* +0x2C0 the save's files */
    SaveSlot slot[11];              /* +0x480 */
    int sheet01;                    /* +0x8CC "window01" */
    int up;                         /* +0x8D0 scroll arrows */
    int down;                       /* +0x8D4 */
    int anim;                       /* +0x8D8 */
    int task;                       /* +0x8DC arrow animation */
    int mcres;                      /* +0x8E0 result of the last card call */
    int saving;                     /* +0x8E4 1 saving, 0 loading */
    char unk8E8[4];
    int free;                       /* +0x8EC free space, KB */
    char unk8F0[8];
    int scenario;                   /* +0x8F8 saving adds a scenario to the title screen */
    int back;                       /* +0x8FC background sheet */
    int sheet;                      /* +0x900 slot frames */
    int charas;                     /* +0x904 slot pictures */
    int tile;                       /* +0x908 background tile sprite */
    char *buf;                      /* +0x90C message and path buffer */
    char unk910[0x14];
    int flags;                      /* +0x924 game flags to save */
    char unk928[0x34];
    int win;                        /* +0x95C banner window */
    int spr;                        /* +0x960 banner sprite */
    char unk964[0x1C];
} SaveWork;

#ifdef EVA2_DESKTOP
/* Each scenario has 99 files instead of a card's 11, and its list goes round. Only the files in
 * sight have sprites. The two cursors of the PS2 are not used. */
enum { SLOTS = SAVE_FILES };
static SaveSlot slots[SLOTS];
static SaveFile files[SLOTS];
static char made[SLOTS];            /* it has sprites */
static int digits[SLOTS][4];        /* of its number, -1 where the painted one is used */
static int scenario;                /* whose list it is */
static int list_top, list_row;      /* the cursor in it */
static int last_file[SAVE_SCENARIOS + 1]; /* loaded or saved last in each, from 1 */
static int bar_name = -1;           /* the scenario's name on the bar at the bottom */
#define SLOT(i) slots[i]
#define WRAP(i) (((i) + SLOTS) % SLOTS)
static int is_next(int from, int to)
{
    return to == WRAP(from + 1);
}
#define IS_NEXT(from, to) is_next(from, to)
#define HAS_ABOVE(top) 1
#define HAS_BELOW(top) 1
extern int func_0014BA18(int spr);                              /* height */
extern void func_0014BA90(int spr, float scale);
extern void func_0014BD80(int spr, int *rect);                  /* the part of its sheet */
extern void func_0014BE90(int sheet, int part, int *rect);
extern void func_0014BDF0(int spr, unsigned char *color);
extern void func_0014DCE0(int menu, int value, const char *item);
extern const char *func_001695D8(int who, int whom);            /* character name */
extern const char *func_title_01F03638(int scenario);           /* scenario name */
extern void desktop_bar_blank(int part);                        /* unk_20d4a0.c */
#else
#define SLOTS 11
#define SLOT(i) D_0031E7C0.slot[i]
#define WRAP(i) (i)
#define IS_NEXT(from, to) ((from) < (to))
#define HAS_ABOVE(top) ((top) > 0)
#define HAS_BELOW(top) ((top) < 8)
#endif

extern SaveWork D_0031E7C0;
extern SaveCursor D_0031F140;                                   /* list cursors */
extern SaveCursor D_0031F150;

extern char D_002101A0[];
extern char D_00210888[];                                       /* "/%s-%02d/%s-%02d" */
extern char D_002108A0[];                                       /* "BISLPS-25299" */
extern char D_00210900[];                                       /* "/%s-%02d/icon.sys" */
extern char D_00210960[];                                       /* "/%s-%02d" */
extern IconSys D_001DE738;
extern struct PadWork D_00215800;
#define PAD_TRG (((unsigned short *)&D_00215800)[2])
extern unsigned short D_00215814;                               /* pad: repeat */
extern const char *D_001DE720[];
extern const char *D_001DE6E8[2];                               /* background sheet: load, save */

/* A card error message window. */
typedef struct SaveMsg {
    int cols, rows;
    const char *msg;
} SaveMsg;
extern SaveMsg D_001DE6F0[4];                                   /* by ports with an unusable card */
extern int D_0031F0A8;                                          /* a save was loaded */
extern int D_0031F160;                                          /* a card holds a save */
extern unsigned short D_0031F0D6;

/* A battle map: size and one byte per cell (see gmbtlmap.c). */
typedef struct BtlMap {
    short w, h;
    void *cell;
} BtlMap;
extern BtlMap D_001E6000[2];                                    /* the maps as built */
extern BtlMap D_001E6010[2];                                    /* the maps in play */

typedef struct GmWorld {
    char unk0[0x7944];
    int broken;                     /* +0x7944 buildings destroyed */
    int repair;                     /* +0x7948 buildings repaired */
} GmWorld;
extern GmWorld D_00384738;
extern signed char D_001DEB00[40];                              /* arrow bob */                                /* captions of empty slots by mode */                                       /* "save01" */


/* The game state (gmmain.c). */
#ifdef EVA2_BROWSER
#include "state.h"
#include "loop.h"
#else
typedef struct GmGame {
    SaveInfo head;                  /* +0x00 */
    int unk44;
    long unk48;
} GmGame;
#endif
extern GmGame D_00333A30;

extern char *func_001507C8(char *d, const char *fmt, ...);      /* sprintf, returns the end */
extern int func_0014FBD0(int v, int lo, int hi);                /* clamp */
extern void func_0014FC38(const char *msg);                     /* message box */
extern void func_0014FCB8(const char *s, int se, int mask);
extern void func_00147E38(WinRect *r, const char *s);           /* text extent */
extern int func_0014BF30(const char *name);
extern int func_0014BB88(int sheet, int part, int x, int y, int prio);
extern void func_0014B410(int spr);
extern void func_0014B988(int sheet);
extern void func_0014BCF8(int no);
extern int func_0014C5D0(int x, int y, int cols, int rows, int color);  /* window create */
extern void func_0014C6B0(int win, const char *fmt, ...);       /* window printf */
extern void func_0014C670(int win, const char *s);
extern int func_0014C9F8(int win, int a, int b);                /* yes/no: 0 is yes */
extern void func_0014C610(int win);                             /* window delete */
extern void func_0014C7A0(int win);                             /* wait for a key */
extern int func_0014FDB0(int x, int y, int w, int h, int prio);
extern void func_0014FE78(int i, const char *s);
extern void func_0014FEE8(int i, void (*func)(int i));
extern int func_0014FF10(int i, int sel, int value);
extern void func_00150168(int i);
extern int func_0010FBB0(int se);                               /* play a sound effect */
extern int func_00145498(void (*func)(void), void *arg);        /* per-frame callback */
extern void func_00145530(int i);
extern void func_0014BF50(int sheet);
extern void func_00147CC8(int i);
extern void func_00147D70(int i);
extern void func_0016AAC0(int sheet, int prio);
extern void func_0016AAF0(void);
extern void func_0016AB18(int part);
extern void *func_001509E0(const char *name);                   /* archive load */
extern void func_00150A50(void *har);                           /* archive free */
extern void func_001063F8(int mode);
extern int func_0015C928(void);
extern int func_00159D20(void);
extern int func_0015C948(void);
extern void func_0010CF78(void *dst, const void *src, int n);   /* copy */
extern void func_0014CD10(int win);                             /* fade in */
extern void func_0014CD38(int win);                             /* wait for the fade */
extern int func_0014B898(const char *name, int x, int y, int prio);  /* sprite create */
extern void func_0014B458(int spr);                             /* hide */
extern void func_0014B5A0(int spr, int x, int y);               /* move */
extern void func_0014B838(int spr, int z);
extern int func_0016B728(int x, int y, int w, int h, int title, int prio);  /* text box */
extern void func_0016B740(int box);
extern void func_0016B7F0(int box, const char *s);
extern void func_0016B8A0(int box);
extern void func_0016B930(int box);
extern void func_0016B9C0(int box, int z);
extern void func_0016BA68(int box, int x, int y);
extern void func_0016BEC0(int box, int prio);
extern int func_0014DAB0(int x, int y, int cols, int rows, int color);  /* menu create */
extern void func_0014DCB0(int menu, const char *item);          /* menu item add */
extern int func_0014DDF8(int menu, int start);                  /* menu run: item or < 0 */
extern void func_0014DC50(int menu);                            /* menu delete */
extern int func_001433A8(const char *fmt, ...);                 /* debug print */
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern int func_00140FD0(const char *name, unsigned mode, int maxent, void *table);  /* getdir */
extern void hhTaskTrans(void);
extern int func_00140F48(void);                                 /* format */
extern int func_00140E20(const char *path);                     /* delete */
extern int func_00141478(int offset, int origin);               /* seek */
extern int func_00141218(const char *path);                     /* mkdir */
extern int func_00150AE0(int i, const char *name);              /* file size */
extern void func_00150B10(int i, const char *name, void *dst, int size); /* file read */
extern void *func_0014A420(int size);                           /* malloc */
extern void func_0014A530(void *p);                             /* free */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern char *func_0016DA78(void);                               /* message buffer */
extern void func_0016DA90(char *buf);                           /* release it */
extern void func_00140B20(int port);                            /* memory card port */
extern unsigned char func_0017B428(void);
int func_0017F700(void);
void func_0017F710(int n);
extern int func_00140B10(void);                                 /* card port */
extern void func_00140B60(int mode);
extern int func_00140BE0(int *result);                          /* card sync */
extern int func_00140D80(void);                                 /* close */
extern int func_001410F0(int *type, int *free, int *format);    /* card info */
extern int func_001412A0(const char *path, int mode);           /* open */
extern int func_00141330(void *buf, int size);                  /* read */
extern int func_00141648(const void *buf, int size);            /* write */
extern void func_0014FEB8(int i, int value);
extern int func_0015CAF8(void);
extern unsigned int func_0015CAD8(void);
extern void func_0015AC18(int *hm, unsigned int t);
extern void func_0015ABE8(int *hm);
int func_0017F688(void);
int func_0017D388(void);
int func_0017D9C0(int port);
void func_0017DEC8(int i);
void func_0017DF38(int i);
void func_0017DFB0(int i);
void func_0017E028(int i, int x, int y);
void func_0017E0D0(int i, int z);
void func_0017E160(int top, int row);
void func_0017E210(int from, int to);
int func_0017E680(void);
int func_0017EA40(int no);
int func_0017EF98(int k);
void func_0017F410(int loaded);
void func_0017F698(int kind);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_0020FDB8);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_0020FDC0);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_0020FDC8);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_0020FEA0);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_0020FF60);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_00210000);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_00210020);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_00210028);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_002100D8);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_002100F8);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_00210110);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_00210128);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_00210148);

void func_0017C610(char *s, SaveInfo *info)
{
    char ep[16];

    switch (info->kind) {
    case 1:
        {
            int day = func_0014FBD0(info->day, 1, 99);
            int hour = func_0014FBD0(info->time / 60, 0, 23);
            int min = func_0014FBD0(info->time % 60, 0, 59);

            func_001507C8(ep, "第%D話", info->episode);
            func_001507C8(s, "\n\n\n%8s %-2D日目 %2D：%02D", ep, day, hour, min);
        }
        break;
    case 2:
        func_001507C8(ep, "第%D話", info->episode - 1);
        func_001507C8(s, "\n\n\n%8s　終了", ep);
        break;
    case 3:
        func_001507C8(s, "\n\n\nシナリオ　終了");
        break;
    default:
        *s = 0;
        break;
    }
}

/* Days since the game started, counting from 1. */
int func_0017C780(void)
{
    int hm[2];
    int start = func_0015CAF8();
    int now = func_0015CAD8();

    func_0015AC18(hm, start);
    return (now - start + hm[0] * 60 + hm[1]) / 1440 + 1;
}

int func_0017C800(void)
{
    int hm[2];

    func_0015ABE8(hm);
    return hm[0] * 60 + hm[1];
}

INCLUDE_RODATA("asm/nonmatchings/saveload", D_002101A0);

void func_0017C838(const char *msg)
{
    WinRect r;
    int sheet;
#ifdef EVA2_DESKTOP
    char line[80];
    int i;

    /* the second line is about the memory card */
    for (i = 0; msg[i] && msg[i] != '\n' && i < (int)sizeof(line) - 1; i++)
        line[i] = msg[i];
    line[i] = 0;
    msg = line;
#endif

    func_00147E38(&r, msg);
    sheet = func_0014BF30(D_002101A0);
    D_0031E7C0.spr = func_0014BB88(sheet, 0xD, 0x4000, r.y, 0x30);
    func_0014B410(D_0031E7C0.spr);
    func_0014B988(sheet);
    D_0031E7C0.win = func_0014C5D0(r.x, r.y, r.w, r.h + 3, 0x31);
    func_0014C6B0(D_0031E7C0.win, "\n\n\n%s", msg);
    hhTaskTrans();
}

void func_0017C8F8(void)
{
    func_0014C610(D_0031E7C0.win);
    func_0014BCF8(D_0031E7C0.spr);
}

/* Asks whether to go on without saving; 1 when the answer is no. */
int func_0017C928(void)
{
    int win, r;

    if (func_0017F688() != 1) {
        win = func_0014C5D0(0x4000, 0x4000, 0x14, 4, 0x30);
        func_0014C670(win, "データをセーブせずにゲームを進めます。\nよろしいですか？");
        r = func_0014C9F8(win, 0, 1);
        func_0014C610(win);
        if (r)
            return 1;
    }
    return 0;
}

void func_0017C9B8(void)
{
    if (D_0031E7C0.scenario)
        func_0014FC38("ここでデータをセーブすることによって、\nタイトル画面に新たなシナリオが追加されます。");
}

void func_0017C9F0(void)
{
    D_0031E7C0.flags = D_00333A30.head.flags;
}

void func_0017CA08(void)
{
    D_00333A30.head.flags |= D_0031E7C0.flags;
}

int func_0017CA28(void)
{
    return 0x2BB;
}

/* Nonzero when the n files of the save do not add up to the save's size. */
int func_0017CA30(int n)
{
    int i, sum = 0;

    for (i = 0; i < n; i++)
        sum += D_0031E7C0.dir[i].size;
    return sum != 0xACED8;
}

/* Whether the card has room for the save's n files. */
int func_0017CA78(int n)
{
    int i;
    int need = func_0017CA28();
    int kb = D_0031E7C0.free + (n + 1) / 2 + 2;

    for (i = 0; i < n; i++)
        kb += (D_0031E7C0.dir[i].size + 1023) >> 10;
    return kb >= need;
}

/* Shows the message for a memory card result. */
void func_0017CAF8(int code)
{
    const char *msg = 0;
    int se = 0x4D;

    switch (code) {
    case 1:
        msg = "メモリーカード（ＰＳ２）が差されていません。";
        se = 0x4D;
        break;
    case 2:
        msg = "メモリーカード（ＰＳ２）がフォーマットされていません。";
        se = 0x4D;
        break;
    case 3:
        func_001507C8(D_0031E7C0.buf, "メモリーカード（ＰＳ２）の空き容量が不足しています。\n新世紀エヴァンゲリオン２のデータをセーブするには\n%DＫＢ以上の空き容量が必要です。", func_0017CA28());
        msg = D_0031E7C0.buf;
        se = 0x4D;
        break;
    case 4:
        msg = "新世紀エヴァンゲリオン２のデータがありません。";
        se = 0x4D;
        break;
    case 5:
        msg = "メモリーカード（ＰＳ２）が抜かれました。";
        se = 0x4D;
        break;
    case 6:
        msg = "メモリーカード（ＰＳ２）の読み込みに失敗しました。";
        se = 0x4D;
        break;
    case 7:
        msg = "ロードに失敗しました。";
        se = 0x4D;
        break;
    case 8:
        msg = "セーブに失敗しました。";
        se = 0x4D;
        break;
    case 9:
        msg = "メモリーカード（ＰＳ２）が抜かれました。\nデータが壊れている可能性があります。";
        se = 0x4D;
        break;
    case 10:
        func_001507C8(D_0031E7C0.buf, "セーブに失敗しました。\nメモリーカード（ＰＳ２）の空き容量が不足しています。\n新世紀エヴァンゲリオン２のデータをセーブするには\n%DＫＢ以上の空き容量が必要です。", func_0017CA28());
        msg = D_0031E7C0.buf;
        se = 0x4D;
        break;
    case 11:
    case 12:
        msg = "データが壊れています。";
        se = 0x4D;
        break;
    case 13:
        msg = "フォーマットしました。";
        se = 0x4C;
        break;
    case 0:
        if (!D_0031E7C0.saving)
            msg = "ロードが完了しました。";
        else
            msg = "セーブが完了しました。";
        se = 0x4C;
        break;
    }
    if (msg)
        func_0014FCB8(msg, se, 0xFF);
}

/* Compares two card dates: -1 when a is later, 1 when b is later. */
int func_0017CC70(McDate *a, McDate *b)
{
    if (a->year > b->year)
        return -1;
    if (a->year < b->year)
        return 1;
    if (a->month > b->month)
        return -1;
    if (a->month < b->month)
        return 1;
    if (a->day > b->day)
        return -1;
    if (a->day < b->day)
        return 1;
    if (a->hour > b->hour)
        return -1;
    if (a->hour < b->hour)
        return 1;
    if (a->min > b->min)
        return -1;
    if (a->min < b->min)
        return 1;
    if (a->sec > b->sec)
        return -1;
    if (a->sec < b->sec)
        return 1;
    return 0;
}

#ifndef EVA2_DESKTOP
int func_0017CD38(int a, int b)
{
    return func_0017CC70(&D_0031E7C0.list[a].modified, &D_0031E7C0.list[b].modified);
}

void func_0017CD68(int pos)
{
    D_0031F140.port = func_00140B10();
    D_0031F140.pos = pos;
    if (pos >= 0) {
        if (pos < 9) {
            D_0031F140.top = pos;
            D_0031F140.row = 0;
        } else {
            D_0031F140.top = 8;
            D_0031F140.row = pos - 8;
        }
    } else {
        D_0031F140.top = 0;
        D_0031F140.row = 0;
    }
}

/* Forgets the cursors of the current port. */
void func_0017CDD0(void)
{
    int port = func_00140B10();

    if (port == D_0031F140.port) {
        D_0031F140.pos = 0;
        D_0031F140.top = 0;
        D_0031F140.row = 0;
    }
    if (port == D_0031F150.port) {
        D_0031F150.pos = 0;
        D_0031F150.top = 0;
        D_0031F150.row = 0;
    }
}

#else
void func_0017CD68(int pos)
{
    last_file[scenario] = pos + 1;
}
#endif

/* Puts the cursor on the newest save. */
void func_0017CE30(void)
{
#ifdef EVA2_DESKTOP
    int i, best = -1;

    for (i = 0; i < SLOTS; i++)
        if (files[i].state == SAVE_GOOD && (best == -1 || files[i].time > files[best].time))
            best = i;
    list_top = best == -1 ? 0 : best;
    list_row = 0;
#else
    int i, best = -1;

    for (i = 0; i < 11; i++) {
        if (D_0031E7C0.slot[i].file >= 0) {
            if (best == -1)
                best = i;
            else if (func_0017CD38(D_0031E7C0.slot[best].file, D_0031E7C0.slot[i].file) > 0)
                best = i;
        }
    }
    func_0017CD68(best);
#endif
}

int func_0017CEE0(const char *path, void *buf, int size)
{
    int r;

    if ((r = func_001412A0(path, 1)) < 0)
        return r;
    r = func_00141330(buf, size);
    if (r < 0)
        return r;
    func_00140D80();
    return r;
}

int func_0017CF40(const char *path, const void *buf, int size)
{
    int r = func_001412A0(path, 2);

    if (r == -4)
        r = func_001412A0(D_0031E7C0.buf, 0x202);
    if (r < 0)
        return r;
    if ((r = func_00141648(buf, size)) != size)
        return r;
    func_00140D80();
    return 0;
}

void func_0017CFC0(void)
{
    func_00140B60(1);
    func_001410F0(0, 0, 0);
}

void func_0017CFE8(void)
{
    func_00140B60(2);
    func_00140BE0(&D_0031E7C0.mcres);
}

int func_0017D010(void)
{
    int r = func_00140BE0(&D_0031E7C0.mcres);

    if (r != 1)
        return 0;
    if (D_0031E7C0.mcres == 0) {
        func_001410F0(0, 0, 0);
        return 0;
    }
    return r;
}

void func_0017D068(int i)
{
    if (func_0017D010())
        func_0014FEB8(i, -2);
}














/* The original starts this function's jump table on a 16-byte boundary. */
__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.balign 16\n# EVA2-ASM-END\n");
/* Unlocks the scenarios the cleared episode opens; notes whether any was new. */
void func_0017D0A8(void)
{
    int n[2];

    n[0] = func_0017F700();
    func_0017F710(1);
    switch (func_0017B428()) {
    case 1:
        func_0017F710(2);
        func_0017F710(3);
        func_0017F710(4);
        break;
    case 2:
    case 3:
    case 4:
        func_0017F710(5);
        func_0017F710(6);
        func_0017F710(7);
        func_0017F710(8);
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        func_0017F710(9);
        func_0017F710(10);
        func_0017F710(11);
        break;
    }
    n[1] = func_0017F700();
    if (n[0] != n[1])
        D_0031E7C0.scenario = 1;
}

/* Clears the game state but keeps its flags. */
void func_0017D180(void)
{
    GmGame save;

    __builtin_memcpy(&save, &D_00333A30, sizeof(SaveInfo));
    func_001BD148(&D_00333A30, 0, sizeof(SaveInfo));
    D_00333A30.head.flags = save.head.flags;
}

void func_0017D208(void)
{
    func_001BD148(&D_0031E7C0, 0, sizeof(D_0031E7C0));
    func_001BD148(&D_0031F140, 0, sizeof(D_0031F140));
    func_001BD148(&D_0031F150, 0, sizeof(D_0031F150));
}

void func_0017D258(void) {
}

void func_0017D260(void)
{
    func_001BD148(&D_0031E7C0, 0, sizeof(D_0031E7C0));
    D_0031E7C0.saving = 1;
    D_0031E7C0.buf = func_0016DA78();
}

void func_0017D2A8(void)
{
    func_001BD148(&D_0031E7C0, 0, sizeof(D_0031E7C0));
    D_0031E7C0.saving = 0;
    D_0031E7C0.buf = func_0016DA78();
}

void func_0017D2E8(void)
{
    func_0016DA90(D_0031E7C0.buf);
    func_00140B20(0);
    func_001BD148(&D_0031E7C0, 0, sizeof(D_0031E7C0));
}

void func_0017D328(void)
{
    func_0016DA90(D_0031E7C0.buf);
    func_00140B20(0);
    func_001BD148(&D_0031E7C0, 0, sizeof(D_0031E7C0));
}

/* The file number in a save directory name ("BISLPS-25299-01"), from 0. */
int func_0017D368(const char *name)
{
    return (name[13] - '0') * 10 + (name[14] - '0') - 1;
}

/* Read the card's save directories and count the valid slots. */
#ifdef EVA2_DESKTOP
int func_0017D388(void)
{
    int i, count;

    desktop_save_folder(scenario);
    count = desktop_saves(scenario, files);
    for (i = 0; i < SLOTS; i++) {
        SaveSlot *s = &slots[i];

        s->info = files[i].info;
        s->exist = files[i].state;
        s->file = s->exist == SAVE_GOOD ? i : -1;
        s->press = s->exist == SAVE_GOOD ? 1 : !D_0031E7C0.saving ? 0 : s->exist == SAVE_BROKEN ? 4 : 3;
        s->mode = s->exist == SAVE_GOOD ? 0 : s->exist == SAVE_BROKEN ? 4 : !D_0031E7C0.saving ? 1 : 3;
    }
    return count;
}
#else
int func_0017D388(void)
{
    int i, r;
    int total, count;
    int press, mode;

    if (!D_0031E7C0.saving) {
        press = 0;
        mode = 1;
    } else if (D_0031E7C0.free < func_0017CA28()) {
        press = 2;
        mode = 2;
    } else {
        press = 3;
        mode = 3;
    }
    for (i = 0; i < 11; i++) {
        D_0031E7C0.slot[i].file = -1;
        D_0031E7C0.slot[i].press = press;
        D_0031E7C0.slot[i].mode = mode;
        D_0031E7C0.slot[i].exist = 0;
    }
    r = func_00140FD0("/BISLPS-25299*", 0, 11, D_0031E7C0.list);
    if (r < 0)
        return r;
    total = r;
    count = 0;
    for (i = 0; i < total; i++) {
        int size = sizeof(SaveInfo);
        int k = func_0017D368(D_0031E7C0.list[i].name);
        SaveInfo *info;
        const char *name = D_0031E7C0.list[i].name;

        info = &D_0031E7C0.slot[k].info;
        func_001BE248(D_0031E7C0.buf, "/%s/*", name);
        r = func_00140FD0(D_0031E7C0.buf, 0, 7, D_0031E7C0.dir);
        if (r == -6) {
            D_0031E7C0.slot[k].mode = 4;
            D_0031E7C0.slot[k].exist = 2;
            continue;
        }
        if (r < 0)
            return r;
        if (func_0017CA30(r)) {
            D_0031E7C0.slot[k].mode = 4;
            D_0031E7C0.slot[k].exist = 2;
            if (D_0031E7C0.saving == 1) {
                if (func_0017CA78(r))
                    D_0031E7C0.slot[k].press = 4;
                else
                    D_0031E7C0.slot[k].press = 2;
            }
            continue;
        }
        func_001BE248(D_0031E7C0.buf, "/%s/%s", name, name);
        r = func_0017CEE0(D_0031E7C0.buf, info, size);
        if (r < 0)
            return r;
        if (r != size) {
            D_0031E7C0.slot[k].mode = 4;
            D_0031E7C0.slot[k].exist = 2;
            continue;
        }
        if (info->magic != 0x20030729) {
            D_0031E7C0.slot[k].mode = 4;
            D_0031E7C0.slot[k].exist = 2;
            continue;
        }
        D_0031E7C0.slot[k].file = i;
        D_0031E7C0.slot[k].press = 1;
        count++;
        D_0031E7C0.slot[k].mode = 0;
        D_0031E7C0.slot[k].exist = 1;
    }
    func_001433A8("port:(%d) files:(%d) count:(%d) free:(%d)\n", func_00140B10(), total, count, D_0031E7C0.free);
    for (i = 0; i < 11; i++)
        func_001433A8("[%2d] index:(%2d) press:(%d) exist:(%d)\n", i, D_0031E7C0.slot[i].file,
                      D_0031E7C0.slot[i].press, D_0031E7C0.slot[i].exist);
    return count;
}
#endif

int func_0017D6A0(void)
{
    int i = func_0014FDB0(0x4000, 0x4000, 0xF, 3, 0xA);
    int r;

    func_0014FEE8(i, func_0017D068);
    func_0014FE78(i, "このファイルでよろしいですか？");
    r = func_0014FF10(i, 0, 1);
    func_00150168(i);
    return r;
}

int func_0017D720(void)
{
    int win;

    func_001507C8(D_0031E7C0.buf, "メモリーカード（ＰＳ２）の空き容量が不足しています。\n新世紀エヴァンゲリオン２のデータをセーブするには\n%DＫＢ以上の空き容量が必要です。", func_0017CA28());
    win = func_0014C5D0(0x4000, 0x4000, 0x1A, 3, 0xA);
    func_0014C670(win, D_0031E7C0.buf);
    func_0014C7A0(win);
    func_0014C610(win);
    hhTaskTrans();
    return 1;
}

int func_0017D7A8(void)
{
    int i = func_0014FDB0(0x4000, 0x4000, 0xF, 3, 0xA);
    int r;

    func_0014FEE8(i, func_0017D068);
    func_0014FE78(i, "このファイルでよろしいですか？");
    r = func_0014FF10(i, 0, 1);
    func_00150168(i);
    return r;
}

int func_0017D828(void)
{
    int i = func_0014FDB0(0x4000, 0x4000, 0x15, 3, 0xA);
    int r;

    func_0014FEE8(i, func_0017D068);
    func_0014FE78(i, "このファイルに上書きしてもよろしいですか？");
    r = func_0014FF10(i, 1, 1);
    func_00150168(i);
    return r;
}

int func_0017D8A8(void)
{
    int i, r;

    func_0017CFC0();
    i = func_0014FDB0(0x4000, 0x4000, 0x1B, 3, 0xA);
    func_0014FEE8(i, func_0017D068);
    func_0014FE78(i, "メモリーカード（ＰＳ２）がフォーマットされていません。\nフォーマットしてよろしいですか？");
    r = func_0014FF10(i, 1, 1);
    func_00150168(i);
    func_0017CFE8();
    return r;
}

int func_0017D938(void)
{
    int r;

    func_0017C838("メモリーカード（ＰＳ２）をフォーマットしています。\nメモリーカード（ＰＳ２）を抜かないでください。");
    r = func_00140F48();
    func_0017C8F8();
    return r;
}

/* Adds the flags of every save on the card to the game's. */
void func_0017D978(void)
{
    int i;

    for (i = 0; i < SLOTS; i++) {
        if (SLOT(i).file >= 0)
            D_00333A30.head.flags |= SLOT(i).info.flags;
    }
}

#ifndef EVA2_DESKTOP
/* Checks the card in a port and lists it (debug); returns a func_0017CAF8 code, 0 when
 * the slots are read. */
int func_0017D9C0(int port)
{
    McDir root[18];
    McDir sub[18];
    char path[32];
    int type, format;
    int i, j, n, m, r;

    func_00140B20(port);
    r = func_001410F0(&type, &D_0031E7C0.free, &format);
    func_001433A8("free:(%d)\n", D_0031E7C0.free);
    n = func_00140FD0("/*", 0, 18, root);
    for (i = 0; i < n; i++) {
        func_001433A8("|\n+---[%6d] (%16s)\n", root[i].size, root[i].name);
        func_001BE248(path, "/%s/*", root[i].name);
        m = func_00140FD0(path, 0, 18, sub);
        for (j = 0; j < m; j++)
            func_001433A8("| +-[%6d] (%16s)\n", sub[j].size, sub[j].name);
    }
    if (r)
        func_0017CDD0();
    if (type == 2) {
        if (format == 0)
            return 2;
        if (format == 1) {
            r = func_0017D388();
            if (r < -10)
                return 5;
            if (r < 0)
                return 6;
            if (r > 0) {
                func_0017D978();
                return 0;
            }
            if (!D_0031E7C0.saving)
                return 4;
            if (D_0031E7C0.free < func_0017CA28())
                return 3;
            return 0;
        }
    }
    return 1;
}

/* Lets the player pick a card port until its card can be used; returns the port or < 0. */
int func_0017DBB0(int port)
{
    int menu = func_0014DAB0(0x28, 0x40, 0xB, 2, -1);
    int r, f;

    func_0014DCB0(menu, "メモリーカード差込口１");
    func_0014DCB0(menu, "メモリーカード差込口２");
    while ((port = func_0014DDF8(menu, port)) >= 0) {
    retry:
        func_0017C838("メモリーカード（ＰＳ２）をチェックしています。\nメモリーカード（ＰＳ２）を抜かないでください。");
        r = func_0017D9C0(port);
        func_0017C8F8();
        if (r == 0)
            break;
        if (r == 1)
            func_0017CAF8(1);
        if (r == 2) {
            if (!D_0031E7C0.saving) {
                func_0017CAF8(4);
            } else {
                f = func_0017D8A8();
                if (f == -2)
                    func_0017CAF8(5);
                if (f == 0) {
                    if (func_0017D938() == 0) {
                        func_0017CAF8(13);
                        goto retry;
                    }
                    func_0017CAF8(5);
                }
            }
        }
        if (r == 3)
            func_0017CAF8(3);
        if (r == 4)
            func_0017CAF8(4);
        if (r == 5)
            func_0017CAF8(5);
        if (r == 6)
            func_0017CAF8(6);
    }
    func_0014DC50(menu);
    return port;
}

#else
/* The pictures of the names and the title screen have different orders. */
static int name_picture(int n)
{
    static const signed char picture[12] = {0, 1, 2, 3, 5, 4, 6, 8, 9, 7, 10, 11};

    return n < 12 ? picture[n] : 12;
}

/* Puts the scenario's name on the bar, where the PS2 has the number of the card. */
static void name_bar(void)
{
    static unsigned char color[4] = {0x80, 0x78, 0x50, 0x80};

    desktop_bar_blank(3);
    bar_name = func_0014BB88(D_0031E7C0.charas, name_picture(scenario), 7, 0x19B, 0x2F);
    func_0014BDF0(bar_name, color);
    func_0014BA90(bar_name, 0.42f);
    func_0014B410(bar_name);
}

/* The bar without a name. */
static void plain_bar(void)
{
    func_0014BCF8(bar_name);
    bar_name = -1;
    func_0016AB18(2);
}

/* Reads the list to load from, and first asks which scenario's if there can be several. `start` is
 * the one the menu starts at, or 0 for the one with the newest save. Returns 0 to leave. */
static int choose_scenario(int several, int start)
{
    int with[SAVE_SCENARIOS];       /* those with a save */
    long long newest = 0;
    int menu, i, n, at = 0, count = 0;

    if (!several) {
        scenario = 1;
        if (func_0017D388() > 0)
            return 1;
        func_0017CAF8(4);
        return 0;
    }
    for (scenario = 1; scenario <= SAVE_SCENARIOS; scenario++) {
        if (func_0017D388() == 0)
            continue;
        for (i = 0; i < SLOTS; i++) {
            if (!start && files[i].state == SAVE_GOOD && files[i].time > newest) {
                newest = files[i].time;
                at = count;
            }
        }
        if (scenario == start)
            at = count;
        with[count++] = scenario;
    }
    if (!count) {
        func_0017CAF8(4);
        return 0;
    }
    menu = func_0014DAB0(0x28, 0x40, 13, count < 12 ? count : 12, -1);
    for (i = 0; i < count; i++) {
        const char *name = func_title_01F03638(with[i]);

        if (with[i] >= 12) {        /* one for each character */
            func_001BE248(D_0031E7C0.buf, "%s: %s", name, func_001695D8(0, with[i] - 11));
            name = D_0031E7C0.buf;
        }
        func_0014DCE0(menu, with[i], name);
    }
    n = func_0014DDF8(menu, at);
    func_0014DC50(menu);
    if (n < 0)
        return 0;
    scenario = n;
    return func_0017D388() > 0;
}

/* FILE 10 and later are put together from the digits of the others. The leaning digits reach over
 * each other there, so the second one is cut out in two halves with different left ends. */
enum { DIGIT_TENS = 41, DIGIT_END = 57, DIGIT_WIDTH = 8, DIGIT_UPPER = 11 };

/* Where half h of digit d begins in the picture it is taken from. */
static int digit_from(int d, int h)
{
    if (d == 0)
        return DIGIT_TENS;          /* the first one of FILE 01 */
    return 50 - h - (d % 3 == 0 || (d == 4 && h == 0));
}

static void make_number(int i)
{
    int r[4], k;

    for (k = 0; k < 4; k++)
        digits[i][k] = -1;
    if (i < 9)
        return;
    for (k = 0; k < 4; k++) {       /* the halves of the first, then of the second */
        int d = k < 2 ? (i + 1) / 10 : (i + 1) % 10, h = k & 1, from = digit_from(d, h);

        digits[i][k] = func_0014BB88(D_0031E7C0.sheet, d ? d : 1, 0, 0, 0x32);
        func_0014BE90(D_0031E7C0.sheet, d ? d : 1, r);
        r[0] += from;
        r[2] = d ? DIGIT_END - from : DIGIT_WIDTH;
        r[1] += h ? DIGIT_UPPER : 0;
        r[3] = h ? r[3] - DIGIT_UPPER : DIGIT_UPPER;
        func_0014BD80(digits[i][k], r);
        desktop_piece_sprite(digits[i][k]);
    }
    func_0014BE90(D_0031E7C0.sheet, 1, r);
    r[2] = DIGIT_TENS;
    func_0014BD80(SLOT(i).spr[SL_SPR_FRAME], r);
}

static void move_number(int i, int x, int y)
{
    int k;

    for (k = 0; k < 4; k++) {
        int d = k < 2 ? (i + 1) / 10 : (i + 1) % 10, h = k & 1;
        int by = k < 2 ? (d ? -DIGIT_WIDTH : 0) : d ? 0 : DIGIT_WIDTH;

        func_0014B5A0(digits[i][k], x + digit_from(d, h) + by, y + (h ? DIGIT_UPPER : 0));
    }
}
#endif

/* Creates the sprites and caption of slot i. */
void func_0017DD70(int i)
{
    SaveSlot *s = &SLOT(i);

#ifdef EVA2_DESKTOP
    made[i] = 1;
    s->spr[SL_SPR_FRAME] = func_0014BB88(D_0031E7C0.sheet, i < 9 ? i + 1 : 1, 0, 0, 0x32);
#else
    s->spr[SL_SPR_FRAME] = func_0014BB88(D_0031E7C0.sheet, i + 1, 0, 0, 0x32);
#endif
    s->text = func_0016B728(0, 0, 0x1C, 4, s->spr[SL_SPR_FRAME], 0x32);
    func_0016BEC0(s->text, 0x35);
#ifdef EVA2_DESKTOP
    make_number(i);
#endif
    if (s->file >= 0) {
        s->spr[SL_SPR_CHARA] = func_0014BB88(D_0031E7C0.charas, func_0014FBD0(s->info.chara, 1, 12), 0, 0, 0x33);
        func_001BE248(D_0031E7C0.buf, "facesv%02d", func_0014FBD0(s->info.face, 1, 16));
        s->spr[SL_SPR_FACE] = func_0014B898(D_0031E7C0.buf, 0, 0, 0x34);
        func_0017C610(D_0031E7C0.buf, &s->info);
        func_0016B7F0(s->text, D_0031E7C0.buf);
    } else {
        s->spr[SL_SPR_CHARA] = -1;
        s->spr[SL_SPR_FACE] = -1;
        func_0016B7F0(s->text, D_001DE720[s->mode]);
    }
}

void func_0017DEC8(int i)
{
#ifdef EVA2_DESKTOP
    int k;

#endif
    func_0016B740(SLOT(i).text);
    func_0014BCF8(SLOT(i).spr[SL_SPR_FACE]);
    func_0014BCF8(SLOT(i).spr[SL_SPR_CHARA]);
    func_0014BCF8(SLOT(i).spr[SL_SPR_FRAME]);
#ifdef EVA2_DESKTOP
    for (k = 0; k < 4; k++)
        func_0014BCF8(digits[i][k]);
    made[i] = 0;
#endif
}

void func_0017DF38(int i)
{
#ifdef EVA2_DESKTOP
    int k;

#endif
    func_0014B410(SLOT(i).spr[SL_SPR_FRAME]);
    func_0014B410(SLOT(i).spr[SL_SPR_CHARA]);
    func_0014B410(SLOT(i).spr[SL_SPR_FACE]);
    func_0016B8A0(SLOT(i).text);
#ifdef EVA2_DESKTOP
    for (k = 0; k < 4; k++)
        func_0014B410(digits[i][k]);
#endif
}

void func_0017DFB0(int i)
{
#ifdef EVA2_DESKTOP
    int k;

#endif
    func_0014B458(SLOT(i).spr[SL_SPR_FRAME]);
    func_0014B458(SLOT(i).spr[SL_SPR_CHARA]);
    func_0014B458(SLOT(i).spr[SL_SPR_FACE]);
    func_0016B930(SLOT(i).text);
#ifdef EVA2_DESKTOP
    for (k = 0; k < 4; k++)
        func_0014B458(digits[i][k]);
#endif
}

void func_0017E028(int i, int x, int y)
{
    func_0014B5A0(SLOT(i).spr[SL_SPR_FRAME], x, y);
    func_0014B5A0(SLOT(i).spr[SL_SPR_CHARA], x, y);
    func_0014B5A0(SLOT(i).spr[SL_SPR_FACE], x + 0xF8, y - 8);
    func_0016BA68(SLOT(i).text, x, y);
#ifdef EVA2_DESKTOP
    /* the box has moved the frame */
    move_number(i, x - 2, y - 8 - func_0014BA18(SLOT(i).spr[SL_SPR_FRAME]));
#endif
}

void func_0017E0D0(int i, int z)
{
#ifdef EVA2_DESKTOP
    int k;

#endif
    func_0014B838(SLOT(i).spr[SL_SPR_FRAME], z);
    func_0014B838(SLOT(i).spr[SL_SPR_CHARA], z);
    func_0014B838(SLOT(i).spr[SL_SPR_FACE], z);
    func_0016B9C0(SLOT(i).text, z);
#ifdef EVA2_DESKTOP
    for (k = 0; k < 4; k++)
        func_0014B838(digits[i][k], z);
#endif
}

#ifdef EVA2_DESKTOP
/* Keeps sprites for n slots from top only. */
static void keep_slots(int top, int n)
{
    int i;

    for (i = 0; i < SLOTS; i++)
        if (made[i] && WRAP(i - top) >= n)
            func_0017DEC8(i);
    for (i = 0; i < n; i++) {
        if (!made[WRAP(top + i)]) {
            func_0017DD70(WRAP(top + i));
            func_0017DFB0(WRAP(top + i));
        }
    }
}
#endif

/* Shows three slots from top, the one at row in front. */
void func_0017E160(int top, int row)
{
    int i;

#ifdef EVA2_DESKTOP
    keep_slots(top, 3);
#else
    for (i = 0; i < 11; i++)
        func_0017DFB0(i);
#endif
    for (i = 0; i < 3; i++) {
        func_0017DF38(WRAP(top + i));
        func_0017E028(WRAP(top + i), 0x20, 0x50 + i * 0x78);
        func_0017E0D0(WRAP(top + i), 0x40);
    }
    func_0017E0D0(WRAP(top + row), menu_lit ? 0x80 : 0x40);
}

/* Scrolls the list from showing slots from..from+2 to to..to+2 (one row). */
void func_0017E210(int from, int to)
{
    int i, t;

#ifdef EVA2_DESKTOP
    keep_slots(IS_NEXT(from, to) ? from : to, 4);
#endif
    if (IS_NEXT(from, to)) {
        for (t = 0; t < 4; t++) {
            func_0017DF38(WRAP(from + t));
            func_0017E0D0(WRAP(from + t), 0x40);
        }
        for (t = 1; t < 13; t++) {
            for (i = 0; i < 4; i++)
                func_0017E028(WRAP(from + i), 0x20, 0x50 - t * 10 + i * 0x78);
            if (t != 12)
                hhTaskTrans();
        }
        func_0017DFB0(from);
        func_0017E0D0(WRAP(from + 3), menu_lit ? 0x80 : 0x40);
    }
    if (IS_NEXT(to, from)) {
        for (t = 0; t < 4; t++) {
            func_0017DF38(WRAP(to + t));
            func_0017E0D0(WRAP(to + t), 0x40);
        }
        for (t = 1; t < 13; t++) {
            for (i = 0; i < 4; i++)
                func_0017E028(WRAP(to + i), 0x20, t * 10 - 0x28 + i * 0x78);
            if (t != 12)
                hhTaskTrans();
        }
        func_0017DFB0(WRAP(to + 3));
        func_0017E0D0(to, menu_lit ? 0x80 : 0x40);
    }
}

#ifndef EVA2_DESKTOP
void func_0017E3D0(void)
{
    int i;

    for (i = 0; i < 11; i++) {
        func_0017DD70(i);
        func_0017DFB0(i);
    }
}

void func_0017E410(void)
{
    int i;

    for (i = 0; i < 11; i++)
        func_0017DEC8(i);
}
#endif

void func_0017E450(void)
{
#ifdef EVA2_DESKTOP
    keep_slots(0, 0);
    menu_lit = desktop_menu_opens();
    func_0017E160(list_top, list_row);
#else
    func_0017E410();
    func_0017E3D0();
    func_0017E160(D_0031F150.top, D_0031F150.row);
#endif
}

void func_0017E488(void)
{
    int y = D_001DEB00[D_0031E7C0.anim++ % 40];

    func_0014B5A0(D_0031E7C0.up, 0x1E0, 0x40 - y);
    func_0014B5A0(D_0031E7C0.down, 0x1E0, y + 0x188);
}

void func_0017E508(void)
{
    D_0031E7C0.sheet01 = func_0014BF30("window01");
    D_0031E7C0.up = func_0014BB88(D_0031E7C0.sheet01, 0xA, 0, 0, 0x30);
    D_0031E7C0.down = func_0014BB88(D_0031E7C0.sheet01, 0xB, 0, 0, 0x30);
    D_0031E7C0.anim = 0;
    D_0031E7C0.task = func_00145498(func_0017E488, 0);
}

void func_0017E590(void)
{
    func_00145530(D_0031E7C0.task);
    func_0014BCF8(D_0031E7C0.down);
    func_0014BCF8(D_0031E7C0.up);
    func_0014BF50(D_0031E7C0.sheet01);
}

void func_0017E5D0(void)
{
    func_0014B458(D_0031E7C0.up);
    func_0014B458(D_0031E7C0.down);
}

/* Shows the arrows that can scroll from top row. */
void func_0017E600(int top)
{
    if (HAS_ABOVE(top))
        func_0014B410(D_0031E7C0.up);
    else
        func_0014B458(D_0031E7C0.up);
    if (HAS_BELOW(top))
        func_0014B410(D_0031E7C0.down);
    else
        func_0014B458(D_0031E7C0.down);
}

/* Lets the player pick a slot; returns its number, -1 on cancel, -2 when the card changed.
 * Each list restores from its own cursor; the slot test takes its pointers from the work base. */
int func_0017E680(void)
{
    int top = 0, otop = 0, row = 0, orow = 0;
    int port = func_00140B10();
    int r;

#ifdef EVA2_DESKTOP
    top = otop = list_top;
    row = orow = list_row;
    menu_lit = desktop_menu_opens();
#else
    if (!D_0031E7C0.saving) {
        if (port == D_0031F140.port) {
            top = D_0031F140.top;
            row = D_0031F140.row;
            orow = row;
            otop = top;
        }
    } else {
        if (port == D_0031F150.port) {
            top = D_0031F150.top;
            row = D_0031F150.row;
            orow = row;
            otop = top;
        }
    }
#endif
    func_0017E160(top, row);
    func_0017E600(top);
    for (;;) {
        unsigned short buttons;

        hhTaskTrans();
        if (func_0017D010()) {
            r = -2;
            goto done;
        }
#ifdef EVA2_DESKTOP
        /* The save under the pointer is the chosen one. The wheel and the arrows move the list,
         * and left and right go through it faster. */
        {
            int i, on = 0, lines = desktop_wheel();

            if (desktop_hot(HOT_SCROLL, 0, 0x1DA, 0x36, 32, 28) == 2)
                lines = -1;
            if (desktop_hot(HOT_SCROLL, 0, 0x1DA, 0x182, 32, 28) == 2)
                lines = 1;
            if (lines) {
                func_0010FBB0(0x3F);
                if (lines < -3 || lines > 3) {  /* a fast wheel does not wait for the scrolling */
                    top = WRAP(top + lines % SLOTS);
                    lines = 0;
                }
                while (lines) {
                    int from = top, step = lines > 0 ? 1 : -1;

                    top = WRAP(top + step);
                    lines -= step;
                    func_0017E210(from, top);
                }
                otop = top;
                func_0017E160(top, row);
            }
            if (D_00215814 & 0xA000) {
                top = otop = WRAP(top + (D_00215814 & 0x2000 ? 10 : -10));
                func_0017E160(top, row);
                func_0010FBB0(0x3F);
            }
            for (i = 0; i < 3; i++) {
                if (desktop_hot(HOT_ITEM, 0x20, 22, 47 + i * 0x78, 468, 111)) {
                    on = 1;
                    if (row != i) {
                        orow = row = i;
                        func_0017E160(top, row);
                        func_0010FBB0(0x3F);
                    }
                }
            }
            on = desktop_lit(on);
            if (menu_lit != on) {
                menu_lit = on;
                func_0017E160(top, row);
            }
        }
#endif
        buttons = PAD_TRG;
        if (buttons & 0x43)
            break;
        if (buttons & 0x2C) {
            int k = WRAP(top + row);
            SaveWork *w = &D_0031E7C0;
#ifdef EVA2_DESKTOP
            int *press = &slots[k].press;
#else
            int *press = &w->slot[k].press;
#endif

            if (*press) {
                func_0017E5D0();
                if (!w->saving) {
                    func_0010FBB0(0x3D);
                    r = func_0017D6A0();
                } else {
                    switch (*press) {
                    case 2:
                        func_0010FBB0(0x3E);
                        r = func_0017D720();
                        break;
                    case 3:
                        func_0010FBB0(0x3D);
                        r = func_0017D7A8();
                        break;
                    default:
                        func_0010FBB0(0x3D);
                        r = func_0017D828();
                        break;
                    }
                }
                if (r == -2)
                    goto done;
                if (r == 0) {
                    r = k;
                    goto done;
                }
                func_0017E600(top);
            } else {
                func_0010FBB0(0x3E);
            }
        }
        if (D_00215814 & 0x1000) {
            if (orow > 0)
                row = orow - 1;
            else if (HAS_ABOVE(otop))
                top = WRAP(otop - 1);
        }
        if (D_00215814 & 0x4000) {
            if (orow < 2)
                row = orow + 1;
            else if (HAS_BELOW(otop))
                top = WRAP(otop + 1);
        }
        if (otop != top) {
            func_0017E600(top);
            func_0017E210(otop, top);
            otop = top;
            func_0010FBB0(0x3F);
        }
        if (orow != row) {
            func_0017E160(top, row);
            func_0010FBB0(0x3F);
            orow = row;
        }
    }
    func_0010FBB0(0x4F);
    r = -1;
done:
    func_0017E5D0();
#ifdef EVA2_DESKTOP
    list_top = top;
    list_row = row;
#endif
    if (r >= 0) {
        D_0031F150.port = port;
        D_0031F150.pos = top + row;
        D_0031F150.top = top;
        D_0031F150.row = row;
    }
    return r;
}

/* Loads the save in slot k into the game state; returns a func_0017CAF8 code. */
int func_0017E950(int k)
{
#ifdef EVA2_BROWSER
    int size = sizeof(D_00333A30);
    int r = desktop_read_slot(k, &D_00333A30, size);
#else
#ifdef EVA2_DESKTOP
    char name[16];
#else
    char *name = D_0031E7C0.list[D_0031E7C0.slot[k].file].name;
#endif
    int r;
    int size = 0x66EE8;                 /* the whole game state */

#ifdef EVA2_DESKTOP
    func_001BE248(name, "%s-%02d", D_002108A0, k + 1);
#endif
    func_001BE248(D_0031E7C0.buf, "/%s/%s", name, name);
    func_0017C838("データをロードしています。\nメモリーカード（ＰＳ２）を抜かないでください。");
    r = func_0017CEE0(D_0031E7C0.buf, &D_00333A30, size);
    func_0017C8F8();
#endif
    if (r < -10)
        return 5;
    if (r != size)
        return 7;
    if (D_00333A30.head.magic != 0x20030729)
        return 11;
    if (D_00333A30.head.size != r)
        return 12;
#ifdef EVA2_BROWSER
    desktop_loaded_slot(k);
#else
    func_0017CD68(k);
#endif
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/saveload", D_00210888);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_002108A0);

/* Writes the game state and the icon description as save number no. */
int func_0017EA40(int no)
{
    int size = 0x66EE8;
    int r;

    func_001BE248(D_0031E7C0.buf, D_00210888, D_002108A0, no, D_002108A0, no);
    /* the original asserts &savefile==(SAVEFILE *)&savefile.info.version (always true) */
    if (!(&D_00333A30 == (GmGame *)&D_00333A30.head.magic)) {
        func_001051D0(__FILE__, __LINE__, "&savefile==(SAVEFILE *)&savefile.info.version");
    }
    D_00333A30.head.magic = 0;
    D_00333A30.head.saves++;
    r = func_001412A0(D_0031E7C0.buf, 2);
    if (r == -4)
        r = func_001412A0(D_0031E7C0.buf, 0x202);
    if (r < 0)
        return r;
    r = func_00141648(&D_00333A30, 0x66EE8);
    if (r != size)
        return r;
    r = func_00141478(0, 0);
    if (r < 0)
        return r;
    D_00333A30.head.magic = 0x20030729;
    size = 4;
    r = func_00141648(&D_00333A30, 4);
    if (r != size)
        return r;
    func_00140D80();
    func_001507C8(D_001DE738.title + D_001DE738.offs, "ＦＩＬＥ%02D", no);
    func_001BE248(D_0031E7C0.buf, D_00210900, D_002108A0, no);
    r = func_0017CF40(D_0031E7C0.buf, &D_001DE738, sizeof(IconSys));
    if (r < 0)
        return r;
    r = func_001410F0(0, &D_0031E7C0.free, 0);
    if (r < 0)
        return r;
    r = func_0017D388();
    if (r < 0)
        return r;
    return 0;
}

/* The file name string is emitted by func_0017EA40's first assert. */
#define SL_ASSERT(e) ((e) ? (void)0 : func_001051D0(__FILE__, __LINE__, #e))

INCLUDE_RODATA("asm/nonmatchings/saveload", D_00210900);

/* Deletes save number no. */
int func_0017EBD8(int no)
{
    int r;

    func_001BE248(D_0031E7C0.buf, D_00210888, D_002108A0, no, D_002108A0, no);
    if ((r = func_00140E20(D_0031E7C0.buf)) < -10)
        return r;
    func_001BE248(D_0031E7C0.buf, "/%s-%02d/icon1.ico", D_002108A0, no);
    if ((r = func_00140E20(D_0031E7C0.buf)) < -10)
        return r;
    func_001BE248(D_0031E7C0.buf, "/%s-%02d/icon2.ico", D_002108A0, no);
    if ((r = func_00140E20(D_0031E7C0.buf)) < -10)
        return r;
    func_001BE248(D_0031E7C0.buf, "/%s-%02d/icon3.ico", D_002108A0, no);
    if ((r = func_00140E20(D_0031E7C0.buf)) < -10)
        return r;
    func_001BE248(D_0031E7C0.buf, D_00210900, D_002108A0, no);
    if ((r = func_00140E20(D_0031E7C0.buf)) < -10)
        return r;
    func_001BE248(D_0031E7C0.buf, D_00210960, D_002108A0, no);
    if ((r = func_00140E20(D_0031E7C0.buf)) < -10)
        return r;
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/saveload", D_00210960);

#define ICON1_ICO 0x17420
#define ICON2_ICO 0x174A0
#define ICON3_ICO 0x1736C

/* Makes the save directory for save number no and copies the three card icons into it. */
int func_0017ED10(int no)
{
    const char *name;
    int filesize;
    void *p;
    int r;

    func_001BE248(D_0031E7C0.buf, D_00210960, D_002108A0, no);
    r = func_00141218(D_0031E7C0.buf);
    if (r != -4 && r != 0)
        return r;

    name = "icon1.ico";
    filesize = func_00150AE0(0, name);
#line 2688
    SL_ASSERT(filesize==ICON1_ICO);
    p = func_0014A420(filesize);
    func_00150B10(0, name, p, filesize);
    func_001BE248(D_0031E7C0.buf, "/%s-%02d/%s", D_002108A0, no, name);
    r = func_0017CF40(D_0031E7C0.buf, p, filesize);
    func_0014A530(p);
    if (r < 0)
        return r;

    name = "icon2.ico";
    filesize = func_00150AE0(0, name);
#line 2703
    SL_ASSERT(filesize==ICON2_ICO);
    p = func_0014A420(filesize);
    func_00150B10(0, name, p, filesize);
    func_001BE248(D_0031E7C0.buf, "/%s-%02d/%s", D_002108A0, no, name);
    r = func_0017CF40(D_0031E7C0.buf, p, filesize);
    func_0014A530(p);
    if (r < 0)
        return r;

    name = "icon3.ico";
    filesize = func_00150AE0(0, name);
#line 2718
    SL_ASSERT(filesize==ICON3_ICO);
    p = func_0014A420(filesize);
    func_00150B10(0, name, p, filesize);
    func_001BE248(D_0031E7C0.buf, "/%s-%02d/%s", D_002108A0, no, name);
    r = func_0017CF40(D_0031E7C0.buf, p, filesize);
    func_0014A530(p);
    if (r < 0)
        return r;
    return 0;
}

/* Saves into slot k: writes a new save, or deletes and rewrites an old one. Returns a func_0017CAF8 code. */
int func_0017EF98(int k)
{
    int no;
    int r;

    func_0017C838("データをセーブしています。\nメモリーカード（ＰＳ２）を抜かないでください。");
    switch (SLOT(k).exist) {
    case 2:
        no = k + 1;
        r = func_0017EBD8(no);
        if (r == 0)
            goto make;
        break;
    case 0:
        no = k + 1;
    make:
        r = func_0017ED10(no);
        if (r)
            break;
        goto write;
    case 1:
        no = k + 1;
    write:
        r = func_0017EA40(no);
        break;
    default:
#line 2785
        SL_ASSERT(0);
        r = -99;
        break;
    }
    func_0017C8F8();
    if (r < -10)
        return 9;
    if (r == -3)
        return 10;
    if (r)
        return 8;
    func_0017CD68(k);
    return 0;
}

/* Loads the save/load screen's sheets and starts its background. */
void func_0017F0C0(void)
{
    D_0031E7C0.back = func_0014BF30(D_001DE6E8[D_0031E7C0.saving]);
    D_0031E7C0.sheet = func_0014BF30(D_002101A0);
    D_0031E7C0.charas = func_0014BF30("save02");
    D_0031E7C0.tile = func_0014B898("tile01", 0, 0, 0x64);
    func_0017E508();
    func_00147CC8(1);
    func_0016AAC0(D_0031E7C0.back, 0x30);
}

void func_0017F158(void)
{
    func_0016AAF0();
    func_00147D70(1);
    func_0017E590();
    func_0014B988(D_0031E7C0.tile);
    func_0014BF50(D_0031E7C0.charas);
    func_0014BF50(D_0031E7C0.sheet);
    func_0014BF50(D_0031E7C0.back);
}

/* The load screen; returns 1 when a save was loaded. */
#ifdef EVA2_DESKTOP
extern void func_00110AC8(int vol, int frames);      /* fades the song */
int desktop_load_only;

int func_0017F1B0(void)
{
    int several = func_0017F700() != 0;     /* the player knows of the scenarios */
    int start = 0, done = 0;
    int k, r;

    func_0017D2A8();
    func_0017F0C0();
    while (!done && choose_scenario(several, start)) {
        start = scenario;
        name_bar();
        func_0017CE30();
        func_0017CFC0();
        k = func_0017E680();
        func_0017CFE8();
        if (k >= 0) {
            func_0017C9F0();
            r = func_0017E950(k);
            func_0017CAF8(r);
            if (r == 0) {
                done = 1;
                func_0017CA08();
                func_0017F410(1);
            }
        }
        keep_slots(0, 0);
        plain_bar();
        if (k < 0 && !several)
            break;
    }
    if (desktop_load_only && !done)
        func_00110AC8(0, 30);               /* the title's song ends with the screen */
    func_0017F158();
    func_0017D328();
    return done;
}

/* The save screen; returns 1 when the game was saved. */
int func_0017F2D0(void)
{
    int done = 0;
    int k, r;

    func_0017D260();
    func_0017F0C0();
    func_0017C9B8();
    scenario = func_0014FBD0(func_0017B428(), 1, SAVE_SCENARIOS);
    func_0017D388();
    /* on the file in use, or the first empty one, or the newest */
    func_0017CE30();
    for (k = SLOTS - 1; k >= 0; k--)
        if (slots[k].exist == SAVE_NONE)
            list_top = k;
    if (last_file[scenario])
        list_top = last_file[scenario] - 1;
    name_bar();
    while (!done) {
        func_0017CFC0();
        k = func_0017E680();
        func_0017CFE8();
        if (k == -1 && !func_0017C928())
            break;
        if (k >= 0) {
            r = func_0017EF98(k);
            if (r == 0) {
                done = 1;
                func_0017E450();
                D_0031F160 = 1;
            }
            func_0017CAF8(r);
            if (r) {
                keep_slots(0, 0);
                func_0017D388();
            }
        }
    }
    keep_slots(0, 0);
    plain_bar();
    func_0017F158();
    func_0017D2E8();
    return done;
}
#else
int func_0017F1B0(void)
{
    int port = 0;
    int done = 0;
    int k, r;

    func_0017D2A8();
    func_0017F0C0();
    while (!done) {
        func_0016AB18(2);
        port = func_0017DBB0(port);
        if (port < 0)
            break;
        func_0016AB18(port + 3);
        func_0017CE30();
        func_0017E3D0();
        func_0017CFC0();
        k = func_0017E680();
        func_0017CFE8();
        if (k >= 0) {
            func_0017C9F0();
            r = func_0017E950(k);
            func_0017CAF8(r);
            if (r == 0) {
                done = 1;
                func_0017CA08();
                func_0017F410(1);
            }
        }
        if (k == -2)
            func_0017CAF8(5);
        func_0017E410();
    }
    func_0017F158();
    func_0017D328();
    return done;
}

/* The save screen; returns 1 when the game was saved. */
int func_0017F2D0(void)
{
    int port = D_0031F140.port;
    int done = 0;
    int k, r;

    func_0017D260();
    func_0017F0C0();
    func_0017C9B8();
    while (!done) {
        func_0016AB18(2);
        port = func_0017DBB0(port);
        func_0016AB18(port + 3);
        if (port < 0) {
            if (func_0017C928())
                continue;
            break;
        }
        func_0017E3D0();
        func_0017CFC0();
        k = func_0017E680();
        func_0017CFE8();
        if (k >= 0) {
            r = func_0017EF98(k);
            if (r == 0) {
                done = 1;
                func_0017E450();
                D_0031F160 = 1;
            }
            func_0017CAF8(r);
        }
        if (k == -2)
            func_0017CAF8(5);
        func_0017E410();
    }
    func_0017F158();
    func_0017D2E8();
    return done;
}
#endif

int func_0017F400(void)
{
    return D_0031F0A8;
}

void func_0017F410(int loaded)
{
    D_0031F0A8 = loaded;
}

/* Start-up card check: asks again while no port has a usable card. */
#ifdef EVA2_DESKTOP
void func_0017F420(void)
{
    func_0017D260();
    for (scenario = 1; scenario <= SAVE_SCENARIOS; scenario++)
        if (func_0017D388() > 0)
            func_0017D978();                /* what they have unlocked counts everywhere */
    D_0031F160 = 1;
    func_0017D2E8();
}
#else
void func_0017F420(void)
{
    char str[16];
    int shown = 0;
    int ok;
    int bad, i, r, win, again;

    func_0017D260();
retry:
    ok = 0;
    bad = 0;
    for (i = 0; i < 2; i++) {
        r = func_0017D9C0(i);
        if (r == 0) {
            ok |= 1 << i;
            D_0031F160 = 1;
        }
        if (r == 2)
            ok |= 1 << i;
        if (r == 3)
            bad |= 1 << i;
    }
    if (ok)
        goto done;
    if (!shown) {
        shown = 1;
        func_00147CC8(1);
    }
    func_001507C8(str, "%D", func_0017CA28());
    win = func_0014C5D0(0x4000, 0x4000, D_001DE6F0[bad].cols, D_001DE6F0[bad].rows + 1, -1);
    func_0014CD10(win);
    func_0014CD38(win);
    func_0014C6B0(win, D_001DE6F0[bad].msg, str);
    again = func_0014C9F8(win, 1, 1);
    func_0014C610(win);
    if (again)
        goto retry;
done:
    if (shown)
        func_00147D70(1);
    if (D_0031F0D6)
        func_0017CA08();
    func_0017D2E8();
}
#endif

void func_0017F5C0(void)
{
    void *har = func_001509E0("game/save.har");

    func_0017F698(2);
    func_001063F8(9);
    func_0017F2D0();
    func_001063F8(0);
    func_00150A50(har);
}

void func_0017F610(void)
{
    func_0017F698(1);
    func_0017F2D0();
}

void func_0017F630(void)
{
    void *har = func_001509E0("game/save.har");

    func_0017D0A8();
    func_0017F698(3);
    func_001063F8(9);
    func_0017F2D0();
    func_001063F8(0);
    func_00150A50(har);
}

int func_0017F688(void)
{
    return D_00333A30.head.kind;
}

/* Fills in the save header shown in the slot list. */
void func_0017F698(int kind)
{
    D_00333A30.head.chara = func_0015C928();
    D_00333A30.head.face = func_00159D20();
    D_00333A30.head.kind = kind;
    D_00333A30.head.episode = func_0015C948();
    D_00333A30.head.day = func_0017C780();
    D_00333A30.head.time = func_0017C800();
    D_00333A30.head.size = 0x66EE8;
}

int func_0017F700(void)
{
    return D_00333A30.head.flags;
}

void func_0017F710(int bit)
{
    D_00333A30.head.flags |= 1 << bit;
}

int func_0017F730(int bit)
{
    return (D_00333A30.head.flags >> bit) & 1;
}

int func_0017F748(void)
{
    return D_0031F160;
}

/* Rebuilds the city: restores the battle maps and clears the damage counts. */
void func_0017F758(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        BtlMap *s = &D_001E6000[i];
        BtlMap *d = &D_001E6010[i];

        d->w = s->w;
        d->h = s->h;
        func_0010CF78(d->cell, s->cell, s->w * s->h);
    }
    D_00384738.broken = 0;
    D_00384738.repair = 0;
}

/* Battle map n; bit 1 picks the maps as built. */
BtlMap *func_0017F800(int n)
{
    if (n & 2)
        return &D_001E6000[n & 1];
    return &D_001E6010[n];
}

