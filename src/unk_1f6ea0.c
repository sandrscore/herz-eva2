/* Event test menus: run an event, an ending, an appearance or a battle with chosen settings,
 * and adjust characters (mystery level, skills, AT, appearance, flags). */
#include "common.h"

#ifndef NULL
#define NULL 0
#endif

typedef struct DbgItem {
    int id;
    const char *name;
} DbgItem;
typedef struct DbgNames5 { const char *s[5]; } DbgNames5;     /* word-aligned copy */
typedef struct DbgNames3 { const char *s[3]; } DbgNames3;

/* An event start block (see evseq.c), as the tests fill it in. */
typedef struct DbgEvent {
    int type;                       /* +0x00 */
    int id;                         /* +0x04 */
    int unk8;
    void *work;                     /* +0x0C */
    int partner;                    /* +0x10 */
    int pilot;                      /* +0x14 */
    int uid;                        /* +0x18 */
    int unk1C;
    int i20;                        /* +0x20 */
    int unk24[2];
    int place;                      /* +0x2C */
    int unk30;
    int name34;                     /* +0x34 */
    int name38;                     /* +0x38 */
    int unk3C[3];
    int (*check)(int id);           /* +0x48 battle result test */
    void (*func4C)(void);           /* +0x4C */
    int unk50[2];
    int tod;                        /* +0x58 time of day */
    int unk5C[6];
} DbgEvent;

typedef struct EvResult {
    int action;                     /* +0x00 */
    int unk4[6];
} EvResult;
typedef struct GmDate { int year, month, day, hour, min, wday; } GmDate;

extern int D_001D2980;                                          /* event run mode */
extern DbgItem D_001D2988[3];                                   /* run modes */
extern DbgItem D_001D2D10[2];                                   /* state flags */
extern DbgItem D_001D2D20[4];                                   /* game flags */
extern const char *D_001D2D40[];                                /* AT test items */
extern const signed char D_001F77D8[4][3];                      /* hour, minute, time of day */
extern DbgNames5 D_001F7938;
extern DbgNames3 D_001F7CC8;                                    /* ending option names */
extern DbgItem D_001D29A0[93];                                  /* events */
extern DbgItem D_001D2C88[15];                                  /* places */
extern DbgItem D_001D2D58[15];                                  /* endings */
extern const char *D_001D2D00[4];                               /* time of day names */
extern const char D_001F7F70[];                                 /* "%s" (first used by the guarded appearance test) */
extern int D_001D2DD0;
extern DbgItem D_001D2DD8[14];                                  /* appearance events */
extern DbgItem D_001D2E48[8];                                   /* appearance positions */
extern DbgItem D_001D2E88[16];
extern DbgItem D_001D2F08[4];
extern DbgItem D_001D2F28[16];                                  /* battle events */
extern DbgItem D_001D2FA8[6];                                   /* battle results */
extern DbgItem D_001D2FD8[7];                                   /* units */
extern DbgItem D_001D3020[70];                                  /* battle sync events */
extern DbgItem D_001D3250[12];                                  /* opening events */                                          /* ending option bits */
extern int D_001D3010[3];                                       /* chosen battle results */                                    /* appearance state names */

extern int func_0010CC00(int n);                                /* random below n */
extern int func_0014C5D0(int x, int y, int cols, int rows, int prio); /* window create */
extern void func_0014C610(int win);                             /* window delete */
extern void func_0014C6B0(int win, const char *fmt, ...);       /* window printf */
extern void func_0014C760(int win);                             /* window clear */
extern int func_0014DAB0(int x, int y, int cols, int rows, int color); /* menu create */
extern void func_0014DC50(int menu);                            /* menu delete */
extern void func_0014DCB0(int menu, const char *s);             /* menu item add */
extern void func_0014DD50(int menu, const char *fmt, ...);      /* menu item add (printf) */
extern int func_0014DDF8(int menu, int start);                  /* menu run: item or < 0 */
extern void func_0014E3C0(int menu);                            /* clear items */
extern int func_0014F9D8(int x, int y, int value, int min, int max, int prio, void (*func)(int, void *), void *arg);
extern int func_00152BC8(int cid);                              /* AT */
extern void func_00152ED8(int cid);
extern int func_00153A88(int cid);                              /* AT divisor */
extern void func_00153BA0(int cid, int v);
extern void *func_001579A8(int cid, unsigned int time, unsigned char sub, int who, int what,
                           unsigned short tag, unsigned char kind, int power);
