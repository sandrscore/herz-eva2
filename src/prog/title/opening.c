#include "common.h"
#include "desktop_place.h"
#include "hahig/hhobject.h"
#include "prog.h"
#include "desktop_pointer.h"

#ifdef EVA2_DESKTOP
static int menu_lit;                /* what is chosen is highlighted */
#else
#define menu_lit 1
#endif

#ifdef EVA2_DESKTOP
#define MENU_ROWS 5                 /* with Extras and Quit */
#define MENU_TOP 168
#define MENU_STEP 53
#else
#define MENU_ROWS 3
#define MENU_TOP 200
#define MENU_STEP 60
#endif

/* Maker logos, the opening movie and the title menu with its ring cursor effect. */

/* An expanding ring drawn by a plain object with a primitive object as its brush. */
typedef struct Ring {
    short x, y;                     /* +0x00 */
    short r;                        /* +0x04 radius */
    HHObject *prim;                 /* +0x08 */
    void (*draw)(HHObject *self, void *work);   /* +0x0C the primitive's own draw callback */
} Ring;

#define RING_OBJTYPE 0x5550
#define RING_MAX 8

/* Sprites of the title screen. */
typedef struct TitleSpr {
    int logo;                       /* +0x00 */
    int parts;                      /* +0x04 sheet the menu items are cut from */
    int start;                      /* +0x08 "press start" */
    int item[MENU_ROWS];            /* +0x0C */
    int black;                      /* +0x18 */
    int trail[5];                   /* +0x1C afterimages of the logo */
} TitleSpr;

extern unsigned short D_00215804[];             /* pad: trigger, as the debug module publishes it */
extern unsigned short D_00215814;               /* pad: repeat */
extern int D_001D3910;                          /* debug switches */
extern int D_title_01F05648;                    /* ring task */
extern int D_title_01F0564C;                    /* next free ring */
extern HHObject *D_title_01F05650[RING_MAX];

extern int func_0017C2B8(void);                 /* option screen */
extern int func_0017F1B0(void);                 /* load screen */
extern int func_0017F700(void);                 /* any scenario cleared */
extern int func_0017F748(void);                 /* a save exists */
extern void func_00183618(const char *name);    /* play a movie */
extern void viewer_open(const char *har, int id);              /* backdrop */
extern void viewer_close(void);
extern void viewer_ambient_set(float x, float y, float z);
extern void func_title_01F03688(void);
extern void func_title_01F036B0(void);
extern int func_title_01F03898(void);
extern int func_title_01F02708(void);

#ifdef EVA2_DESKTOP
extern void desktop_backdrop_open(const char *name);            /* makes it wide enough */
extern void desktop_backdrop_close(void);
extern int desktop_title_item(int which, int sheet, int x, int y, int prio);
extern CROSS void desktop_quit(void);                           /* once picture and sound have faded */
#endif

void func_title_01F01058(TitleSpr *s, int *item);
void func_title_01F01148(TitleSpr *s);
void func_title_01F012B8(int no, int t);

/* Wait, ending early on a button when skip is set. */
void func_title_01F00440(int frames, int skip)
{
    int i;

    for (i = 0; i < frames; i++) {
        hhTaskTrans();
        if (skip && (D_00215804[0] & 0xFFF))
            break;
    }
}

#ifdef EVA2_DESKTOP
/* A logo with the disc's fades and frames. Circle, cross or start ends it with a short fade from
 * the brightness it has. */
static void logo_show(int no, int frames)
{
    int t, alpha, out = 48;

    func_0014B410(no);
    for (t = 1; t <= 48 + 1 + frames; t++) {
        alpha = t < 48 ? func_0014FAA0(0, 0x80, t, 48) : 0x80;
        func_0014B6C8(no, alpha);
        hhTaskTrans();
        if (D_00215804[0] & 0x860) {
            out = 12;
            break;
        }
    }
    for (t = 1; t <= out; t++) {
        func_0014B6C8(no, func_0014FAA0(alpha, 0, t, out));
        hhTaskTrans();
    }
    hhTaskTrans();
    func_0014B458(no);
}
#endif

