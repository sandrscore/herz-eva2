#include "common.h"

/* Daily repair of the Evas and Tokyo-3 from the budgets, and the event-script helpers (script
 * position, message and picture commands). */
#include "game_assert.h"

#define NULL 0

typedef struct Gauge {
    int val;                        /* +0x0 */
    int rate;                       /* +0x4 */
    int acc;                        /* +0x8 hundredths */
} Gauge;

typedef struct Gauges {
    Gauge a;                        /* +0x00 */
    Gauge b;                        /* +0x0C */
} Gauges;

typedef struct EvClass {
    char pad0[0x20];
    int (*f20)();                   /* +0x20 */
    char pad24[8];
    int (*f2C)();                   /* +0x2C */
    void (*f30)();                  /* +0x30 */
    void (*f34)();                  /* +0x34 */
} EvClass;

typedef struct EvObj {
    int type;                       /* +0x00 9: skippable */
    char pad4[8];
    EvClass *cls;                   /* +0x0C */
    char pad10[0x1C];
    int face;                       /* +0x2C */
    char pad30[0x24];
    int autoskip;                   /* +0x54 */
} EvObj;

typedef struct EvCmd {
    unsigned short op;
    short pad2;
    int arg;                        /* +0x04 */
} EvCmd;

typedef struct EvCtx {
    EvObj *obj;                     /* +0x00 */
    int pad4[2];
    char *code;                     /* +0x0C */
    int pad10;
    unsigned int n;                 /* +0x14 */
    int *ofs;                       /* +0x18 */
    int pad1C;
    unsigned int pc;                /* +0x20 */
    struct HHObject *prim;          /* +0x24 fade primitive */
    int pic;                        /* +0x28 */
    int bg;                         /* +0x2C */
    int voice[2];                   /* +0x30 */
    int cutin;                      /* +0x38 */
    int skip;                       /* +0x3C */
    int pad40;
    int f44;                        /* +0x44 */
    int f48;                        /* +0x48 */
} EvCtx;

extern EvCtx *D_001DE41C;
extern int D_0031E710;
extern struct PadWork D_00215800;
#define PAD_TRIG_B (((unsigned char *)&D_00215800)[4])

extern int D_001DE408[5];                                       /* Eva unit IDs */
extern int D_0031D700;

extern int func_001433A8(const char *fmt, ...);                 /* debug print */
extern int func_0010CC00(int n);                                /* random below n */
extern int func_0015AFC0(void);
extern int func_0015AFE0(void);
extern int func_0015B000(void);
extern int func_0015B040(void);
extern int func_0015B060(void);                                 /* year */
extern Gauges *func_0015CA08(void);
extern int func_0015C830(void);
extern int func_0015CFF0(int uid);
extern int func_0015D150(int uid);
extern int func_0015D170(int uid);
extern void func_0015D1E0(int uid, int n);
extern char *func_001527C8(int v);
extern int func_00165A38(int id, int sno);
extern int func_00167FA0(int cid);
extern int func_0016CCF8(void);
extern int func_0016CD80(void);
extern void func_0016CD48(int n);
extern void func_0016CE00(int n);
extern void func_0016CED8(void);
extern void func_0016CFC8(void);
extern int func_0017F890(void);
extern void func_0017F840(int n);
extern int func_00139138();
extern void func_001391E0(int cam, float v);
extern void func_00150308(void);
extern void func_00150350(void);
extern void hhTaskTrans(void);
extern int func_0012A390(int port);                             /* pad held bits */
extern int func_0015C928(void);
extern int func_0015C948(void);
extern int func_00164CA0(int id);                               /* event flag */
extern void func_0014C268(int win, int a, int b);
extern void func_00148FD0(int se);
extern void func_00164AE0(int win);
extern void func_00164B18(int win);
extern void func_00162F38(int win);
extern void func_00162F68(int win);
int func_0016E790(int face);
typedef struct FacePltParam {
    int cid;                        /* +0x00 */
    int kao;                        /* +0x04 */
    int pos;                        /* +0x08 */
    int noarc;                      /* +0x0C parts already loaded */
    int side;                       /* +0x10 */
} FacePltParam;
extern void *func_001BD148(void *p, int c, unsigned int n);    /* memset */
extern int func_00164B50(int i);
extern int func_00164B70(int i, int cid);
extern int func_00164BB0(int i, int cid, int kao);
extern int func_00164978(int i, FacePltParam *param, int n);
extern void func_00164910(int i, int n);
extern void func_00164758(int i);
extern int func_001646E0(FacePltParam *param);                  /* face plate open */
extern void func_00164790(int i, int n);
extern int func_001647E0(int i);
extern void func_00164890(int i, int n);
extern int func_001648E0(int i);
extern void func_00171020(int slot, int n);
extern int func_00162628(int slot, int chara, int expr);
extern int func_001710F0(int slot, int chara, int expr, int x, int y, int type, int n);
extern void func_0014B988(int spr);                             /* delete */
extern void func_00138758(int id, int lev, unsigned int color);
extern void func_001387A8(int id, int n, unsigned int color);
extern void func_001387F0(int id, int n, unsigned int color);
extern void func_00138838(int id);
extern struct HHObject *hhPrimCreate(int prio);
extern void hhObjectDestroy(struct HHObject *obj);
extern void func_0012B7A0(struct HHObject *prim);               /* primitive begin */
extern void func_0012B4A8(struct HHObject *prim);               /* primitive end */
extern void hhPrimAddFRect(struct HHObject *prim, short *rect, unsigned int col);
extern void func_001213D8(struct HHObject *obj, int show);
extern void func_0017A5B8(short *p, short a, short b, short c, short d);
int func_0016E378(int id);
void func_0016E870(int fade);
void func_0016E8A8(int fade);
void func_0016E910(void);
void func_0016E958(void);
void func_0016E9B0(void);
void func_0016E9F8(void);
void func_0016EA58(unsigned int col, int in);

