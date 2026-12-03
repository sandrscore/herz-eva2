#include "common.h"


/* HahiG sample tests: menus, message windows, sprites and the bind archive. */
extern char *D_001DA2D0[];                                      /* 15 country names */
extern int func_0014C5D0(int x, int y, int w, int h, int color); /* window create */
extern void func_0014C610(int win);                             /* window delete */
extern void func_0014C6B0(int win, const char *fmt, ...);       /* window printf */
extern void func_0014C760(int win);                             /* window clear */
extern void func_0014C7A0(int win);                             /* wait for a key */
extern void func_0014CC58(int win, int fade);
extern void func_0014C2F0(int win, int x, int y);               /* window move */
extern int func_0014DAB0(int x, int y, int w, int h, int color); /* menu create */
extern void func_0014DC50(int menu);                            /* menu delete */
extern void func_0014DCB0(int menu, const char *item);          /* menu item add */
extern void func_0014DD50(int menu, const char *fmt, ...);      /* menu item add (printf) */
extern int func_0014DDF8(int menu, int start);                  /* menu run: item or < 0 */
extern void func_0014E2B0(int menu, void (*func)(int i, void *arg), void *arg);  /* cursor callback */
extern void func_0014E648(int menu, char **items, int n);       /* menu items add */
extern void func_0014E6F0(int menu, int item, int attr);
extern void func_0014E7F0(int menu, int item, int off);
extern void func_001491A0(const char *fmt, ...);                /* one-line message */
extern int func_0014FAA0(int from, int to, int t, int n);       /* interpolate */
extern int func_0014FBE8(int x, int w);                         /* align x */
extern int func_0014FC10(int y, int h);                         /* align y */
extern float func_001B5010(float x);                            /* cosf */
extern float func_001B51E8(float x);                            /* sinf */
extern void hhTaskTrans(void);
extern void hhTaskSleep(int frames);
extern int func_0014B898(const char *name, int x, int y, int prio); /* sprite slot create */
extern void func_0014B988(int no);
extern void func_0014B410(int no);                              /* show */
extern void func_0014B458(int no);                              /* hide */
extern void func_0014B5A0(int no, int x, int y);
extern void func_0014B258(int no, int mask, int on);
extern void func_0014B668(int no, int prio);
extern void func_0014B738(int no, int frames);                  /* fade in */
extern void func_0014B7B8(int no, int frames);                  /* fade out */
extern void func_0014B838(int no, int v);                       /* shade */
extern void func_0014BA90(int no, float s);                     /* scale */
extern int func_0014B9D8(int no);                               /* width */
extern int func_0014BA18(int no);                               /* height */
extern int func_00146858(const char *name);                     /* archive load */
extern int func_00146A10(const char *name);                     /* archive open */
extern void func_001468F0(int fd);                              /* archive close */
extern int func_00146988(int fd, int index);                    /* entry size */
extern char *func_001469B8(int fd, int index);                  /* entry data */
extern void func_00146B30(int fd, int index, void *dst);        /* entry read */
extern void *func_0014A420(unsigned int n);                     /* malloc */
extern void func_0014A530(void *p);                             /* free */

typedef struct CursorArg {
    int win;
    char **items;
} CursorArg;

/* Show a line in the message window and wait for a key. */
#define say(win, s) (func_0014C760(win), func_0014C6B0(win, s), func_0014C7A0(win))

INCLUDE_RODATA("asm/nonmatchings/unk_2053a8", D_00205460);

INCLUDE_RODATA("asm/nonmatchings/unk_2053a8", D_00205470);

INCLUDE_RODATA("asm/nonmatchings/unk_2053a8", D_00205480);

INCLUDE_RODATA("asm/nonmatchings/unk_2053a8", D_00205488);

INCLUDE_RODATA("asm/nonmatchings/unk_2053a8", D_00205498);

INCLUDE_RODATA("asm/nonmatchings/unk_2053a8", D_002054A8);