extern int func_0015B628(const char **names, int x, int y, int start);
extern void func_00159D30(int cid, const char *who);
extern void func_00159D40(const char *name);
extern void func_0015AE90(GmDate *d);                           /* clock read */
extern void func_0015AEC0(GmDate *d);                           /* clock set */
extern int func_0015CA18(void);
extern void func_0015CA28(int v);
extern void func_00164C18(int id, int v);                       /* game flag set */
extern int func_00164CA0(int id);                               /* game flag */
extern int func_001655D8(int id);
extern void func_001655F0(int id);
extern void func_00165610(int id);
extern int func_00165A38(int cid, int k);                       /* battle skill */
extern void func_00165A88(int cid, int k, int v);
extern int func_00166B80(int cid);                              /* appearance state */
extern void func_00166BA0(int cid, int v);
extern int func_00167140(int cid, int k);                       /* mystery element */
extern void func_00167170(int cid, int k, int v);
extern int func_001672B0(int cid);                              /* mystery level */
extern const char *func_001697A8(int cid);                      /* character name */
extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern void func_0010F818(int bank);
extern void func_0010FA30(void);
extern void func_00110708(void);
extern void func_00110848(void);
extern void func_0014A910(void);
extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern int func_00159D20(void);                                 /* the stat player */
extern int func_0015C590(void);
extern void func_0015CF78(int v);
extern void func_0015CFA0(int v);
extern void func_00169BE0(const char *by, int id, int time);
extern int func_0016FE28(DbgEvent *ev, EvResult *res, int flags); /* run an event */
extern int func_00180038(DbgEvent *ev, EvResult *res);          /* ending check */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_001BE7EC(const char *s);                        /* strlen */
extern void func_0014DCE0(int menu, int value, const char *s);  /* menu item with a value */

int func_00104008(DbgItem *t, int n, int id);                   /* index of id, 0 when missing */
int func_00104050(DbgItem *t, int n, int id, int num);          /* pick from a table */
void func_001020A0(void);
void func_00103F48(DbgItem *t, int n, int *cols, int *rows);
void func_001021C0(int cid, int level);
int func_00102290(int cid, int def);
void func_00102338(void);
void func_00102468(int cid);
void func_00102040(void);
void func_00101C98(void);
void func_00101DD0(int cid);
int func_00102E48(void);
int func_00103420(int id);
void func_00103880(void);
int func_00101B80(void);
void func_00101B90(void);
const char *func_00101BD0(void);
int func_00101C18(int n);

/* An unreferenced "nothing" string after the header block. */
__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.align 3\n.asciz \"何もない\"\n# EVA2-ASM-END\n");


/* Event test setup: every character appears, then the debug save loads. */
void func_00101B28(void)
{
    int cid;

    func_00159D30(1, "event_test_dummy_init");
    for (cid = 1; cid < 17; cid++)
        func_00166BA0(cid, 1);
    func_00159D40("game/s001.dat");
}

int func_00101B80(void)
{
    return D_001D2980;
}

/* Picks how events run (internal only, conversation extraction, normal). */
void func_00101B90(void)
{
    D_001D2980 = func_00104050(D_001D2988, 3, D_001D2980, 1);
}

const char *func_00101BD0(void)
{
    return D_001D2988[func_00104008(D_001D2988, 3, D_001D2980)].name;
}

/* Steps the clock to the next time of day; returns its index. */
int func_00101C18(int n)
{
    GmDate d;

    n = (n + 1) % 4;
    func_0015AE90(&d);
    d.hour = D_001F77D8[n][0];
    d.min = D_001F77D8[n][1];
    func_0015AEC0(&d);
    return n;
}

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F6F90);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F6FA0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F6FB0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F6FC0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F6FD8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F6FF0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7018);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7040);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7050);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7060);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7080);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7098);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F70B0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F70C8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F70E0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F70F8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7110);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7128);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7140);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7158);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7170);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7188);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F71A0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F71B0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F71C0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F71D8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F71F0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7200);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7210);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7220);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7230);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7240);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7258);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7270);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7288);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F72A0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F72B0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F72C8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F72E8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7308);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7328);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7338);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7340);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7348);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7350);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7358);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7360);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7368);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7370);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7378);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7388);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7390);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7398);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F73A0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F73A8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F73C8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F73E8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F73F8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7400);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7418);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7430);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7440);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7450);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7458);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7468);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7478);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7498);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F74A0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F74B8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F74D0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F74E8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7500);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7518);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7528);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7540);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7558);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7570);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7588);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F75A0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F75B0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F75C8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F75D0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F75E0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F75F0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7608);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7618);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7628);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7640);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7658);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7668);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7680);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7690);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7698);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F76B8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F76C8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F76D8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F76E8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F76F8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7708);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7718);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7728);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7738);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7748);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7758);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7768);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7778);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7788);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7798);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F77A8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F77B8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F77C8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F77D8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F77E8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F77F0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F77F8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7800);

/* Toggles the two state flags in D_001D2D10. */
void func_00101C98(void)
{
    char buf[0x30];
    int menu, sel, i, id;

    sel = 0;
    menu = func_0014DAB0(0x4000, 0x4000, 12, 2, -1);
    for (;;) {
        func_0014E3C0(menu);
        for (i = 0; i < 2; i++) {
            func_001BE248(buf, "%-20s　%s", D_001D2D10[i].name, func_001655D8(D_001D2D10[i].id) ? "○" : "×");
            func_0014DCB0(menu, buf);
        }
        sel = func_0014DDF8(menu, sel);
        if (sel < 0)
            break;
        id = D_001D2D10[sel].id;
        if (func_001655D8(id))
            func_00165610(id);
        else
            func_001655F0(id);
    }
    func_0014DC50(menu);
}

