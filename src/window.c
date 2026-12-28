/* window.c: framed windows (shadow, title tab, gradient frame and a text window), the
 * key-wait cursor, choice windows built on them, and model sets loaded from an archive. */
#include "common.h"
#include "game_assert.h"
#include "desktop_pointer.h"

#define NULL 0

typedef __builtin_va_list hh_va_list;

typedef struct WinRect {
    int x, y;                       /* +0x0 */
    int w, h;                       /* +0x8 */
} WinRect;

typedef struct Window {
    int w, h;                       /* +0x00 */
    int tw, th;                     /* +0x08 title sprite size */
    int mask;                       /* +0x10 buttons that close a key wait */
    int title;                      /* +0x14 title sprite, -1 when none */
    int text;                       /* +0x18 text window */
    int prim[10];                   /* +0x1C shadow, tab shadow, tab, frame pieces */
    WinRect r;                      /* +0x44 */
    int prio;                       /* +0x54 */
} Window;

typedef struct WinMgr {
    Window win[16];
    Window *used[16];               /* +0x580 D_0031D690 */
} WinMgr;

typedef struct ChoiceWin {
    int win;
    int choose;
} ChoiceWin;

typedef struct ChoiceMgr {
    ChoiceWin slot[4];
    ChoiceWin *used[4];             /* +0x20 D_0031D6F0 */
} ChoiceMgr;

/* A set of objects and textures loaded from one archive. */
typedef struct ModelSet {
    int nobj;                       /* +0x0 */
    int ntex;                       /* +0x4 */
    HHObject **obj;                 /* +0x8 */
    void **tex;                     /* +0xC */
} ModelSet;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

extern WinMgr D_0031D110;
extern ChoiceMgr D_0031D6D0;
extern signed char D_001DE3E0[40];                              /* key cursor bounce */
extern unsigned short D_00215804;                               /* pad: trigger */

