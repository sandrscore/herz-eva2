#include "common.h"
#include "desktop_pointer.h"

#define NULL 0

typedef __builtin_va_list hh_va_list;
typedef struct HHTask HHTask;

/* Debug memory card manager (browse, format, unformat, make a junk file) and the four-way
 * choice dialog used by the game (one choice per pad direction). */

/* A memory card directory entry (sceMcTblGetDir). */
typedef struct McEnt {
    char created[8];
    char modified[8];
    unsigned int size;              /* +0x10 bytes */
    unsigned short attr;
    short pad16;
    int pad18;
    int pad1C;
    char name[32];                  /* +0x20 */
} McEnt;

/* icon.sys (0x3C4 bytes). */
typedef struct McIcon {
    char magic[4];
    short pad4;
    unsigned short brk;             /* +0x06 title line break */
    char pad8[0xB8];
    char title[68];                 /* +0xC0 */
    char rest[0x3C4 - 0x104];
} McIcon;

/* One save directory: its files, its icon.sys and its file count. */
typedef struct McDir {
    McEnt ent[18];                  /* +0x000 */
    McIcon icon;                    /* +0x480 */
    int count;                      /* +0x844 */
    char pad848[0x38];
} McDir;

typedef struct McManager {
    McEnt *dirs;                    /* +0x00 root entries */
    int ndirs;                      /* +0x04 */
    McDir *files;                   /* +0x08 one per root entry */
    int title;                      /* +0x0C window */
    int menu;                       /* +0x10 */
    int info;                       /* +0x14 window */
    int free;                       /* +0x18 KB */
} McManager;

/* The four-way choice dialog. */
typedef enum ChoiceSlotState {
    CHOICE_SLOT_EMPTY,
    CHOICE_SLOT_USED
} ChoiceSlotState;

typedef struct ChoiceWork {
    int sound;                      /* +0x00 */
    int sel;                        /* +0x04 */
    int done;                       /* +0x08 */
    ChoiceSlotState used[4];        /* +0x0C */
    int spr[4];                     /* +0x1C */
    int text[4];                    /* +0x2C */
    int dy[4];                      /* +0x3C */
    int value[4];                   /* +0x4C */
} ChoiceWork;

typedef struct Choice {
    ChoiceWork w;
    ChoiceWork *cur;                /* +0x5C */
} Choice;

typedef struct Unk0031BC60 {
    int a, b, c;
    int pad[4];
} Unk0031BC60;

extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern char *func_001BED68(char *d, const char *s, int n);      /* strncpy */
extern char *func_001BE6D8(char *dst, const char *src);         /* strcpy */
extern char *func_001BE404(const char *s, int c);               /* strchr */
extern unsigned int func_001BE7EC(const char *s);               /* strlen */
extern int func_001C0FC8(char *buf, const char *fmt, hh_va_list ap);  /* vsprintf */
extern void *func_0014A420(int size);                           /* alloc */
extern void *func_0014A790(int align, int size);                /* memalign */
extern void func_0014A530(void *p);                             /* free */
extern void hhTaskTrans(void);
extern void hhTaskSleep(int n);
extern HHTask *hhTaskMake(void (*func)(void), int prio);
extern void hhTaskKill(HHTask *t);

/* memory card */
extern int func_001410F0(int *type, int *free, int *format);    /* info */
extern int func_00140BE0(int *msg);                             /* sync */
extern int func_00140FD0(const char *name, unsigned mode, int maxent, void *table);  /* getdir */
extern int func_001412A0(const char *path, int mode);           /* open */
extern int func_00141330(void *buf, int size);                  /* read */
extern int func_00141648(void *buf, int size);                  /* write */
extern int func_00140D80(void);                                 /* close */
extern int func_00140EA8(void);                                 /* flush */
extern int func_00140E20(const char *path);                     /* delete */
extern int func_00141218(const char *path);                     /* mkdir */
extern int func_00140F48(void);                                 /* format */
extern int func_001415C0(void);                                 /* unformat */
extern void func_00140B20(int port);
extern void func_00140B60(int mode);
extern void func_0015F960(void);                                /* card watch task */

