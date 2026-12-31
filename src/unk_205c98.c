#include "common.h"
#include "desktop_place.h"
#include "desktop_pointer.h"
#ifdef EVA2_DESKTOP
extern void func_0014F180(int i);         /* show and hide a cursor */
extern void func_0014F1D8(int i);
#endif


#ifndef NULL
#define NULL 0
#endif

/* EzWindow: up to 32 message windows, each a frame and a text window. One frame callback
 * fades opening windows in and draws them. */
typedef __builtin_va_list hh_va_list;

typedef struct WinRect {
    int x, y;                       /* +0x0 */
    int w, h;                       /* +0x8 */
} WinRect;

typedef struct EzWin {
    int frame;                      /* +0x00 frame primitive */
    int flags;                      /* +0x04 1: shown, 4: waiting, 0x20: sound on open */
    int user;                       /* +0x08 */
    int fade;                       /* +0x0C frames of fade-in left */
    int text;                       /* +0x10 text window */
    int w0;                         /* +0x14 width when created */
    int se_open;                    /* +0x18 */
    int se_key;                     /* +0x1C */
    int keymask;                    /* +0x20 pad buttons that close a wait */
    WinRect rect;                   /* +0x24 */
} EzWin;

typedef struct EzWins {
    int cb;                         /* +0x00 frame callback */
    EzWin *slot[32];                /* +0x04 */
} EzWins;

extern EzWins D_002CB2D8;
extern unsigned short D_00215804;                               /* pad: trigger */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern void *func_0014A420(int size);                           /* debug alloc */
extern void func_0014A530(void *p);                             /* debug free */
extern int func_00148D98(void (*func)(void));                   /* add a frame callback */
extern void func_00148FD0(int se);                              /* sound effect */
extern void hhTaskTrans(void);
extern void func_00147B78(WinRect *r, int x, int y, int cols, int rows);
extern int func_0014FAA0(int from, int to, int t, int n);       /* interpolate */
extern int func_0014FAF8(int from, int to, int t, int n);
extern int func_0014FBE8(int x, int w);                         /* align x */
extern int func_0014FC10(int y, int h);                         /* align y */
extern int func_00150B50(WinRect *r, int color);                /* frame create */
extern void func_00150C50(int frame);                           /* frame delete */
extern void func_00150CB0(int frame);
extern void func_00150E90(int frame, int w, int h);
extern void func_00151068(int frame, int flags);
extern void func_00151140(int frame, int prio);
extern void func_001511F0(int frame);                           /* frame draw */
extern int func_0014CFB0(int x, int y, int cols, int rows, int color);  /* text window */
extern void func_0014D0A0(int text);
extern void func_0014D0E8(int text, int a);
extern void func_0014D128(int text);
extern void func_0014D170(int text);
extern void func_0014D1B8(int text);                            /* clear */
extern void func_0014D1F8(int text, const char *s);           /* print */
extern void func_0014D2A8(int text, const char *fmt, hh_va_list ap);  /* vprintf */
extern void func_0014CC58(int win, int fade);
extern void func_0014CEB8(int text, int x, int y);
extern void func_0014D358(int text, int fade);
extern void func_0014D498(int text, int mode);
extern void func_0014D618(int text, int k);
extern void func_00151198(int frame, int fade);
extern void func_00151360(int frame, int right);
extern int func_00151368(int frame);                            /* frame colour */
extern int func_0014EF40(int x, int y, int w, int h, int color); /* cursor */
extern void func_0014F000(int cur);
extern void func_0014F040(int cur, int x, int y);
extern int func_00147C58(void);                                 /* cell width */
extern int func_00147C90(void);                                 /* cell height */
extern int func_001063E8(void);                                 /* pad mode */
extern void func_001063F8(int mode);
void func_0014C408(int win, int w, int h);
void func_0014C610(int win);
void func_0014C268(int win, int mask, int on);

#define my D_002CB2D8

/* Held pad buttons. */
static __inline__ unsigned short padheld(void)
{
    return D_00215804;
}

/* Fade-in step of an opening window. */
void func_0014C008(int win)
{
    EzWin *w;
    int t;

    if (win != -1 && (w = my.slot[win])->fade > 0) {
        w->fade--;
        t = 8 - w->fade;
        func_0014CC58(win, func_0014FAA0(0, 0x80, t, 8));
        func_0014C408(win, func_0014FAF8(w->w0 * 3 / 4, w->w0, t, 8), 0x8000);
        if (w->fade == 0 && (w->flags & 0x20) && w->se_open)
            func_00148FD0(w->se_open);
    }
}

void func_0014C100(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (my.slot[i] != NULL) {
            func_0014C008(i);
            func_001511F0(my.slot[i]->frame);
        }
    }
}

