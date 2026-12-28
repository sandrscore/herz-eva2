#include "common.h"
#include "hahig/hhobject.h"
#include "prog.h"
#include "desktop_pointer.h"

#ifdef EVA2_DESKTOP
static int menu_lit;                /* what is chosen is highlighted */
#else
#define menu_lit 1
#endif

/* Scenario selection of the title screen: a scrolling column of plates with a help window, and the
 * developers' plain list. */

#define SCENARIO_MAX 28
#define PLATE_H 60
#define PLATE_SHOWN 4               /* plates on screen at once */

typedef struct Plate {
    int no;                         /* +0x00 sprite */
    int x, y;                       /* +0x04 */
    int alpha;                      /* +0x0C */
    int id;                         /* +0x10 scenario */
} Plate;

typedef struct ScenaSel {
    int top;                        /* +0x00 plate in the first row */
    int cur;                        /* +0x04 row of the cursor */
    int sheet;                      /* +0x08 "scena01" */
    int num;                        /* +0x0C plates */
    int shown;                      /* +0x10 rows in use */
    int frame_at;                   /* +0x14 plate with the cursor frame, -1 none */
    int winsheet;                   /* +0x18 "window01" */
    int up, down;                   /* +0x1C arrows, -1 when everything fits */
    int arrow;                      /* +0x24 arrow bob phase, -1 hidden */
    int frame;                      /* +0x28 cursor frame sprite */
    int win;                        /* +0x2C help window */
    int active;                     /* +0x30 move the plates under the cursor */
    int task;                       /* +0x34 */
    Plate plate[SCENARIO_MAX];      /* +0x38 */
} ScenaSel;

extern ScenaSel *D_title_01F03AE0;
extern char D_title_01F05670[];                 /* sprite name */
extern unsigned short D_00215804[];             /* pad: trigger, as the debug module publishes it */
extern unsigned short D_00215814;               /* pad: repeat */

extern int func_001BE248(char *buf, const char *fmt, ...);      /* sprintf */
extern void *func_001BD148(void *p, int c, int n);              /* memset */
extern void func_0014BDF0(int no, unsigned char *c);            /* sprite colour */
extern int func_0014BF30(const char *name);                     /* sprite sheet */
extern void func_0014BF50(int no);
extern void func_0014C670(int win, const char *s);
extern void func_0014C868(int win);                             /* open */
extern void func_0014C8C0(int win);                             /* close at once */
extern int func_0014C9F8(int win, int sel, int cancel);         /* yes or no */
extern void func_0014CC58(int win, int fade);
extern void func_0014DCE0(int sno, int value, const char *s);
extern void func_0014FC38(const char *s);
extern int func_0014FAF8(int from, int to, int t, int n);       /* ease out */
extern int func_0014FB68(int from, int to, int t, int n);       /* ease in */
extern int func_00159D20(void);                                 /* player character */
extern void func_00159D30(int cid, const char *who);
extern int func_0015C928(void);
extern void func_00164C18(int id, int v);
extern void func_00166BA0(int cid, int v);
extern void func_00166BE8(int cid, int v);
extern const char *func_001695D8(int who, int whom);            /* character name */
extern void func_0016AAC0(int sheet, int prio);                 /* backdrop in */
extern void func_0016AAF0(void);                                /* backdrop out */
extern int func_0017F700(void);                                 /* cleared scenarios, a bit each */
extern void func_0017F710(int bit);
extern void func_title_01F03580(int scenario);                  /* start */
extern const char *func_title_01F03638(int scenario);           /* name */

int func_title_01F02550(void);
int func_title_01F02590(void);
void func_title_01F01D98(void);
void func_title_01F01F98(void *arg);
void func_title_01F025A0(void);
void func_title_01F025B8(void);
void func_title_01F02778(int win, int id);

char *func_title_01F01540(int id)
{
    func_001BE248(D_title_01F05670, "plate%02d", id);
    return D_title_01F05670;
}

void func_title_01F01580(Plate *p, int id)
{
    char *name = func_title_01F01540(id);

    p->id = id;
    p->no = func_0014B898(name, 40, 0, 0x5D);
    p->x = 32;
    p->alpha = 0;
    func_0014B6C8(p->no, 0);
    func_0014B410(p->no);
}

void func_title_01F015F0(Plate *p)
{
    func_0014B988(p->no);
}