/* debug windows and menus */
extern int func_0014C5D0(int x, int y, int cols, int rows, int color);  /* window create */
extern void func_0014C610(int win);                             /* window delete */
extern void func_0014C670(int win, const char *s);
extern void func_0014C6B0(int win, const char *fmt, ...);       /* window printf */
extern void func_0014C760(int win);                             /* window clear */
extern void func_0014C7A0(int win);                             /* wait for a key */
extern int func_0014C9F8(int win, int a, int b);                /* yes/no: 0 is yes */
extern int func_0014DAB0(int x, int y, int w, int h, int color);    /* menu create */
extern void func_0014DC50(int menu);                            /* close */
extern void func_0014DCB0(int menu, const char *s);             /* add item */
extern int func_0014DDF8(int menu, int start);                  /* run: item or < 0 */
extern void func_0014E258(int menu, int a, int b);
extern void func_0014E2B0(int menu, void (*func)(int i), void *arg);  /* cursor callback */
extern void func_0014E300(int menu, int v);
extern void func_0014E3C0(int menu);                            /* clear items */
extern int func_0014E530(int menu);                             /* cursor */
extern int func_0014E5F8(int menu);                             /* last key */

/* sprites, text, fades, sound */
extern int func_00147C90(void);                                 /* cell height */
extern int func_0014B898(int name, int a, int b, int c);
extern void func_0014B410(int spr);                             /* show */
extern void func_0014B458(int spr);                             /* hide */
extern void func_0014B988(int spr);                             /* delete */
extern int func_0014B9D8(int spr);                              /* width */
extern int func_0014BA18(int spr);                              /* height */
extern void func_0014B5A0(int spr, int x, int y);
extern void func_0014B6C8(int spr, int v);
extern int func_0014CFB0(int x, int y, int cols, int rows, int color);  /* text create */
extern void func_0014D0A0(int text);                            /* text delete */
extern void func_0014D128(int text);                            /* text show */
extern void func_0014D170(int text);                            /* text hide */
extern void func_0014D1B8(int text);                            /* text clear */
extern void func_0014D1F8(int text, const char *s);             /* print */
extern void func_0014CEB8(int text, int x, int y);              /* text move */
extern void func_0014D358(int text, int fade);
extern void func_0014D498(int text, int v);
extern int func_0010FBB0(int id);                               /* sound */
extern void func_0016D9C0(void);
extern void func_0016D9D8(void);
extern void func_0016D9F0(int n, int d);
extern void func_00169AC0(int a, int b);
extern void func_00169B08(int a, int b, int c, int d);
extern void func_00169B98(int a);
extern int func_0017C548(int n);
extern int func_00182FC0(int n);

extern McManager D_0031BBD0;
extern Choice D_0031BBF0;
extern Unk0031BC60 D_0031BC60;
extern struct PadWork D_00215800;
/* Buttons pressed this frame. Only the cast through the address matches (an array or a struct
 * field keeps the whole address in a register in the card check loop). */
#define PAD_TRG (((unsigned short *)&D_00215800)[2])
extern int D_001DCC98[4];               /* slot preference order */
extern signed char D_001DCCA8[4];       /* text x offsets */
extern signed char D_001DCCB0[4];       /* text y offsets */
extern int D_001DCCB8[4];               /* arrow sprites */
extern int D_001DCCC8[4];               /* pad buttons */

#define mc D_0031BBD0
#define choice D_0031BBF0

int func_00161198(int slot, int value, const char *text);
void func_001614C8(void);

/* Read directory i's icon.sys. */
void func_0015F9C0(int i)
{
    char path[64];

    func_001BE248(path, "/%s/icon.sys", mc.dirs[i].name);
    if (func_001412A0(path, 1) >= 0) {
        func_00141330(&mc.files[i].icon, sizeof(McIcon));
        func_00140D80();
    }
}

/* Read the card's root directory and every save directory's files. */
int func_0015FA48(void)
{
    char path[64];
    const char *all = "/*";
    int n, i, k;

    mc.dirs = NULL;
    mc.ndirs = 0;
    mc.files = NULL;
    n = func_00140FD0(all, 0, -1, NULL);
    if (n < 0)
        return 0;
    mc.dirs = func_0014A790(64, n * sizeof(McEnt));
    if ((mc.ndirs = func_00140FD0(all, 0, n, mc.dirs)) < 0)
        return 0;
    mc.files = func_0014A420(n * sizeof(McDir));
    func_001BD148(mc.files, 0, n * sizeof(McDir));
    for (i = 0; i < n; i++) {
        func_001BE248(path, "/%s/*", mc.dirs[i].name);
        if ((k = func_00140FD0(path, 0, -1, NULL)) < 0)
            return 0;
        if ((mc.files[i].count = func_00140FD0(path, 0, k, mc.files[i].ent)) < 0)
            return 0;
        func_0015F9C0(i);
    }
    return 1;
}