INCLUDE_RODATA("asm/nonmatchings/unk_2053a8", D_002054B8);

INCLUDE_RODATA("asm/nonmatchings/unk_2053a8", D_002054C0);

INCLUDE_RODATA("asm/nonmatchings/unk_2053a8", D_002054D0);

INCLUDE_RODATA("asm/nonmatchings/unk_2053a8", D_002054E0);

INCLUDE_RODATA("asm/nonmatchings/unk_2053a8", D_002054E8);

INCLUDE_RODATA("asm/nonmatchings/unk_2053a8", D_002054F8);

INCLUDE_RODATA("asm/nonmatchings/unk_2053a8", D_00205508);

INCLUDE_RODATA("asm/nonmatchings/unk_2053a8", D_00205518);

INCLUDE_RODATA("asm/nonmatchings/unk_2053a8", D_00205528);

void func_00149258(void)
{
    int menu;

    menu = func_0014DAB0(0x4000, 0x4000, 10, 4, -1);
    func_0014E648(menu, D_001DA2D0, 15);
    func_0014DDF8(menu, 0);
    func_0014DC50(menu);
    func_001491A0("終了します。");
}

void func_001492C0(void)
{
    int menu;
    int i;
    int sel;

    menu = func_0014DAB0(0x4000, 0x4000, 10, 4, -1);
    for (i = 0; i < 15; i++)
        func_0014DD50(menu, "No.%02d %s\n", i, D_001DA2D0[i]);
    sel = func_0014DDF8(menu, 0);
    func_0014DC50(menu);
    if (sel >= 0)
        func_001491A0("返り値： No.%02d （%s）", sel, D_001DA2D0[sel]);
    else
        func_001491A0("キャンセルされました。");
}

void func_001493B8(void)
{
    int menu;
    int i;
    int sel;

    menu = func_0014DAB0(0x28, 0x28, 10, 4, -1);
    for (i = 0; i < 15; i++)
        func_0014DD50(menu, "No.%02d %s\n", i, D_001DA2D0[i]);
    func_0014DCB0(menu, "おしまい\n");
    for (;;) {
        sel = func_0014DDF8(menu, -1);
        if (sel >= 0) {
            if (sel < 15) {
                func_001491A0("「%s」を選択しました。", D_001DA2D0[sel]);
                continue;
            }
        }
        break;
    }
    func_0014DC50(menu);
    if (sel >= 0)
        func_001491A0("項目の選択により終了。");
    else
        func_001491A0("キャンセルにより終了。");
}

void func_001494D8(int i, CursorArg *arg)
{
    func_0014C760(arg->win);
    func_0014C6B0(arg->win, "項目番号 No.%2d です。（%s）", i, arg->items[i]);
}

void func_00149530(void)
{
    CursorArg arg;
    int win;
    int menu;
    int i;

    win = func_0014C5D0(0x28, 0x17C, 0x14, 1, -1);
    menu = func_0014DAB0(0x28, 0x28, 10, 4, -1);
    arg.win = win;
    arg.items = D_001DA2D0;
    func_0014E2B0(menu, (void (*)(int, void *))func_001494D8, &arg);
    for (i = 0; i < 15; i++)
        func_0014DD50(menu, "No.%02d %s\n", i, D_001DA2D0[i]);
    func_0014DDF8(menu, 0);
    func_0014DC50(menu);
    func_0014C610(win);
}

