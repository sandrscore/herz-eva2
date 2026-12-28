#include "common.h"

#include "game_assert.h"
#include "desktop_pointer.h"

#ifndef NULL
#define NULL 0
#endif

/* choose.c: menus. A menu is a message window, a text window and a cursor; its items are
 * the lines of the strings added to it (up to MAXITEM in a MAXBUFF buffer). */
typedef __builtin_va_list hh_va_list;

#define MAXITEM 256
#define MAXBUFF 0x1400

typedef struct WinRect {
    int x, y;                       /* +0x0 */
    int w, h;                       /* +0x8 */
} WinRect;

typedef struct ChooseItem {
    char *str;                      /* +0x0 */
    int value;                      /* +0x4 returned when chosen (the index by default) */
    int color;                      /* +0x8 palette index */
    int disabled;                   /* +0xC */
} ChooseItem;

typedef struct Choose {
    WinRect rect;                   /* +0x0000 */
    int flags;                      /* +0x0010 1: wrap, 2: decide, 4: cancel, 8: move sound, 0x10: sounds */
    int result;                     /* +0x0014 0: decided, 1: cancelled, 2: stopped */
    int win;                        /* +0x0018 message window */
    int text;                       /* +0x001C text window */
    int cursor;                     /* +0x0020 */
    ChooseItem item[MAXITEM];       /* +0x0024 */
    int max;                        /* +0x1024 items */
    int cur;                        /* +0x1028 cursor row */
    int cols;                       /* +0x102C */
    int rows;                       /* +0x1030 visible rows */
    int top;                        /* +0x1034 first visible item */
    int sel;                        /* +0x1038 chosen item or -1 */
    int stop;                       /* +0x103C */
    int save_top;                   /* +0x1040 */
    int save_cur;                   /* +0x1044 */
    char buff[MAXBUFF];             /* +0x1048 */
    char *tail;                     /* +0x2448 */
    void (*cursor_func)(int i, void *arg);  /* +0x244C called when the cursor moves */
    void *cursor_arg;               /* +0x2450 */
    void (*frame_func)(int sno, void *arg); /* +0x2454 called every frame */
    void *frame_arg;                /* +0x2458 */
} Choose;

typedef struct Chooses {
    Choose ent[32];                 /* +0x00000 */
    Choose *slot[32];               /* +0x48B80 */
} Chooses;

extern Chooses D_002CB660;
extern unsigned short D_00215804;                               /* pad: held */
extern unsigned short D_00215814;                               /* pad: repeat */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern unsigned int func_001BE7EC(const char *s);               /* strlen */
extern char *func_001BE6D8(char *d, const char *s);            /* strcpy */
extern int func_001C0FC8(char *buf, const char *fmt, hh_va_list ap);  /* vsprintf */
extern void hhTaskTrans(void);
extern void func_00148FD0(int se);                              /* sound effect */
extern int func_001063E8(void);                                 /* pad mode */
extern void func_001063F8(int mode);
extern void func_00147B78(WinRect *r, int x, int y, int cols, int rows);
extern int func_00147C90(void);                                 /* cell height */
extern void func_0014C268(int win, int mask, int on);           /* window flags */
extern void func_0014C2F0(int win, int x, int y);               /* window move */
extern int func_0014C5D0(int x, int y, int cols, int rows, int color);  /* window create */
extern void func_0014C610(int win);                             /* window delete */
extern void func_0014C868(int win);                             /* window show */
extern void func_0014C8C0(int win);                             /* window hide */
extern void func_0014C918(int win, int prio);
extern void func_0014CC58(int win, int fade);
extern void func_0014CCD0(int win, int right);
extern void func_0014CEB8(int text, int x, int y);              /* text move */
extern int func_0014CFB0(int x, int y, int cols, int rows, int color);  /* text create */
extern void func_0014D0A0(int text);                            /* text delete */
extern void func_0014D0E8(int text, int prio);
extern void func_0014D128(int text);                            /* text show */
extern void func_0014D170(int text);                            /* text hide */
extern void func_0014D1B8(int text);                            /* text clear */
extern void func_0014D238(int text, const char *fmt, ...);      /* text printf */
extern void func_0014D358(int text, int fade);
extern void func_0014D3C8(int text, int v);                     /* brightness */
extern void func_0014D498(int text, int v);
extern void func_0014D618(int text, int k);                     /* palette colour */
extern int func_0014EF40(int x, int y, int cols, int rows, int color);  /* cursor create */
extern void func_0014F000(int cur);                             /* cursor delete */
extern void func_0014F040(int cur, int x, int y);               /* cursor move */
extern void func_0014F0E8(int cur, int w, int h);               /* cursor size */
extern void func_0014F180(int cur);                             /* cursor show */
extern void func_0014F1D8(int cur);                             /* cursor hide */
extern void func_0014F230(int cur, int prio);
extern void func_0014F2A0(int cur, int fade);
extern void func_0014F310(int cur, int v);                      /* brightness */
void func_0014D790(int sno);
void func_0014D7F8(int sno, const char *src);
void func_0014D980(int sno, int hl);
void func_0014DCB0(int sno, const char *s);
void func_0014E560(int sno, int i);
void func_0014E770(int sno, int num, int v);