void func_0015FBB8(void)
{
    if (mc.dirs != NULL)
        func_0014A530(mc.dirs);
    if (mc.files != NULL)
        func_0014A530(mc.files);
    func_001BD148(&mc, 0, sizeof(McManager));
}

char *func_0015FC10(int i)
{
    return mc.dirs[i].name;
}

/* Directory i's size in KB (entries take half a KB each). */
int func_0015FC28(int i)
{
    int n = mc.files[i].count;
    int kb = (n + 1) / 2 - 1;
    int k;

    for (k = 2; k < n; k++)
        kb += (mc.files[i].ent[k].size + 1023) >> 10;
    return kb;
}

/* Cursor callback: show directory i's title (two lines). */
void func_0015FC98(int i)
{
    char line[2][68];
    int brk = mc.files[i].icon.brk;
    char *title = mc.files[i].icon.title;
    int win;

    func_001BED68(line[0], title, brk);
    line[0][brk] = 0;
    func_001BE6D8(line[1], title + brk);
    win = mc.info;
    line[0][40] = 0;
    line[1][40] = 0;
    func_0014C760(win);
    func_0014C6B0(win, "%s\n%s", line[0], line[1]);
}

int func_0015FD48(int start)
{
    char buf[64];
    int menu = mc.menu;
    int i, n;

    func_0014E2B0(menu, func_0015FC98, NULL);
    func_0014E258(menu, 2, 1);
    func_0014E3C0(menu);
    n = mc.ndirs;
    for (i = 0; i < n; i++) {
        func_001BE248(buf, "%-32s  %4dKB", func_0015FC10(i), func_0015FC28(i));
        func_0014DCB0(menu, buf);
    }
    return func_0014DDF8(menu, start);
}

int func_0015FE28(int i)
{
    char buf[64];
    int menu = mc.menu;
    int k, n;

    func_0014E2B0(menu, NULL, NULL);
    func_0014E258(menu, 2, 0);
    func_0014E3C0(menu);
    n = mc.files[i].count;
    for (k = 2; k < n; k++) {
        func_001BE248(buf, "%-32s %7d", mc.files[i].ent[k].name, mc.files[i].ent[k].size);
        func_0014DCB0(menu, buf);
    }
    return func_0014DDF8(menu, 0);
}

int func_0015FF40(void)
{
    int menu = func_0014DAB0(0x4000, 0x4000, 4, 2, -1);
    int r;

    func_0014E300(menu, 21);
    func_0014DCB0(menu, "続行する");
    func_0014DCB0(menu, "中断する");
    r = func_0014DDF8(menu, 0);
    func_0014DC50(menu);
    return r == 1;
}

/* Browse the card: directories, then a directory's files. Returns 1 to quit. */
int func_0015FFD0(void)
{
    char buf[64];
    int quit;
    int cur = 0;
    int mode = 0;
    int r, key;

    mc.title = func_0014C5D0(40, 40, 20, 1, -1);
    mc.menu = func_0014DAB0(40, 90, 20, 10, -1);
    mc.info = func_0014C5D0(40, 340, 20, 2, -1);
    func_001BE248(buf, "%-28sFree: %4dKB", "メモリーカードマネージャ", mc.free);
    func_0014C670(mc.title, buf);
    quit = 0;
    while (1) {
        if (mode == 0) {
            cur = func_0015FD48(cur);
            if (cur == -1) {
                key = func_0014E5F8(mc.menu);
                if (key == 1) {
                    if (func_0015FF40()) {
                        quit = 1;
                        break;
                    }
                    cur = func_0014E530(mc.menu);
                }
                if (key == 2)
                    break;
            } else {
                mode = 1;
            }
        } else {
            r = func_0015FE28(cur);
            if (r == -1)
                func_0014E5F8(mc.menu);
            if (r == -2)
                break;
            if (r == -1)
                mode = 0;
        }
    }
    func_0014DC50(mc.menu);
    func_0014C610(mc.title);
    func_0014C610(mc.info);
    return quit;
}