/* Character adjustments. */
void func_00101DD0(int cid)
{
    int menu, sel, c, v;

    sel = 0;
    for (;;) {
        menu = func_0014DAB0(0x4000, 0x4000, 10, 7, -1);
        func_0014DD50(menu, "謎レベル調整");
        func_0014DD50(menu, "戦闘技能調整");
        func_0014DD50(menu, "ＡＴ値調整");
        func_0014DD50(menu, "登場と退場");
        func_0014DD50(menu, "フラグ調整");
        func_0014DD50(menu, "対人防衛能力");
        func_0014DD50(menu, "起動済みイベント");
        sel = func_0014DDF8(menu, sel);
        func_0014DC50(menu);
        if (sel < 0)
            return;
        switch (sel) {
        case 0:
            c = func_00102290(cid, -1);
            if (c != -1) {
                v = func_0014F9D8(0x4000, 0x4000, func_001672B0(c), 0, 72, 1, NULL, NULL);
                if (v != -1)
                    func_001021C0(c, v);
            }
            break;
        case 1:
            c = func_00102290(cid, -1);
            if (c != -1) {
                v = func_0014F9D8(0x4000, 0x4000, func_00165A38(c, 4), 0, 99, 1, NULL, NULL);
                if (v != -1)
                    func_00165A88(c, 4, v);
            }
            break;
        case 2:
            c = func_00102290(cid, -1);
            if (c != -1)
                func_00102468(c);
            break;
        case 3:
            func_00102338();
            break;
        case 4:
            func_001020A0();
            break;
        case 5:
            func_00102040();
            break;
        case 6:
            func_00101C98();
            break;
        }
    }
}

void func_00102040(void)
{
    int v;

    v = func_0014F9D8(0x4000, 0x4000, func_0015CA18(), 0, 200, 1, NULL, NULL);
    if (v != -1)
        func_0015CA28(v);
}

/* Toggles the four game flags in D_001D2D20. */
void func_001020A0(void)
{
    char buf[0x30];
    int menu, sel, i, id;

    sel = 0;
    menu = func_0014DAB0(0x4000, 0x4000, 12, 4, -1);
    for (;;) {
        func_0014E3C0(menu);
        for (i = 0; i < 4; i++) {
            func_001BE248(buf, "%-20s　%s", D_001D2D20[i].name, func_00164CA0(D_001D2D20[i].id) ? "○" : "×");
            func_0014DCB0(menu, buf);
        }
        sel = func_0014DDF8(menu, sel);
        if (sel < 0)
            break;
        id = D_001D2D20[sel].id;
        func_00164C18(id, func_00164CA0(id) == 0);
    }
    func_0014DC50(menu);
}

/* Moves a character's mystery level to the given value, one random element at a time. */
void func_001021C0(int cid, int level)
{
    int diff, n, i, k, v;

    diff = level - func_001672B0(cid);
    n = diff < 0 ? -diff : diff;
    for (i = 0; i < n; i++) {
        if (diff > 0) {
            do {
                k = func_0010CC00(24) + 1;
                v = func_00167140(cid, k);
            } while (v >= 3);
            v++;
        } else {
            do {
                k = func_0010CC00(24) + 1;
                v = func_00167140(cid, k);
            } while (v <= 0);
            v--;
        }
        func_00167170(cid, k, v);
    }
}

/* Picks a character; returns def when cancelled. */
int func_00102290(int cid, int def)
{
    int menu, i, sel;

    menu = func_0014DAB0(0x4000, 0x4000, 4, 8, -1);
    for (i = 0; i < 16;)
        func_0014DCB0(menu, func_001697A8(++i));
    sel = func_0014DDF8(menu, cid - 1);
    func_0014DC50(menu);
    return sel < 0 ? def : sel + 1;
}

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F78C0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F78D0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F78E8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7900);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7910);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7918);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7928);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7930);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7938);

#ifdef NON_MATCHING /* the loop counter and the name result swap s0/s1 */
/* Character appearance states (waiting, appeared, suspended, left, dead). */
void func_00102338(void)
{
    DbgNames5 names = D_001F7938;
    int menu, sel, i, c, s;

    sel = 0;
    menu = func_0014DAB0(0x4000, 0x4000, 9, 16, -1);
    for (;;) {
        func_0014E3C0(menu);
        for (i = 0; i < 16;) {
            i++;
            func_0014DD50(menu, "%8s：%s", func_001697A8(i), names.s[func_00166B80(i)]);
        }
        sel = func_0014DDF8(menu, sel);
        if (sel < 0)
            break;
        c = sel + 1;
        s = func_00166B80(c);
        func_00166BA0(c, s != 4 ? s + 1 : 0);
    }
    func_0014DC50(menu);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_1f6ea0", func_00102338);
#endif

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7958);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7968);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7978);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7988);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7998);