#define my D_002CB660
#define strlen(s) func_001BE7EC(s)

/* Held and repeating pad buttons. */
static __inline__ unsigned short padheld(void)
{
    return D_00215804;
}

static __inline__ unsigned short padrepeat(void)
{
    return D_00215814;
}

int func_0014D740(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (my.slot[i] == NULL)
            return i;
    }
    return -1;
}

/* Remove all items. */
void func_0014D790(int sno)
{
    Choose *slot;
    ChooseItem *it;
    int i;

    if (sno != -1) {
        slot = my.slot[sno];
        slot->max = 0;
        slot->cur = 0;
        slot->top = 0;
        slot->sel = 0;
        slot->tail = slot->buff;
        slot->buff[0] = '\0';
        for (i = 0, it = slot->item; i < MAXITEM; i++, it++) {
            it->value = i;
            it->str = NULL;
            it->color = 1;
            it->disabled = 0;
        }
    }
}

/* Add the lines of src as items. */
void func_0014D7F8(int sno, const char *src)
{
    Choose *slot = my.slot[sno];
    char *p;
    int ino;

#line 150
    ASSERT(slot->tail+strlen(src)<&slot->buff[MAXBUFF]);
    func_001BE6D8(slot->tail, src);
    for (p = slot->tail; *p != '\0'; p++) {
        if (*p == '\n') {
            ino = slot->max;
#line 163
            ASSERT(ino<MAXITEM);
            slot->item[ino].str = slot->tail;
            slot->max++;
            slot->tail = p + 1;
            *p = '\0';
        }
    }
    if (p != slot->tail) {
        ino = slot->max;
#line 183
        ASSERT(ino<MAXITEM);
        slot->item[ino].str = slot->tail;
        slot->max++;
        slot->tail = p + 1;
    }
}

/* Draw the visible items; the cursor row gets brightness hl. */
void func_0014D980(int sno, int hl)
{
    Choose *slot = my.slot[sno];
    int i, n;
    char *s;

    func_0014D1B8(slot->text);
    n = slot->max;
    if (slot->rows < n)
        n = slot->rows;
    for (i = 0; i < n; i++) {
        s = slot->item[slot->top + i].str;
        func_0014D618(slot->text, slot->item[slot->top + i].color);
        func_0014D3C8(slot->text, i == slot->cur ? hl : 0x50);
        func_0014D238(slot->text, "%s\n", s);
    }
}

void func_0014DA88(void)
{
    func_001BD148(&my, 0, sizeof(my));
}

int func_0014DAB0(int x, int y, int cols, int rows, int color)
{
    WinRect r;
    int sno;

    sno = func_0014D740();
    if (sno != -1) {
        if (color < 0)
            color = 0x18;
        my.slot[sno] = &my.ent[sno];
        my.slot[sno]->flags = 0x1F;
        my.slot[sno]->result = 0;
        my.slot[sno]->win = func_0014C5D0(x, y, cols, rows, color);
        my.slot[sno]->cursor = func_0014EF40(x, y, cols, 1, color);
        my.slot[sno]->text = func_0014CFB0(x, y, cols, rows, color);
        my.slot[sno]->cursor_func = NULL;
        my.slot[sno]->cursor_arg = NULL;
        my.slot[sno]->frame_func = NULL;
        my.slot[sno]->frame_arg = NULL;
        my.slot[sno]->stop = 0;
        my.slot[sno]->cols = cols;
        my.slot[sno]->rows = rows;
        func_0014D790(sno);
        func_00147B78(&my.slot[sno]->rect, x, y, cols, rows);
        func_00147B78(&r, x, y, cols, 1);
        func_0014F0E8(my.slot[sno]->cursor, r.w, r.h);
        func_0014F040(my.slot[sno]->cursor, x, y);
        func_0014F1D8(my.slot[sno]->cursor);
    }
    return sno;
}