/* The plate i rows below the first one. */
Plate *func_title_01F01608(int i)
{
    ScenaSel *w = D_title_01F03AE0;

    return &w->plate[(w->top + w->num + i) % w->num];
}

/* The plate under the cursor. */
Plate *func_title_01F01648(void)
{
    int i = func_title_01F02550();

    return &D_title_01F03AE0->plate[i];
}

unsigned char D_title_01F03990[4] = {0x20, 0xFF, 0x80, 0x80};

void func_title_01F01680(void)
{
    int mask = func_0017F700();
    Plate *p;
    int i;

#ifdef EVA2_DESKTOP
    menu_lit = desktop_menu_opens();
#endif
    D_title_01F03AE0 = func_0014A420(sizeof(ScenaSel));
    func_001BD148(D_title_01F03AE0, 0, sizeof(ScenaSel));
    mask |= 2;
    D_title_01F03AE0->sheet = func_0014BF30("scena01");
    D_title_01F03AE0->frame = func_0014B898("ss_frame", 0, 0, 0x5E);
    func_0014BDF0(D_title_01F03AE0->frame, D_title_01F03990);
    p = D_title_01F03AE0->plate;
    for (i = 1; i < SCENARIO_MAX; i++) {
        if ((mask >> i) & 1) {
            func_title_01F01580(p++, i);
            D_title_01F03AE0->num++;
        }
    }
    D_title_01F03AE0->shown = D_title_01F03AE0->num <= PLATE_SHOWN ? D_title_01F03AE0->num : PLATE_SHOWN;
    D_title_01F03AE0->win = func_0014C5D0(0x4000, 320, 22, 3, -1);
    func_0014C8C0(D_title_01F03AE0->win);
    func_title_01F02778(D_title_01F03AE0->win, D_title_01F03AE0->plate[0].id);
    D_title_01F03AE0->winsheet = func_0014BF30("window01");
    if (D_title_01F03AE0->num > PLATE_SHOWN) {
        D_title_01F03AE0->up = func_0014BB88(D_title_01F03AE0->winsheet, 10, 450, 0, 0x5C);
        D_title_01F03AE0->down = func_0014BB88(D_title_01F03AE0->winsheet, 11, 450, 0, 0x5C);
    } else {
        D_title_01F03AE0->down = D_title_01F03AE0->up = -1;
    }
    D_title_01F03AE0->arrow = -1;
    D_title_01F03AE0->frame_at = -1;
    D_title_01F03AE0->cur = 0;
    D_title_01F03AE0->top = 0;
    D_title_01F03AE0->task = func_00145498(func_title_01F01F98, NULL);
    D_title_01F03AE0->active = 0;
}

void func_title_01F01870(void)
{
    int i;

    for (i = 0; i < D_title_01F03AE0->num; i++)
        func_title_01F015F0(&D_title_01F03AE0->plate[i]);
    if (D_title_01F03AE0->up != -1)
        func_0014BCF8(D_title_01F03AE0->up);
    if (D_title_01F03AE0->down != -1)
        func_0014BCF8(D_title_01F03AE0->down);
    func_0014B988(D_title_01F03AE0->frame);
    func_0014BF50(D_title_01F03AE0->winsheet);
    func_0014BF50(D_title_01F03AE0->sheet);
    func_0014C610(D_title_01F03AE0->win);
    func_00145530(D_title_01F03AE0->task);
    func_0014A530(D_title_01F03AE0);
}

/* The plates slide in from both sides, then the help window opens. */
void func_title_01F01970(void)
{
    Plate *p;
    int n, t, i, k, a, x, y;

    func_0016AAC0(D_title_01F03AE0->sheet, 0x5A);
    n = D_title_01F03AE0->shown;
    for (i = 0; i < n; i++)
        k = (D_title_01F03AE0->top + i) % D_title_01F03AE0->num;
    for (t = 0; t <= 48; t++) {
        a = func_0014FAA0(0, 0x40, t, 48);
        x = func_0014FAF8(0x100, 0, t, 48);
        y = 64;
        for (i = 0; i < n; i++) {
            p = func_title_01F01608(i);
            p->y = y;
            p->x = i % 2 == 0 ? 32 - x : 32 + x;
            p->alpha = a;
            y += PLATE_H;
        }
        func_title_01F01D98();
        hhTaskTrans();
    }
    func_0014C868(D_title_01F03AE0->win);
    p = func_title_01F01608(0);
    for (t = 0; t <= 8; t++) {
        a = func_0014FAA0(0, 0x40, t, 8);
        p->alpha = menu_lit ? a + 0x40 : 0x40;
        if (p->x < 48 && menu_lit)
            p->x += 2;
        func_0014CC58(D_title_01F03AE0->win, a * 2);
        func_title_01F01D98();
        hhTaskTrans();
    }
    func_title_01F025B8();
}

