/* The option screen: five items (sound output, message speed, vibration, voice, exit) with a
 * value row each, the help window and the yes/no confirmation; the settings table and the
 * per-item apply callbacks. */
#include "common.h"
#include "game_assert.h"
#include "desktop_pointer.h"

#ifdef EVA2_DESKTOP
static int menu_lit;                /* what is chosen is highlighted */
#else
#define menu_lit 1
#endif

#define NULL 0
#define eOptionMax 5

INCLUDE_RODATA("asm/nonmatchings/option", D_0020FBC0);

INCLUDE_RODATA("asm/nonmatchings/option", D_0020FBD0);

INCLUDE_RODATA("asm/nonmatchings/option", D_0020FBE0);

INCLUDE_RODATA("asm/nonmatchings/option", D_0020FBE8);

INCLUDE_RODATA("asm/nonmatchings/option", D_0020FBF0);

INCLUDE_RODATA("asm/nonmatchings/option", D_0020FBF8);

INCLUDE_RODATA("asm/nonmatchings/option", D_0020FC00);

INCLUDE_RODATA("asm/nonmatchings/option", D_0020FC08);

INCLUDE_RODATA("asm/nonmatchings/option", D_0020FC18);

typedef struct OptVal {                 /* 0xC */
    short slot;                         /* value sprite slot */
    short part;                         /* sheet part */
    short value;
    short x;                            /* offset from the value column */
    const char *name;
} OptVal;

typedef struct OptItem {                /* 0x14 */
    const char *help;
    int type;                           /* setting */
    int part;                           /* title sheet part */
    int count;                          /* values; 0 for the exit item */
    OptVal *val;
} OptItem;

enum OptSelection { OPT_NO_SELECTION = -1 };

typedef struct Option {                 /* 0xC8 */
    OptItem *items;                     /* +0x00 */
    int title[5];                       /* +0x04 title sprites */
    int win[5];                         /* +0x18 value row backgrounds */
    int y[5];                           /* +0x2C */
    int x[5];                           /* +0x40 title x */
    int vx[5];                          /* +0x54 value column x */
    int sel[5];                         /* +0x68 */
    int val[12];                        /* +0x7C value sprites */
    int frame;                          /* +0xAC cursor frame sprite */
    int help;                           /* +0xB0 help window */
    int cur;                            /* +0xB4 */
    int shown;                          /* +0xB8 item the help shows */
    enum OptSelection shownsel;         /* +0xBC value the help shows */
    int alpha;                          /* +0xC0 */
    int count;                          /* +0xC4 */
} Option;

typedef struct WinRect {
    int x, y;
    int w, h;
} WinRect;

typedef struct RectDesc {               /* debug primitive description, type 4 (flat) */
    int type;
    int pri;
    WinRect rect;
    unsigned char col[4];
} RectDesc;

extern struct PadWork D_00215800;
extern unsigned short D_00215814;                               /* pad: repeat */
#define PAD_TRIG (((unsigned short *)&D_00215800)[2])
extern char D_001DE5C0[];               /* exit help: memory card */
extern char D_001DE610[];               /* exit help */
extern OptItem D_001DE658[5];
extern char D_001DE6C0[];               /* frame animation */
extern const char *D_001DE6C4;          /* "update and quit" */
extern const char *D_001DE6C8;          /* "discard and quit" */
extern void (*D_001DE6D0[5])(int v);    /* apply per setting */
extern int D_0038DA78[5];               /* settings */

