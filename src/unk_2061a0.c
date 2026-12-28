#include "common.h"
#include "desktop_pointer.h"
#ifdef EVA2_DESKTOP
extern void func_0014F180(int i);         /* show and hide a cursor */
extern void func_0014F1D8(int i);
#endif


#ifndef NULL
#define NULL 0
#endif

/* Yes/no prompt: a message window with はい/いいえ in its lower right corner (one at a time). */
typedef struct WinRect {
    int x, y;                       /* +0x0 */
    int w, h;                       /* +0x8 */
} WinRect;

typedef struct YesNo {
    int win;                        /* +0x00 */
    int value;                      /* +0x04 answer forced by YesNoSet */
    int set;                        /* +0x08 */
    int prio;                       /* +0x0C */
    void (*func)(int i);            /* +0x10 called every frame */
} YesNo;

typedef struct YesNos {
    YesNo ent[1];                   /* +0x00 */
    YesNo *slot[1];                 /* +0x14 */
} YesNos;

extern YesNos D_00314668;
extern unsigned short D_00215804;                               /* pad: held */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern void hhTaskTrans(void);
extern void func_00147B78(WinRect *r, int x, int y, int cols, int rows);
extern int func_00147C58(void);                                 /* cell width */
extern int func_00147C90(void);                                 /* cell height */
extern void func_00148FD0(int se);                              /* sound effect */
extern int func_0014C5D0(int x, int y, int w, int h, int prio); /* window create */
extern void func_0014C610(int win);
extern void func_0014C670(int win, const char *s);              /* window print */
extern void func_0014C9B8(int win, WinRect *r);                 /* window rectangle */
extern int func_0014CFB0(int x, int y, int cols, int rows, int prio);  /* text create */
extern void func_0014D0A0(int text);
extern void func_0014D1F8(int text, const char *s);             /* text print */
extern int func_0014EF40(int x, int y, int cols, int rows, int prio);  /* cursor create */
extern void func_0014F000(int cur);
extern void func_0014F040(int cur, int x, int y);

#define my D_00314668

/* Held pad buttons. */
static __inline__ unsigned short padheld(void)
{
    return D_00215804;
}

int func_0014FD68(void)
{
    int i;

    for (i = 0; i < 1; i++) {
        if (my.slot[i] == NULL)
            return i;
    }
    return -1;
}

void func_0014FD80(void)
{
    func_001BD148(&my, 0, sizeof(my));
}

void func_0014FDA8(void)
{
}

int func_0014FDB0(int x, int y, int w, int h, int prio)
{
    int i;
    int win;

    i = func_0014FD68();
    if (i != -1) {
        my.slot[i] = &my.ent[i];
        win = func_0014C5D0(x, y, w, h, prio);
        my.slot[i]->prio = prio;
        my.slot[i]->func = NULL;
        my.slot[i]->value = 0;
        my.slot[i]->set = 0;
        my.slot[i]->win = win;
    }
    return i;
}

void func_0014FE78(int i, const char *s)
{
    if (i != -1)
        func_0014C670(my.slot[i]->win, s);
}

void func_0014FEB8(int i, int value)
{
    if (i != -1) {
        my.slot[i]->set = 1;
        my.slot[i]->value = value;
    }
}

void func_0014FEE8(int i, void (*func)(int i))
{
    if (i != -1)
        my.slot[i]->func = func;
}

/* Ask: returns 0 (yes) or 1 (no); cancel returns value unless it is -1 (then cancel is refused). */
int func_0014FF10(int i, int sel, int value)
{
    WinRect r;
    WinRect t;
    int cw;
    int x, y;
    int cursor, text;

    if (i != -1) {
        sel = sel != 0;
        func_0014C9B8(my.slot[i]->win, &r);
        func_00147B78(&t, 0, 0, 7, 1);
        cw = func_00147C58();
        func_00147C90();
        x = r.x + r.w - t.w;
        y = r.y + r.h - t.h;
        cursor = func_0014EF40(x, y, 3, 1, my.slot[i]->prio);
        text = func_0014CFB0(x, y, 7, 1, my.slot[i]->prio);
        func_0014D1F8(text, "は　い　いいえ");
        func_0014F040(cursor, x + sel * cw * 4, y);
#ifdef EVA2_DESKTOP
        if (!desktop_menu_opens())
            func_0014F1D8(cursor);
#endif
        hhTaskTrans();
        while (1) {
            hhTaskTrans();
            if (my.slot[i]->func != NULL) {
                my.slot[i]->func(i);
                if (my.slot[i]->set) {
                    value = my.slot[i]->value;
                    break;
                }
            }
#ifdef EVA2_DESKTOP
            if (sel != desktop_answer(sel, cursor, x, y, cw, t.h)) {
                sel = 1 - sel;
                func_0014F040(cursor, x + sel * cw * 4, y);
            }
#endif
            if (padheld() & 0x43) {
                if (value != -1) {
                    func_00148FD0(0x4F);
                    break;
                }
                func_00148FD0(0x3E);
            }
            if (padheld() & 0x2C) {
                if (sel == 0)
                    func_00148FD0(0x3D);
                else
                    func_00148FD0(0x4F);
                value = sel;
                break;
            }
            if (padheld() & 0xA000) {
                sel = 1 - sel;
                func_0014F040(cursor, x + sel * cw * 4, y);
                func_00148FD0(0x3F);
            }
        }
        func_0014D0A0(text);
        func_0014F000(cursor);
    }
    return value;
}

void func_00150168(int i)
{
    if (i != -1) {
        func_0014C610(my.slot[i]->win);
        my.slot[i] = NULL;
    }
}