void func_title_01F01B40(void)
{
    int sel = func_title_01F02550();
    int t, i, a, k;

    func_title_01F025A0();
    for (t = 0; t <= 24; t++) {
        a = func_0014FAA0(0x80, 0, t, 24);
        for (i = 0; i < D_title_01F03AE0->shown; i++) {
            k = (D_title_01F03AE0->top + i) % D_title_01F03AE0->num;
            func_title_01F01608(i)->alpha = sel == k && menu_lit ? a : a / 2;
            func_0014CC58(D_title_01F03AE0->win, a);
        }
        func_title_01F01D98();
        hhTaskTrans();
    }
    func_0016AAF0();
}

void func_title_01F01C68(void)
{
    func_title_01F02778(D_title_01F03AE0->win, D_title_01F03AE0->plate[func_title_01F02550()].id);
}

int func_title_01F01CB8(void)
{
    int id = D_title_01F03AE0->plate[func_title_01F02550()].id;
    const char *name;
    int r;

    func_0014C760(D_title_01F03AE0->win);
    name = func_title_01F03638(id);
    if (id == 10)
        func_0014C6B0(D_title_01F03AE0->win, "「%s」を\nプレイしますか？", name);
    else
        func_0014C6B0(D_title_01F03AE0->win, "「%s」をプレイしますか？", name);
    r = func_0014C9F8(D_title_01F03AE0->win, 0, 1);
    hhTaskTrans();
    if (r != 0)
        func_title_01F01C68();
    return r == 0;
}

void func_title_01F01D98(void)
{
}

void func_title_01F01DA0(void *arg)
{
    int at = func_title_01F02590();
    signed char bob[32] = {0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 7, 7, 6, 6, 5, 5, 4, 4, 3, 3, 2, 2, 1, 1};
    Plate *p;
    int i, no;

    if (at == -1 || !menu_lit) {
        func_0014B458(D_title_01F03AE0->frame);
    } else {
        func_0014B410(D_title_01F03AE0->frame);
        p = func_title_01F01648();
        func_0014B5A0(D_title_01F03AE0->frame, p->x - 6, p->y - 6);
    }
    if (D_title_01F03AE0->arrow != -1) {
        no = D_title_01F03AE0->up;
        if (no != -1) {
            func_0014B410(no);
            func_0014B5A0(no, 0x4000, 56 - bob[D_title_01F03AE0->arrow]);
        }
        no = D_title_01F03AE0->down;
        if (no != -1) {
            func_0014B410(no);
            func_0014B5A0(no, 0x4000, 288 + bob[D_title_01F03AE0->arrow]);
        }
        D_title_01F03AE0->arrow = (D_title_01F03AE0->arrow + 1) % 32;
    } else {
        func_0014B458(D_title_01F03AE0->up);
        func_0014B458(D_title_01F03AE0->down);
    }
    for (i = 0; i < D_title_01F03AE0->num; i++) {
        p = func_title_01F01608(i);
        func_0014B5A0(p->no, p->x, p->y);
        func_0014B6C8(p->no, p->alpha);
    }
}

void func_title_01F01F98(void *arg)
{
    int i;

    if (D_title_01F03AE0->active) {
        for (i = 0; i < D_title_01F03AE0->num; i++) {
            int k = (D_title_01F03AE0->top + i) % D_title_01F03AE0->num;
            Plate *p = func_title_01F01608(i);

            if (func_title_01F02550() == k && menu_lit) {
                if (p->x < 48)
                    p->x += 2;
                p->alpha = 0x80;
            } else {
                if (p->x > 32)
                    p->x -= 2;
#ifdef EVA2_DESKTOP
                if (func_title_01F02550() == k)
                    p->alpha = 0x40;
#endif
            }
        }
    }
    func_title_01F01DA0(arg);
}

