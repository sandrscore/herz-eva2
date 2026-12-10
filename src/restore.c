#include "common.h"

/* Daily repair of the Evas and Tokyo-3 from the budgets. (The event-script helpers that follow
 * in the binary, from 0x16D9A8, are the start of evseq.c.) */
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

#include "game/evscript.h"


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