/* AT test: raises or lowers a character's AT through the battle message queue. */
void func_00102468(int cid)
{
    int at, div, w0, w1, sel, no, t, v;

    sel = 0;
    at = func_00152BC8(cid);
    div = func_00153A88(cid);
    w0 = func_0014C5D0(0x4000, 0x40, 16, 1, -1);
    w1 = func_0014C5D0(0x4000, 0x60, 16, 1, -1);
    func_0014C6B0(w0, "初期値：ＡＴ＝%3d 除数＝%5d", at, div);
    do {
        func_0014C760(w1);
        func_0014C6B0(w1, "現在値：ＡＴ＝%3d 除数＝%5d", func_00152BC8(cid), func_00153A88(cid));
        sel = func_0015B628(D_001D2D40, 0x4000, 0x4000, sel);
        no = func_0010CC00(23) + 1;
        t = func_0010CC00(900);
        switch (sel) {
        case 0:
            func_001579A8(cid, -1, no, 1 << cid, 0x1FFFE, t, 0x3A, 50);
            break;
        case 1:
            func_001579A8(cid, -1, no, 1 << cid, 0x1FFFE, t, 0x3B, 50);
            break;
        case 2:
            func_001579A8(cid, -1, no, 1 << cid, 0x1FFFE, t, 0x3A, 1500);
            break;
        case 3:
            func_001579A8(cid, -1, no, 1 << cid, 0x1FFFE, t, 0x3B, 1500);
            break;
        case 4:
            v = func_0014F9D8(0x4000, 0x4000, func_00153A88(cid), 0, 5000, 3, NULL, NULL);
            if (v > 0)
                func_00153BA0(cid, v);
            break;
        }
        func_00152ED8(cid);
    } while (sel != -1);
    func_0014C610(w1);
    func_0014C610(w0);
}

__asm__(".align 3"); /* old-as bug: the jump table lui below was assembled as lw */

/* Event test: pick an event, a player, the time of day and character values, then run it. */
void func_001026C8(void)
{
    DbgEvent ev;
    char work[0x4C];
    EvResult res;
    GmDate date;
    int saved, cid, menu, sel, id, n, tod, i;

    sel = 0;
    id = 1;
    saved = func_00159D20();
    cid = func_00159D20();
    func_0015AE90(&date);
    tod = func_00101C18(-1);
    func_001BD148(&ev, 0, sizeof(ev));
    func_001BD148(work, 0, sizeof(work));
    func_001BD148(&res, 0, sizeof(res));
    ev.work = work;
    func_00169BE0("dummyEventTest", 4, 1);
restart:
    func_00110848();
    func_00110708();
menu_new:
    menu = func_0014DAB0(0x4000, 0x4000, 22, 9, -1);
refill:
    func_0014A910();
    n = 0;
    for (i = 0; i < 93; i++) {
        if (D_001D29A0[i].id == id) {
            n = i;
            break;
        }
    }
    func_0014E3C0(menu);
    func_0014DD50(menu, "実行");
    func_0014DD50(menu, "イベント：%s", D_001D29A0[n].name);
    func_0014DD50(menu, "プレーヤ：%s", func_001697A8(cid));
    func_0014DD50(menu, "謎レベル調整：%3d", func_001672B0(cid));
    func_0014DD50(menu, "戦闘技能調整：%3d", func_00165A38(cid, 4));
    func_0014DD50(menu, "ＡＴ値変更　：%3d", func_00152BC8(cid));
    func_0014DD50(menu, "環境設定");
    func_0014DD50(menu, "時間帯　：%s", D_001D2D00[tod]);
    func_0014DD50(menu, "実行方法：%s", func_00101BD0());
    sel = func_0014DDF8(menu, sel);
    switch (sel) {
    case 1:
        id = func_00104050(D_001D29A0, 93, id, 1);
        goto refill;
    case 2:
        cid = func_00102290(cid, cid);
        goto refill;
    case 3:
        n = func_0014F9D8(0x4000, 0x4000, func_001672B0(cid), 0, 72, 1, NULL, NULL);
        if (n != -1)
            func_001021C0(cid, n);
        goto refill;
    case 4:
        n = func_0014F9D8(0x4000, 0x4000, func_00165A38(cid, 4), 0, 99, 1, NULL, NULL);
        if (n != -1)
            func_00165A88(cid, 4, n);
        goto refill;
    case 5:
        func_00102468(cid);
        goto refill;
    case 8:
        func_00101B90();
        goto refill;
    case 7:
        tod = func_00101C18(tod);
        goto refill;
    case 6:
        func_0014DC50(menu);
        func_00101DD0(cid);
        goto menu_new;
    case 0:
        func_00159D30(cid, "dummyEventTest");
        func_0014DC50(menu);
        if (id == 7 || (id == 8 || (id == 11 || id == 5))) {
            int p = func_00104050(D_001D2C88, 15, 3, 0);

            if (p == -1)
                p = 3;
            ev.place = p;
        }
        ev.id = id;
        ev.type = 0;
        ev.tod = D_001F77D8[tod][2];
        func_0014A910();
        func_0016FE28(&ev, &res, func_00101B80());
        func_0014A910();
        if (func_00180038(&ev, &res))
            func_001433A8("エンディング行き\n");
        func_001BD148(&res, 0, sizeof(res));
        goto restart;
    }
    func_0015AEC0(&date);
    func_0014DC50(menu);
    func_00159D30(saved, "dummyEventTest");
}

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7AF8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7B08);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7B18);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7B28);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7B38);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7B48);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7B58);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7B68);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7B78);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7B88);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7B98);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7BA8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7BB8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7BC8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7BD8);