extern int func_0016ABE8(void);                                 /* free window slot */
extern int func_0014B9D8(int spr);                              /* sprite width */
extern int func_0014BA18(int spr);                              /* sprite height */
extern void func_00147B78(WinRect *r, int x, int y, int w, int h);
extern int func_0016B250(int w, int h, int z);
extern int func_0016B2A8(int w, int h, int z);
extern int func_0016AEA8(int w, int h, int z);
extern int func_0016AF90(int t, int n, int w, int h, int z);
extern int func_0016B090(int t, int n, int w, int h, int z);
extern int func_0016B180(int t, int n, int w, int h, int z);
extern int func_0016ACF8(int w, int h, int z);
extern int func_0016ADD0(int w, int h, int z);
extern int func_0014CFB0(int x, int y, int w, int h, int prio); /* text window */
extern void func_0014B668(int spr, int prio);
extern void func_0014D0A0(int text);
extern void func_00146130(int prim);
extern void func_0014D1B8(int text, const char *s);
extern void func_0014D690(int text, const char *s);
extern void func_0014D1F8(int text, const char *s);
extern void func_0014D2A8(int text, const char *fmt, hh_va_list ap);
extern void func_0014B410(int spr);
extern void func_0014B458(int spr);
extern void func_0014D128(int text);
extern void func_0014D170(int text);
extern void func_00146180(int prim);
extern void func_001461C8(int prim);
extern void func_0014B838(int spr, int a);
extern void func_0014D430(int text, int a);
extern void func_00146368(int prim, int a);
extern void func_00146210(int prim, int x, int y);
extern void func_0014CEB8(int text, int x, int y);
extern void func_0014B5A0(int spr, int x, int y);
extern void func_001462F0(int prim, int a);
extern void func_0014D358(int text, int a);
extern void func_0014B6C8(int spr, int a);
extern void func_001462A0(int prim, int prio);
extern void func_0014D0E8(int text, int prio);
extern int func_0014BF30(const char *name);
extern void func_0014BF50(int sheet);
extern int func_0014BB88(int sheet, int part, int x, int y, int prio);
extern void func_0014BCF8(int spr);
extern void hhTaskTrans(void);
extern void func_0010FBB0(int se);
extern char *func_0016DA78(void);                               /* message buffer */
extern void func_0016DA90(char *buf);
extern void func_0014D618(int text, int k);
extern void func_0014D700(int text, int id);
extern void func_00148FD0(int se);
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern int func_0014DAB0(int x, int y, int w, int h, int prio); /* choose */
extern void func_0014E8B8(int ch);
extern void func_0014E9D8(int ch, int a);
extern void func_0014DC50(int ch);
extern void func_0014DCB0(int ch, const char *s);
extern void func_0014E2B0(int ch, void (*func)(int, void *), void *arg);
extern int func_0014DDF8(int ch, int start);
extern void func_0014E3C0(int ch);
extern void func_0014E438(int ch);
extern void func_0014E4A0(int ch);
extern void func_0014E2D8(int ch, void (*func)(int, void *), void *arg);
extern void func_0014E508(int ch);
extern int func_0014E5F8(int ch);
extern void func_0014E900(int ch, int x, int y);
extern void func_0014EA18(int ch);
extern void func_0014EA70(int ch, int a);
extern void func_0014EAE8(int ch);
extern void func_0014EB78(int ch);
extern void *func_0014A420(int size);                           /* debug alloc */
extern void func_0014A530(void *p);                             /* debug free */
extern int hhFileArchiveLoad(const char *name);
extern unsigned short func_00115010(int arc);                   /* archive entry count */
extern int func_00115100(int arc, int *ids, int type);
extern void func_00114F88(int arc);                             /* archive free */
extern void *func_00130A98(int id, int b);                      /* texture by ID */
extern void func_00130728(void *tex);                           /* texture release */
extern HHObject *hhObjectGetByID(int id);
extern void hhObjectDestroy(HHObject *obj);
extern void func_001213D8(HHObject *obj, int show);
extern void func_00122D88(HHObject *self, unsigned short type, void (*fn)(HHObject *, void *), void *arg);
extern void func_0016CCB0(HHObject *obj, void *arg);
void func_0016BA68(int sno, int x, int y);
void func_0016CB40(ModelSet *ms, int x, int y);
void func_0016CC38(ModelSet *ms, int prio);

#line 400
/* Opens a w*h window at (x, y) with an optional title sprite; returns its slot. */
int func_0016B308(int x, int y, int w, int h, int title, int prio)
{
    WinRect r;
    int sno, tw, th, i;
    int ox, oy, ow;
    Window *win;

    sno = func_0016ABE8();
#line 421
    ASSERT(sno!=-1);
    win = &D_0031D110.win[sno];
    D_0031D110.used[sno] = win;
    {
        int *p = win->prim;

        for (i = 0; i < 10; i++)
            *p++ = -1;
    }
    tw = func_0014B9D8(title);
    th = func_0014BA18(title);
    D_0031D110.used[sno]->w = w;
    D_0031D110.used[sno]->h = h;
    D_0031D110.used[sno]->tw = tw;
    D_0031D110.used[sno]->th = th;
    D_0031D110.used[sno]->title = title;
    if (title == -1) {
        ox = 0;
        oy = 0;
        ow = 0;
    } else {
        ox = tw + 12;
        oy = th + 4;
        ow = 8;
    }
    func_00147B78(&D_0031D110.used[sno]->r, x, y, w, h);
    D_0031D110.used[sno]->prio = prio;
    func_00147B78(&r, x, y, w, h);
    r.x -= 10;
    r.y -= 10;
    r.w += 20;
    r.h += 20;
    if (title == -1) {
        D_0031D110.used[sno]->prim[0] = func_0016B250(r.w, r.h, prio);
        D_0031D110.used[sno]->prim[3] = func_0016AEA8(r.w, 2, prio);
        D_0031D110.used[sno]->prim[7] = func_0016ACF8(2, r.h + oy, prio);
        D_0031D110.used[sno]->prim[8] = func_0016ADD0(2, r.h, prio);
        D_0031D110.used[sno]->prim[9] = func_0016AEA8(r.w, 2, prio);
    } else {
        D_0031D110.used[sno]->prim[0] = func_0016B250(r.w, r.h, prio);
        D_0031D110.used[sno]->prim[1] = func_0016B2A8(ow, oy, prio);
        D_0031D110.used[sno]->prim[2] = func_0016B250(ox, oy, prio);
        D_0031D110.used[sno]->prim[3] = func_0016AF90(ox, r.w, ox, 2, prio);
        D_0031D110.used[sno]->prim[4] = func_0016B090(ox + ow, r.w, r.w - ox - ow, 2, prio);
        D_0031D110.used[sno]->prim[5] = func_0016B180(ox, r.w, ow, oy, prio);
        D_0031D110.used[sno]->prim[6] = func_0016B180(ox, r.w, ow, oy, prio);
        D_0031D110.used[sno]->prim[7] = func_0016ACF8(2, r.h + oy, prio);
        D_0031D110.used[sno]->prim[8] = func_0016ADD0(2, r.h, prio);
        D_0031D110.used[sno]->prim[9] = func_0016AEA8(r.w, 2, prio);
    }
    D_0031D110.used[sno]->mask = 0xFF;
    D_0031D110.used[sno]->text = func_0014CFB0(x, y, w, h, prio);
    func_0014B668(D_0031D110.used[sno]->title, prio);
    func_0016BA68(sno, x, y);
    return sno;
}