void func_0016D5E8(void);
void func_0016D778(void);

void func_0016D068(void)
{
    func_001433A8("Ｆ：本日の修復：[%04d/%02d/%02d %02d:%02d]\n", func_0015B060(), func_0015B040(),
                  func_0015B000(), func_0015AFE0(), func_0015AFC0());
    func_0016CED8();
    func_0016CFC8();
}

/* Budget the Evas still need today. */
int func_0016D0F0(void)
{
    int i;
    int id;
    int now;
    int max;
    int total;
    int budget;
    int need;
    int add;
    int bonus;

    total = 0;
    for (i = 0; i < 5; i++) {
        id = D_001DE408[i];
        if (func_0015CFF0(id)) {
            now = func_0015D170(id);
            max = func_0015D150(id);
            func_001433A8("[%d]:(%d/%d)\n", i, now, max);
#line 462
            ASSERT(now<=max);
            total += (max - now) * 100;
        }
    }
    func_001433A8("エヴァの被害状況：%s億円\n", func_001527C8(total));
    budget = func_0016CCF8();
    func_001433A8("エヴァの修復予算：%s億円\n", func_001527C8(budget));
    if (budget < total) {
        need = total - budget;
        bonus = 0;
        add = need / 10 + 10;
        if (func_00167FA0(5)) {
            bonus = func_00165A38(5, 2);
        }
        add = add + add * bonus / 100;
        if (total < budget + add) {
            add = need;
        }
        func_001433A8("budget: (%d)\n", add);
        return add;
    }
    func_001433A8("budget: (%d)\n", 0);
    return 0;
}

/* The same for Tokyo-3. */
int func_0016D2C8(void)
{
    int total;
    int budget;
    int need;
    int add;
    int bonus;

    total = func_0017F890() * 100;
    func_001433A8("東京市の被害状況：%s億円\n", func_001527C8(total));
    budget = func_0016CD80();
    need = total - budget;
    func_001433A8("東京市の修復予算：%s億円\n", func_001527C8(budget));
    if (budget < total) {
        bonus = 0;
        add = need / 20 + 50;
        if (func_00167FA0(5)) {
            bonus = func_00165A38(5, 2);
        }
        add = add + add * bonus / 100;
        if (total < budget + add) {
            add = need;
        }
        func_001433A8("budget: (%d)\n", add);
        return add;
    }
    func_001433A8("budget: (%d)\n", 0);
    return 0;
}