/* Wait for a formatted PS2 card; returns 1 if cancelled. */
int func_00160180(void)
{
    int type, free, format;
    int msg;
    int cancel = 0;
    int last = -1;
    int win;

    win = func_0014C5D0(40, 340, 20, 2, -1);
    func_0014C670(win, "メモリーカードをチェックしています…");
    hhTaskTrans();
    while (1) {
        func_001410F0(&type, &free, &format);
        while (func_00140BE0(&msg) == 0) {
            hhTaskTrans();
            if (PAD_TRG & 0x40)
                cancel = 1;
        }
        if (cancel == 1)
            break;
        if (last == type)
            continue;
        if (type == 0) {
            func_0014C760(win);
            func_0014C670(win, "メモリーカードが差さっていません。");
        }
        if (type == 1) {
            func_0014C760(win);
            func_0014C670(win, "ＰＳ用のメモリーカードが差さっています。");
        }
        if (type == 2) {
            if (format == 1) {
                mc.free = free;
                break;
            }
            func_0014C760(win);
            func_0014C670(win, "未フォーマットのメモリーカードです。");
        }
        if (type == 3) {
            func_0014C760(win);
            func_0014C670(win, "ＰＳ用のメモリーカードが差さっています。");
        }
        last = type;
    }
    func_0014C610(win);
    return cancel;
}

void func_00160340(void)
{
    int msg[4];
    HHTask *task;
    int r;

    do {
        func_00140B60(1);
        r = func_00160180();
        func_00140B60(2);
        if (r == 1)
            break;
        if (func_0015FA48()) {
            func_00140B60(1);
            task = hhTaskMake(func_0015F960, 1);
            r = func_0015FFD0();
            hhTaskKill(task);
            func_00140B60(2);
            func_00140BE0(msg);
        }
        func_0015FBB8();
    } while (r != 1);
}

int func_001603F8(const char *s)
{
    int win = func_0014C5D0(0x4000, 0x4000, 16, 3, -1);
    int r;

    func_0014C670(win, s);
    r = func_0014C9F8(win, 1, 1);
    func_0014C610(win);
    return r;
}

void func_00160468(void)
{
    int type;
    int win;

    if (func_001603F8("フォーマットします。\nよろしいですか？") != 0)
        return;
    win = func_0014C5D0(0x4000, 400, 20, 1, -1);
    func_0014C6B0(win, "メモリーカードをチェック中…");
    hhTaskTrans();
    if (func_001410F0(&type, NULL, NULL) < -2) {
        func_0014C760(win);
        func_0014C6B0(win, "メモリーカードを検出できません。");
        func_0014C7A0(win);
    } else {
        func_0014C760(win);
        func_0014C6B0(win, "フォーマット中です…");
        hhTaskTrans();
        if (func_00140F48() == 0) {
            func_0014C760(win);
            func_0014C6B0(win, "フォーマットしました。");
            func_0014C7A0(win);
        } else {
            func_0014C760(win);
            func_0014C6B0(win, "フォーマットできませんでした。");
            func_0014C7A0(win);
        }
    }
    func_0014C610(win);
}

void func_00160588(void)
{
    int type;
    int win;

    if (func_001603F8("アンフォーマットします。\nよろしいですか？") != 0)
        return;
    win = func_0014C5D0(0x4000, 400, 20, 1, -1);
    func_0014C6B0(win, "メモリーカードをチェック中…");
    hhTaskTrans();
    if (func_001410F0(&type, NULL, NULL) < -2) {
        func_0014C760(win);
        func_0014C6B0(win, "メモリーカードを検出できません。");
        func_0014C7A0(win);
    } else {
        func_0014C760(win);
        func_0014C6B0(win, "アンフォーマット中です…");
        hhTaskTrans();
        if (func_001415C0() == 0) {
            func_0014C760(win);
            func_0014C6B0(win, "アンフォーマットしました。");
            func_0014C7A0(win);
        } else {
            func_0014C760(win);
            func_0014C6B0(win, "アンフォーマットできませんでした。");
            func_0014C7A0(win);
        }
    }
    func_0014C610(win);
}