/* Ending test. */
void func_00102B80(void)
{
    DbgEvent ev;
    char work[0x4C];
    EvResult res;
    int cid, menu, sel, ending, r;

    sel = 0;
    ending = 6;
    cid = func_00159D20();
    if (func_0015C590() == 2)
        func_0010FA30();
    while (1) {
        func_0014A910();
        menu = func_0014DAB0(0x4000, 0x4000, 14, 7, -1);
        func_0014E3C0(menu);
        func_0014DD50(menu, "使徒のリリス接触");
        func_0014DD50(menu, "劇場版敗北エンディング");
        func_0014DD50(menu, "父と子の和解エンディング");
        func_0014DD50(menu, "劇場版勝利エンディング");
        func_0014DD50(menu, "プレーヤ：%s", func_001697A8(cid));
        func_0014DD50(menu, "キャラ登場");
        func_0014DD50(menu, "実行方法：%s", func_00101BD0());
        sel = func_0014DDF8(menu, sel);
        func_0014DC50(menu);
        if (sel < 0)
            break;
        func_001BD148(&ev, 0, sizeof(ev));
        func_001BD148(work, 0, sizeof(work));
        func_001BD148(&res, 0, sizeof(res));
        ev.work = work;
        ev.type = 8;
        switch (sel) {
        case 0:
            ev.id = 1;
            ending = func_00104050(D_001D2D58, 15, ending, 0);
            if (ending == -1)
                continue;
            ev.uid = ending;
            break;
        case 1:
            ev.id = 2;
            if ((r = func_00102E48()) == -1)
                continue;
            ev.partner = r;
            break;
        case 2:
            ev.id = 3;
            break;
        case 3:
            ev.id = 4;
            if ((r = func_00102E48()) == -1)
                continue;
            ev.partner = r;
            break;
        case 4:
            cid = func_00102290(cid, cid);
            continue;
        case 5:
            func_00102338();
            continue;
        case 6:
            func_00101B90();
            continue;
        }
        func_00159D30(cid, "dummyEndingTest");
        func_0016FE28(&ev, &res, func_00101B80());
        func_001BD148(&res, 0, sizeof(res));
    }
    if (func_0015C590() == 2)
        func_0010F818(1);
}

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7C90);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7CA8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7CB8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7CC8);

/* Ending options (three switches); returns the partner value, or -1 when cancelled. */
int func_00102E48(void)
{
    DbgNames3 names = D_001F7CC8;
    char buf[0x50];
    int menu, sel, i, r;

    sel = 0;
    for (;;) {
        menu = func_0014DAB0(0x4000, 0x4000, 12, 4, -1);
        for (i = 0; i < 3; i++) {
            int on = D_001D2DD0 & (1 << i);

            func_001BE248(buf, "%-20s　%s", names.s[i], on ? "○" : "×");
            func_0014DCB0(menu, buf);
        }
        func_0014DCB0(menu, "開始");
        sel = func_0014DDF8(menu, sel);
        func_0014DC50(menu);
        if (sel < 0)
            return -1;
        if (sel == 3)
            break;
        D_001D2DD0 ^= 1 << sel;
    }
    func_00164C18(0xA18, D_001D2DD0 & 1);
    r = 0;
    if (D_001D2DD0 & 2)
        r = 15;
    if (D_001D2DD0 & 4)
        func_0015CF78(2);
    else
        func_0015CFA0(2);
    return r;
}

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7CE0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7CF8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7D10);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7D20);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7D30);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7D48);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7D60);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7D70);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7D88);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7D98);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7DA8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7DC8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7DD8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7DF0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7E00);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7E10);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7E20);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7E30);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7E40);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7E50);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7E60);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7E70);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7E80);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7E88);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7E90);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7E98);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7EA0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7EA8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7EB0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7EB8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7EC0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7EC8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7ED0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7ED8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7EE0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7EE8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7EF0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7EF8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7F00);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7F10);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7F30);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7F48);

