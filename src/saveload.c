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

/* The head of the game state: the head of a save file and the caption of its slot. */
typedef struct SaveInfo {
    int magic;                      /* +0x00 0x20030729 */
    int chara;                      /* +0x04 slot picture, 1..12 */
    int face;                       /* +0x08 face picture, 1..16 */
    int flags;                      /* +0x0C */
    int kind;                       /* +0x10 1 playing, 2 episode cleared, 3 scenario cleared */
    int episode;                    /* +0x14 */
    int day;                        /* +0x18 */
    int time;                       /* +0x1C minutes of the day */
    char unk20[0x1C];
    int saves;                      /* +0x3C times saved */
    int size;                       /* +0x40 size of the save */
} SaveInfo;

/* The card icon description (icon.sys). */
typedef struct IconSys {
    char head[4];
    unsigned short reserve;
    unsigned short offs;            /* +0x06 start of the title's second line */
    char unk8[0xB8];
    char title[68];                 /* +0xC0 */
    char unk104[0x2C0];
} IconSys;

/* One of the 11 save slots shown in the list. */
typedef struct SaveSlot {
    SaveInfo info;                  /* +0x00 */
    int file;                       /* +0x44 index into list[], -1 when empty */
    int press;                      /* +0x48 1 saved, 2 no room, 3 room, 4 room to replace */
    int exist;                      /* +0x4C 1 good save, 2 broken */
    int mode;                       /* +0x50 0 good, 1 load list, 2 or 3 save list, 4 broken */
    int frame;                      /* +0x54 sprites */
    int chara;                      /* +0x58 */
    int face;                       /* +0x5C */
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

extern SaveWork D_0031E7C0;
extern SaveCursor D_0031F140;                                   /* list cursors */
extern SaveCursor D_0031F150;

extern char D_002101A0[];
extern char D_002105C8[];
extern char D_00210888[];                                       /* "/%s-%02d/%s-%02d" */
extern char D_002108A0[];                                       /* "BISLPS-25299" */
extern char D_00210900[];                                       /* "/%s-%02d/icon.sys" */
extern char D_00210960[];                                       /* "/%s-%02d" */
extern IconSys D_001DE738;                                       /* "/%s/%s", emitted with func_0017D388 */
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
typedef struct GmGame {
    SaveInfo head;                  /* +0x00 */
    int unk44;
    long unk48;
} GmGame;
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
extern void *func_0010CF78(void *dst, const void *src, int n);  /* memcpy */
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

__asm__(".align 3");  /* the old assembler otherwise turns a lui below into a lw */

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

/* Puts the cursor on the newest save. */
void func_0017CE30(void)
{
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

#ifdef NON_MATCHING /* registers and addressing: the original re-derives each slot field's address from several bases (D+8, D+0xC, D+0x20) */
/* Reads the card's save directories into the 11 slots; returns the number of good saves. */
int func_0017D388(void)
{
    int i, r;
    int cnt[2];
    int press = 0, mode;
    McDir *ent;

    if (!D_0031E7C0.saving) {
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
    cnt[0] = r;
    cnt[1] = 0;
    for (i = 0, ent = D_0031E7C0.list; i < cnt[0]; i++, ent++) {
        int k = func_0017D368(ent->name);
        SaveInfo *info = &D_0031E7C0.slot[k].info;

        func_001BE248(D_0031E7C0.buf, "/%s/*", ent->name);
        r = func_00140FD0(D_0031E7C0.buf, 0, 7, D_0031E7C0.dir);
        if (r == -6)
            goto broken;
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
        func_001BE248(D_0031E7C0.buf, "/%s/%s", ent->name, ent->name);
        r = func_0017CEE0(D_0031E7C0.buf, info, sizeof(SaveInfo));
        if (r < 0)
            return r;
        if (r != sizeof(SaveInfo) || info->magic != 0x20030729) {
        broken:
            D_0031E7C0.slot[k].mode = 4;
            D_0031E7C0.slot[k].exist = 2;
            continue;
        }
        D_0031E7C0.slot[k].file = i;
        D_0031E7C0.slot[k].press = 1;
        cnt[1]++;
        D_0031E7C0.slot[k].mode = 0;
        D_0031E7C0.slot[k].exist = 1;
    }
    func_001433A8("port:(%d) files:(%d) count:(%d) free:(%d)\n", func_00140B10(), cnt[0], cnt[1], D_0031E7C0.free);
    for (i = 0; i < 11; i++)
        func_001433A8("[%2d] index:(%2d) press:(%d) exist:(%d)\n", i, D_0031E7C0.slot[i].file,
                      D_0031E7C0.slot[i].press, D_0031E7C0.slot[i].exist);
    return cnt[1];
}
#else
INCLUDE_ASM("asm/nonmatchings/saveload", func_0017D388);
INCLUDE_RODATA("asm/nonmatchings/saveload", D_002105C0);
INCLUDE_RODATA("asm/nonmatchings/saveload", D_002105C8);
INCLUDE_RODATA("asm/nonmatchings/saveload", D_002105D0);
INCLUDE_RODATA("asm/nonmatchings/saveload", D_00210600);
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

    for (i = 0; i < 11; i++) {
        if (D_0031E7C0.slot[i].file >= 0)
            D_00333A30.head.flags |= D_0031E7C0.slot[i].info.flags;
    }
}

#ifdef NON_MATCHING /* the original keeps the compare constants 2 and 1 in v0 and returns them (bnel/beql); gcc loads them separately */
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
    if (type != 2)
        return 1;
    if (format == 0)
        return 2;
    if (format != 1)
        return 1;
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
#else
INCLUDE_ASM("asm/nonmatchings/saveload", func_0017D9C0);
#endif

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

/* Creates the sprites and caption of slot i. */
void func_0017DD70(int i)
{
    SaveSlot *s = &D_0031E7C0.slot[i];

    s->frame = func_0014BB88(D_0031E7C0.sheet, i + 1, 0, 0, 0x32);
    s->text = func_0016B728(0, 0, 0x1C, 4, s->frame, 0x32);
    func_0016BEC0(s->text, 0x35);
    if (s->file >= 0) {
        s->chara = func_0014BB88(D_0031E7C0.charas, func_0014FBD0(s->info.chara, 1, 12), 0, 0, 0x33);
        func_001BE248(D_0031E7C0.buf, "facesv%02d", func_0014FBD0(s->info.face, 1, 16));
        s->face = func_0014B898(D_0031E7C0.buf, 0, 0, 0x34);
        func_0017C610(D_0031E7C0.buf, &s->info);
        func_0016B7F0(s->text, D_0031E7C0.buf);
    } else {
        s->chara = -1;
        s->face = -1;
        func_0016B7F0(s->text, D_001DE720[s->mode]);
    }
}

#ifdef NON_MATCHING /* address order: the original keeps &D_0031E7C0 + 4 in a register and adds the slot offset to it (open pattern, notes) */
void func_0017DEC8(int i)
{
    func_0016B740(D_0031E7C0.slot[i].text);
    func_0014BCF8(D_0031E7C0.slot[i].face);
    func_0014BCF8(D_0031E7C0.slot[i].chara);
    func_0014BCF8(D_0031E7C0.slot[i].frame);
}
#else
INCLUDE_ASM("asm/nonmatchings/saveload", func_0017DEC8);
#endif

#ifdef NON_MATCHING /* address order: the original keeps &D_0031E7C0 + 4 in a register and adds the slot offset to it (open pattern, notes) */
void func_0017DF38(int i)
{
    func_0014B410(D_0031E7C0.slot[i].frame);
    func_0014B410(D_0031E7C0.slot[i].chara);
    func_0014B410(D_0031E7C0.slot[i].face);
    func_0016B8A0(D_0031E7C0.slot[i].text);
}
#else
INCLUDE_ASM("asm/nonmatchings/saveload", func_0017DF38);
#endif

#ifdef NON_MATCHING /* address order: the original keeps &D_0031E7C0 + 4 in a register and adds the slot offset to it (open pattern, notes) */
void func_0017DFB0(int i)
{
    func_0014B458(D_0031E7C0.slot[i].frame);
    func_0014B458(D_0031E7C0.slot[i].chara);
    func_0014B458(D_0031E7C0.slot[i].face);
    func_0016B930(D_0031E7C0.slot[i].text);
}
#else
INCLUDE_ASM("asm/nonmatchings/saveload", func_0017DFB0);
#endif

#ifdef NON_MATCHING /* address order: the original keeps &D_0031E7C0 + 4 in a register and adds the slot offset to it (open pattern, notes) */
void func_0017E028(int i, int x, int y)
{
    func_0014B5A0(D_0031E7C0.slot[i].frame, x, y);
    func_0014B5A0(D_0031E7C0.slot[i].chara, x, y);
    func_0014B5A0(D_0031E7C0.slot[i].face, x + 0xF8, y - 8);
    func_0016BA68(D_0031E7C0.slot[i].text, x, y);
}
#else
INCLUDE_ASM("asm/nonmatchings/saveload", func_0017E028);
#endif

#ifdef NON_MATCHING /* address order: the original keeps &D_0031E7C0 + 4 in a register and adds the slot offset to it (open pattern, notes) */
void func_0017E0D0(int i, int z)
{
    func_0014B838(D_0031E7C0.slot[i].frame, z);
    func_0014B838(D_0031E7C0.slot[i].chara, z);
    func_0014B838(D_0031E7C0.slot[i].face, z);
    func_0016B9C0(D_0031E7C0.slot[i].text, z);
}
#else
INCLUDE_ASM("asm/nonmatchings/saveload", func_0017E0D0);
#endif

#ifdef NON_MATCHING /* matches once func_0017DFB0 is C (with the callee in asm the first loop's branch becomes bnezl) */
/* Shows three slots from top, the one at row in front. */
void func_0017E160(int top, int row)
{
    int i;

    for (i = 0; i < 11; i++)
        func_0017DFB0(i);
    for (i = 0; i < 3; i++) {
        func_0017DF38(top + i);
        func_0017E028(top + i, 0x20, 0x50 + i * 0x78);
        func_0017E0D0(top + i, 0x40);
    }
    func_0017E0D0(top + row, 0x80);
}
#else
INCLUDE_ASM("asm/nonmatchings/saveload", func_0017E160);
#endif

#ifdef NON_MATCHING /* matches once the slot helpers it calls are C (with them in asm two loop branches become branch-likely) */
/* Scrolls the list from showing slots from..from+2 to to..to+2 (one row). */
void func_0017E210(int from, int to)
{
    int i, t;

    if (from < to) {
        for (t = 0; t < 4; t++) {
            func_0017DF38(from + t);
            func_0017E0D0(from + t, 0x40);
        }
        for (t = 1; t < 13; t++) {
            for (i = 0; i < 4; i++)
                func_0017E028(from + i, 0x20, 0x50 - t * 10 + i * 0x78);
            if (t != 12)
                hhTaskTrans();
        }
        func_0017DFB0(from);
        func_0017E0D0(from + 3, 0x80);
    }
    if (to < from) {
        for (t = 0; t < 4; t++) {
            func_0017DF38(to + t);
            func_0017E0D0(to + t, 0x40);
        }
        for (t = 1; t < 13; t++) {
            for (i = 0; i < 4; i++)
                func_0017E028(to + i, 0x20, t * 10 - 0x28 + i * 0x78);
            if (t != 12)
                hhTaskTrans();
        }
        func_0017DFB0(to + 3);
        func_0017E0D0(to, 0x80);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/saveload", func_0017E210);
#endif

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

void func_0017E450(void)
{
    func_0017E410();
    func_0017E3D0();
    func_0017E160(D_0031F150.top, D_0031F150.row);
}

__asm__(".align 3");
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
    if (top > 0)
        func_0014B410(D_0031E7C0.up);
    else
        func_0014B458(D_0031E7C0.up);
    if (top < 8)
        func_0014B410(D_0031E7C0.down);
    else
        func_0014B458(D_0031E7C0.down);
}

#ifdef NON_MATCHING /* body matches; gcc hoists the work struct's address out of the loop, so the port spills to the stack */
/* Lets the player pick a slot; returns its number, -1 on cancel, -2 when the card changed. */
int func_0017E680(void)
{
    int top = 0, otop = 0, orow = 0, row = 0;
    int port = func_00140B10();
    SaveCursor *c;
    int r, k;

    if (D_0031E7C0.saving)
        c = &D_0031F150;
    else
        c = &D_0031F140;
    if (port == c->port) {
        row = c->row;
        top = c->top;
        orow = row;
        otop = top;
    }
    func_0017E160(top, row);
    func_0017E600(top);
    for (;;) {
        hhTaskTrans();
        if (func_0017D010()) {
            r = -2;
            break;
        }
        if (PAD_TRG & 0x43) {
            func_0010FBB0(0x4F);
            r = -1;
            break;
        }
        if (PAD_TRG & 0x2C) {
            k = top + row;
            if (D_0031E7C0.slot[k].press) {
                func_0017E5D0();
                if (!D_0031E7C0.saving) {
                    func_0010FBB0(0x3D);
                    r = func_0017D6A0();
                } else {
                    switch (D_0031E7C0.slot[k].press) {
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
                    break;
                if (r == 0) {
                    r = k;
                    break;
                }
                func_0017E600(top);
            } else {
                func_0010FBB0(0x3E);
            }
        }
        if (D_00215814 & 0x1000) {
            if (orow > 0)
                row = orow - 1;
            else if (otop > 0)
                top = otop - 1;
        }
        if (D_00215814 & 0x4000) {
            if (orow < 2)
                row = orow + 1;
            else if (otop < 8)
                top = otop + 1;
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
    func_0017E5D0();
    if (r >= 0) {
        D_0031F150.row = row;
        D_0031F150.port = port;
        D_0031F150.pos = top + row;
        D_0031F150.top = top;
    }
    return r;
}
#else
INCLUDE_ASM("asm/nonmatchings/saveload", func_0017E680);
#endif

/* Loads the save in slot k into the game state; returns a func_0017CAF8 code. */
int func_0017E950(int k)
{
    char *name = D_0031E7C0.list[D_0031E7C0.slot[k].file].name;
    int r;
    int size = 0x66EE8;                 /* the whole game state */

    func_001BE248(D_0031E7C0.buf, D_002105C8, name, name);
    func_0017C838("データをロードしています。\nメモリーカード（ＰＳ２）を抜かないでください。");
    r = func_0017CEE0(D_0031E7C0.buf, &D_00333A30, size);
    func_0017C8F8();
    if (r < -10)
        return 5;
    if (r != size)
        return 7;
    if (D_00333A30.head.magic != 0x20030729)
        return 11;
    if (D_00333A30.head.size != r)
        return 12;
    func_0017CD68(k);
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/saveload", D_00210888);

INCLUDE_RODATA("asm/nonmatchings/saveload", D_002108A0);

#ifdef NON_MATCHING /* matches in match.py; with the directory scan func_0017D388 in asm one branch becomes branch-likely */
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
#else
INCLUDE_RODATA("asm/nonmatchings/saveload", D_002108B0);
INCLUDE_ASM("asm/nonmatchings/saveload", func_0017EA40);
#endif

/* The file name string is emitted by func_0017EA40's first assert. */
#ifdef NON_MATCHING
#define SL_FILE __FILE__
#else
extern char D_002108B0[];                                       /* "saveload.c" */
#define SL_FILE D_002108B0
#endif
#define SL_ASSERT(e) ((e) ? (void)0 : func_001051D0(SL_FILE, __LINE__, #e))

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

#ifdef NON_MATCHING /* matches in match.py; needs func_0017EA40 in C (with it in asm the switch's branches change) */
/* Saves into slot k: writes a new save, or deletes and rewrites an old one. Returns a func_0017CAF8 code. */
int func_0017EF98(int k)
{
    int no;
    int r;

    func_0017C838("データをセーブしています。\nメモリーカード（ＰＳ２）を抜かないでください。");
    switch (D_0031E7C0.slot[k].exist) {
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
#else
INCLUDE_ASM("asm/nonmatchings/saveload", func_0017EF98);
#endif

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

int func_0017F400(void)
{
    return D_0031F0A8;
}

void func_0017F410(int loaded)
{
    D_0031F0A8 = loaded;
}

/* Start-up card check: asks again while no port has a usable card. */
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

#ifdef NON_MATCHING /* the original reads both data pointers before storing the size (direct array indexing gives that order, but then gcc strength-reduces the loop) */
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
#else
INCLUDE_ASM("asm/nonmatchings/saveload", func_0017F758);
#endif

/* Battle map n; bit 1 picks the maps as built. */
BtlMap *func_0017F800(int n)
{
    if (n & 2)
        return &D_001E6000[n & 1];
    return &D_001E6010[n];
}