/* Closes window sno. */
void func_0016B690(int sno)
{
    int i;

    if (sno != -1) {
        func_0014D0A0(D_0031D110.used[sno]->text);
        for (i = 0; i < 10; i++)
            func_00146130(D_0031D110.used[sno]->prim[i]);
        D_0031D110.used[sno] = NULL;
    }
}

int func_0016B728(int x, int y, int w, int h, int title, int prio)
{
    return func_0016B308(x, y, w, h, title, prio);
}

void func_0016B740(int sno)
{
    if (sno != -1)
        func_0016B690(sno);
}

void func_0016B770(int sno, const char *s)
{
    if (sno != -1)
        func_0014D1B8(D_0031D110.used[sno]->text, s);
}

void func_0016B7B0(int sno, const char *s)
{
    if (sno != -1)
        func_0014D690(D_0031D110.used[sno]->text, s);
}

void func_0016B7F0(int sno, const char *s)
{
    if (sno != -1)
        func_0014D1F8(D_0031D110.used[sno]->text, s);
}

void func_0016B830(int sno, const char *fmt, ...)
{
    hh_va_list ap;

    __builtin_stdarg_start(ap, fmt);
    if (sno != -1)
        func_0014D2A8(D_0031D110.used[sno]->text, fmt, ap);
}

/* Shows window sno. */
void func_0016B8A0(int sno)
{
    int i;

    if (sno != -1) {
        func_0014B410(D_0031D110.used[sno]->title);
        func_0014D128(D_0031D110.used[sno]->text);
        for (i = 0; i < 10; i++)
            func_00146180(D_0031D110.used[sno]->prim[i]);
    }
}

/* Hides window sno. */
void func_0016B930(int sno)
{
    int i;

    if (sno != -1) {
        func_0014B458(D_0031D110.used[sno]->title);
        func_0014D170(D_0031D110.used[sno]->text);
        for (i = 0; i < 10; i++)
            func_001461C8(D_0031D110.used[sno]->prim[i]);
    }
}

void func_0016B9C0(int sno, int a)
{
    int i;

    if (sno != -1) {
        func_0014B838(D_0031D110.used[sno]->title, a);
        func_0014D430(D_0031D110.used[sno]->text, a);
        for (i = 0; i < 10; i++)
            func_00146368(D_0031D110.used[sno]->prim[i], a);
    }
}