int func_0014C168(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (my.slot[i] == NULL)
            return i;
    }
    return -1;
}

void func_0014C1B0(void)
{
    func_001BD148(&my, 0, sizeof(my));
    my.cb = func_00148D98(func_0014C100);
}

void func_0014C1F8(void)
{
    func_0014C610(my.cb);
    func_001BD148(&my, 0, sizeof(my));
}

int func_0014C230(int win, int mask)
{
    if (win != -1 && (my.slot[win]->flags & mask))
        return 1;
    return 0;
}

void func_0014C268(int win, int mask, int on)
{
    if (win != -1) {
        if (!on)
            my.slot[win]->flags &= ~mask;
        else
            my.slot[win]->flags |= mask;
        func_00151068(my.slot[win]->frame, my.slot[win]->flags);
    }
}

/* Move; 0x8000 keeps a coordinate. */
void func_0014C2F0(int win, int x, int y)
{
    if (win != -1) {
        if (x != 0x8000) {
            my.slot[win]->rect.x = func_0014FBE8(x, my.slot[win]->rect.w);
            func_0014CEB8(my.slot[win]->text, x, 0x8000);
        }
        if (y != 0x8000) {
            my.slot[win]->rect.y = func_0014FC10(y, my.slot[win]->rect.h);
            func_0014CEB8(my.slot[win]->text, 0x8000, y);
        }
        func_00150CB0(my.slot[win]->frame);
    }
}

/* Resize the frame; 0x8000 keeps a size. */
void func_0014C408(int win, int w, int h)
{
    EzWin *p;

    if (win != -1) {
        if (w == 0x8000)
            w = my.slot[win]->rect.w;
        if (h == 0x8000)
            h = my.slot[win]->rect.h;
        do {                    /* (permuter) the slot pointer loaded after the tests */
            p = my.slot[win];
        } while (0);
        p->rect.w = w;
        p->rect.h = h;
        func_00150E90(p->frame, w, h);
        func_00150CB0(my.slot[win]->frame);
    }
}

int func_0014C4A8(int x, int y, int cols, int rows, int flags, int color)
{
    int win;

    win = func_0014C168();
    if (win != -1) {
        my.slot[win] = func_0014A420(sizeof(EzWin));
        func_00147B78(&my.slot[win]->rect, x, y, cols, rows);
        my.slot[win]->flags = flags;
        my.slot[win]->w0 = my.slot[win]->rect.w;
        my.slot[win]->fade = 0;
        my.slot[win]->frame = func_00150B50(&my.slot[win]->rect, color);
        my.slot[win]->text = func_0014CFB0(x, y, cols, rows, color);
        my.slot[win]->se_open = 0x4B;
        my.slot[win]->se_key = 0x4E;
        my.slot[win]->keymask = 0xFF;
        func_00151068(my.slot[win]->frame, my.slot[win]->flags);
    }
    return win;
}

int func_0014C5D0(int x, int y, int cols, int rows, int color)
{
    return func_0014C4A8(x, y, cols, rows, 0x23, color < 0 ? 0x18 : color);
}

int func_0014C5F8(int x, int y, int cols, int rows, int flags, int color)
{
    return func_0014C4A8(x, y, cols, rows, flags, color);
}

void func_0014C610(int win)
{
    if (win != -1) {
        func_00150C50(my.slot[win]->frame);
        func_0014D0A0(my.slot[win]->text);
        func_0014A530(my.slot[win]);
        my.slot[win] = NULL;
    }
}

void func_0014C670(int win, const char *s)
{
    if (win != -1)
        func_0014D1F8(my.slot[win]->text, s);
}

void func_0014C6B0(int win, const char *fmt, ...)
{
    hh_va_list ap;

    __builtin_stdarg_start(ap, fmt);
    if (win != -1)
        func_0014D2A8(my.slot[win]->text, fmt, ap);
}

void func_0014C720(int win, const char *fmt, hh_va_list ap)
{
    if (win != -1)
        func_0014D2A8(my.slot[win]->text, fmt, ap);
}

void func_0014C760(int win)
{
    if (win != -1)
        func_0014D1B8(my.slot[win]->text);
}

#ifdef EVA2_DESKTOP
/* Which of yes and no is chosen: the one under the pointer. The cursor hides while neither is. */
int desktop_answer(int sel, int cursor, int x, int y, int cw, int h)
{
    int i, over = 0;

    if (desktop_place == PLACE_LOWER && desktop_margin() > 0)
        y += LOWER_LINES;
    for (i = 0; i < 2; i++) {
        if (desktop_hot(HOT_ITEM, 0x20, x + i * cw * 4 - 2, y - 2, cw * 3 + 4, h + 4)) {
            if (sel != i)
                func_00148FD0(0x3F);
            sel = i;
            over = 1;
        }
    }
    if (desktop_lit(over))
        func_0014F180(cursor);
    else
        func_0014F1D8(cursor);
    return sel;
}
#endif