void func_00149618(void)
{
    int menu;

    menu = func_0014DAB0(0x28, 0x28, 10, 4, -1);
    func_0014DCB0(menu, D_001DA2D0[0]);
    func_0014DCB0(menu, D_001DA2D0[1]);
    func_0014DCB0(menu, D_001DA2D0[2]);
    func_0014DCB0(menu, D_001DA2D0[3]);
    func_0014DCB0(menu, D_001DA2D0[4]);
    func_0014DCB0(menu, D_001DA2D0[5]);
    func_0014DCB0(menu, D_001DA2D0[6]);
    func_0014DCB0(menu, D_001DA2D0[7]);
    func_0014DCB0(menu, "選べません");
    func_0014E6F0(menu, 0, 1);
    func_0014E6F0(menu, 1, 0);
    func_0014E6F0(menu, 2, 2);
    func_0014E6F0(menu, 3, 3);
    func_0014E6F0(menu, 4, 4);
    func_0014E6F0(menu, 5, 5);
    func_0014E6F0(menu, 6, 6);
    func_0014E6F0(menu, 7, 7);
    func_0014E7F0(menu, 8, 1);
    func_0014DDF8(menu, 0);
    func_0014DC50(menu);
}

static __inline__ void winpos(int win, int v)
{
    func_0014C2F0(win, v, v);
}

void func_00149770(void)
{
    int msg;
    int win;
    int i;
    int v;

    msg = func_0014C5D0(0x28, 0x17C, 0x14, 1, -1);
    say(msg, "ウィンドウのテストを開始します。");
    say(msg, "ウィンドウを作成します。");
    win = func_0014C5D0(0x28, 0x28, 10, 8, -1);
    say(msg, "文字列を出力します。");
    func_0014C6B0(win, "はろーわーるど。");
    say(msg, "文字列を消去します。");
    func_0014C760(win);
    say(msg, "文字列を出力します。");
    func_0014C6B0(win, "あいうえお\n");
    say(msg, "文字列を追加します。");
    func_0014C6B0(win, "かきくけこ\n");
    say(msg, "フェード値を操作します。");
    for (i = 0; i <= 0x80; i++) {
        func_0014CC58(win, func_0014FAA0(0x80, 0, i, 0x80));
        hhTaskTrans();
    }
    for (i = 0; i <= 0x80; i++) {
        func_0014CC58(win, func_0014FAA0(0, 0x80, i, 0x80));
        hhTaskTrans();
    }
    say(msg, "ウィンドウを移動させます。");
    for (i = 1; i <= 0x40; i++) {
        winpos(win, func_0014FAA0(0, 0x40, i, 0x40) + 0x28);
        hhTaskSleep(2);
    }
    for (i = 1; i <= 0x40; i++) {
        winpos(win, func_0014FAA0(0x40, 0, i, 0x40) + 0x28);
        hhTaskSleep(2);
    }
    say(msg, "ウィンドウを破棄します。");
    func_0014C610(win);
    say(msg, "ウィンドウのテストを終了します。");
    func_0014C610(msg);
}