#ifdef NON_MATCHING /* the run case's seven event stores are scheduled in another order */
/* Appearance test: place, event, the appearing pair and the time of day. */
void func_00102FF0(void)
{
    DbgEvent ev;
    char work[0x4C];
    EvResult res;
    GmDate date;
    int a, b, saved, cid, menu, sel, place, id, tod, n, m, r;

    sel = 0;
    id = 0;
    place = D_001D2C88[0].id;
    saved = func_00159D20();
    cid = func_00159D20();
    func_0015AE90(&date);
    tod = func_00101C18(-1);
    func_001BD148(&ev, 0, sizeof(ev));
    func_001BD148(work, 0, sizeof(work));
    func_001BD148(&res, 0, sizeof(res));
    a = 0;
    b = 0;
    ev.work = work;
    func_00110848();
    func_00110708();
    func_00169BE0("dummyAppearTest", 4, 1);
restart:
    func_0014A910();
    menu = func_0014DAB0(0x4000, 0x4000, 22, 7, -1);
refill:
    func_0014E3C0(menu);
    func_0014DD50(menu, "実行");
    func_0014DD50(menu, D_001F7F70, D_001D2C88[func_00104008(D_001D2C88, 15, place)].name);
    func_0014DD50(menu, "イベント：%s", D_001D2DD8[func_00104008(D_001D2DD8, 14, id)].name);
    func_0014DD50(menu, "登場位置：%s−%s", D_001D2E48[a].name, D_001D2E88[b].name);
    func_0014DD50(menu, "時間帯　：%s", D_001D2D00[tod]);
    func_0014DD50(menu, "キャラ登場設定");
    func_0014DD50(menu, "実行方法：%s", func_00101BD0());
ask:
    sel = func_0014DDF8(menu, sel);
    switch (sel) {
    case 2:
        id = func_00104050(D_001D2DD8, 14, id, 1);
        goto refill;
    case 1:
        n = func_00104050(D_001D2C88, 15, place, 0);
        if (n != -1)
            place = n;
        goto refill;
    case 4:
        tod = func_00101C18(tod);
        goto refill;
    case 5:
        func_00102338();
        goto ask;
    case 6:
        func_00101B90();
        goto ask;
    case 3:
        n = func_00104050(D_001D2E48, 8, a, 0);
        if (n == -1)
            goto refill;
        m = func_00104050(D_001D2E88, 16, b, 0);
        if (m == -1)
            goto refill;
        a = n;
        b = m;
        goto refill;
    case 0:
        r = 0;
        if (id == 3) {
            r = func_00104050(D_001D2F08, 4, 0, 0);
            if (r == -1)
                goto refill;
        }
        func_00159D30(cid, "dummyAppearTest");
        func_0014DC50(menu);
        ev.type = 6;
        ev.tod = D_001F77D8[tod][2];
        ev.name38 = b;
        ev.name34 = a;
        ev.partner = r;
        ev.place = place;
        ev.id = id;
        func_0016FE28(&ev, &res, func_00101B80());
        func_001BD148(&res, 0, sizeof(res));
        func_00110848();
        func_00110708();
        goto restart;
    }
    func_0015AEC0(&date);
    func_0014DC50(menu);
    func_00159D30(saved, "dummyAppearTest");
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_1f6ea0", func_00102FF0);
#endif

/* Battle callback: nonzero when id is one of the three chosen battle results. */
int func_00103420(int id)
{
    int i;

    for (i = 0; i < 3; i++)
        if (D_001D3010[i] == id)
            return 1;
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7F70);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7F78);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7F90);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", jtbl_001F7FA0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7FC0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7FC8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7FD0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F7FF8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8018);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8038);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8040);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8050);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8060);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8070);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8078);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8080);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8088);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8090);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8098);