/* Moves window sno to (x, y). */
void func_0016BA68(int sno, int x, int y)
{
    WinRect r;
    int ox, oy, ow;
    Window *win;

    if (sno != -1) {
        win = D_0031D110.used[sno];
        if (win->title == -1) {
            ox = 0;
            oy = 0;
            ow = 0;
        } else {
            ow = 8;
            ox = win->tw + 12;
            oy = win->th + 4;
        }
        func_00147B78(&r, x, y, D_0031D110.used[sno]->w, D_0031D110.used[sno]->h);
        r.x -= 10;
        r.y -= 10;
        r.w += 18;
        r.h += 18;
        func_00146210(D_0031D110.used[sno]->prim[7], r.x, r.y - oy);
        func_00146210(D_0031D110.used[sno]->prim[8], r.x + r.w, r.y);
        func_00146210(D_0031D110.used[sno]->prim[9], r.x, r.y + r.h);
        func_00146210(D_0031D110.used[sno]->prim[3], r.x, r.y - oy);
        func_00146210(D_0031D110.used[sno]->prim[4], r.x + ox + ow, r.y);
        func_00146210(D_0031D110.used[sno]->prim[5], r.x + ox, r.y - oy);
        func_00146210(D_0031D110.used[sno]->prim[6], r.x + ox, r.y - oy + 1);
        func_00146210(D_0031D110.used[sno]->prim[0], r.x, r.y);
        func_00146210(D_0031D110.used[sno]->prim[2], r.x, r.y - oy);
        func_00146210(D_0031D110.used[sno]->prim[1], r.x + ox, r.y - oy);
        func_0014CEB8(D_0031D110.used[sno]->text, x, y);
        func_0014B5A0(D_0031D110.used[sno]->title, r.x + 8, r.y - oy + 6);
    }
}

/* Fades window sno. */
void func_0016BC90(int sno, int a)
{
    int i;

    if (sno != -1) {
        for (i = 0; i < 10; i++)
            func_001462F0(D_0031D110.used[sno]->prim[i], a);
        func_0014D358(D_0031D110.used[sno]->text, a);
        func_0014B6C8(D_0031D110.used[sno]->title, a);
    }
}

/* Sets window sno's draw priority. */
void func_0016BD68(int sno, int prio)
{
    int i;

    if (sno != -1) {
        for (i = 0; i < 10; i++)
            func_001462A0(D_0031D110.used[sno]->prim[i], prio);
        func_0014D0E8(D_0031D110.used[sno]->text, prio);
        func_0014B668(D_0031D110.used[sno]->title, prio);
    }
}

/* Fades the shadow and the title tab. */
void func_0016BE40(int sno, int a)
{
    Window **w = &D_0031D110.used[sno];

    if (sno != -1) {
        func_001462F0((*w)->prim[0], a);
        func_001462F0((*w)->prim[2], a);
        func_001462F0((*w)->prim[1], a);
    }
}

void func_0016BEC0(int sno, int prio)
{
    Window **w = &D_0031D110.used[sno];

    if (sno != -1) {
        func_001462A0((*w)->prim[0], prio);
        func_001462A0((*w)->prim[2], prio);
        func_001462A0((*w)->prim[1], prio);
    }
}

/* Waits for a key with a bouncing cursor in the corner of window sno. */
void func_0016BF40(int sno)
{
    int h[2];
    int sw, sh, i;

    if (sno != -1) {
        h[0] = func_0014BF30("window01");
        h[1] = func_0014BB88(h[0], 12, 0, 0, D_0031D110.used[sno]->prio);
        sw = func_0014B9D8(h[1]);
        sh = func_0014BA18(h[1]);
        func_0014B410(h[1]);
        i = 0;
        do {
            func_0014B5A0(h[1], D_0031D110.used[sno]->r.x + D_0031D110.used[sno]->r.w - sw / 3,
                          D_0031D110.used[sno]->r.y + D_0031D110.used[sno]->r.h - sh / 3 - D_001DE3E0[i]);
            hhTaskTrans();
            DESKTOP_NEXT();
            i = i < 39 ? i + 1 : 0;
        } while (!(D_00215804 & D_0031D110.used[sno]->mask));
        func_0010FBB0(0x4E);
        func_0014BCF8(h[1]);
        func_0014BF50(h[0]);
    }
}