void func_00149A70(void)
{
    int msg;
    int spr1, spr2;
    int i;
    int x, y, yy;
    float a;

    msg = func_0014C5D0(0x28, 0x17C, 0x14, 1, -1);
    say(msg, "スプライトのテストを始めます。");
    say(msg, "スプライトを作成、表示します。");
    spr1 = func_0014B898("dev/sample1.hmt", 0x4000, 0x4000, 10);
    func_0014B410(spr1);
    spr2 = func_0014B898("dev/sample2.hmt", 0x4000, 0x4000, 11);
    func_0014B410(spr2);
    say(msg, "スプライトの表示、非表示を行ないます。");
    func_0014B458(spr1);
    hhTaskSleep(30);
    func_0014B410(spr1);
    hhTaskSleep(30);
    func_0014B458(spr1);
    hhTaskSleep(30);
    func_0014B410(spr1);
    say(msg, "スプライトの移動を行ないます。");
    x = func_0014FBE8(0x4000, func_0014B9D8(spr1));
    y = func_0014FC10(0x4000, func_0014BA18(spr1));
    for (i = 0; i <= 0x40; i++) {
        func_0014B5A0(spr1, x, y + i);
        hhTaskTrans();
    }
    for (i = 0; i <= 360; i++) {
        a = i * 3.14159265f / 180.0f;
        func_0014B5A0(spr1, func_001B51E8(a) * 64.0f + x, func_001B5010(a) * 64.0f + y);
        hhTaskTrans();
    }
    for (i = 0x40, yy = y + 0x40; i >= 0; i--) {
        func_0014B5A0(spr1, x, yy--);
        hhTaskTrans();
    }
    say(msg, "スプライトのアルファ値を操作します。");
    func_0014B7B8(spr1, 0x80);
    hhTaskSleep(60);
    func_0014B738(spr1, 0x80);
    say(msg, "スプライトのシェード値を操作します。");
    for (i = 0; i <= 0x80; i++) {
        func_0014B838(spr1, 0x80 - i);
        hhTaskTrans();
    }
    hhTaskSleep(60);
    for (i = 0; i < 0x100; i++) {
        func_0014B838(spr1, i);
        hhTaskTrans();
    }
    hhTaskSleep(60);
    for (i = 0; i <= 0x80; i++) {
        func_0014B838(spr1, 0x100 - i);
        hhTaskTrans();
    }
    say(msg, "スプライトを水平方向に反転させます。");
    func_0014B258(spr1, 1, 1);
    say(msg, "スプライトを垂直方向に反転させます。");
    func_0014B258(spr1, 2, 1);
    say(msg, "元に戻します。");
    func_0014B258(spr1, 1, 0);
    func_0014B258(spr1, 2, 0);
    say(msg, "スプライトの拡縮を行ないます。");
    func_0014B258(spr1, 0xC, 1);
    for (i = 0; i <= 0x80; i++) {
        func_0014BA90(spr1, (128.0f - i) / 128.0f);
        hhTaskTrans();
    }
    for (i = 0; i <= 0x100; i++) {
        func_0014BA90(spr1, i / 128.0f);
        hhTaskTrans();
    }
    for (i = 0; i <= 0x80; i++) {
        func_0014BA90(spr1, (256.0f - i) / 128.0f);
        hhTaskTrans();
    }
    say(msg, "スプライトの優先順位を変更します。");
    y = (0x1C0 - func_0014BA18(spr2)) / 2;
    for (i = 0; i <= 0x100; i++) {
        func_0014B5A0(spr2, 0x4000, y - i);
        hhTaskTrans();
    }
    func_0014B668(spr2, 9);
    for (yy = y - 0x100, i = 0x200; i >= 0; i--) {
        func_0014B5A0(spr2, 0x4000, yy++);
        hhTaskTrans();
    }
    func_0014B668(spr2, 11);
    for (i = 0x100, yy = y + 0x100; i >= 0; i--) {
        func_0014B5A0(spr2, 0x4000, yy--);
        hhTaskTrans();
    }
    say(msg, "スプライトを破棄します。");
    func_0014B988(spr1);
    func_0014B988(spr2);
    say(msg, "スプライトのテストを終了します。");
    func_0014C610(msg);
}

void func_0014A0F8(void)
{
    int fd;
    int size;
    char *data;
    int win;

    fd = func_00146858("dev/ezbind.bin");
    size = func_00146988(fd, 0);
    data = func_001469B8(fd, 0);
    win = func_0014C5D0(0x4000, 0x4000, 0x14, 2, -1);
    func_0014C6B0(win, "number:0 filesize:%d\n%s", size, data);
    func_0014C7A0(win);
    func_0014C610(win);
    func_001468F0(fd);
}

void func_0014A1A8(void)
{
    int fd;
    int size;
    char *buf;
    int win;

    fd = func_00146A10("dev/ezbind.bin");
    size = func_00146988(fd, 1);
    buf = func_0014A420(size);
    func_00146B30(fd, 1, buf);
    win = func_0014C5D0(0x4000, 0x4000, 0x14, 2, -1);
    func_0014C6B0(win, "number:1 filesize:%d\n%s", size, buf);
    func_0014C7A0(win);
    func_0014C610(win);
    func_0014A530(buf);
    func_001468F0(fd);
}