/* 1 when the Eva budget cannot cover the damage. */
int func_0016D3F8(void)
{
    int i;
    int *p;
    int id;
    int now;
    int max;
    int total;

    total = 0;
    p = D_001DE408;
    for (i = 4; i >= 0; i--) {
        id = *p++;
        if (func_0015CFF0(id)) {
            now = func_0015D170(id);
            max = func_0015D150(id);
#line 592
            ASSERT(now<=max);
            total += max - now;
        }
    }
    total *= 100;
    return func_0016CCF8() < total;
}

int func_0016D4D8(void)
{
    int total = func_0017F890() * 100;

    return func_0016CD80() < total;
}

int func_0016D518(void)
{
    return func_0015CA08()->a.rate;
}

void func_0016D538(int v)
{
    func_0015CA08()->a.rate = v;
}

void func_0016D560(void)
{
    func_0016D538(func_0016D518() + 0xA0);
}

int func_0016D580(void)
{
    return func_0015CA08()->b.rate;
}

void func_0016D5A0(int v)
{
    func_0015CA08()->b.rate = v;
}

void func_0016D5C8(void)
{
    func_0016D5A0(func_0016D580() + 0x50);
}

/* Repair the Evas: up to four points each, 100 from the budget per point. */
void func_0016D5E8(void)
{
    int j;
    int i;
    int *p;
    int id;
    int now;
    int max;

    for (i = 0; i < 5; i++) {
        id = D_001DE408[i];
        if (func_0015CFF0(id)) {
            for (j = 0; j < 4; j++) {
                now = func_0015D170(id);
                max = func_0015D150(id);
#line 771
                ASSERT(now<=max);
                if (now < max) {
                    func_0015D1E0(id, 1);
                    func_0016CD48(100);
                }
            }
        }
    }
}

/* Chance of a Tokyo-3 repair by difficulty. */
int func_0016D6D8(void)
{
    int lv;
    int r;

    lv = func_0015C830();
    r = func_0010CC00(100);
    switch (lv) {
    case 1:
        if (r < 100) {
            return 1;
        }
        break;
    case 2:
        if (r < 80) {
            return 1;
        }
        break;
    case 3:
        if (r < 60) {
            return 1;
        }
        break;
    case 4:
        if (r < 40) {
            return 1;
        }
        break;
    case 5:
        if (r < 20) {
            return 1;
        }
        break;
    }
    return 0;
}

void func_0016D778(void)
{
    if (func_0017F890() > 0 && func_0016D6D8()) {
        func_0017F840(1);
        func_0016CE00(100);
    }
}

void func_0016D7C8(void)
{
    func_001433A8("Ａ：本日の修復：[%04d/%02d/%02d %02d:%02d]\n", func_0015B060(), func_0015B040(),
                  func_0015B000(), func_0015AFE0(), func_0015AFC0());
    func_0016D5E8();
    func_0016D778();
}

void func_0016D850(void)
{
    int i;

    func_001433A8("＝＝＝処理前＝＝＝\n");
    func_001433A8("修理予算：%d 億円\n", func_0016CCF8());
    for (i = 0; i < 5; i++) {
        func_001433A8("[%d](%d/%d)\n", D_001DE408[i], func_0015D170(D_001DE408[i]), func_0015D150(D_001DE408[i]));
    }
    func_001433A8("復興予算：%d 億円\n", func_0016CD80());
    func_0016D5E8();
    func_0016D778();
    func_001433A8("＝＝＝処理後＝＝＝\n");
    func_001433A8("修理予算：%d 億円\n", func_0016CCF8());
    for (i = 0; i < 5; i++) {
        func_001433A8("[%d](%d/%d)\n", D_001DE408[i], func_0015D170(D_001DE408[i]), func_0015D150(D_001DE408[i]));
    }
    func_001433A8("復興予算：%d 億円\n", func_0016CD80());
    func_001433A8("＝＝＝＝＝＝＝＝＝\n");
}

void func_0016D9A8(void)
{
    D_0031D700 = 0;
}

void func_0016D9B8(void) {
}