void func_title_01F004B0(void)
{
    int no = func_0014B898("bandai", 0x4000, 0x4000, 0x40);

#ifdef EVA2_DESKTOP
    logo_show(no, 180);
#else
    func_0014B738(no, 48);
    func_title_01F00440(180, 0);
    func_0014B7B8(no, 48);
#endif
    func_0014B988(no);
}

void func_title_01F00510(void)
{
    int no = func_0014B898("alfa", 0x4000, 0x4000, 0x40);

    PLACE_SPRITE(no, BAR);          /* its white and its line go on */
#ifdef EVA2_DESKTOP
    logo_show(no, 120);
#else
    func_0014B738(no, 48);
    func_title_01F00440(120, 0);
    func_0014B7B8(no, 48);
#endif
    func_0014B988(no);
}

int func_title_01F00570(void)
{
    if (D_001D3910 & 1)
        return 0;
    func_title_01F004B0();
    func_title_01F00510();
    func_00183618("movie/opening.pss");
    return 0;
}

extern int func_title_01F00B40(int sel);

/* What the title mode does for a menu row, and back. */
static __inline__ int title_item(int row)
{
    switch (row) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
#ifdef EVA2_DESKTOP
    case 3: return 4;               /* Extras: eTitleExtras in title.c */
#endif
    default: return 3;
    }
}

static __inline__ int title_row(int item)
{
    switch (item) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
#ifdef EVA2_DESKTOP
    case 4: return 3;
#endif
    default: return -1;
    }
}

int func_title_01F005B8(int sel)
{
    return func_title_01F00B40(title_row(sel));
}

int func_title_01F00608(void)
{
    return func_0017C2B8();
}

typedef struct RingPt {
    short x, y;
} RingPt;

#define RING_STEP 0x400
#define RING_PTS (0x10000 / RING_STEP + 1)

/* One band of the ring as a strip of pairs: points at radius r, and the same scaled by r2 / r. */
void func_title_01F00620(HHObject *prim, int r, int col, int r2, int col2)
{
    RingPt pts[(RING_PTS + 1) * 2];
    int cols[(RING_PTS + 1) * 2];
    RingPt *p = pts;
    int *c = cols;
    int a;

    for (a = 0; a <= 0x10000; a += RING_STEP) {
        float t = (float)(((a + 0x8000) & 0xFFFF) - 0x8000) * 3.14159265f * (1.0f / 32768.0f);

        p[0].x = (float)r * cosf(t);
        p[0].y = (float)r * func_001B51E8(t);
        c[0] = col;
        p[1].x = p[0].x * r2 / r;
        p[1].y = p[0].y * r2 / r;
        c[1] = col2;
        p += 2;
        c += 2;
    }
    func_0012C528(prim, pts, cols, p - pts);
}

void func_title_01F007A0(HHObject *self, void *work)
{
    hhObjectDestroy(((Ring *)self->work)->prim);
    func_0014A530(work);
}

void func_title_01F007D0(HHObject *self, void *work)
{
    Ring *w = work;

    func_0012B458(w->prim);
    func_0012B7A0(w->prim);
#ifdef EVA2_DESKTOP
    if (w->r > 416) {               /* it stops growing beside the 4:3 picture: fade it there */
        int left = 512 - w->r;

        if (left > 0) {
            func_title_01F00620(w->prim, w->r + 8, (left * 2) << 24 | 0xF0A040, w->r + 7, (left * 4 / 3) << 24 | 0xF0A040);
            func_title_01F00620(w->prim, w->r + 6, (left * 4 / 3) << 24 | 0xF0A040, w->r, 0x00F0A040);
        }
    } else {
#endif
    func_title_01F00620(w->prim, w->r + 8, 0xC0F0A040, w->r + 7, 0x80F0A040);
    func_title_01F00620(w->prim, w->r + 6, 0x80F0A040, w->r, 0x00F0A040);
#ifdef EVA2_DESKTOP
    }
#endif
    func_0012B4A8(w->prim);
    w->draw(w->prim, w->prim->work);
}

