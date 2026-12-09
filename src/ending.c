/* Picks the ending to play when the scenario ends. */
#include "common.h"
#include "game_assert.h"

/* The chosen ending (D_0038DAB8). */
typedef struct GmEnding {
    int kind;                       /* +0x0 */
    int on;                         /* +0x4 */
    int bgm;                        /* +0x8 */
    int sub;                        /* +0xC */
} GmEnding;

/* The event that ended the scenario. */
typedef struct EvEnd {
    int type;                       /* +0x00 */
    int id;                         /* +0x04 */
    char unk8[8];
    int unk10;                      /* +0x10 */
    char unk14[0x1C];
    int unk30;                      /* +0x30 */
} EvEnd;

/* How the scenario ended. */
typedef struct EvResult {
    int kind;                       /* +0x0 */
    int unk4;
    int unk8;                       /* +0x8 */
    int ending;                     /* +0xC */
} EvResult;

typedef struct GmModeWork {
    char unk0[0x44];
    int bgm;                        /* +0x44 */
} GmModeWork;

extern int func_001433A8(const char *fmt, ...);                 /* debug print */
extern GmModeWork *func_0015C5C0(void);
extern GmEnding *func_0017FD60(void);
extern int func_0017FD70(EvEnd *ev);

void func_0017FFA0(void);
void func_0017FF50(void);

void func_0017FDA0(EvEnd *ev, EvResult *res)
{
    GmEnding *e = func_0017FD60();
    int t, bgm;

    func_001433A8("gmEndingSet_lose  \n");
    e->kind = res->ending;
    e->sub = 0;
    e->on = 1;
    bgm = func_0015C5C0()->bgm;
    t = ev->unk10;
    e->bgm = bgm;
    if (t == 12)
        e->sub = 14;
    else if (func_0017FD70(ev))
        e->sub = 17;
}

void func_0017FE38(EvEnd *ev, EvResult *res)
{
    GmEnding *e = func_0017FD60();
    int t;

    func_001433A8("gmEndingSet_theater  \n");
    t = ev->type;
    e->kind = res->ending;
    e->sub = 0;
    e->on = 1;
    e->bgm = 15;
    if (t == 1 && ev->id == 0x20) {
        if (ev->unk30 == 0x12)
            e->sub = 15;
    } else if (t == 5 && ev->id == 15) {
        if (ev->unk10 == 6 || ev->unk10 == 7)
            e->sub = 15;
    }
}

void func_0017FF00(void)
{
    GmEnding *e = func_0017FD60();

    func_001433A8("gmEndingSet_theater_lose  \n");
    e->kind = 2;
    e->on = 1;
    e->bgm = 15;
    e->sub = 0;
}

void func_0017FF50(void)
{
    GmEnding *e = func_0017FD60();

    func_001433A8("gmEndingSet_Fishing  \n");
    e->kind = 3;
    e->on = 1;
    e->bgm = 0;
    e->sub = 0;
}

void func_0017FFA0(void)
{
    GmEnding *e = func_0017FD60();

    func_001433A8("gmEndingSet_FLY_ME_TO_THE_MOON  \n");
    e->kind = 0;
    e->sub = 0;
    e->bgm = 0;
    e->on = 1;
}

void func_0017FFE8(void)
{
    GmEnding *e = func_0017FD60();

    func_001433A8("gmEndingSet_TV  \n");
    e->kind = 5;
    e->on = 1;
    e->bgm = 0;
    e->sub = 0;
}

/* Sets the ending for how the scenario ended; returns 1 if there is one. */
int func_00180038(EvEnd *ev, EvResult *res)
{
    func_001433A8("gmEndingCheck  \n");
    if (res->kind == 13) {
        func_0017FFA0();
        return 1;
    }
    if (res->kind == 12 && res->unk8 == 8) {
        switch (res->ending) {
        case 1:
            func_0017FDA0(ev, res);
            return 1;
        case 2:
        case 4:
            func_0017FE38(ev, res);
            return 1;
        case 3:
            func_0017FF50();
            return 1;
        default:
#line 211
            ASSERT(0);
            return 0;
        }
    }
    return 0;
}