/* Fill the card with one junk file. */
void func_001606A8(void)
{
    int type, free;
    int win;

    if (func_001603F8("ゴミファイルを作成します。\nよろしいですか？") != 0)
        return;
    win = func_0014C5D0(0x4000, 400, 20, 1, -1);
    func_0014C6B0(win, "メモリーカードをチェック中…");
    hhTaskTrans();
    if (func_001410F0(&type, NULL, NULL) < -2) {
        func_0014C760(win);
        func_0014C6B0(win, "メモリーカードを検出できません。");
        func_0014C7A0(win);
    } else {
        func_0014C760(win);
        func_0014C6B0(win, "ゴミファイル作成中…");
        hhTaskTrans();
        func_00140E20("/BISLPM_99999/BISLPM_99999");
        func_00141218("/BISLPM_99999");
        func_001410F0(NULL, &free, NULL);
        if (func_001412A0("/BISLPM_99999/BISLPM_99999", 0x202) >= 0) {
            func_00141648((void *)0x80000000, free << 10);
            func_00140EA8();
            func_00140D80();
        }
    }
    func_0014C610(win);
}

void func_001607E0(void)
{
    int sel = 0;
    int menu;

    while (1) {
        menu = func_0014DAB0(40, 64, 11, 2, -1);
        func_0014DCB0(menu, "メモリーカード差込口１");
        func_0014DCB0(menu, "メモリーカード差込口２");
        sel = func_0014DDF8(menu, sel);
        func_0014DC50(menu);
        if (sel < 0)
            break;
        func_00140B20(sel);
        while (1) {
            menu = func_0014DAB0(40, 40, 10, 4, -1);
            func_0014DCB0(menu, "メモリーカード閲覧");
            func_0014DCB0(menu, "フォーマット");
            func_0014DCB0(menu, "アンフォーマット");
            func_0014DCB0(menu, "ゴミファイルの作成");
            sel = func_0014DDF8(menu, 0);
            func_0014DC50(menu);
            if (sel < 0)
                break;
            switch (sel) {
            case 0:
                func_00160340();
                break;
            case 1:
                func_00160468();
                break;
            case 2:
                func_00160588();
                break;
            case 3:
                func_001606A8();
                break;
            }
        }
    }
}

void func_00160990(void) {
}

void func_00160998(void) {
}

#ifdef EVA2_DESKTOP
extern int desktop_word_wrap;

/* The lines a translated choice takes, broken between words as in hhtext.c. */
static int desktop_choice_lines(const char *s)
{
    int lines = 1, x = 0, w;

    while (*s != 0) {
        if (*s == '%') {                                        /* %8p: a colour */
            do
                s++;
            while (*s >= '0' && *s <= '9');
            if (*s != 0)
                s++;
        } else if (*s == '\n') {
            if (*++s != 0)
                lines++;
            x = 0;
        } else if (*s == ' ') {
            x++;
            s++;
        } else {
            for (w = 0; *s != 0 && *s != '\n' && *s != ' ' && *s != '%'; s++)
                w++;
            if (x > 0 && x + w > 16) {
                lines++;
                x = 0;
            }
            x += w;
        }
    }
    return lines;
}
#endif

/* A one-line choice text is moved down half a cell. */
int func_001609A0(const char *s)
{
    char *nl = func_001BE404(s, '\n');

#ifdef EVA2_DESKTOP
    if (desktop_word_wrap)
        return desktop_choice_lines(s) == 1 ? func_00147C90() / 2 : 0;
#endif
    if (nl == NULL) {
        if (func_001BE7EC(s) <= 16)
            goto half;
    } else {
        if (nl[1] == 0) {
        half:
            return func_00147C90() / 2;
        }
    }
    return 0;
}

void func_00160A10(void)
{
    func_001BD148(&choice, 0, sizeof(Choice));
}

void func_00160A38(void)
{
    func_001614C8();
}

void func_00160A50(void)
{
    int i;

    if (choice.cur != NULL) {
        for (i = 0; i < 4; i++) {
            func_0014D128(choice.cur->text[i]);
            func_0014B410(choice.cur->spr[i]);
        }
    }
}

void func_00160AC8(void)
{
    int i;

    if (choice.cur != NULL) {
        for (i = 0; i < 4; i++) {
            func_0014D170(choice.cur->text[i]);
            func_0014B458(choice.cur->spr[i]);
        }
    }
}

#ifdef EVA2_DESKTOP
/* The choice under the pointer is highlighted, and the others get darker. */
static struct {
    int cur, back;                  /* -1: none */
    int swap;                       /* Cross confirms: the right and the bottom choice change places */
    int level[4];                   /* brightness, 128 full */
} pick;

void desktop_choice_back(int slot) { pick.back = slot; }

/* Where the choice of a slot stands */
static int desktop_place(int slot) { return pick.swap && (slot == 0 || slot == 1) ? 1 - slot : slot; }