/* Wait for a key. */
void func_0014C7A0(int win)
{
    if (win != -1) {
        func_0014C268(win, 4, 1);
        do {
            hhTaskTrans();
            DESKTOP_NEXT();
        } while (!(padheld() & my.slot[win]->keymask));
        func_0014C268(win, 4, 0);
        if (my.slot[win]->se_key)
            func_00148FD0(my.slot[win]->se_key);
    }
}

void func_0014C868(int win)
{
    if (win != -1) {
        func_0014C268(win, 1, 1);
        func_0014D128(my.slot[win]->text);
    }
}

void func_0014C8C0(int win)
{
    if (win != -1) {
        func_0014C268(win, 1, 0);
        func_0014D170(my.slot[win]->text);
    }
}

void func_0014C918(int win, int a)
{
    if (win != -1) {
        func_00151140(my.slot[win]->frame, a);
        func_0014D0E8(my.slot[win]->text, a);
    }
}

void func_0014C990(int win, int v)
{
    if (win != -1)
        my.slot[win]->user = v;
}

void func_0014C9B8(int win, WinRect *r)
{
    if (win != -1)
        *r = my.slot[win]->rect;
}

/* Yes/no at the window's bottom right, starting on no if `sel`; returns 0 (yes), 1 (no) or `cancel`.
 * `cancel` of -1 disables the cancel buttons. */
int func_0014C9F8(int win, int sel, int cancel)
{
    WinRect r;
    int mode;
    int cw;
    int x, y;
    int color;
    int cur;
    int text;

    if (win != -1) {
        sel = sel != 0;
        mode = func_001063E8();
        func_001063F8(9);
        func_00147B78(&r, 0, 0, 7, 1);
        cw = func_00147C58();
        func_00147C90();
        x = my.slot[win]->rect.x + my.slot[win]->rect.w - r.w;
        y = my.slot[win]->rect.y + my.slot[win]->rect.h - r.h;
        color = func_00151368(my.slot[win]->frame);
        cur = func_0014EF40(x, y, 3, 1, color);
        text = func_0014CFB0(x, y, 7, 1, color);
        func_0014D1F8(text, "は　い　いいえ");
#ifdef EVA2_DESKTOP
        if (!desktop_menu_opens())
            func_0014F1D8(cur);
#endif
        hhTaskTrans();
        for (;;) {
            func_0014F040(cur, x + sel * cw * 4, y);
            hhTaskTrans();
#ifdef EVA2_DESKTOP
            sel = desktop_answer(sel, cur, x, y, cw, r.h);
#endif
            if ((padheld() & 0x43) && cancel != -1) {
                func_00148FD0(0x4F);
                break;
            }
            if (padheld() & 0x2C) {
                if (sel == 0)
                    func_00148FD0(0x3D);
                else
                    func_00148FD0(0x4F);
                cancel = sel;
                break;
            }
            if (padheld() & 0x8000) {
                func_00148FD0(0x3F);
                sel = 1 - sel;
            }
            if (padheld() & 0x2000) {
                func_00148FD0(0x3F);
                sel = 1 - sel;
            }
        }
        func_0014F000(cur);
        func_0014D0A0(text);
        func_001063F8(mode);
    }
    return cancel;
}

void func_0014CC18(int win, int mode)
{
    if (win != -1)
        func_0014D498(my.slot[win]->text, mode);
}

/* Fade (0..0x80) of the text and the frame. */
void func_0014CC58(int win, int fade)
{
    if (win != -1) {
        func_0014D358(my.slot[win]->text, fade);
        func_00151198(my.slot[win]->frame, fade);
    }
}

void func_0014CCD0(int win, int right)
{
    if (win != -1)
        func_00151360(my.slot[win]->frame, right);
}

/* Start the fade-in. */
void func_0014CD10(int win)
{
    if (win != -1)
        my.slot[win]->fade = 8;
}

/* Wait for the fade-in (at most 8 frames). */
void func_0014CD38(int win)
{
    int i;

    if (win != -1) {
        i = 0;
        if (my.slot[win]->fade != 0) {
            do {
                hhTaskTrans();
                i++;
            } while (i < 8 && my.slot[win]->fade != 0);
        }
    }
}

void func_0014CDB0(int win, int k)
{
    if (win != -1)
        func_0014D618(my.slot[win]->text, k);
}

/* Sound effect `k` (0: open, 1: key). */
void func_0014CDF0(int win, int k, int se)
{
    if (win != -1)
        (&my.slot[win]->se_open)[k] = se;
}

void func_0014CE20(int win, int mask)
{
    if (win != -1)
        my.slot[win]->keymask = mask;
}