extern void hhTaskTrans(void);
extern int func_0010FBB0(int se);                               /* SePlay */
extern void func_0010D268(int);
extern int func_00110CF8(void);
extern void func_00110A88(int);
extern void func_00110A30(int);
extern void func_001063F8(int mode);
extern int func_00146000(RectDesc *d);                          /* debug primitive create */
extern void func_00146130(int i);                               /* delete */
extern void func_00146180(int i);                               /* show */
extern void func_00146210(int i, int x, int y);                 /* move */
extern void func_001462F0(int i, int a);                        /* fade */
extern int func_00145498(void (*func)(Option *), Option *arg);  /* per-frame callback */
extern void func_00145530(int task);
extern void func_001490B8(WinRect *r, int x, int y, int w, int h);  /* aligned rectangle */
extern void func_00149118(unsigned char *c, int r, int g, int b, int a);
extern void *func_0014A420(int size);                           /* debug alloc */
extern void func_0014A530(void *p);                             /* debug free */
extern void func_0014B410(int spr);                             /* show */
extern void func_0014B458(int spr);                             /* hide */
extern void func_0014B5A0(int spr, int x, int y);
extern void func_0014B6C8(int spr, int v);
extern int func_0014B898(const char *name, int x, int y, int pri);  /* sprite from archive */
extern void func_0014B988(int spr);                             /* delete */
extern int func_0014BB88(int sheet, int part, int x, int y, int prio);
extern void func_0014BCF8(int spr);
extern void func_0014BDF0(int spr, void *anim);
extern int func_0014C5D0(int x, int y, int cols, int rows, int color);  /* window create */
extern void func_0014C610(int win);
extern void func_0014C670(int win, const char *s);              /* window print */
extern void func_0014C6B0(int win, const char *fmt, ...);       /* window printf */
extern void func_0014C760(int win);                             /* window clear */
extern void func_0014C868(int win);
extern void func_0014C8C0(int win);
extern int func_0014C9F8(int win, int a, int b);                /* yes/no: 0 is yes */
extern int func_0014FAA0(int from, int to, int t, int n);       /* interpolate */
extern int func_0014FAF8(int from, int to, int t, int n);
extern int func_001509E0(const char *path);                     /* archive open */
extern void func_00150A50(int arc);
extern void func_0015ABA0(int);
extern int func_0015C590(void);
extern void func_0016AAC0(int spr, int a);
extern void func_0016AAF0(void);

void func_0017B950(Option *o);
int func_0017C0A0(Option *o, const char *msg);
void func_0017C3F8(void);
void func_0017C438(int type);
int func_0017C548(int type);
void func_0017C5A8(int type, int v);

Option *func_0017B4C8(int sheet, OptItem *it, int count)
{
    Option *ret;
    RectDesc d;
    OptVal *v;
    int i;
    int j;
    int cur;

    ret = func_0014A420(sizeof(Option));
#line 185
    ASSERT(ret!=NULL);
    d.type = 4;
    d.pri = 0x30;
    ret->items = it;
    ret->cur = 0;
    ret->count = count;
    ret->shown = -1;
    ret->shownsel = OPT_NO_SELECTION;
    ret->alpha = 0x80;
    for (i = 0; i < ret->count; i++, it++) {
        ret->y[i] = i * 0x2C + 0x50;
        ret->x[i] = -0xA0;
        ret->vx[i] = 0x210;
        ret->title[i] = func_0014BB88(sheet, it->part, ret->x[i], ret->y[i], 0x30);
        func_0014B410(ret->title[i]);
        cur = func_0017C548(it->type);
        if (it->count > 0) {
            func_001490B8(&d.rect, 0, 0, 0x100, 2);
            func_00149118(d.col, 0xF0, 0xD0, 0x20, 0x80);
            ret->win[i] = func_00146000(&d);
            func_00146180(ret->win[i]);
        } else {
            ret->win[i] = -1;
        }
        ret->sel[i] = 0;
        v = it->val;
        for (j = 0; j < it->count; j++, v++) {
            if (cur == v->value) {
                ret->sel[i] = j;
            }
            ret->val[v->slot] = func_0014BB88(sheet, v->part, ret->vx[i] + v->x, ret->y[i], 0x30);
            func_0014B410(ret->val[v->slot]);
        }
    }
    ret->frame = func_0014B898("opframe", 0, 0, 0x31);
    func_0014BDF0(ret->frame, D_001DE6C0);
    ret->help = func_0014C5D0(0x4000, 0x13E, 0x15, 3, -1);
    func_0014C8C0(ret->help);
    return ret;
}

/* Slide in. */
void func_0017B7D8(Option *o)
{
    int t;
    int i;

    for (t = 0; t < o->count * 4 + 0x1D; t++) {
        for (i = 0; i < o->count; i++) {
            o->x[i] = func_0014FAF8(-0xA0, 8, t, i * 4 + 0x20);
            o->vx[i] = func_0014FAF8(0x210, 0xD8, t, i * 4 + 0x20);
        }
        func_0017B950(o);
        hhTaskTrans();
    }
    func_0014C868(o->help);
    func_0014B410(o->frame);
}

/* Fade out. */
void func_0017B8E0(Option *o)
{
    int t;

    func_0014C8C0(o->help);
    func_0014B458(o->frame);
    t = 0;
    do {
        o->alpha = func_0014FAA0(0x80, 0, t, 0x20);
        hhTaskTrans();
    } while (++t < 0x20);
}