/* The symbols of the buttons, for the player's controller or keyboard. d: how far out they are while they open */
static void desktop_pick_symbol(int i, int d, int alpha)
{
    static const short x[4] = { 282, 257, 231, 257 }, y[4] = { 224, 249, 224, 198 };
    static const signed char dx[4] = { 1, 0, -1, 0 }, dy[4] = { 0, 1, 0, -1 };

    desktop_arrow(i, x[i] + dx[i] * d, y[i] + dy[i] * d, alpha);
}

static void desktop_pick_symbols(int d, int fade, int chosen)
{
    int i, alpha;

    for (i = 0; i < 4; i++) {
        alpha = choice.cur->used[i] ? fade < pick.level[i] ? fade : pick.level[i] : d && fade < 64 ? fade : d ? 64 : fade / 2;
        if (i == chosen)                                        /* it goes last */
            alpha = 128;
        desktop_pick_symbol(i, d, alpha);
    }
}

static int desktop_pick_used(int slot)
{
    return choice.cur->used[slot] == CHOICE_SLOT_USED;
}

/* A choice made with the mouse or the keyboard: its slot, CHOICE_LEAVE, or -1. Each direction takes
 * the choice that lies there. Confirm is the one under the pointer, or else the one of Circle. */
static int desktop_pick(void)
{
    static const struct { short x, y; } box[4] = { { 303, 195 }, { 160, 290 }, { 17, 195 }, { 160, 101 } };
    static const short way[4] = { 0x2000, 0x4000, 0x8000, 0x1000 };
    int keys = desktop_choice();
    int i, hot, over = -1, made = -1;

    for (i = 0; i < 4; i++) {
        if (keys & way[i])
            made = i;
    }
    if (keys & 0x20)
        made = pick.cur >= 0 ? pick.cur : desktop_place(0);
    for (i = 0; i < 4; i++) {
        if (!desktop_pick_used(i))
            continue;
        hot = desktop_hot(HOT_BUBBLE, 0, box[i].x, box[i].y, 192, 57);
        if (hot)
            over = i;
        if (hot == 2)
            made = i;
    }
    if (over != pick.cur && over >= 0)
        func_0010FBB0(0x3F);
    pick.cur = over;
    if (keys & 0x40) {
        if (pick.back >= 0)
            made = desktop_place(pick.back);
        else
            func_0010FBB0(0x3E);
    }
    for (i = 0; i < 4; i++) {
        int to = pick.cur < 0 || pick.cur == i ? 128 : 72;

        pick.level[i] += to > pick.level[i] ? 14 : to < pick.level[i] ? -14 : 0;
        if (pick.level[i] > 128)
            pick.level[i] = 128;
        if (pick.level[i] < 72)
            pick.level[i] = 72;
        if (desktop_pick_used(i)) {
            func_0014B6C8(choice.cur->spr[i], pick.level[i]);
            func_0014D358(choice.cur->text[i], pick.level[i]);
        }
    }
    desktop_pick_symbols(0, 128, -1);
    return made;
}
#endif

/* Open: the arrows slide in from the centre and fade up. */
void func_00160B40(void)
{
    int x[4], y[4];
    int w[4], h[4];
    int i, j, d, e, fade, early;

    if (choice.cur == NULL)
        return;
    for (i = 0; i < 4; i++) {
        w[i] = func_0014B9D8(choice.cur->spr[i]);
        h[i] = func_0014BA18(choice.cur->spr[i]);
        func_0014B410(choice.cur->spr[i]);
        func_0014D128(choice.cur->text[i]);
    }
    x[0] = 256;
    y[0] = (448 - h[0]) / 2;
    x[1] = (512 - w[1]) / 2;
    y[1] = 224;
    x[2] = 256 - w[2];
    y[2] = (448 - h[2]) / 2;
    x[3] = (512 - w[3]) / 2;
    y[3] = 224 - h[3];
    func_0010FBB0(0x3C);
    func_0016D9C0();
    for (i = 1; i < 9; i++) {
        d = 68 - i * 8;
        early = i < 5;
        func_0014B5A0(choice.cur->spr[0], x[0] + d, y[0]);
        e = i * 8 - 68;
        fade = i * 16;
        func_0014B5A0(choice.cur->spr[1], x[1], y[1] + d);
        func_0014B5A0(choice.cur->spr[2], x[2] + e, y[2]);
        func_0014B5A0(choice.cur->spr[3], x[3], y[3] + e);
        func_0014CEB8(choice.cur->text[0], x[0] + D_001DCCA8[0] + d, y[0] + D_001DCCB0[0] + choice.cur->dy[0]);
        func_0014CEB8(choice.cur->text[1], x[1] + D_001DCCA8[1], y[1] + D_001DCCB0[1] + d + choice.cur->dy[1]);
        func_0014CEB8(choice.cur->text[2], x[2] + D_001DCCA8[2] + e, y[2] + D_001DCCB0[2] + choice.cur->dy[2]);
        func_0014CEB8(choice.cur->text[3], x[3] + D_001DCCA8[3], y[3] + D_001DCCB0[3] + e + choice.cur->dy[3]);
        for (j = 0; j < 4; j++) {
            if (early || choice.cur->used[j]) {
                func_0014B6C8(choice.cur->spr[j], fade);
                func_0014D358(choice.cur->text[j], fade);
            }
        }
        func_0016D9F0(i, 8);
#ifdef EVA2_DESKTOP
        desktop_choice();
        desktop_pick_symbols(d - 4, fade, -1);
#endif
        hhTaskTrans();
    }
#ifdef EVA2_DESKTOP
    desktop_choice();
    desktop_pick_symbols(0, 128, -1);
#endif
    hhTaskTrans();
}