void func_title_01F02090(void)
{
    D_title_01F03AE0->arrow = 0;
}

void func_title_01F020A0(void)
{
    D_title_01F03AE0->arrow = -1;
}

/* Scroll one row: the plate below comes in under the cursor. */
void func_title_01F020B8(void)
{
    Plate *p;
    int t, i, y;

    D_title_01F03AE0->active = 0;
    for (t = 1; t <= 8; t++) {
        y = func_0014FAA0(64, 4, t, 8);
        for (i = 0; i < D_title_01F03AE0->shown; i++) {
            p = func_title_01F01608(i);
            if (p->x > 32)
                p->x -= 2;
            p->y = y;
            if (i == 0)
                p->alpha = func_0014FB68(0x40, 0, t, 8);
            else
                p->alpha = 0x40;
            y += PLATE_H;
        }
        p = func_title_01F01608(i);
        if (p->x < 48)
            p->x += 2;
        p->y = y;
        p->alpha = menu_lit ? 0x80 : 0x40;
        func_title_01F01D98();
        hhTaskTrans();
    }
    D_title_01F03AE0->active = 1;
}

/* The same upwards. */
void func_title_01F02208(void)
{
    Plate *p;
    int t, i, y;

    D_title_01F03AE0->active = 0;
    for (t = 1; t <= 8; t++) {
        y = func_0014FAA0(4, 64, t, 8);
        p = func_title_01F01608(-1);
        if (p->x < 48)
            p->x += 2;
        p->alpha = menu_lit ? 0x80 : 0x40;
        p->y = y;
        for (i = 0; i < D_title_01F03AE0->shown; i++) {
            y += PLATE_H;
            p = func_title_01F01608(i);
            if (p->x > 32)
                p->x -= 2;
            p->y = y;
            if (i == D_title_01F03AE0->shown - 1)
                p->alpha = func_0014FB68(0x40, 0, t, 8);
            else
                p->alpha = 0x40;
        }
        func_title_01F01D98();
        hhTaskTrans();
    }
    D_title_01F03AE0->active = 1;
}

int func_title_01F02360(void)
{
    int top = D_title_01F03AE0->top;
    int cur = D_title_01F03AE0->cur;
    int num = D_title_01F03AE0->num;
    int last = D_title_01F03AE0->shown - 1;

    func_title_01F01648()->alpha = 0x40;
    if (num >= last && cur >= last && num > PLATE_SHOWN) {
        func_title_01F025A0();
        func_title_01F020B8();
        cur = last;
        top = (top + 1) % num;
    } else {
        cur = (cur + num + 1) % num;
    }
    D_title_01F03AE0->cur = cur;
    D_title_01F03AE0->top = top;
    func_title_01F01648()->alpha = 0x80;
    func_0010FBB0(0x3F);
    func_title_01F025B8();
    func_title_01F01C68();
    return 0;
}

int func_title_01F02460(void)
{
    int num = D_title_01F03AE0->num;

    func_title_01F01648()->alpha = 0x40;
    if (num <= PLATE_SHOWN) {
        D_title_01F03AE0->cur = (D_title_01F03AE0->cur + num - 1) % num;
    } else if (D_title_01F03AE0->cur > 0) {
        D_title_01F03AE0->cur--;
    } else {
        func_title_01F025A0();
        func_title_01F02208();
        D_title_01F03AE0->top = (D_title_01F03AE0->top + num - 1) % num;
    }
    func_0010FBB0(0x3F);
    func_title_01F025B8();
    func_title_01F01C68();
    func_title_01F01648()->alpha = 0x80;
    return 0;
}

/* Index of the plate under the cursor. */
int func_title_01F02550(void)
{
    ScenaSel *w = D_title_01F03AE0;

    if (w->cur == -1)
        return -1;
    return (w->top + w->cur + w->num) % w->num;
}

int func_title_01F02590(void)
{
    return D_title_01F03AE0->frame_at;
}

void func_title_01F025A0(void)
{
    D_title_01F03AE0->frame_at = -1;
}

void func_title_01F025B8(void)
{
    D_title_01F03AE0->frame_at = func_title_01F02550();
}