HHObject *func_title_01F00860(int prio, int x, int y)
{
    HHObject *self = hhObjectCreate();
    Ring *w;
    HHObject *prim;

    self->objtype = RING_OBJTYPE;
    self->work = func_0014A420(sizeof(Ring));
    self->free_func = func_title_01F007A0;
    func_00122820(self, func_title_01F007D0);
    w = self->work;
    prim = hhPrimCreate(prio);
    w->prim = prim;
    w->draw = prim->draw_func;
    func_001214E0(prim, self);
    func_00122A40(w->prim, 0x80);
    func_00122820(w->prim, NULL);
    w->x = x;
    w->y = y;
    w->r = 1;
    func_001236D8(self, "RING");
    hhObjectDrawPrioSet(self, prio);
    func_001213D8(self, 1);
    self->pos[0] = w->x;
    self->pos[1] = w->y;
    self->flags |= 0x440000;
    func_00122A40(self, 0x700);
    return self;
}

/* Grow the live rings. */
void func_title_01F00998(void *arg)
{
    int i;

    for (i = 0; i < RING_MAX; i++) {
        HHObject *o = D_title_01F05650[i];

        if (o != NULL) {
            Ring *w = o->work;

            if (w->r < 0x200)
                w->r += 8;
        }
    }
}

void func_title_01F009E0(void)
{
    int i;

    D_title_01F0564C = 0;
    for (i = 0; i < RING_MAX; i++)
        D_title_01F05650[i] = NULL;
    D_title_01F05648 = func_00145498(func_title_01F00998, NULL);
}

void func_title_01F00A40(void)
{
    int i;

    for (i = 0; i < RING_MAX; i++) {
        if (D_title_01F05650[i] != NULL)
            hhObjectDestroy(D_title_01F05650[i]);
    }
    func_00145530(D_title_01F05648);
}

void func_title_01F00AA0(int x, int y)
{
    if (D_title_01F05650[D_title_01F0564C] != NULL)
        hhObjectDestroy(D_title_01F05650[D_title_01F0564C]);
    D_title_01F05650[D_title_01F0564C] = func_title_01F00860(50, x, y);
    if (++D_title_01F0564C == RING_MAX)
        D_title_01F0564C = 0;
}

/* The title screen. sel is the item to start on, or -1 to wait for a button first. Returns the
 * item, or 3 after 30 seconds without input. */