/* Prints a message: "$l" starts a new page, "$k" waits for a key. */
void func_0016C0A8(int sno, const char *s)
{
    char *buf = func_0016DA78();
    char *d = buf;
    char *line = buf;

    while (*s) {
        if (*s == '$') {
            if (s[1] == 'k') {
                *d = 0;
                s += 2;
                func_0016B7F0(sno, line);
                func_0016BF40(sno);
                line = d;
                continue;
            }
            if (s[1] == 'l') {
                s += 2;
                func_0016B770(sno, line);
                line = buf;
                d = buf;
                if (*s == '\n')
                    s++;
                continue;
            }
        }
        *d++ = *s++;
    }
    *d = 0;
    func_0016B7F0(sno, line);
    func_0016BF40(sno);
    func_0016DA90(buf);
}

void func_0016C1D0(int sno, int k)
{
    if (sno != -1)
        func_0014D618(D_0031D110.used[sno]->text, k);
}

void func_0016C210(int sno, int id)
{
    if (sno != -1)
        func_0014D700(D_0031D110.used[sno]->text, id);
}

void func_0016C250(int sno)
{
    if (sno != -1)
        func_00148FD0(0x4B);
}

void func_0016C280(int sno, int mask)
{
    if (sno != -1)
        D_0031D110.used[sno]->mask = mask;
}

/* The first free choice window, -1 when all four are used. */
int func_0016C2A8(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (!D_0031D6D0.used[i])
            return i;
    }
    return -1;
}

void func_0016C2F0(void)
{
    func_001BD148(&D_0031D6D0, 0, sizeof(D_0031D6D0));
}

void func_0016C318(void)
{
    func_001BD148(&D_0031D6D0, 0, sizeof(D_0031D6D0));
}

/* Opens a choice window: a window with a choose list in it. */
int func_0016C340(int x, int y, int w, int h, int title, int prio)
{
    int n = func_0016C2A8();
    int ch;

    if (n != -1) {
        D_0031D6D0.used[n] = &D_0031D6D0.slot[n];
        D_0031D6D0.used[n]->win = func_0016B728(x, y, w, h, title, prio);
        ch = func_0014DAB0(x, y, w, h, prio);
        D_0031D6D0.used[n]->choose = ch;
        func_0014E8B8(ch);
        func_0014E9D8(D_0031D6D0.used[n]->choose, 1);
    }
    return n;
}

void func_0016C440(int n)
{
    ChoiceWin **u;

    if (n != -1) {
        u = &D_0031D6D0.used[n];
        func_0016B740((*u)->win);
        func_0014DC50((*u)->choose);
        *u = NULL;
    }
}

void func_0016C490(int n, const char *s)
{
    if (n != -1)
        func_0014DCB0(D_0031D6D0.used[n]->choose, s);
}

void func_0016C4D0(int n, void (*func)(int, void *), void *arg)
{
    if (n != -1)
        func_0014E2B0(D_0031D6D0.used[n]->choose, func, arg);
}

int func_0016C510(int n, int start)
{
    if (n != -1)
        return func_0014DDF8(D_0031D6D0.used[n]->choose, start);
    return -1;
}

void func_0016C550(int n)
{
    if (n != -1)
        func_0014E3C0(D_0031D6D0.used[n]->choose);
}

void func_0016C590(int n)
{
    ChoiceWin **u;

    if (n != -1) {
        u = &D_0031D6D0.used[n];
        func_0016B8A0((*u)->win);
        func_0014E438((*u)->choose);
    }
}