void func_0014DC50(int sno)
{
    if (sno != -1) {
        func_0014D0A0(my.slot[sno]->text);
        func_0014C610(my.slot[sno]->win);
        func_0014F000(my.slot[sno]->cursor);
        my.slot[sno] = NULL;
    }
}

void func_0014DCB0(int sno, const char *s)
{
    if (sno != -1)
        func_0014D7F8(sno, s);
}

/* Add an item with a value. */
void func_0014DCE0(int sno, int value, const char *s)
{
    if (sno != -1) {
        func_0014E770(sno, my.slot[sno]->max, value);
        func_0014D7F8(sno, s);
    }
}

void func_0014DD50(int sno, const char *fmt, ...)
{
    hh_va_list ap;
    char buff[256];

    __builtin_stdarg_start(ap, fmt);
    if (sno != -1) {
        func_001C0FC8(buff, fmt, ap);
#line 372
        ASSERT(strlen(buff)<sizeof(buff));
        func_0014DCB0(sno, buff);
    }
}

#ifdef EVA2_DESKTOP
static int lit;                     /* the chosen line of the running menu is highlighted */
#define LIGHT(level) (lit ? (level) : 0x50)

static void desktop_cursor(Choose *slot, int show)
{
    if (show)
        func_0014F180(slot->cursor);
    else
        func_0014F1D8(slot->cursor);
}

/* The line under the pointer is the chosen one. The wheel moves a long list under it. Returns
 * whether the pointer is on a line. */
static int desktop_mouse(Choose *slot, int n, int over, int ch)
{
    int i, on = 0;

    slot->top += desktop_wheel();
    slot->top = slot->top < 0 ? 0 : slot->top > over ? over : slot->top;
    if (slot->top > 0)
        desktop_hot(HOT_SCROLL, 0x1000, slot->rect.x + slot->rect.w / 2 - 12, slot->rect.y - 20, 24, 18);
    if (slot->top < over)
        desktop_hot(HOT_SCROLL, 0x4000, slot->rect.x + slot->rect.w / 2 - 12, slot->rect.y + n * ch, 24, 18);
    for (i = 0; i < n; i++) {
        if (desktop_hot(HOT_ITEM, slot->flags & 2 ? 0x20 : 0, slot->rect.x, slot->rect.y + i * ch, slot->rect.w, ch)) {
            slot->cur = i;
            on = 1;
        }
    }
    return on;
}
#else
#define LIGHT(level) (level)
#endif

/* Run the menu from item `start`; returns the chosen item's value or -1. */
int func_0014DDF8(int sno, int start)
{
    Choose *slot;
    int ch;
    int n, over;
    int cur, last;
    int mode;
#ifdef EVA2_DESKTOP
    int i;
#endif

    if (sno == -1)
        return -1;
    ch = func_00147C90();
    over = 0;
    slot = my.slot[sno];
    n = slot->rows < slot->max ? slot->rows : slot->max;
    over = slot->rows < slot->max ? slot->max - n : 0;
    if (slot->max == 0) {
        do {
            hhTaskTrans();
        } while (!(padheld() & 0x6F));
        slot->sel = -1;
        slot->result = 1;
        if (slot->flags & 0x10)
            func_00148FD0(0x4F);
        return -1;
    }
    last = -1;
    func_0014F180(slot->cursor);
    func_0014F310(slot->cursor, 0x80);
#ifdef EVA2_DESKTOP
    lit = desktop_lit(0);
    desktop_cursor(slot, lit);
#endif
    func_0014E560(sno, start);
    mode = func_001063E8();
    func_001063F8(9);
    while (1) {
        cur = slot->top + slot->cur;
        if (last != cur) {
            last = cur;
            func_0014F040(slot->cursor, slot->rect.x, slot->rect.y + slot->cur * ch);
            func_0014D980(sno, LIGHT(0x80));
            if (slot->top > 0)
                func_0014C268(slot->win, 8, 1);
            else
                func_0014C268(slot->win, 8, 0);
            if (slot->top < over)
                func_0014C268(slot->win, 0x10, 1);
            else
                func_0014C268(slot->win, 0x10, 0);
            if (slot->cursor_func != NULL)
                slot->cursor_func(cur, slot->cursor_arg);
#ifdef EVA2_DESKTOP
            desktop_cursor(slot, lit);  /* the function may have opened the list again */
#endif
        }
        hhTaskTrans();
#ifdef EVA2_DESKTOP
        i = desktop_lit(desktop_mouse(slot, n, over, ch));
        if (lit != i) {
            lit = i;
            desktop_cursor(slot, lit);
            func_0014F040(slot->cursor, slot->rect.x, slot->rect.y + slot->cur * ch);
            func_0014D980(sno, LIGHT(0x80));
        }
        if (cur != slot->top + slot->cur) {
            cur = slot->top + slot->cur;
            if (slot->flags & 8)
                func_00148FD0(0x3F);
        }
#endif
        if (slot->stop) {
            slot->sel = cur;
            slot->result = 2;
            slot->stop = 0;
            break;
        }
        if ((padheld() & 0x43) && (slot->flags & 4)) {
            slot->sel = -1;
            slot->result = 1;
            if (slot->flags & 0x10)
                func_00148FD0(0x4F);
            break;
        }
        if ((padheld() & 0x2C) && (slot->flags & 2)) {
            if (slot->item[cur].disabled == 0) {
                slot->sel = cur;
                slot->result = 0;
                if (slot->flags & 0x10)
                    func_00148FD0(0x3D);
                break;
            }
            if (slot->flags & 0x10)
                func_00148FD0(0x3E);
        }
        if (padrepeat() & 0x1000) {
            if (slot->cur > 0)
                slot->cur--;
            else if (slot->top > 0)
                slot->top--;
            else if (slot->flags & 1) {
                slot->cur = n - 1;
                if (over > 0)
                    slot->top = over;
            }
            if (slot->flags & 8)
                func_00148FD0(0x3F);
        }
        if (padrepeat() & 0x4000) {
            if (slot->cur + 1 < n)
                slot->cur++;
            else if (slot->top < over)
                slot->top++;
            else if (slot->flags & 1) {
                slot->top = 0;
                slot->cur = 0;
            }
            if (slot->flags & 8)
                func_00148FD0(0x3F);
        }
        if (slot->frame_func != NULL)
            slot->frame_func(sno, slot->frame_arg);
    }
    func_0014F310(slot->cursor, 0x60);
    func_0014D980(sno, LIGHT(0x60));
    func_0014C268(slot->win, 8, 0);
    func_0014C268(slot->win, 0x10, 0);
    func_001063F8(mode);
    return slot->sel != -1 ? slot->item[slot->sel].value : -1;
}