void func_0016D9C0(void)
{
    D_0031D700++;
}

void func_0016D9D8(void)
{
    D_0031D700--;
}

void func_0016D9F0(int n, int max)
{
    if (D_0031D700 == 1) {
        func_001391E0(func_00139138(), 3.0f / (float)max * (float)n);
    }
}

void func_0016DA78(void)
{
    func_00150308();
}

void func_0016DA90(void)
{
    func_00150350();
}

EvCmd *func_0016DAA8(void)
{
    return (EvCmd *)(D_001DE41C->code + D_001DE41C->ofs[D_001DE41C->pc]);
}

int func_0016DAD0(void)
{
    int r = 0;

    if (D_001DE41C->skip != 0 || D_001DE41C->pc >= D_001DE41C->n) {
        r = 1;
    }
    return r;
}

int func_0016DB08(void)
{
    EvCtx *c = D_001DE41C;

    if (c->prim != 0) {
        return 1;
    }
    if (c->pic >= 0) {
        return 1;
    }
    if (c->bg >= 0) {
        return 1;
    }
    if (c->cutin >= 0) {
        return 1;
    }
    if (c->f44 != 0 && c->f48 == 1) {
        return 1;
    }
    return 0;
}

/* Skipping: auto-skip, or a skip button held. */
int func_0016DB68(void)
{
    int r = 0;

    if (D_001DE41C->obj->autoskip) {
        r = (func_0012A390(0) & 0x43) != 0;
    }
    return r;
}

int func_0016DBA8(void)
{
    return func_0016DAA8()->op == 1;
}

int func_0016DBD0(void)
{
    return func_0016DAA8()->op == 0x8C;
}

int func_0016DBF8(void)
{
    return func_0016DAA8()->op == 0x8D;
}

int func_0016DC20(void)
{
    return func_0016DAA8()->op == 0x92;
}

int func_0016DC48(void)
{
    return func_0016DAA8()->op == 0x91;
}

int func_0016DC70(void)
{
    return func_0016DAA8()->op == 0x90;
}

int func_0016DC98(void)
{
    int m;

    m = func_0015C928();
    if ((m == 1 || m == 5) && D_001DE41C->obj->face == 3 && func_0015C948() < 3) {
        return 1;
    }
    return 0;
}

int func_0016DD00(int uid)
{
    if (func_00164CA0(0xA25)) {
        if (uid == 2) {
            return 0;
        }
        if (uid == 0x24) {
            uid = 2;
        }
    } else if (uid == 0x24) {
        return 0;
    }
    return func_0015CFF0(uid);
}

int func_0016DD70(void)
{
    return D_0031E710 != -1;
}

int func_0016DD88(void)
{
    return func_0016DAA8()->arg;
}

/* Picture placement from the command flags. */
void func_0016DDA8(int f, int *type, int *x, int *y)
{
    *type = 2;
    *y = 0;
    *x = 0;
    if (f & 0x100) {
        *type = 1;
        if (f & 0x400) {
            *x = -0x40;
            *y = 0;
            return;
        }
        if (f & 0x800) {
            *x = 0x40;
            *y = 0;
            return;
        }
        *x = 0;
        *y = 0;
        return;
    }
    if (f & 0x200) {
        *type = 3;
        if (f & 0x400) {
            *x = -0xA0;
            *y = 0x3C;
            return;
        }
        if (f & 0x800) {
            *x = 0xA0;
            *y = 0x3C;
            return;
        }
        *x = 0;
        *y = 0x3C;
        return;
    }
    *type = 2;
    if (f & 0x400) {
        *x = -0x80;
        *y = 0;
        return;
    }
    if (f & 0x800) {
        *x = 0x80;
        *y = 0;
        return;
    }
    *x = 0;
    *y = 0;
}

int func_0016DE80(void)
{
    int r = 0;

    if (D_001DE41C->obj->type == 9) {
        r = D_001DE41C->skip != 0;
    }
    return r;
}

int func_0016DEB0(int a, int b)
{
    EvClass *cls = D_001DE41C->obj->cls;
    int r = 0;

    if (cls->f20 != NULL) {
        cls->f20(a, b);
        r = 1;
    }
    return r;
}