void func_0016C5E8(int n)
{
    ChoiceWin **u;

    if (n != -1) {
        u = &D_0031D6D0.used[n];
        func_0016B930((*u)->win);
        func_0014E4A0((*u)->choose);
    }
}

void func_0016C640(int n, void (*func)(int, void *), void *arg)
{
    if (n != -1)
        func_0014E2D8(D_0031D6D0.used[n]->choose, func, arg);
}

void func_0016C680(int n)
{
    if (n != -1)
        func_0014E508(D_0031D6D0.used[n]->choose);
}

int func_0016C6C0(int n)
{
    if (n != -1)
        return func_0014E5F8(D_0031D6D0.used[n]->choose);
    return 0;
}

void func_0016C700(int n, int x, int y)
{
    ChoiceWin **u = &D_0031D6D0.used[n];

    if (n != -1) {
        func_0016BA68((*u)->win, x, y);
        func_0014E900((*u)->choose, x, y);
    }
}

void func_0016C780(int n)
{
    if (n != -1)
        func_0014EA18(D_0031D6D0.used[n]->choose);
}

void func_0016C7C0(int n, int a)
{
    ChoiceWin **u = &D_0031D6D0.used[n];

    if (n != -1) {
        func_0016BC90((*u)->win, a);
        func_0014EA70((*u)->choose, a);
    }
}

void func_0016C830(int n)
{
    if (n != -1)
        func_0014EAE8(D_0031D6D0.used[n]->choose);
}

void func_0016C870(int n)
{
    if (n != -1)
        func_0014EB78(D_0031D6D0.used[n]->choose);
}

ModelSet *func_0016C8D0(const char *name, int x, int y, int prio);

ModelSet *func_0016C8B0(const char *name)
{
    return func_0016C8D0(name, 0, 0, 100);
}

/* Loads every texture and object in archive name and places the objects at (x, y). */
ModelSet *func_0016C8D0(const char *name, int x, int y, int prio)
{
    ModelSet *ms = func_0014A420(sizeof(ModelSet));
    int arc = hhFileArchiveLoad(name);
    int *ids = func_0014A420(func_00115010(arc) * 4);
    int i;

    ms->ntex = func_00115100(arc, ids, 0x10000000);
    ms->tex = func_0014A420(ms->ntex * 0x130);
    for (i = 0; i < ms->ntex; i++)
        ms->tex[i] = func_00130A98(ids[i] & 0xFFFFFF, 0);
    ms->nobj = func_00115100(arc, ids, 0x11000000);
    ms->obj = func_0014A420(ms->ntex * 0x130);
    for (i = 0; i < ms->nobj; i++)
        ms->obj[i] = hhObjectGetByID(ids[i] & 0xFFFFFF);
    func_0014A530(ids);
    func_00114F88(arc);
    func_0016CB40(ms, x, y);
    func_0016CC38(ms, prio);
    return ms;
}

void func_0016CA90(ModelSet *ms)
{
    int i;

    for (i = 0; i < ms->nobj; i++)
        hhObjectDestroy(ms->obj[i]);
    func_0014A530(ms->obj);
    for (i = 0; i < ms->ntex; i++)
        func_00130728(ms->tex[i]);
    func_0014A530(ms->tex);
    func_0014A530(ms);
    do { } while (0);
}

void func_0016CB40(ModelSet *ms, int x, int y)
{
    Vec4 v;
    int i;

    v.x = x;
    v.y = y;
    v.z = 0;
    for (i = 0; i < ms->nobj; i++) {
        HHObject *obj = ms->obj[i];

        *(Vec4 *)obj->pos = v;
        obj->flags |= 0x440000;
    }
}

void func_0016CBC8(ModelSet *ms, int show)
{
    int i;

    for (i = 0; i < ms->nobj; i++)
        func_001213D8(ms->obj[i], show);
}

void func_0016CC38(ModelSet *ms, int prio)
{
    int i;

    for (i = 0; i < ms->nobj; i++)
        func_00122D88(ms->obj[i], 0x5053, func_0016CCB0, &prio);
}