/* Nonag (battle) test: place, battle event, result and the three participating units. */
void func_00103460(void)
{
    DbgEvent ev;
    char work[0x4C];
    EvResult res;
    int id, result, saved, cid, menu, sel, place, k, n;

    sel = 0;
    place = D_001D2C88[0].id;
    saved = func_00159D20();
    cid = func_00159D20();
    func_001BD148(&ev, 0, sizeof(ev));
    func_001BD148(work, 0, sizeof(work));
    id = 0;
    func_001BD148(&res, 0, sizeof(res));
    result = 6;
    ev.work = work;
    func_00110848();
    func_00110708();
    func_00169BE0("dummyNonagTest", 4, 1);
restart:
    func_0014A910();
    menu = func_0014DAB0(0x4000, 0x4000, 22, 8, -1);
refill:
    func_0014E3C0(menu);
    func_0014DD50(menu, "実行");
    func_0014DD50(menu, D_001F7F70, D_001D2C88[func_00104008(D_001D2C88, 15, place)].name);
    func_0014DD50(menu, "イベント：%s", D_001D2F28[func_00104008(D_001D2F28, 16, id)].name);
    func_0014DD50(menu, "戦闘結果：%s", D_001D2FA8[func_00104008(D_001D2FA8, 6, result)].name);
    func_0014DD50(menu, "参加機体：%s", D_001D2FD8[func_00104008(D_001D2FD8, 7, D_001D3010[0])].name);
    func_0014DD50(menu, "参加機体：%s", D_001D2FD8[func_00104008(D_001D2FD8, 7, D_001D3010[1])].name);
    func_0014DD50(menu, "参加機体：%s", D_001D2FD8[func_00104008(D_001D2FD8, 7, D_001D3010[2])].name);
    func_0014DD50(menu, "実行方法：%s", func_00101BD0());
    sel = func_0014DDF8(menu, sel);
    switch (sel) {
    case 2:
        id = func_00104050(D_001D2F28, 16, id, 1);
        goto refill;
    case 1:
        n = func_00104050(D_001D2C88, 15, place, 0);
        if (n != -1)
            place = n;
        goto refill;
    case 3:
        n = func_00104050(D_001D2FA8, 6, result, 0);
        if (n != -1)
            result = n;
        goto refill;
    case 4:
        k = 0;
        goto unit;
    case 5:
        k = 1;
        goto unit;
    case 6:
        k = 2;
    unit:
        n = func_00104050(D_001D2FD8, 7, D_001D3010[k], 0);
        if (n != -1)
            D_001D3010[k] = n;
        goto refill;
    case 7:
        func_00101B90();
        goto refill;
    case 0:
        func_00159D30(cid, "dummyNonagTest");
        func_0014DC50(menu);
        ev.type = 5;
        ev.check = func_00103420;
        ev.id = id;
        ev.place = place;
        ev.partner = result;
        func_0016FE28(&ev, &res, func_00101B80());
        func_001BD148(&res, 0, sizeof(res));
        func_00110848();
        func_00110708();
        goto restart;
    }
    func_0014DC50(menu);
    func_00159D30(saved, "dummyNonagTest");
}

void func_00103880(void) {
}

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F80F0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8100);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8120);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8158);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8170);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F81A8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F81C8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F81D8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F81F8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8218);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8230);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8240);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8258);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8268);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8280);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8298);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F82A8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F82C0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F82D0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F82E0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F82F0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8308);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8328);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8348);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8368);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8388);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F83A8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F83C0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F83E0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F83F8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8410);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8420);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8440);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8458);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8478);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8498);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F84B8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F84D8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F84F8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8518);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8530);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8548);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8560);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8580);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F85A0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F85B8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F85D8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F85F0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8600);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8610);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8620);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8638);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8640);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8658);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8670);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8680);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8698);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F86B0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F86C8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F86D8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F86E8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F86F8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8710);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8728);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8738);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8748);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8768);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8778);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8780);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8788);

#ifdef NON_MATCHING /* the run case's six event stores are scheduled in another order (no order of the six matches) */
/* Battle sync test. */
void func_00103888(void)
{
    DbgEvent ev;
    char work[0x4C];
    EvResult res;
    GmDate date;
    int saved, cid, menu, sel, id, tod, k, n;

    sel = 0;
    id = D_001D3020[0].id;
    saved = func_00159D20();
    cid = func_00159D20();
    func_0015AE90(&date);
    tod = func_00101C18(-1);
    func_001BD148(&ev, 0, sizeof(ev));
    func_001BD148(work, 0, sizeof(work));
    func_001BD148(&res, 0, sizeof(res));
    ev.func4C = func_00103880;
    ev.work = work;
    ev.i20 = 2;
    func_00166BA0(3, 1);
    func_00166BA0(2, 1);
    func_00166BA0(15, 1);
    func_00164C18(0xA00, 1);
    func_00164C18(0xA0A, 1);
    func_00166BA0(13, 1);
    func_00164C18(0xA09, 1);
    func_00110848();
    func_00110708();
    func_00169BE0("dummyBattleSyncTest", 4, 1);
restart:
    func_0014A910();
    menu = func_0014DAB0(0x4000, 0x4000, 22, 7, -1);
refill:
    func_0014E3C0(menu);
    func_0014DD50(menu, "実行");
    func_0014DD50(menu, "イベント：%s", D_001D3020[func_00104008(D_001D3020, 70, id)].name);
    func_0014DD50(menu, "参加機体：%s", D_001D2FD8[func_00104008(D_001D2FD8, 7, D_001D3010[0])].name);
    func_0014DD50(menu, "参加機体：%s", D_001D2FD8[func_00104008(D_001D2FD8, 7, D_001D3010[1])].name);
    func_0014DD50(menu, "参加機体：%s", D_001D2FD8[func_00104008(D_001D2FD8, 7, D_001D3010[2])].name);
    func_0014DD50(menu, "時間帯　：%s", D_001D2D00[tod]);
    func_0014DD50(menu, "実行方法：%s", func_00101BD0());
    sel = func_0014DDF8(menu, sel);
    switch (sel) {
    case 1:
        id = func_00104050(D_001D3020, 70, id, 1);
        goto refill;
    case 6:
        func_00101B90();
        goto refill;
    case 5:
        tod = func_00101C18(tod);
        goto refill;
    case 2:
        k = 0;
        goto unit;
    case 3:
        k = 1;
        goto unit;
    case 4:
        k = 2;
    unit:
        n = func_00104050(D_001D2FD8, 7, D_001D3010[k], 0);
        if (n != -1)
            D_001D3010[k] = n;
        goto refill;
    case 0:
        func_00159D30(cid, "dummyBattleSyncTest");
        func_0014DC50(menu);
        ev.tod = D_001F77D8[tod][2];
        ev.type = 1;
        ev.check = func_00103420;
        ev.partner = 6;
        ev.id = id;
        ev.pilot = cid;
        func_0016FE28(&ev, &res, func_00101B80());
        func_001433A8("result->action = %d\n", res.action);
        if (func_00180038(&ev, &res))
            func_001433A8("エンディング行き\n");
        func_001BD148(&res, 0, sizeof(res));
        func_00110848();
        func_00110708();
        goto restart;
    }
    func_0015AEC0(&date);
    func_0014DC50(menu);
    func_00159D30(saved, "dummyBattleSyncTest");
}
#else
INCLUDE_ASM("asm/nonmatchings/unk_1f6ea0", func_00103888);
#endif

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F87F0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8800);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8810);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8830);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8840);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8850);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8868);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8880);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F8890);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F88A0);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F88B8);