int func_0016DEF0(void)
{
    EvClass *cls = D_001DE41C->obj->cls;
    int r = 0;

    if (cls->f2C != NULL) {
        cls->f2C(cls);
        r = 1;
    }
    return r;
}

void func_0016DF30(int a, int b, int c)
{
    EvObj *obj = D_001DE41C->obj;

    if (obj->cls->f30 != NULL) {
        obj->cls->f30(a, b, c);
    }
}

void func_0016DF68(int a)
{
    EvObj *obj = D_001DE41C->obj;

    if (obj->cls->f34 != NULL) {
        obj->cls->f34(a);
    }
}

/* Message wait: wait for a button (or skipping), then close. */
void func_0016DFA0(int win)
{
    if (win != -1) {
        func_0014C268(win, 4, 1);
        do {
            hhTaskTrans();
        } while (!func_0016DB68() && PAD_TRIG_B == 0);
        func_0014C268(win, 4, 0);
        func_00148FD0(0x4E);
    }
}

void func_0016E030(int win)
{
    func_00164AE0(win);
}

void func_0016E048(int win)
{
    func_00164B18(win);
}

void func_0016E060(int win)
{
    func_00162F38(win);
}

void func_0016E078(int win)
{
    func_00162F68(win);
}

void func_0016E090(int win, int face, int open)
{
    void (*f)(int);

    if (win != -1) {
        if (func_0016E790(face & 0xFF)) {
            if (open) {
                f = func_0016E030;
            } else {
                f = func_0016E048;
            }
        } else if (open) {
            f = func_0016E060;
        } else {
            f = func_0016E078;
        }
        f(win);
    }
}

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E120);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E280);

/* Face IDs 0x10000/0x10001 are the player's face (two expressions). */
int func_0016E330(int id)
{
    int r;

    switch (id) {
    case 0x10000:
        r = func_0016E378(0x7482);
        break;
    case 0x10001:
        r = func_0016E378(0x74A4);
        break;
    default:
        r = id;
        break;
    }
    return r;
}

int func_0016E378(int id)
{
    return id + D_001DE41C->obj->face - 3;
}

INCLUDE_ASM("asm/nonmatchings/restore", func_0016E398);

/* Show a face: a face plate for characters 0x1F..0x29, else a portrait window. */
void func_0016E4F8(int cid, int kao, int pos, int x, int y, int fade, int *h)
{
    FacePltParam prm;

    if (func_0016DB68()) {
        fade = 4;
    }
    if (func_0016E790(kao)) {
        if (*h >= 0 && !func_00164B50(*h)) {
            func_00171020(*h, fade);
            *h = -1;
        }
        func_001BD148(&prm, 0, sizeof(prm));
        prm.cid = cid;
        prm.kao = kao;
        if (pos < 0) {
            prm.pos = 1;
        } else if (pos > 0) {
            prm.pos = 2;
        } else {
            prm.pos = 0;
        }
        if (D_001DE41C->obj->type == 9) {
            prm.noarc = 1;
            prm.side = 1;
        }
        if (!func_00164BB0(*h, cid, kao)) {
            if (func_00164B70(*h, prm.cid)) {
                *h = func_00164978(*h, &prm, fade);
            } else {
                func_00164910(*h, fade);
                func_00164758(*h);
                *h = func_001646E0(&prm);
                func_00164790(*h, fade);
                while (func_001647E0(*h) && !func_0016DE80()) {
                    hhTaskTrans();
                }
            }
        }
    } else {
        if (func_00164B50(*h)) {
            func_00164910(*h, fade);
            func_00164758(*h);
            *h = -1;
        }
        if (!func_00162628(*h, cid, kao)) {
            *h = func_001710F0(*h, cid, kao, pos, x, y, fade);
        }
    }
}

int func_0016E720(int cid, int kao, int pos, int x, int y, int fade)
{
    func_0016E4F8(cid, kao, pos, x, y, fade, &D_001DE41C->voice[0]);
    return D_001DE41C->voice[0];
}

int func_0016E758(int cid, int kao, int pos, int x, int y, int fade)
{
    func_0016E4F8(cid, kao, pos, x, y, fade, &D_001DE41C->voice[1]);
    return D_001DE41C->voice[1];
}