int func_0014E228(int sno, int mask)
{
    if (sno != -1)
        return (my.slot[sno]->flags & mask) != 0;
    return 0;
}

void func_0014E258(int sno, int mask, int on)
{
    if (sno != -1) {
        if (!on)
            my.slot[sno]->flags &= ~mask;
        else
            my.slot[sno]->flags |= mask;
    }
}

void func_0014E2B0(int sno, void (*func)(int i, void *arg), void *arg)
{
    if (sno != -1) {
        my.slot[sno]->cursor_func = func;
        my.slot[sno]->cursor_arg = arg;
    }
}

void func_0014E2D8(int sno, void (*func)(int sno, void *arg), void *arg)
{
    if (sno != -1) {
        my.slot[sno]->frame_func = func;
        my.slot[sno]->frame_arg = arg;
    }
}

/* Draw priority (the parts use prio - 1 and prio). */
void func_0014E300(int sno, int prio)
{
    if (sno != -1) {
        func_0014C918(my.slot[sno]->win, prio - 1);
        func_0014C918(my.slot[sno]->win, prio);
        func_0014F230(my.slot[sno]->cursor, prio - 1);
        func_0014F230(my.slot[sno]->cursor, prio);
        func_0014D0E8(my.slot[sno]->text, prio - 1);
        func_0014D0E8(my.slot[sno]->text, prio);
    }
}

void func_0014E3C0(int sno)
{
    if (sno != -1) {
        func_0014D1B8(my.slot[sno]->text);
        func_0014F1D8(my.slot[sno]->cursor);
        func_0014D790(sno);
    }
}

void func_0014E438(int sno)
{
    if (sno != -1) {
        func_0014C868(my.slot[sno]->win);
        func_0014D128(my.slot[sno]->text);
        func_0014F180(my.slot[sno]->cursor);
#ifdef EVA2_DESKTOP
        desktop_cursor(my.slot[sno], desktop_menu_opens());
#endif
    }
}

void func_0014E4A0(int sno)
{
    if (sno != -1) {
        func_0014C8C0(my.slot[sno]->win);
        func_0014D170(my.slot[sno]->text);
        func_0014F1D8(my.slot[sno]->cursor);
    }
}

/* Make a running menu return. */
void func_0014E508(int sno)
{
    if (sno != -1)
        my.slot[sno]->stop = 1;
}

int func_0014E530(int sno)
{
    if (sno != -1)
        return my.slot[sno]->top + my.slot[sno]->cur;
    return 0;
}