/* Close: fade out the others, then the chosen one. */
void func_00160EA8(void)
{
    int i, j, v;

    if (choice.cur != NULL) {
        for (i = 0; i < 17; i++) {
            for (j = 0; j < 4; j++) {
                if (j != choice.cur->sel) {
                    v = !choice.cur->used[j] ? 64 - i * 4 : 128 - i * 8;
#ifdef EVA2_DESKTOP
                    if (choice.cur->used[j] && v > pick.level[j])
                        v = pick.level[j];
#endif
                    func_0014B6C8(choice.cur->spr[j], v);
                    func_0014D358(choice.cur->text[j], v);
                }
            }
            func_0016D9F0(16 - i, 16);
#ifdef EVA2_DESKTOP
            desktop_choice();
            desktop_pick_symbols(0, 128 - i * 8, choice.cur->sel);
#endif
            hhTaskTrans();
        }
        func_0016D9D8();
        hhTaskSleep(8);
        if (choice.cur->sel >= 0) {
            v = 128;
            for (i = 16; i >= 0; i--) {
                func_0014B6C8(choice.cur->spr[choice.cur->sel], v);
                func_0014D358(choice.cur->text[choice.cur->sel], v);
#ifdef EVA2_DESKTOP
                desktop_pick_symbol(choice.cur->sel, 0, v);
#endif
                v -= 8;
                hhTaskTrans();
            }
            hhTaskTrans();
        }
    }
}

void func_00161070(void)
{
    int i;

    if (choice.cur != NULL)
        return;
    func_001BD148(&choice.w, 0, sizeof(ChoiceWork));
    choice.cur = &choice.w;
    choice.w.sound = 1;
#ifdef EVA2_DESKTOP
    pick.cur = pick.back = -1;
    pick.swap = (D_001DCCC8[0] & 0x40) != 0;    /* set by input.c */
    pick.level[0] = pick.level[1] = pick.level[2] = pick.level[3] = 128;
#endif
    for (i = 0; i < 4; i++) {
        ChoiceWork *work = choice.cur;
        int spr;

        work->used[i] = CHOICE_SLOT_EMPTY;
        spr = D_001DCCB8[i];
        choice.cur->spr[i] = func_0014B898(spr, 0, 0, 31);
        choice.cur->text[i] = func_0014CFB0(0, 0, 8, 2, 30);
        func_0014D498(choice.cur->text[i], 2);
        func_0014D170(choice.cur->text[i]);
    }
}

int func_00161178(int slot, const char *text)
{
    return func_00161198(slot, slot, text);
}

/* Put `text` on a direction (-1: the first free one in preference order); choosing it
 * returns `value` (-1: the slot). */