int func_0016E790(int kao)
{
    return (unsigned int)(kao - 0x1F) < 0xB;
}

void func_0016E7A0(int fade)
{
    func_0016E870(fade);
    func_0016E8A8(fade);
}

/* Close a face. */
void func_0016E7C8(int fade, int *h)
{
    if (func_0016DB68()) {
        fade = 4;
    }
    if (func_00164B50(*h)) {
        func_00164890(*h, fade);
        while (func_001648E0(*h) && !func_0016DE80()) {
            hhTaskTrans();
        }
        func_00164758(*h);
    } else {
        func_00171020(*h, fade);
    }
    *h = -1;
}

void func_0016E870(int fade)
{
    if (D_001DE41C->voice[0] >= 0) {
        func_0016E7C8(fade, &D_001DE41C->voice[0]);
    }
}

void func_0016E8A8(int fade)
{
    if (D_001DE41C->voice[1] >= 0) {
        func_0016E7C8(fade, &D_001DE41C->voice[1]);
    }
}

void func_0016E8E0(void)
{
    func_0016E910();
    func_0016E958();
    func_0016E9B0();
    func_0016E9F8();
}

void func_0016E910(void)
{
    if (D_001DE41C->cutin >= 0) {
        func_0014B988(D_001DE41C->cutin);
        D_001DE41C->cutin = -1;
    }
}

void func_0016E958(void)
{
    if (D_001DE41C->bg >= 0) {
        func_00138838(0x5F);
        func_0014B988(D_001DE41C->bg);
        D_001DE41C->bg = -1;
    }
}

void func_0016E9B0(void)
{
    if (D_001DE41C->pic >= 0) {
        func_0014B988(D_001DE41C->pic);
        D_001DE41C->pic = -1;
    }
}

void func_0016E9F8(void)
{
    if (D_001DE41C->prim != NULL) {
        hhObjectDestroy(D_001DE41C->prim);
        D_001DE41C->prim = NULL;
    }
}

void func_0016EA40(unsigned int col)
{
    func_0016EA58(col, 0);
}

/* Screen fade: out to a color (a full-screen rectangle), or back in. */
void func_0016EA58(unsigned int col, int in)
{
    short rect[4];
    int n;

    n = 0x60;
    if (func_0016DB68()) {
        n = 4;
    }
    if (in) {
        func_0016E7A0(0);
        func_0016E8E0();
        func_00138758(0x46, 0xFF, col);
        func_001387F0(0x46, n, col);
        func_00138838(0x46);
        return;
    }
    func_001387A8(0x46, n, col);
    func_0016E7A0(0);
    func_0016E8E0();
    D_001DE41C->prim = hhPrimCreate(0x46);
    func_0012B7A0(D_001DE41C->prim);
    func_0017A5B8(rect, 0, 0, 0x200, 0x1C0);
    hhPrimAddFRect(D_001DE41C->prim, rect, col);
    func_0012B4A8(D_001DE41C->prim);
    func_001213D8(D_001DE41C->prim, 1);
    func_00138838(0x46);
}

/* Fade length from the command flags. */
int func_0016EB70(int f)
{
    if (func_0016DB68()) {
        return 4;
    }
    if (f & 0x40) {
        return 6;
    }
    if (f & 0x10) {
        return 0x18;
    }
    return (f & 0x20) ? 0x60 : 0x30;
}

extern int func_0014B898(int name, int a, int b, int c);
extern int func_0016ED58(int flags, int id);
extern int func_0016EC40(int flags, int id);   /* static in the original; still asm */

int func_0016EBD0(int flags, int name)
{
    int id = -1;
    if (name)
        id = func_0014B898(name, 0, 0, 100);
    if (flags & 0x8000)
        return func_0016ED58(flags, id);
    return func_0016EC40(flags, id);
}

INCLUDE_ASM("asm/nonmatchings/restore", func_0016EC40);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016ED58);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016EE40);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016EE90);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016F048);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016F098);

INCLUDE_ASM("asm/nonmatchings/restore", func_0016F2A0);