INCLUDE_RODATA("asm/nonmatchings/unk_1f6ea0", D_001F88C8);

/* Start test: runs one of the opening events. */
void func_00103CE8(void)
{
    DbgEvent ev;
    char work[0x4C];
    EvResult res;
    int saved, cid, menu, sel, id;

    sel = 0;
    id = D_001D3250[0].id;
    saved = func_00159D20();
    cid = func_00159D20();
    func_001BD148(&ev, 0, sizeof(ev));
    func_001BD148(work, 0, sizeof(work));
    func_001BD148(&res, 0, sizeof(res));
    ev.work = work;
    func_00110848();
    func_00110708();
    func_00169BE0("dummyStartTest", 4, 1);
restart:
    func_0014A910();
    menu = func_0014DAB0(0x4000, 0x4000, 22, 3, -1);
refill:
    func_0014E3C0(menu);
    func_0014DD50(menu, "実行");
    func_0014DD50(menu, "イベント：%s", D_001D3250[func_00104008(D_001D3250, 12, id)].name);
    func_0014DD50(menu, "実行方法：%s", func_00101BD0());
    sel = func_0014DDF8(menu, sel);
    switch (sel) {
    case 1:
        id = func_00104050(D_001D3250, 12, id, 1);
        goto refill;
    case 2:
        func_00101B90();
        goto refill;
    case 0:
        func_00159D30(cid, "dummyStartTest");
        func_0014DC50(menu);
        ev.id = id;
        ev.type = 7;
        {
            int p = ev.place;

            if (id == 2)
                p = 7;
            ev.place = p;
        }
        ev.pilot = cid;
        func_0016FE28(&ev, &res, func_00101B80());
        func_001BD148(&res, 0, sizeof(res));
        func_00110848();
        func_00110708();
        goto restart;
    }
    func_0014DC50(menu);
    func_00159D30(saved, "dummyStartTest");
}

/* Menu size for a table: columns from the longest name, up to 5 or 7 rows. */
void func_00103F48(DbgItem *t, int n, int *cols, int *rows)
{
    int i, w, l;

    w = 0;
    for (i = 0; i < n; i++, t++) {
        l = func_001BE7EC(t->name);
        w = w < l ? l : w;
    }
    *cols = (w + 1) / 2;
    if (*cols >= 5)
        *rows = n < 6 ? n : 5;
    else
        *rows = n < 8 ? n : 7;
}

int func_00104008(DbgItem *t, int n, int id)
{
    int i, r;

    r = 0;
    for (i = 0; i < n; i++) {
        if (t[i].id == id) {
            r = i;
            break;
        }
    }
    return r;
}

/* Picks an id from a table (num: show the numbers); returns -1, or id when numbered, on cancel. */
int func_00104050(DbgItem *t, int n, int id, int num)
{
    char buf[0x50];
    int cols, rows, menu, i, cur, sel;

    i = 0;
    cur = 0;
    func_00103F48(t, n, &cols, &rows);
    menu = func_0014DAB0(8, 0x4000, num ? cols + 2 : cols, rows, -1);
    for (; i < n; i++, t++) {
        if (num) {
            func_001BE248(buf, "%3d:%s", t->id, t->name);
            func_0014DCE0(menu, t->id, buf);
        } else {
            func_0014DCE0(menu, t->id, t->name);
        }
        if (id == t->id)
            cur = i;
    }
    sel = func_0014DDF8(menu, cur);
    func_0014DC50(menu);
    if (sel < 0)
        return num ? id : -1;
    return sel;
}