/* Put the cursor on item i, scrolling as needed. */
void func_0014E560(int sno, int i)
{
    Choose *slot;
    int over;

    if (sno != -1 && i >= 0) {
        slot = my.slot[sno];
        if (i >= slot->max)
            i = slot->max - 1;
        over = slot->rows >= slot->max ? 0 : slot->max - slot->rows;
        if (i >= slot->top && i < slot->top + slot->rows) {
            slot->cur = i - slot->top;
            return;
        }
        if (i < over) {
            slot->top = i;
            slot->cur = 0;
        } else {
            slot->top = over;
            slot->cur = i - over;
        }
    }
}

int func_0014E5F8(int sno)
{
    if (sno != -1)
        return my.slot[sno]->result;
    return 0;
}

void func_0014E620(int sno, int result)
{
    if (sno != -1)
        my.slot[sno]->result = result;
}

void func_0014E648(int sno, char **items, int n)
{
    int i;

    if (sno != -1) {
        for (i = 0; i < n; i++)
            func_0014DCB0(sno, items[i]);
    }
}

void func_0014E6B0(int sno, int v)
{
    if (sno != -1)
        func_0014D498(my.slot[sno]->text, v);
}

void func_0014E6F0(int sno, int num, int color)
{
    Choose *slot;

    if (sno != -1) {
        slot = my.slot[sno];
#line 956
        ASSERT(num<MAXITEM);
        slot->item[num].color = color;
    }
}

void func_0014E770(int sno, int num, int value)
{
    Choose *slot;

    if (sno != -1) {
        slot = my.slot[sno];
#line 1005
        ASSERT(num<MAXITEM);
        slot->item[num].value = value;
    }
}

void func_0014E7F0(int sno, int num, int disabled)
{
    if (sno != -1) {
#line 1029
        ASSERT(num<MAXITEM);
        my.slot[sno]->item[num].disabled = disabled;
    }
}

void func_0014E870(int sno)
{
    if (sno != -1)
        func_0014C268(my.slot[sno]->win, 2, 1);
}

void func_0014E8B8(int sno)
{
    if (sno != -1)
        func_0014C268(my.slot[sno]->win, 2, 0);
}

void func_0014E900(int sno, int x, int y)
{
    Choose *slot;
    int ch;

    if (sno != -1) {
        ch = func_00147C90();
        slot = my.slot[sno];
        func_00147B78(&slot->rect, x, y, slot->cols, slot->rows);
        func_0014C2F0(slot->win, x, y);
        func_0014CEB8(slot->text, x, y);
        func_0014F040(slot->cursor, slot->rect.x, slot->rect.y + slot->cur * ch);
    }
}

void func_0014E9D8(int sno, int right)
{
    if (sno != -1)
        func_0014CCD0(my.slot[sno]->win, right);
}

/* Redraw without the highlight. */
void func_0014EA18(int sno)
{
    Choose *slot;

    if (sno != -1) {
        slot = my.slot[sno];
        func_0014D980(sno, 0x50);
        if (slot->cursor_func != NULL)
            slot->cursor_func(slot->cur, slot->cursor_arg);
    }
}

void func_0014EA70(int sno, int fade)
{
    Choose *slot;

    if (sno != -1) {
        slot = my.slot[sno];
        func_0014CC58(slot->win, fade);
        func_0014D358(slot->text, fade);
        func_0014F2A0(slot->cursor, fade);
    }
}

void func_0014EAE8(int sno)
{
    if (sno != -1) {
#line 1195
        ASSERT(my.slot[sno]->max>0);
        func_0014F180(my.slot[sno]->cursor);
        func_0014D980(sno, 0x60);
#ifdef EVA2_DESKTOP
        if (!desktop_lit(0)) {
            desktop_cursor(my.slot[sno], 0);
            func_0014D980(sno, 0x50);
        }
#endif
    }
}

void func_0014EB78(int sno)
{
    if (sno != -1) {
#line 1216
        ASSERT(my.slot[sno]->max>0);
        func_0014F1D8(my.slot[sno]->cursor);
        func_0014D980(sno, 0x50);
    }
}

void func_0014EC08(int sno)
{
    if (sno != -1) {
        my.slot[sno]->save_top = my.slot[sno]->top;
        my.slot[sno]->save_cur = my.slot[sno]->cur;
    }
}

void func_0014EC38(int sno)
{
    if (sno != -1) {
        my.slot[sno]->top = my.slot[sno]->save_top;
        my.slot[sno]->cur = my.slot[sno]->save_cur;
    }
}