/* Returns the chosen scenario, or -1. */
#ifdef EVA2_DESKTOP
static void desktop_choose_row(int row)
{
    func_title_01F01648()->alpha = 0x40;
    D_title_01F03AE0->cur = row;
    func_title_01F01648()->alpha = 0x80;
}

/* The plate under the pointer is the chosen one. The wheel and the arrows move the list. */
static void desktop_mouse(void)
{
    ScenaSel *w = D_title_01F03AE0;
    int i, on = 0, turned = desktop_wheel();

    if (w->num > PLATE_SHOWN) {
        int up = desktop_hot(HOT_SCROLL, 0, 244, 50, 24, 20);
        int down = desktop_hot(HOT_SCROLL, 0, 244, 286, 24, 20);

        if (turned < 0 || up == 2) {
            desktop_choose_row(0);
            func_title_01F02460();
        } else if (turned > 0 || down == 2) {
            desktop_choose_row(w->shown - 1);
            func_title_01F02360();
        }
    }
    for (i = 0; i < w->shown; i++) {
        Plate *p = func_title_01F01608(i);

        if (desktop_hot(HOT_ITEM, 0x20, p->x, p->y, func_0014B9D8(p->no), func_0014BA18(p->no))) {
            on = 1;
            if (w->cur == i)
                continue;
            desktop_choose_row(i);
            func_0010FBB0(0x3F);
            func_title_01F025B8();
            func_title_01F01C68();
        }
    }
    menu_lit = desktop_lit(on);
}
#endif

int func_title_01F025E0(void)
{
    int r;

    func_title_01F02090();
    D_title_01F03AE0->active = 1;
    D_title_01F03AE0->arrow = 0;
    func_title_01F01D98();
    while (1) {
        hhTaskTrans();
        func_title_01F01D98();
#ifdef EVA2_DESKTOP
        desktop_mouse();
#endif
        if (D_00215814 & 0x1000)
            func_title_01F02460();
        if (D_00215814 & 0x4000)
            func_title_01F02360();
        if (D_00215804[0] & 0x43) {
            func_0010FBB0(0x4F);
            func_title_01F020A0();
            r = -1;
            break;
        }
        if (D_00215804[0] & 0x2C) {
            func_title_01F020A0();
            func_title_01F01D98();
            func_0010FBB0(0x3D);
            if (func_title_01F01CB8()) {
                r = D_title_01F03AE0->plate[func_title_01F02550()].id;
                break;
            }
            func_title_01F02090();
        }
    }
    D_title_01F03AE0->active = 0;
    return r;
}

int func_title_01F02708(void)
{
    int id;

    func_0017F710(1);
    func_title_01F01680();
    func_title_01F01970();
    id = func_title_01F025E0();
    func_title_01F01B40();
    func_title_01F01870();
    if (id != -1) {
        func_title_01F03580(id);
        return 1;
    }
    return 0;
}

/* Help texts by scenario. */
const char *D_title_01F03998[SCENARIO_MAX] = {
    "",
    "エヴァンゲリオン初号機パイロット、\n碇シンジでプレイ。\n第三使徒、サキエルとの戦闘よりゲーム開始。",
    "惣流・アスカ・ラングレーでプレイ。\n第六使徒、ガギエルよりゲーム開始。",
    "綾波レイでプレイ。\nその、孤独な心の向こうにあるものは…。",
    "葛城ミサトでプレイ。\nエヴァチームを率い、ミサトの戦いが始まる。",
    "碇シンジでプレイ。\n多くを失い、自分をも見失うシンジの前に、\n一人の少年が現れた…。",
    "碇シンジでプレイ。\nシンジ達の穏やかな生活が永遠に続く…。\n注：このシナリオに結末は存在しません。",
    "鈴原トウジでプレイ。\n全ての使徒を倒し、残った荒野で\nトウジが見たものは…。",
    "加持リョウジでプレイ。\nゼーレとネルフを相手に、\n加持の真実を求める孤独な戦いが始まる。",
    "渚カヲルでプレイ。\nタブリスは、全ての使徒を敵に回す戦いを\n選択した…。",
    "碇シンジでプレイ。　ゲーム難易度最高。\n絶望的な状況から、プレイヤは世界を\n救うことができるか。",
    "碇ゲンドウでプレイ。\n望むものは、たった一つ。\n真実を手に、たどり着く先は？",
    "シンジ補完シナリオ。",
    "アスカ補完シナリオ。",
    "レイ補完シナリオ。",
    "ミサト補完シナリオ。",
    "ゲンドウ補完シナリオ。",
    "冬月補完シナリオ。",
    "リツコ補完シナリオ。",
    "マヤ補完シナリオ。",
    "日向補完シナリオ。",
    "青葉補完シナリオ。",
    "加持補完シナリオ。",
    "ヒカリ補完シナリオ。",
    "トウジ補完シナリオ。",
    "ケンスケ補完シナリオ。",
    "カヲル補完シナリオ。",
    "ペンペン補完シナリオ。",
};