void func_0017B950(Option *o)
{
    OptItem *it;
    OptVal *v;
    int i;
    int j;

    it = o->items;
    for (i = 0; i < o->count; i++, it++) {
        if (o->cur == i && menu_lit) {
            func_0014B6C8(o->title[i], o->alpha);
            func_0014B5A0(o->frame, o->x[i] - 6, o->y[i] - 6);
        } else {
            func_0014B6C8(o->title[i], o->alpha / 2);
        }
        func_0014B5A0(o->title[i], o->x[i], o->y[i]);
        if (o->win[i] != -1) {
            func_00146210(o->win[i], o->vx[i], o->y[i] + 0x18);
            func_001462F0(o->win[i], o->alpha);
        }
        v = it->val;
        for (j = 0; j < it->count; j++, v++) {
            if (o->sel[i] == j) {
                func_0014B6C8(o->val[v->slot], o->alpha);
            } else {
                func_0014B6C8(o->val[v->slot], o->alpha / 2);
            }
            func_0014B5A0(o->val[v->slot], o->vx[i] + v->x, o->y[i]);
        }
    }
}

/* Per frame: slide the current title out, others back, and update the help. */
void func_0017BBC8(Option *o)
{
    OptItem *it;
    int i;

    for (i = 0; i < o->count; i++) {
        if (o->cur == i && menu_lit) {
            if (o->x[i] < 0x18) {
                o->x[i] += 2;
            }
        } else if (o->x[i] >= 9) {
            o->x[i] -= 2;
        }
    }
    if (o->cur != o->shown || o->sel[o->cur] != o->shownsel) {
        func_0014C760(o->help);
        if (o->items[o->cur].count > 0) {
            it = &o->items[o->cur];
            func_0014C6B0(o->help, "現在の設定：%s\n", it->val[o->sel[o->cur]].name);
        }
        if (o->cur == o->count - 1) {
            func_0014C670(o->help, func_0015C590() == 1 ? D_001DE5C0 : D_001DE610);
        } else {
            func_0014C670(o->help, o->items[o->cur].help);
        }
        o->shown = o->cur;
        o->shownsel = o->sel[o->cur];
    }
#ifdef EVA2_DESKTOP
    if (!menu_lit)
        func_0014B458(o->frame);
#endif
    func_0017B950(o);
}

func_0017BD70(Option *o)
{
    OptItem *it;
    OptVal *v;
    int i;
    int j;

    it = o->items;
    for (i = 0; i < o->count; i++, it++) {
        func_0014BCF8(o->title[i]);
        v = it->val;
        if (o->win[i] != -1) {
            func_00146130(o->win[i]);
        }
        for (j = 0; j < it->count; j++, v++) {
            func_0014BCF8(o->val[v->slot]);
        }
    }
    func_0014B988(o->frame);
    func_0014C610(o->help);
    do {
        func_0014A530(o);   /* not a tail call in the original */
    } while (0);
}

#ifdef EVA2_DESKTOP
/* The setting under the pointer is the chosen one. A click on a value takes it. */
static void desktop_mouse(Option *o)
{
    int i, j, hot, at = o->cur, on = 0;

    for (i = 0; i < o->count; i++) {
        OptVal *v = o->items[i].val;

        if (desktop_hot(HOT_ITEM, i == o->count - 1 ? 0x20 : 0x2000, o->x[i], o->y[i], func_0014B9D8(o->title[i]), func_0014BA18(o->title[i])))
            at = i, on = 1;
        for (j = 0; j < o->items[i].count; j++, v++) {
            int no = o->val[v->slot];

            hot = desktop_hot(HOT_ITEM, 0, o->vx[i] + v->x, o->y[i], func_0014B9D8(no), func_0014BA18(no));
            if (hot)
                at = i, on = 1;
            if (hot == 2 && o->sel[i] != j) {
                o->sel[i] = j;
                func_0010FBB0(0x3D);
            }
        }
    }
    if (at != o->cur) {
        o->cur = at;
        func_0010FBB0(0x3F);
    }
    on = desktop_lit(on);
    if (on && !menu_lit)
        func_0014B410(o->frame);
    menu_lit = on;
}
#endif