int func_00161198(int slot, int value, const char *text)
{
    int i;
#ifdef EVA2_DESKTOP
    int chosen;
#endif

    if (choice.cur == NULL || text == NULL)
        return slot;
    if (slot == -1) {
        for (i = 0; i < 4; i++) {
#ifdef EVA2_DESKTOP
            if (choice.cur->used[desktop_place(D_001DCC98[i])] == 0) {
#else
            if (choice.cur->used[D_001DCC98[i]] == 0) {
#endif
                slot = D_001DCC98[i];
                break;
            }
        }
    }
    if (value == -1)
        value = slot;
#ifdef EVA2_DESKTOP
    chosen = slot;
    slot = desktop_place(slot);
#endif
    if (slot != -1) {
        choice.cur->used[slot] = CHOICE_SLOT_USED;
        choice.cur->value[slot] = value;
        choice.cur->dy[slot] = func_001609A0(text);
        func_0014D1B8(choice.cur->text[slot]);
        func_0014D1F8(choice.cur->text[slot], text);
    }
#ifdef EVA2_DESKTOP
    slot = chosen;
#endif
    return slot;
}

int func_001612D8(int slot, const char *fmt, ...)
{
    char buf[64];
    hh_va_list ap;

    __builtin_stdarg_start(ap, fmt);
    func_001C0FC8(buf, fmt, ap);
    return func_00161178(slot, buf);
}

/* Wait for a direction button on a used slot; returns its value. */
int func_00161348(void)
{
    int value = -1;
    int i;
#ifdef EVA2_DESKTOP
    int made;
#endif

    if (choice.cur != NULL) {
        choice.cur->done = 0;
        if (choice.cur->sound)
            func_00169AC0(0x47, 0x60);
        func_00160B40();
        while (choice.cur->done == 0) {
            hhTaskTrans();
            if (choice.cur->done) {
                choice.cur->sel = -1;
                func_0010FBB0(0x3E);
                break;
            }
#ifdef EVA2_DESKTOP
            made = desktop_pick();
            if (made == CHOICE_LEAVE) {
                choice.cur->done = 1;
                choice.cur->sel = -1;
                func_0010FBB0(0x3E);
                break;
            }
#endif
            for (i = 0; i < 4; i++) {
#ifdef EVA2_DESKTOP
                if ((PAD_TRG & D_001DCCC8[i]) || made == i) {
#else
                if (PAD_TRG & D_001DCCC8[i]) {
#endif
                    if (choice.cur->used[i] == 1) {
                        choice.cur->done = 1;
                        choice.cur->sel = i;
                        value = choice.cur->value[i];
                        func_0010FBB0(0x3D);
                    } else {
                        func_0010FBB0(0x3E);
                    }
                    break;
                }
            }
        }
        if (choice.cur->sound) {
            func_00169B08(0x47, 0x28, 0x60, 0);
            func_00160EA8();
            func_00169B98(0x47);
        } else {
            func_00160EA8();
        }
    }
    return value;
}

void func_001614C8(void)
{
    int i;

    if (choice.cur != NULL) {
        for (i = 0; i < 4; i++) {
            func_0014D0A0(choice.cur->text[i]);
            func_0014B988(choice.cur->spr[i]);
        }
        choice.cur = NULL;
    }
}

void func_00161558(void)
{
    if (choice.cur != NULL)
        choice.cur->done = 1;
}

void func_00161578(void)
{
    if (choice.cur != NULL)
        choice.cur->sound = 1;
}

void func_00161598(void)
{
    if (choice.cur != NULL)
        choice.cur->sound = 0;
}

/* Show up to four texts (NULL: unused) and return the chosen slot. */
int func_001615B0(const char **texts)
{
    int i, r;

    func_00161070();
    for (i = 0; i < 4; i++) {
        if (texts[i] != NULL)
            func_00161178(i, texts[i]);
    }
    r = func_00161348();
    func_001614C8();
    return r;
}

/* Is the slot free (-1: is any slot free)? */
int func_00161628(unsigned int slot)
{
    int i;

    if (slot < 4)
#ifdef EVA2_DESKTOP
        return choice.cur->used[desktop_place(slot)] == 0;
#else
        return choice.cur->used[slot] == 0;
#endif
    if (slot == -1) {
        for (i = 0; i < 4; i++) {
            if (choice.cur->used[i] == 0)
                return 1;
        }
    }
    return 0;
}

void func_001616A8(void)
{
    func_001BD148(&D_0031BC60, 0, sizeof(Unk0031BC60));
    D_0031BC60.a = -1;
    D_0031BC60.b = -1;
    D_0031BC60.c = -1;
}

int func_001616F0(int n)
{
    int r = 0;

    if (func_0017C548(3) == 0 && n > 0)
        r = func_00182FC0(n);
    return r;
}

int func_00161748(int n)
{
    if (func_0017C548(3) == 0 && n > 0)
        return 1;
    return 0;
}