int func_title_01F00B40(int sel)
{
    TitleSpr s;
    int item[MENU_ROWS];
    int i, j, t, cur, r;

    func_00169BB0(4);
    s.logo = func_0014B898("title00", 16, 100, 0x20);
    for (i = 0; i < 5; i++) {
        s.trail[i] = func_0014B898("title00", 16, 100, 0x21 + i);
        func_0014B6C8(s.trail[i], 0x20);
    }
    s.parts = func_0014B898("title01", 0xA6, 0x130, 0x30);
    s.start = func_0014BB88(s.parts, 1, 0xA0, 0x12C, 0x40);
    s.black = func_0014B898("title10", 0x4000, 0x172, 0x40);
    s.item[0] = -1;
    s.item[1] = -1;
    s.item[2] = -1;
#ifdef EVA2_DESKTOP
    s.item[3] = -1;
    s.item[4] = -1;
#endif
    func_title_01F009E0();
#ifdef EVA2_DESKTOP
    desktop_backdrop_open("game/title01.har");
#endif
    viewer_open("game/title01.har", 0x265000);
    viewer_ambient_set(0.2f, 0.45f, 1.1f);
    func_0014B410(s.logo);
    if (sel != -1) {
        func_title_01F012B8(s.logo, 0x18);
        cur = sel;
        func_title_01F01058(&s, item);
        func_00169BE0("TitleSelect_Product", 4, 0x18);
    } else {
        func_0014B410(s.black);
        func_00169BE0("TitleSelect_Product", 4, 0x30);
        t = 0;
        do {
            hhTaskTrans();
            if (t % 32 < 24)
                func_0014B410(s.start);
            else
                func_0014B458(s.start);
            DESKTOP_NEXT();
            if (func_title_01F03898())
                t %= 32;
            if (func_0012A358(0) & 0xFFF)
                break;
            t++;
        } while (t < 1800);
        r = 3;
        if (t == 1800)
            goto end;
        func_title_01F00AA0(0x100, 0xC8);
        func_0014B5A0(s.start, 0xA8, 0x134);
        func_0010FBB0(0x3D);
        hhTaskSleep(10);
        func_0014B5A0(s.start, 0xA0, 0x12C);
        func_title_01F01148(&s);
        func_title_01F01058(&s, item);
        for (i = 0; i < 16 + 5 * MENU_ROWS; i++) {
            for (j = 0; j < MENU_ROWS; j++)
                func_0014B4A0(item[j], func_0014FAA0(0x200 + 100 * j, 0x138, i, 20 + 5 * j));
            hhTaskTrans();
        }
        cur = func_0017F748() != 0;
    }
#ifdef EVA2_DESKTOP
    menu_lit = desktop_menu_opens();
#endif
    while (1) {
        if (D_00215814 & 0x1000) {
            if (--cur < 0)
                cur = MENU_ROWS - 1;
            func_0010FBB0(0x3F);
        }
        if (D_00215814 & 0x4000) {
            if (++cur > MENU_ROWS - 1)
                cur = 0;
            func_0010FBB0(0x3F);
        }
        for (j = 0; j < MENU_ROWS; j++)
            func_0014B6C8(item[j], cur == j && menu_lit ? 0x80 : 0x40);
        if (D_00215804[0] & 0x2C)
            break;
        hhTaskTrans();
#ifdef EVA2_DESKTOP
        menu_lit = 0;
        for (j = 0; j < MENU_ROWS; j++) {
            if (desktop_hot(HOT_ITEM, 0x20, 0x138, MENU_TOP + MENU_STEP * j, func_0014B9D8(item[j]), func_0014BA18(item[j]))) {
                if (cur != j)
                    func_0010FBB0(0x3F);
                cur = j;
                menu_lit = 1;
            }
        }
        menu_lit = desktop_lit(menu_lit);
#endif
    }
    func_title_01F00AA0(0x17E, MENU_TOP + MENU_STEP * cur);
    func_0014B5A0(item[cur], 0x140, MENU_TOP + 8 + MENU_STEP * cur);
    func_0010FBB0(0x3D);
    hhTaskSleep(10);
    func_0014B5A0(item[cur], 0x138, MENU_TOP + MENU_STEP * cur);
#ifdef EVA2_DESKTOP
    if (cur == 4) {
        desktop_quit();
        while (1)
            hhTaskTrans();
    }
#endif
    r = title_item(cur);
end:
    func_00169C48(4, 0x30);
    func_title_01F00A40();
    viewer_close();
#ifdef EVA2_DESKTOP
    desktop_backdrop_close();
#endif
    func_0014BCF8(s.start);
    if (s.item[0] != -1)
        func_0014BCF8(s.item[0]);
    if (s.item[1] != -1)
        func_0014BCF8(s.item[1]);
    if (s.item[2] != -1)
        func_0014BCF8(s.item[2]);
#ifdef EVA2_DESKTOP
    if (s.item[3] != -1)
        func_0014BCF8(s.item[3]);
    if (s.item[4] != -1)
        func_0014BCF8(s.item[4]);
#endif
    func_0014B988(s.black);
    func_0014B988(s.parts);
    func_0014B988(s.logo);
    for (i = 0; i < 5; i++)
        func_0014B988(s.trail[i]);
    func_00169BC8(4);
    return r;
}

