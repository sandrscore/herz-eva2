#include "common.h"

#ifndef NULL
#define NULL 0
#endif

/* HahiG sample programs: the top menu and its helpers. */
typedef struct HHSampleMenu {
    const char *name;
    void (*func)(void);             /* NULL: separator */
} HHSampleMenu;

extern int func_001BE7EC(const char *s);                        /* strlen */
extern void func_0014DA88(void);
extern void *func_0014DAB0(int x, int y, int w, int h, int color);  /* debug menu window */
extern void func_0014DD50(void *win, const char *fmt, ...);     /* add item */
extern int func_0014DDF8(void *win, int a);                     /* run, returns the item or -1 */
extern void func_0014DC50(void *win);                           /* close */
extern void *func_0014C5D0(int x, int y, int w, int h, int color);  /* debug message window */
extern void func_0014C6B0(void *win, const char *s);
extern void func_0014C7A0(void *win);
extern void func_0014C610(void *win);
extern void func_0013E130(void);                                /* sprite samples */
extern void func_0013DA80(void);                                /* primitive samples */
extern void func_0013ED08(void);                                /* 2D object samples */
extern void func_0013D808(void);                                /* 3D samples */
extern void func_0013EB78(void);                                /* task samples */
void func_0013D638(HHSampleMenu *menu, int n);
void (*func_0013D688(HHSampleMenu *menu, int n))(void);

void func_0013D5A0(void)
{
    HHSampleMenu menu[7] = {
        { "スプライト関連", func_0013E130 },
        { "プリミティブ関連", func_0013DA80 },
        { "２Ｄオブジェクトテクニック", func_0013ED08 },
        { "--------------------------", NULL },
        { "３Ｄ関連", func_0013D808 },
        { "--------------------------", NULL },
        { "タスク関連", func_0013EB78 },
    };

    for (;;)
        func_0013D638(menu, 7);
}

/* Run the chosen sample until the menu is cancelled. */
void func_0013D638(HHSampleMenu *menu, int n)
{
    void (*func)(void);

    while ((func = func_0013D688(menu, n)) != NULL)
        func();
}

void (*func_0013D688(HHSampleMenu *menu, int n))(void)
{
    int w = 0;
    int i, len, width, rows, sel;
    void *win;

    for (i = 0; i < n; i++) {
        len = func_001BE7EC(menu[i].name);
        if (w < len)
            w = len;
    }
    width = (w + 1) / 2;
    rows = n < 9 ? n : 8;
    func_0014DA88();
    win = func_0014DAB0(20, 20, width, rows, -1);
    for (i = 0; i < n; i++)
        func_0014DD50(win, "%s\n", menu[i].name);
    sel = func_0014DDF8(win, 0);
    func_0014DC50(win);
    if (sel < 0)
        return NULL;
    return menu[sel].func;
}

/* Show a one-line message (default: "press circle to finish"). */
void func_0013D798(const char *msg)
{
    void *win;

    if (msg == NULL)
        msg = "○ボタンで終了";
    win = func_0014C5D0(20, 380, 20, 1, -1);
    func_0014C6B0(win, msg);
    func_0014C7A0(win);
    do {                        /* the original does not tail-call */
        func_0014C610(win);
    } while (0);
}