/* Input loop: 1 to keep the new settings, 0 to discard them. */
int func_0017BE80(Option *o)
{
    OptItem *items;
    int n;
    int r;

    items = o->items;
    while (1) {
        hhTaskTrans();
#ifdef EVA2_DESKTOP
        desktop_mouse(o);
#endif
        if (D_00215814 & 0x1000) {
            func_0010FBB0(0x3F);
            if (--o->cur < 0) {
                o->cur = o->count - 1;
            }
            continue;
        }
        if (D_00215814 & 0x4000) {
            func_0010FBB0(0x3F);
            if (++o->cur >= o->count) {
                o->cur = 0;
            }
            continue;
        }
        n = items[o->cur].count;
        if (n > 0) {
            if (D_00215814 & 0x2000) {
                func_0010FBB0(0x3F);
                o->sel[o->cur]++;
                if (o->sel[o->cur] >= n) {
                    o->sel[o->cur] = 0;
                }
                continue;
            }
            if (D_00215814 & 0x8000) {
                func_0010FBB0(0x3F);
                o->sel[o->cur]--;
                if (o->sel[o->cur] < 0) {
                    o->sel[o->cur] = n - 1;
                }
                continue;
            }
        }
        if (PAD_TRIG & 0x2C) {
            func_0010FBB0(0x3D);
            if (o->cur == o->count - 1 && func_0017C0A0(o, D_001DE6C4)) {
                r = 1;
                break;
            }
        } else if (PAD_TRIG & 0x43) {
            func_0010FBB0(0x4F);
            if (func_0017C0A0(o, D_001DE6C8)) {
                r = 0;
                break;
            }
        }
    }
    hhTaskTrans();
    return r;
}

int func_0017C0A0(Option *o, const char *msg)
{
    int win;
    int r;

    win = o->help;
    func_0014C760(win);
    func_0014C670(win, msg);
    r = func_0014C9F8(win, 0, 1);
    o->shownsel = OPT_NO_SELECTION;
    o->shown = -1;
    return r == 0;
}

/* Store the selected values. */
void func_0017C110(Option *o)
{
    int i;
    OptItem *it = o->items;
    for (i = 0; i < o->count; i++, it++) {
        if (it->count > 0)
            func_0017C5A8(it->type, it->val[o->sel[i]].value);
    }
}

INCLUDE_RODATA("asm/nonmatchings/option", D_0020FC60);

INCLUDE_RODATA("asm/nonmatchings/option", D_0020FC90);

/* The option screen; 1 when the settings were kept. */
int func_0017C1A8(void)
{
    int bg;
    int sheet;
    Option *o;
    int task;
    int r;

    r = 0;
#ifdef EVA2_DESKTOP
    menu_lit = desktop_menu_opens();
#endif
    bg = func_0014B898("sash21", 0, 0, 0x64);
    sheet = func_0014B898("option", 0, 0, 0x64);
    func_0016AAC0(bg, 0x30);
    o = func_0017B4C8(sheet, D_001DE658, 5);
    task = func_00145498(func_0017BBC8, o);
    func_0017B7D8(o);
    if (func_0017BE80(o)) {
        r = 1;
        func_0017C110(o);
    }
    func_0017B8E0(o);
    func_0017BD70(o);
    if (task >= 0) {
        func_00145530(task);
    }
    func_0016AAF0();
    func_0014B988(bg);
    func_0014B988(sheet);
    return r;
}

int func_0017C2B8(void)
{
    int r;
    int arc;
    int st;

    st = func_00110CF8();
    switch (st) {
    case 2:
        func_00110A88(0x1E);
    case 4:
        while (func_00110CF8() != 1) {
            hhTaskTrans();
        }
        break;
    }
    if (func_0015C590() == 1 || func_0015C590() == 5) {
        r = func_0017C1A8();
    } else {
        arc = func_001509E0("game/option.har");
        func_001063F8(9);
        r = func_0017C1A8();
        func_001063F8(0);
        func_00150A50(arc);
    }
    func_0017C3F8();
    if (st == 2) {
        func_00110A30(0x1E);
    }
    return r;
}

void func_0017C3C0(void)
{
    int i;

    for (i = eOptionMax - 1; i >= 0; i--) {
        D_0038DA78[i] = 0;
    }
}

/* Apply every setting. */
void func_0017C3F8(void)
{
    int i;

    for (i = 0; i < eOptionMax; i++) {
        func_0017C438(i);
    }
}

void func_0017C438(int type)
{
    void (*f)(int v);

#line 642
    ASSERT(type<eOptionMax);
    f = D_001DE6D0[type];
    if (f != NULL) {
        f(func_0017C548(type));
    }
}

void func_0017C4A8(int v)
{
    func_0010D268(v == 0);
}

void func_0017C4C0(int v)
{
    int speed;

    speed = 0x3C;
    switch (v) {
    case 0:
        break;
    case 1:
        speed = 0x28;
        break;
    case 2:
        speed = 0x50;
        break;
    default:
#line 666
        ASSERT(0);
        break;
    }
    func_0015ABA0(speed);
}

void func_0017C540(void) {
}

int func_0017C548(int type)
{
    int *opt = D_0038DA78;

#line 682
    ASSERT(type<eOptionMax);
    return opt[type];
}

void func_0017C5A8(int type, int v)
{
    int *opt = D_0038DA78;

#line 691
    ASSERT(type<eOptionMax);
    opt[type] = v;
}