/* Create the menu items. The first reads differently once a scenario has been cleared. */
void func_title_01F01058(TitleSpr *s, int *item)
{
    int i;

    if (func_0017F700())
        s->item[0] = func_0014BB88(s->parts, 2, 0x138, MENU_TOP, 0x40);
    else
        s->item[0] = func_0014BB88(s->parts, 5, 0x138, MENU_TOP, 0x40);
    s->item[1] = func_0014BB88(s->parts, 3, 0x138, MENU_TOP + MENU_STEP, 0x40);
    s->item[2] = func_0014BB88(s->parts, 4, 0x138, MENU_TOP + MENU_STEP * 2, 0x40);
    item[0] = s->item[0];
    item[1] = s->item[1];
    item[2] = s->item[2];
#ifdef EVA2_DESKTOP
    item[3] = s->item[3] = desktop_title_item(0, s->parts, 0x138, MENU_TOP + MENU_STEP * 3, 0x40);
    item[4] = s->item[4] = desktop_title_item(1, s->parts, 0x138, MENU_TOP + MENU_STEP * 4, 0x40);
#endif
    for (i = 0; i < MENU_ROWS; i++) {
        func_0014B410(item[i]);
        func_0014B6C8(item[i], 0x40);
    }
}

/* The logo shrinks to the corner with its afterimages while "press start" fades. */
void func_title_01F01148(TitleSpr *s)
{
    int t = 1;
    int i, no, a;

    func_0014B410(s->trail[4]);
    for (; t < 25; t++) {
        func_title_01F012B8(s->logo, t);
        for (i = 0; i < 5; i++) {
            if (t >= i * 4) {
                no = s->trail[i];
                func_0014B410(no);
                func_title_01F012B8(no, t - i * 4);
            }
        }
        a = func_0014FAA0(0x80, 0, t, 24);
        func_0014B6C8(s->start, a);
        func_0014B6C8(s->black, a);
        hhTaskTrans();
    }
    func_0014B458(s->black);
    func_0014B458(s->start);
    for (; t < 45; t++) {
        for (i = 0; i < 5; i++) {
            no = s->trail[i];
            if (t >= i * 4 + 24)
                func_0014B458(no);
            else
                func_title_01F012B8(no, t - i * 4);
        }
        hhTaskTrans();
    }
}

void func_title_01F012B8(int no, int t)
{
    int x = func_0014FAA0(16, 10, t, 24);
    int y = func_0014FAA0(100, 62, t, 24);

    func_0014B5A0(no, x, y);
    func_0014BA90(no, (float)(64 - t) * (1.0f / 64.0f));
}

const char *D_title_01F03980[3] = {"スタート", "ロード", "オプション"};

/* Early placeholder of the title screen. */
int func_title_01F01348(void)
{
    int no, i, j;

    i = 0;
    no = func_0014C5D0(0x4000, 0x4000, 20, 1, -1);
    func_0014C760(no);
    func_0014C6B0(no, "タイトル画面予定地");
    while (i < 1800) {
        hhTaskTrans();
        if (func_0012A358(0))
            break;
        i++;
    }
    func_0014C610(no);
    if (i == 1800)
        return 3;
    no = func_0014DAB0(40, 40, 5, 3, -1);
    for (j = 0; j < 3; j++)
        func_0014DD50(no, "%s\n", D_title_01F03980[j]);
    i = func_0014DDF8(no, 0);
    func_0014DC50(no);
    return title_item(i);
}

int func_title_01F01498(void)
{
    return func_0017F1B0();
}

void func_title_01F014B0(void)
{
    func_title_01F03688();
}

void func_title_01F014C8(void)
{
    func_title_01F036B0();
}

void func_title_01F014E0(void)
{
    func_00110600(2);
    func_00110780();
}

void func_title_01F01500(void)
{
    func_00110A88(0x30);
    func_00110708();
    func_001109B0(0x7F);
}

int func_title_01F01528(void)
{
    return func_title_01F02708();
}