void func_title_01F02778(int win, int id)
{
    func_0014C760(win);
    func_0014C6B0(win, D_title_01F03998[id]);
}

typedef struct ScenaName {
    const char *name;
    int id;
} ScenaName;

ScenaName D_title_01F03A08[27] = {
    {"01：使徒、襲来　　　　　　　　シンジ", 1},
    {"02：アスカ来日　　　　　　　　アスカ", 2},
    {"03：レイ　心のむこうに　　　　　レイ", 3},
    {"04：女の戦い　　　　　　　　　ミサト", 4},
    {"05：最後のシ者　　　　　　　　シンジ", 5},
    {"06：アナザー・ワールド　　　　シンジ", 6},
    {"07：トウジふたたび　　　　　　トウジ", 7},
    {"08：ＶＳゼーレ　　　　　　　　　加持", 8},
    {"09：エンジェルバスター　　　　カヲル", 9},
    {"10：シバムラティックバランス　シンジ", 10},
    {"11：人類補完計画　　　　　　ゲンドウ", 11},
    {"12：補完される心　　　　　　　シンジ", 12},
    {"13：補完される心　　　　　　　アスカ", 13},
    {"14：補完される心　　　　　　　　レイ", 14},
    {"15：補完される心　　　　　　　ミサト", 15},
    {"16：補完される心　　　　　　ゲンドウ", 16},
    {"17：補完される心　　　　　　　　冬月", 17},
    {"18：補完される心　　　　　　　リツコ", 18},
    {"19：補完される心　　　　　　　　マヤ", 19},
    {"20：補完される心　　　　　　　　日向", 20},
    {"21：補完される心　　　　　　　　青葉", 21},
    {"22：補完される心　　　　　　　　加持", 22},
    {"23：補完される心　　　　　　　ヒカリ", 23},
    {"24：補完される心　　　　　　　トウジ", 24},
    {"25：補完される心　　　　　　ケンスケ", 25},
    {"26：補完される心　　　　　　　カヲル", 26},
    {"27：補完される心　　　　　　ペンペン", 27},
};

ScenaSel *D_title_01F03AE0 = NULL;

/* The developers' list: any scenario, then any player character. */
int func_title_01F027C0(void)
{
    ScenaName *e, *tbl;
    int no, win, sno, sel, i, k, mode;

    no = func_0014DAB0(10, 10, 22, 10, -1);
    e = D_title_01F03A08;
    for (i = 0; i < 27; i++, e++)
        func_0014DD50(no, "%s\n", e->name);
    tbl = D_title_01F03A08;
    sel = func_0014DDF8(no, 0);
    func_0014DC50(no);
    func_00110A88(30);
    if (sel < 0)
        return 0;
    e = tbl + sel;
    func_title_01F03580(e->id);
    win = func_0014C5D0(0x4000, 80, 20, 1, -1);
    func_0014C670(win, "プレイヤーキャラを変更しますか？");
    sno = func_0014DAB0(0x4000, 160, 6, 8, -1);
    k = 0;
    for (i = 1; i <= 16; i++) {
        func_0014DCE0(sno, i, func_001695D8(0, i));
        if (i == func_00159D20())
            k = i - 1;
    }
    i = func_0014DDF8(sno, k);
    func_0014DC50(sno);
    func_0014C610(win);
    if (i != -1 && i != func_00159D20()) {
        func_00159D30(i, "TitleScenarioSelect_Devlop");
        func_00166BA0(i, 1);
        func_00166BE8(i, 0);
        mode = func_0015C928();
        if (mode == 1 || mode == 5) {
            func_00164C18(0xA1A, 1);
            func_0014FC38("シナリオ開始イベントをキャンセルします。");
        }
    }
    return 1;
}
