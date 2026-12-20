#include "common.h"
#include "free.h"
#include "shell.h"
#include "spim.h"

/* fcsp.c: which events a person may start now, and with whom. */
#define Arraysize(a) (sizeof(a) / sizeof((a)[0]))

typedef int JudgeFunc(SpIm *spim, SpIntercept *icpt, int act, int pas);
typedef int PairFunc(SpIm *spim, int act, int pas);
typedef int LocateFunc(SpIm *spim, int act);
typedef int ParamFunc(SpParam *p, int cid, int other);
typedef int RelFunc(SpRel *rel, int cid, int other);

JudgeFunc fc_sp_judgement_intercept, func_free_01F32428, func_free_01F32628, func_free_01F32670, func_free_01F326D8, func_free_01F32710,
    func_free_01F327B0, func_free_01F32820, func_free_01F32888, func_free_01F32950, func_free_01F32A08, func_free_01F32A80,
    func_free_01F32AE8, func_free_01F32B50, func_free_01F32BE0, func_free_01F32C98, func_free_01F32D58, func_free_01F32D98,
    func_free_01F32E08, func_free_01F32E70, func_free_01F32EC8, func_free_01F32F38, func_free_01F32FD0, func_free_01F33120,
    func_free_01F33160, func_free_01F33190, func_free_01F331F0;
PairFunc func_free_01F331F8, func_free_01F33200, func_free_01F33248, func_free_01F33278, func_free_01F332A8, func_free_01F332F0,
    func_free_01F33320, func_free_01F33350, func_free_01F33380, func_free_01F333B0, func_free_01F333E0, func_free_01F33410,
    func_free_01F335D8, func_free_01F33608, func_free_01F33638, func_free_01F336D0, func_free_01F336F0, func_free_01F34038,
    func_free_01F34040, func_free_01F34060, func_free_01F34088, func_free_01F340A8, func_free_01F340C8, func_free_01F340E8,
    func_free_01F34188, func_free_01F341A0, func_free_01F341E0, func_free_01F34230, func_free_01F34280, func_free_01F342D0,
    func_free_01F34320, func_free_01F34338, func_free_01F34368, func_free_01F34388, func_free_01F343A0, func_free_01F343B8,
    func_free_01F343F8,
    func_free_01F346F0, func_free_01F346F8, func_free_01F34710, func_free_01F34728, func_free_01F34788, func_free_01F347A8,
    func_free_01F347C8, func_free_01F347E8, func_free_01F34808, func_free_01F34880, func_free_01F34898, func_free_01F348C0,
    func_free_01F34908, func_free_01F34930, func_free_01F34938, func_free_01F349F0;
LocateFunc func_free_01F34608, func_free_01F34610, func_free_01F34678, func_free_01F346C8, func_free_01F346D0;
ParamFunc fc_sp_judge_param_target_at_clear_keep, func_free_01F33718, func_free_01F33720, func_free_01F337C0, func_free_01F337C8, func_free_01F33868,
    func_free_01F33888, func_free_01F33950, func_free_01F339A8, func_free_01F339D8, func_free_01F33A00, func_free_01F33A58,
    func_free_01F33A70, func_free_01F33B40, func_free_01F33B60, func_free_01F33B80, func_free_01F33BA0, func_free_01F33BC0,
    func_free_01F33BE0, func_free_01F33C18, func_free_01F33C78, func_free_01F33CB0, func_free_01F33CD0, func_free_01F33D80,
    func_free_01F33DA0;
RelFunc func_free_01F33DC0, func_free_01F33DC8, func_free_01F33E20, func_free_01F33E78, func_free_01F33ED0, func_free_01F33F28,
    func_free_01F33FA0, func_free_01F34010, func_free_01F34030;

typedef struct GameFlag {
    PairFunc *func;
    int arg;
    int want;
} GameFlag;

typedef struct Locate {
    int type;
    int map;
} Locate;

static PairFunc *playerfunclist[6] = {
    func_free_01F331F8, func_free_01F331F8, func_free_01F33200, func_free_01F33248,
    func_free_01F33278, func_free_01F332A8
};
static PairFunc *rangefunclist[8] = {
    func_free_01F331F8, func_free_01F332F0, func_free_01F33320, func_free_01F33350,
    func_free_01F33380, func_free_01F333B0, func_free_01F333E0, func_free_01F33410
};
static PairFunc *mapcondfunclist[6] = {
    func_free_01F331F8, func_free_01F335D8, func_free_01F33608, func_free_01F33638,
    func_free_01F336F0, func_free_01F336D0
};
static ParamFunc *paramfunclist[26] = {
    func_free_01F33718, func_free_01F33720, func_free_01F337C0, func_free_01F337C8,
    func_free_01F33868, func_free_01F33888, func_free_01F339A8, func_free_01F339D8,
    func_free_01F33A00, func_free_01F33888, func_free_01F33A58, func_free_01F33A70,
    func_free_01F33B40, func_free_01F33B60, func_free_01F33B80, func_free_01F33BA0,
    func_free_01F33BC0, func_free_01F33BE0, func_free_01F33C18, fc_sp_judge_param_target_at_clear_keep,
    func_free_01F33C78, func_free_01F33CB0, func_free_01F33CD0, func_free_01F33D80,
    func_free_01F33DA0, func_free_01F33950
};
static RelFunc *relfunclist[9] = {
    func_free_01F33DC0, func_free_01F33DC8, func_free_01F33E20, func_free_01F33E78,
    func_free_01F33ED0, func_free_01F33F28, func_free_01F33FA0, func_free_01F34010,
    func_free_01F34030
};
static GameFlag _flagfunclist[39] = {
    { func_free_01F34038, 0, 1 }, { func_free_01F34088, 0, 1 }, { func_free_01F34060, 0, 1 },
    { func_free_01F34040, 0, 1 }, { func_free_01F340C8, 0, 1 }, { func_free_01F340E8, 0, 1 },
    { func_free_01F34038, 0, 0 }, { func_free_01F34320, 0, 0 }, { func_free_01F340A8, 0, 1 },
    { func_free_01F34038, 0, 0 }, { func_free_01F34038, 0, 0 }, { func_free_01F34038, 0, 0 },
    { func_free_01F34038, 0, 0 }, { func_free_01F34038, 0, 0 }, { func_free_01F342D0, 0, 1 },
    { func_free_01F34338, 0, 1 }, { func_free_01F34368, 0, 1 }, { func_free_01F34188, 0, 1 },
    { func_free_01F341A0, 0, 1 }, { func_free_01F341E0, 0, 1 }, { func_free_01F34230, 0, 1 },
    { func_free_01F34280, 0, 1 }, { func_free_01F34388, 0, 1 }, { func_free_01F343A0, 0, 1 },
    { func_free_01F343B8, 12, 1 }, { func_free_01F343B8, 2, 1 }, { func_free_01F343B8, 5, 1 },
    { func_free_01F343B8, 4, 1 }, { func_free_01F343B8, 7, 1 }, { func_free_01F343B8, 14, 1 },
    { func_free_01F343B8, 13, 1 }, { func_free_01F343B8, 11, 1 }, { func_free_01F343B8, 3, 1 },
    { func_free_01F343F8, 1, 1 }, { func_free_01F343F8, 2, 1 }, { func_free_01F343F8, 19, 1 },
    { func_free_01F343F8, 3, 1 }, { func_free_01F343F8, 4, 1 }, { func_free_01F343F8, 111, 1 }
};
static Locate _locatelist[11] = {
    { 0, 0 }, { 1, 8 }, { 1, 17 }, { 2, 2 }, { 1, 11 }, { 1, 10 },
    { 2, 1 }, { 3, 0 }, { 3, 0 }, { 1, 12 }, { 4, 0 }
};
static LocateFunc *locatefunclist[5] = {
    func_free_01F34608, func_free_01F34610, func_free_01F34678, func_free_01F346C8,
    func_free_01F346D0
};
static PairFunc *specialfunclist[15] = {
    func_free_01F346F0, func_free_01F346F8, func_free_01F34710, func_free_01F34788,
    func_free_01F347A8, func_free_01F34728, func_free_01F347C8, func_free_01F34788,
    func_free_01F347A8, func_free_01F34880, func_free_01F34898, func_free_01F348C0,
    func_free_01F347E8, func_free_01F34808, func_free_01F34908
};
enum { SCENARIO_FUNC_MAX = 3 };

static PairFunc *scenariofunclist[SCENARIO_FUNC_MAX] = {
    func_free_01F34930, func_free_01F34938, func_free_01F349F0
};
enum { JUDGE_MAX = 27 };

static JudgeFunc *judgefunclist[JUDGE_MAX] = {
    func_free_01F33190, func_free_01F32428, func_free_01F32628, fc_sp_judgement_intercept,
    func_free_01F32C98, func_free_01F326D8, func_free_01F327B0, func_free_01F32888,
    func_free_01F32710, func_free_01F32950, func_free_01F32820, func_free_01F32F38,
    func_free_01F32EC8, func_free_01F32D58, func_free_01F32BE0, func_free_01F32670,
    func_free_01F32A80, func_free_01F32AE8, func_free_01F32A08, func_free_01F32B50,
    func_free_01F32E08, func_free_01F32E70, func_free_01F32D98, func_free_01F32FD0,
    func_free_01F33120, func_free_01F33160, func_free_01F331F0
};
/* Not into an event that is for the same person. */
static unsigned char D_free_01F81768[6] = { 0, 1, 1, 1, 1, 1 };

extern SpIm *D_free_01FD2188;
extern SpIntercept *D_free_01FD218C;
extern int D_free_01FD2190;                 /* entries */
extern struct {
    int tried[32];
    int passed[32];
    int count;
    int total;
} D_free_01FD2198;
extern int D_free_01FD22A0[CP_MAX][CP_MAX]; /* how far each is */
extern int D_free_01FD2728[CP_MAX][CP_MAX]; /* and through walls? */

#define SP_ASSERT(line, e) ((e) ? (void)0 : func_001051D0("fcsp.c", line, #e)) /* not via ASSERT_AT: that would expand e in the text */

void func_free_01F31B28(void)
{
    SpIm *spim, *p;
    int i, idx, end;

    D_free_01FD2188 = func_free_01F6D818();
    D_free_01FD218C = (SpIntercept *)func_free_01F6D828();
    D_free_01FD2190 = 0;
    for (p = D_free_01FD2188; p->number; p++)
        D_free_01FD2190++;
    func_0015B4E8(1);
    for (i = 0; i < D_free_01FD2190; i++) {
        spim = &D_free_01FD2188[i];
        SP_ASSERT(441, spim->range < Arraysize(rangefunclist));
        SP_ASSERT(442, spim->player < Arraysize(playerfunclist));
        SP_ASSERT(443, spim->gameflag < Arraysize(_flagfunclist));
        SP_ASSERT(444, spim->locate < Arraysize(_locatelist));
        SP_ASSERT(445, spim->mapcond < Arraysize(mapcondfunclist));
        SP_ASSERT(446, spim->rel3rd.type < Arraysize(relfunclist));
        SP_ASSERT(447, spim->special < Arraysize(specialfunclist));
        SP_ASSERT(448, spim->param3rd.type < Arraysize(paramfunclist));
        for (idx = 0; idx < 12; idx++)
            SP_ASSERT(450, spim->scenario[idx] < Arraysize(scenariofunclist));
        for (idx = 0; idx < 2; idx++)
            SP_ASSERT(453, spim->actparam[idx].type < Arraysize(paramfunclist));
        for (idx = 0; idx < 2; idx++)
            SP_ASSERT(456, spim->psvparam[idx].type < Arraysize(paramfunclist));
        for (idx = 0; idx < 2; idx++)
            SP_ASSERT(459, spim->rel[idx].type < Arraysize(relfunclist));
    }
    func_0015B4E8(0);
    GM_NO_SIBCALL(end);
}

void func_free_01F31E50(void)
{
}

void *func_free_01F31E58(void)
{
    return &D_free_01FD2198;
}

int func_free_01F31E68(void)
{
    return D_free_01FD2190;
}

SpIm *func_free_01F31E78(void)
{
    return D_free_01FD2188;
}

/* Does the event break into others? */
int func_free_01F31E88(int number)
{
    int i;

    for (i = 0; i < D_free_01FD2190; i++) {
        if (D_free_01FD2188[i].number == number && D_free_01FD2188[i].intercept)
            return 1;
    }
    return 0;
}

/* May the player choose the event as they feel? */
int func_free_01F31EE0(int act, int number)
{
    SpIm *spim;
    int i, j, ok, value;
    int n = 0;

    for (i = 0; i < D_free_01FD2190; i++) {
        spim = &D_free_01FD2188[i];
        if (spim->number == number && func_free_01F32670(spim, NULL, act, 0)) {
            n++;
            ok = 1;
            for (j = 1; j < 6; j++) {
                value = func_00180300(func_00159D20(), j);
                if (value < spim->satis[j - 1].min || value > spim->satis[j - 1].max) {
                    ok = 0;
                    break;
                }
            }
            if (ok)
                return 1;
        }
    }
    return n == 0;
}

int func_free_01F32010(int number)
{
    int i;

    for (i = 0; i < D_free_01FD2190; i++) {
        if (D_free_01FD2188[i].number == number)
            return 1;
    }
    return 0;
}

int func_free_01F32060(int number)
{
    int i;

    for (i = 0; i < D_free_01FD2190; i++) {
        if (D_free_01FD2188[i].number == number && D_free_01FD2188[i].flags & 0x10)
            return 1;
    }
    return 0;
}

#define NEXT_INTERCEPT(icpt) ((SpIntercept *)((char *)(icpt) + (icpt)->count * 2 + 4))

/* May act start the event with pas? */
int func_free_01F320B8(int number, int act, int pas)
{
    SpIm *spim;
    SpIntercept *icpt, *next;
    int i;

    func_free_01F33478(act);
    next = D_free_01FD218C;
    for (i = 0; i < D_free_01FD2190; i++) {
        icpt = next;
        spim = &D_free_01FD2188[i];
        next = NEXT_INTERCEPT(icpt);
        if (spim->number == number && func_free_01F32330(spim, icpt, act, pas))
            return 1;
    }
    return 0;
}

/* Call func for every event act may start now. */
void func_free_01F321A0(void (*func)(SpIm *spim, int act, int pas, void *work), int act, void *work)
{
    unsigned char who[CP_MAX];
    SpIm *spim;
    SpIntercept *icpt, *next;
    int i, j, n, pas;

    SP_ASSERT(695, func != NULL);
    next = D_free_01FD218C;
    n = func_00167010(1, who, CP_MAX);
    func_free_01F33478(act);
    for (i = 0; i < D_free_01FD2190; i++) {
        icpt = next;
        spim = &D_free_01FD2188[i];
        next = NEXT_INTERCEPT(icpt);
        if (icpt->count || spim->intercept) {
            for (j = 0; j < n; j++) {
                pas = who[j];
                if (func_free_01F32330(spim, icpt, act, pas))
                    func(spim, act, pas, work);
            }
        } else if (func_free_01F32330(spim, icpt, act, 0)) {
            func(spim, act, 0, work);
        }
    }
}

int func_free_01F32330(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    int i;

    D_free_01FD2198.count = JUDGE_MAX;
    D_free_01FD2198.total++;
    for (i = 0; i < JUDGE_MAX; i++) {
        if (judgefunclist[i]) {
            D_free_01FD2198.tried[i]++;
            if (!judgefunclist[i](spim, icpt, act, pas))
                return 0;
            D_free_01FD2198.passed[i]++;
        }
    }
    return 1;
}

int func_free_01F32428(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    if (spim->range >= Arraysize(rangefunclist)) {
        func_001433A8("!! warning !! 距離判定に異常値が設定されています。\n");
        return 1;
    }
    return rangefunclist[spim->range](spim, act, pas) != 0;
}

int fc_sp_judgement_intercept(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    Im *im;
    int i, n, map, map2;

    if (icpt->count) {
        map = func_free_01F4D128(act);
        if (pas)
            map2 = func_free_01F4D128(pas);
        else
            map2 = 0;
        if (!func_free_01F590A0(map, map2))
            return 0;
        if (fcAIStateTrapWaitUsedCheck(act))
            return 0;
        if (fcAIStateTrapIgnoreCheck(pas))
            return 0;
        n = fcAIStateActionGet(pas);
        for (i = 0; i < icpt->count; i++) {
            if (icpt->list[i] == n)
                return 1;
        }
        return 0;
    }
    if (spim->intercept) {
        im = NULL;
        if (PID_OK(pas))
            im = _fcAIStateIMArgGet(pas, __FUNCTION__);
        if (!im)
            return 0;
        if (im->number == -1)
            return 0;
        if (im->trd)
            return 0;
        if (D_free_01F81768[spim->intercept] && pas == im->pas)
            return 0;
        if (func_00168FD0(im->number)->kind != spim->intercept)
            return 0;
    }
    return 1;
}

int func_free_01F32628(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    if (act && !((spim->act >> (act - 1)) & 1))
        return 0;
    if (pas && !((spim->psv >> (pas - 1)) & 1))
        return 0;
    return 1;
}

int func_free_01F32670(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    if (spim->player >= Arraysize(playerfunclist)) {
        func_001433A8("!! warning !! プレイヤー判定に異常値が設定されています。\n");
        return 1;
    }
    return playerfunclist[spim->player](spim, act, pas) != 0;
}

int func_free_01F326D8(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    return fcAIStateModeGet(act) == spim->mode;
}

int func_free_01F32710(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    if (spim->gameflag >= Arraysize(_flagfunclist)) {
        func_001433A8("!! warning !! フラグ判定に異常値が設定されています。\n");
        return 1;
    }
    return _flagfunclist[spim->gameflag].func(spim, act, pas) == _flagfunclist[spim->gameflag].want;
}

int func_free_01F327B0(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    if (spim->locate >= Arraysize(_locatelist)) {
        func_001433A8("!! warning !! 場所判定に異常値が設定されています。\n");
        return 1;
    }
    return locatefunclist[_locatelist[spim->locate].type](spim, act) != 0;
}

int func_free_01F32820(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    if (spim->mapcond >= Arraysize(mapcondfunclist)) {
        func_001433A8("!! warning !! マップ状態判定に異常値が設定されています。\n");
        return 1;
    }
    return mapcondfunclist[spim->mapcond](spim, act, pas) != 0;
}

int func_free_01F32888(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (spim->actparam[i].type >= Arraysize(paramfunclist))
            func_001433A8("!! warning !! 能動者側パラメータ判定に異常値が設定されています。\n");
        else if (!paramfunclist[spim->actparam[i].type](&spim->actparam[i], act, pas))
            return 0;
    }
    return 1;
}

int func_free_01F32950(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (spim->psvparam[i].type >= Arraysize(paramfunclist))
            func_001433A8("!! warning !! 受動者側パラメータ判定に異常値が設定されています。\n");
        else if (!paramfunclist[spim->psvparam[i].type](&spim->psvparam[i], pas, act))
            return 0;
    }
    return 1;
}

int func_free_01F32A08(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    if (!PID_OK(spim->third))
        return 1;
    if (spim->param3rd.type >= Arraysize(paramfunclist)) {
        func_001433A8("!! warning !! 第３者パラメータ判定に異常値が設定されています。\n");
        return 1;
    }
    return paramfunclist[spim->param3rd.type](&spim->param3rd, spim->third, 0) != 0;
}

int func_free_01F32A80(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    if (spim->rel[0].type >= Arraysize(relfunclist)) {
        func_001433A8("!! warning !! 能動者→受動者の人間関係判定に異常値が設定されています。\n");
        return 1;
    }
    return relfunclist[spim->rel[0].type](&spim->rel[0], act, pas) != 0;
}

int func_free_01F32AE8(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    if (spim->rel[1].type >= Arraysize(relfunclist)) {
        func_001433A8("!! warning !! 受動者→能動者の人間関係判定に異常値が設定されています。\n");
        return 1;
    }
    return relfunclist[spim->rel[1].type](&spim->rel[1], pas, act) != 0;
}

int func_free_01F32B50(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    if (!PID_OK(spim->third1) || !spim->third2 || spim->third2 >= CP_MAX)
        return 1;
    if (spim->rel3rd.type >= Arraysize(relfunclist)) {
        func_001433A8("!! warning !! 第３者間の人間関係判定に異常値が設定されています。\n");
        return 1;
    }
    return relfunclist[spim->rel3rd.type](&spim->rel3rd, spim->third1, spim->third2) != 0;
}

int func_free_01F32BE0(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    int i = 1;
    int value;

    if (act == func_00159D20())
        return 1;
    for (; i < 6; i++) {
        value = func_00180300(act, i);
        if (value < spim->satis[i - 1].min || value > spim->satis[i - 1].max)
            return 0;
    }
    return 1;
}

/* Is there what the event needs? */
int func_free_01F32C98(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    Vec4 pos;
    int map, number;
    int ok = 1;

    map = func_free_01F4D128(act);
    fmCharaPosGet(act, &pos);
    if (spim->flags & 1) {
        number = spim->number;
        if (number == 0x10C)
            number = 0x10D;
        if (act == func_00159D20()) {
            if (!func_free_01F6FFD0(map, &pos, act, number))
                ok = 0;
        } else {
            ok = func_free_01F49790(act, number) > 0;
        }
    }
    return ok;
}

int func_free_01F32D58(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    if (spim->flags & 2 && !func_free_01F3CA50(act, spim->number))
        return 0;
    return 1;
}

int func_free_01F32D98(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    if (spim->special) {
        if (spim->special >= Arraysize(specialfunclist)) {
            func_001433A8("!! warning !! 特殊条件判定に異常値が設定されています。\n");
            return 1;
        }
        if (!specialfunclist[spim->special](spim, act, pas))
            return 0;
    }
    return 1;
}

/* Only where nobody sees, or at night. */
int func_free_01F32E08(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    int ok = 1;

    if (spim->flags & 4) {
        int time = func_0015AF80();
        if (!(time >= 330 && time < 1120))
            ok = func_free_01F413A8(func_free_01F4D128(act));
    }
    return ok;
}

int func_free_01F32E70(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    int map = func_free_01F4D128(act);

    return !(spim->nomap[map / 32] & (1 << map));
}

int func_free_01F32EC8(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    int time = func_0015AF80();

    if (time >= spim->begin && time <= spim->end)
        return 1;
    time += 1440;
    if (time >= spim->begin && time <= spim->end)
        return 1;
    return 0;
}

int func_free_01F32F38(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    int idx = func_0015C928();
    int kind;

    if (idx >= 11)
        idx = 11;
    kind = spim->scenario[idx];
    if (kind >= SCENARIO_FUNC_MAX) {
        func_001433A8("!! warning !! シナリオ固有条件判定に異常値が設定されています。\n");
        return 1;
    }
    return scenariofunclist[kind](spim, act, pas);
}

int func_free_01F32FD0(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    int i;

    if (spim->flags & 0x40 && func_free_01F39A80(act, spim->number))
        return 0;
    for (i = 0; i < 2; i++) {
        int n = spim->notyet[i];
        if (n && func_free_01F39A30(act, n))
            return 0;
    }
    for (i = 0; i < 2; i++) {
        int n = spim->done[i];
        if (n && !func_free_01F39A30(act, n))
            return 0;
    }
    for (i = 0; i < 2; i++) {
        int n = spim->notyet2[i];
        if (n && func_free_01F39A58(act, n))
            return 0;
    }
    for (i = 0; i < 2; i++) {
        int n = spim->done2[i];
        if (n && !func_free_01F39A58(act, n))
            return 0;
    }
    return 1;
}

/* When the angel is here. */
int func_free_01F33120(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    if (!func_00164CA0(0xA17))
        return 1;
    return (spim->flags >> 5) & 1;
}

int func_free_01F33160(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    if (!spim->item)
        return 1;
    return func_001655D8(spim->item) != 0;
}

int func_free_01F33190(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    if (!spim->x36)
        return 1;
    if (func_0015C928() != 1)
        return 1;
    if (func_0017AE68() >= 4)
        return 1;
    return (spim->flags >> 3) & 1;
}

int func_free_01F331F0(SpIm *spim, SpIntercept *icpt, int act, int pas)
{
    return 1;
}

int func_free_01F331F8(SpIm *spim, int act, int pas)
{
    return 1;
}

int func_free_01F33200(SpIm *spim, int act, int pas)
{
    if (act == func_00159D20())
        return 1;
    return pas == func_00159D20();
}

int func_free_01F33248(SpIm *spim, int act, int pas)
{
    return act == func_00159D20();
}

int func_free_01F33278(SpIm *spim, int act, int pas)
{
    return pas == func_00159D20();
}

int func_free_01F332A8(SpIm *spim, int act, int pas)
{
    if (act == func_00159D20())
        return 0;
    return pas != func_00159D20();
}

int func_free_01F332F0(SpIm *spim, int act, int pas)
{
    return func_free_01F33430(act, pas, spim->flags & 0x80) == 1;
}

int func_free_01F33320(SpIm *spim, int act, int pas)
{
    int range = func_free_01F33430(act, pas, spim->flags & 0x80);

    return range >= 1 && range <= 2;
}

int func_free_01F33350(SpIm *spim, int act, int pas)
{
    int range = func_free_01F33430(act, pas, spim->flags & 0x80);

    return range >= 1 && range <= 3;
}

int func_free_01F33380(SpIm *spim, int act, int pas)
{
    int range = func_free_01F33430(act, pas, spim->flags & 0x80);

    return range >= 1 && range <= 3;
}

int func_free_01F333B0(SpIm *spim, int act, int pas)
{
    int range = func_free_01F33430(act, pas, spim->flags & 0x80);

    return range >= 2 && range <= 3;
}

int func_free_01F333E0(SpIm *spim, int act, int pas)
{
    int range = func_free_01F33430(act, pas, spim->flags & 0x80);

    return range >= 3 && range <= 4;
}

int func_free_01F33410(SpIm *spim, int act, int pas)
{
    return func_free_01F4F248(act, pas);
}

int func_free_01F33430(int act, int pas, int wall)
{
    return wall ? D_free_01FD2728[act][pas] : D_free_01FD22A0[act][pas];
}

/* How far everybody is from act: 1 near to 4, 5 out of reach. */
void func_free_01F33478(int act)
{
    Vec4 pos;
    int i;

    for (i = 0; i < CP_MAX; i++) {
        D_free_01FD2728[act][i] = 5;
        D_free_01FD22A0[act][i] = 5;
    }
    fmCharaPosGet(act, &pos);
    if (func_free_01F6C938(func_free_01F4D128(act), &pos) < 0)
        return;
    for (i = CP_SHINJI; i < CP_MAX; i++) {
        fmCharaPosGet(i, &pos);
        if (fcAIStateActionGet(i) == 1 && func_free_01F6C938(func_free_01F4D128(i), &pos) < 0)
            continue;
        if (func_free_01F4F248(act, i)) {
            D_free_01FD2728[act][i] = func_free_01F4BC60(act, i, 1);
            D_free_01FD22A0[act][i] = func_free_01F4BC60(act, i, 0);
        }
    }
}

int func_free_01F335D8(SpIm *spim, int act, int pas)
{
    return func_00159560(func_free_01F4D128(act), NULL) == 1;
}

int func_free_01F33608(SpIm *spim, int act, int pas)
{
    return func_00159560(func_free_01F4D128(act), NULL) == 2;
}

/* Is somebody else in an event on the map? */
int func_free_01F33638(SpIm *spim, int act, int pas)
{
    int who[CP_MAX + 3];
    int i;
    int n = func_free_01F4D168(func_free_01F4D128(act), who);

    for (i = 0; i < n; i++) {
        if (who[i] != func_00159D20() && fcAIStateActionGet(who[i]) >= 2)
            return 1;
    }
    return 0;
}

int func_free_01F336D0(SpIm *spim, int act, int pas)
{
    return func_free_01F413A8(func_free_01F4D128(act));
}

int func_free_01F336F0(SpIm *spim, int act, int pas)
{
    return !func_free_01F413A8(func_free_01F4D128(act));
}

int func_free_01F33718(SpParam *p, int cid, int other)
{
    return 1;
}

int func_free_01F33720(SpParam *p, int cid, int other)
{
    int value = func_00152BC8(cid);
    int min = p->min < 0 ? func_00152BC8(other) : p->min;
    int max = p->max > 100 ? func_00152BC8(other) : p->max;

    if (value < min || value > max)
        return 0;
    return 1;
}

int func_free_01F337C0(SpParam *p, int cid, int other)
{
    return 1;
}

/* How many of the items. */
int func_free_01F337C8(SpParam *p, int cid, int other)
{
    int i;
    int n = 0;

    for (i = 1; i < 8; i++) {
        if ((p->bits >> i) & 1)
            n += func_001582A8(cid, i);
    }
    if (n < p->min || n > p->max)
        return 0;
    return 1;
}

int func_free_01F33868(SpParam *p, int cid, int other)
{
    return ((unsigned int)((p->max << 8) | p->min) >> cid) & 1;
}

int func_free_01F33888(SpParam *p, int cid, int other)
{
    int value = func_001672B0(cid);
    int min = p->min;
    int max = p->max;

    if (min == -1)
        min = func_001672B0(other);
    if (min == -2)
        min = func_001672B0(other) - 1;
    if (max == 101)
        max = func_001672B0(other);
    if (max == 102)
        max = func_001672B0(other) + 1;
    if (value < min || value > max)
        return 0;
    return 1;
}

int func_free_01F33950(SpParam *p, int cid, int other)
{
    char list[0x70];

    func_001433A8("fc_sp_judge_param_teach_mystery(min %d -> max %d)\n", p->min, p->max);
    return func_free_01F1B0A0(cid, other, list) > 0;
}

int func_free_01F339A8(SpParam *p, int cid, int other)
{
    int ok = 1;

    if (cid)
        ok = fcAIStateModeGet(cid) == 1;
    return ok;
}

int func_free_01F339D8(SpParam *p, int cid, int other)
{
    return func_00166F10(cid, other) != 0;
}

int func_free_01F33A00(SpParam *p, int cid, int other)
{
    int value = func_00165F58(cid, p->bits);

    if (value < p->min || value > p->max)
        return 0;
    return 1;
}

int func_free_01F33A58(SpParam *p, int cid, int other)
{
    return func_free_01F33A88(p, cid, other, 3);
}

int func_free_01F33A70(SpParam *p, int cid, int other)
{
    return func_free_01F33A88(p, cid, other, 2);
}

int func_free_01F33A88(SpParam *p, int cid, int other, int kind)
{
    int value = func_00165A38(cid, kind);
    int min = p->min < 0 ? func_00165A38(other, kind) : p->min;
    int max = p->max > 100 ? func_00165A38(other, kind) : p->max;

    if (value < min || value > max)
        return 0;
    return 1;
}

int func_free_01F33B40(SpParam *p, int cid, int other)
{
    return !fcAIStateTrapped(cid);
}

int func_free_01F33B60(SpParam *p, int cid, int other)
{
    return fcAIStateTrapped(cid) != 0;
}

int func_free_01F33B80(SpParam *p, int cid, int other)
{
    return func_free_01F789E8(cid) <= 0;
}

int func_free_01F33BA0(SpParam *p, int cid, int other)
{
    return func_free_01F789E8(cid) > 0;
}

int func_free_01F33BC0(SpParam *p, int cid, int other)
{
    return !func_001682D0(other, cid);
}

int func_free_01F33BE0(SpParam *p, int cid, int other)
{
    return func_00152BC8(cid) >= func_free_01F33D68();
}

int func_free_01F33C18(SpParam *p, int cid, int other)
{
    return func_00152BC8(cid) < func_free_01F33D68();
}

int fc_sp_judge_param_target_at_clear_keep(SpParam *p, int cid, int other)
{
    return func_free_01F301E8(cid, __FUNCTION__)->ignore >= 180;
}

int func_free_01F33C78(SpParam *p, int cid, int other)
{
    return func_00152BC8(cid) < func_free_01F33D68() - 20;
}

int func_free_01F33CB0(SpParam *p, int cid, int other)
{
    return func_00166868(cid, 0x26);
}

/* Does somebody know them who is not here? */
int func_free_01F33CD0(SpParam *p, int cid, int other)
{
    int i;
    int n = 0;

    for (i = CP_SHINJI; i < CP_MAX; i++) {
        if (cid == i || i == CP_PENPEN)
            continue;
        if (func_00167FA0(i) && !func_00167FB8(i) && func_001682D0(cid, i))
            n++;
    }
    return n > 0;
}

int func_free_01F33D68(void)
{
    return func_free_01F401F8();
}

int func_free_01F33D80(SpParam *p, int cid, int other)
{
    return func_001680F8(cid) != 0;
}

int func_free_01F33DA0(SpParam *p, int cid, int other)
{
    return func_free_01F1A188(cid) != 0;
}

int func_free_01F33DC0(SpRel *rel, int cid, int other)
{
    return 1;
}

int func_free_01F33DC8(SpRel *rel, int cid, int other)
{
    int value = func_00152C08(cid, other);

    if (value < rel->min || value > rel->max)
        return 0;
    return 1;
}

int func_free_01F33E20(SpRel *rel, int cid, int other)
{
    int value = func_00152C40(cid, other);

    if (value < rel->min || value > rel->max)
        return 0;
    return 1;
}

int func_free_01F33E78(SpRel *rel, int cid, int other)
{
    int value = func_00152C78(cid, other);

    if (value < rel->min || value > rel->max)
        return 0;
    return 1;
}

int func_free_01F33ED0(SpRel *rel, int cid, int other)
{
    int value = func_00152CB0(cid, other);

    if (value < rel->min || value > rel->max)
        return 0;
    return 1;
}

int func_free_01F33F28(SpRel *rel, int cid, int other)
{
    if (func_free_01F33DC8(rel, cid, other) || func_free_01F33E20(rel, cid, other))
        return 1;
    return func_free_01F33E78(rel, cid, other) != 0;
}

int func_free_01F33FA0(SpRel *rel, int cid, int other)
{
    if (!func_free_01F33DC8(rel, cid, other))
        return 0;
    if (!func_free_01F33E20(rel, cid, other))
        return 0;
    return func_free_01F33E78(rel, cid, other) != 0;
}

int func_free_01F34010(SpRel *rel, int cid, int other)
{
    return func_00168240(cid, other);
}

int func_free_01F34030(SpRel *rel, int cid, int other)
{
    return 1;
}

int func_free_01F34038(SpIm *spim, int act, int pas)
{
    return 1;
}

int func_free_01F34040(SpIm *spim, int act, int pas)
{
    return func_0015C8A0() != 0;
}

int func_free_01F34060(SpIm *spim, int act, int pas)
{
    return !func_00167668(act, pas);
}

int func_free_01F34088(SpIm *spim, int act, int pas)
{
    return func_00167928(act) > 0;
}

int func_free_01F340A8(SpIm *spim, int act, int pas)
{
    return func_001678E0(act) != 0;
}

int func_free_01F340C8(SpIm *spim, int act, int pas)
{
    return !func_001678E0(act);
}

/* Visits in hospital. */
int func_free_01F340E8(SpIm *spim, int act, int pas)
{
    if (spim->number == 0x2E8) {
        if (pas == CP_SHINJI)
            return func_00164CA0(0xA15);
        if (pas == CP_ASUKA)
            return func_00164CA0(0xA16);
    }
    if (spim->number == 0x129) {
        if (act == CP_SHINJI)
            return func_00164CA0(0xA15);
        if (act == CP_ASUKA)
            return func_00164CA0(0xA16);
    }
    return 0;
}

int func_free_01F34188(SpIm *spim, int act, int pas)
{
    return func_00164CA0(0xA17);
}

int func_free_01F341A0(SpIm *spim, int act, int pas)
{
    return !func_00164CA0(0xA05) && !func_00164CA0(0xA2A);
}

int func_free_01F341E0(SpIm *spim, int act, int pas)
{
    return func_00164CA0(0xA05) && !func_00164CA0(0xA21) && !func_00164CA0(0xA2B);
}

int func_free_01F34230(SpIm *spim, int act, int pas)
{
    return func_00164CA0(0xA21) && !func_00164CA0(0xA1F) && !func_00164CA0(0xA2D);
}

int func_free_01F34280(SpIm *spim, int act, int pas)
{
    return func_00164CA0(0xA1F) && !func_00164CA0(0xA20) && !func_00164CA0(0xA2C);
}

int func_free_01F342D0(SpIm *spim, int act, int pas)
{
    if (!func_001673A0(act, pas))
        return 0;
    return func_001673D0(act, pas) != 0;
}

int func_free_01F34320(SpIm *spim, int act, int pas)
{
    return func_001674F8(pas);
}

int func_free_01F34338(SpIm *spim, int act, int pas)
{
    return func_001677A8(act) == pas;
}

int func_free_01F34368(SpIm *spim, int act, int pas)
{
    return !func_001677A8(pas);
}

int func_free_01F34388(SpIm *spim, int act, int pas)
{
    return func_00181C08(4);
}

int func_free_01F343A0(SpIm *spim, int act, int pas)
{
    return func_0015C7F0();
}

int func_free_01F343B8(SpIm *spim, int act, int pas)
{
    return func_00166B80(_flagfunclist[spim->gameflag].arg) == 1;
}

static inline float distance(Vec4 *a, Vec4 *b)
{
    float d[3];

    d[0] = a->x - b->x;
    d[1] = a->y - b->y;
    d[2] = a->z - b->z;
    return sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
}

/* Is the thing free, with nobody at it or on the way? */
int func_free_01F343F8(SpIm *spim, int act, int pas)
{
    Vec4 pos, at;
    int who[20];
    Gimmick *g;
    int i, n, map, there, cid;
    int kind = _flagfunclist[spim->gameflag].arg;

    if (!func_free_01F48978(kind))
        return 0;
    map = func_free_01F4D128(act);
    kind = func_free_01F492E8(kind);
    n = func_free_01F493E8(act, who);
    for (i = 0; i < n; i++) {
        cid = who[i];
        if (cid == act)
            continue;
        there = func_free_01F4D128(cid);
        fmCharaPosGet(cid, &pos);
        g = func_free_01F6FDA0(there, &pos, cid);
        if (!g)
            continue;
        if (g->kind != kind)
            continue;
        if (fmCharaMoveCheck(cid)) {
            if (!(*(int *)((char *)frShellGeomPathenvGet(cid) + 0x830) & 4))
                continue;
        } else if (map == there) {
            func_free_01F48B90(g, cid, &at);
            if (distance(&pos, &at) > 0.3f)
                continue;
        }
        return 0;
    }
    return 1;
}

int func_free_01F345F0(void)
{
    return 1;
}

int func_free_01F345F8(void)
{
    return 1;
}

int func_free_01F34600(void)
{
    return 1;
}

int func_free_01F34608(SpIm *spim, int act)
{
    return 1;
}

int func_free_01F34610(SpIm *spim, int act)
{
    int map = func_free_01F4D128(act);
    int want = _locatelist[spim->locate].map;
    int ok = want == map;

    if (map == 27) {
        if (want == 10)
            return 1;
    }
    return ok;
}

int func_free_01F34678(SpIm *spim, int act)
{
    return _locatelist[spim->locate].map == func_free_01F42B60(func_free_01F4D128(act));
}

int func_free_01F346C8(SpIm *spim, int act)
{
    return 0;
}

int func_free_01F346D0(SpIm *spim, int act)
{
    return func_free_01F41410(func_free_01F4D128(act));
}

int func_free_01F346F0(SpIm *spim, int act, int pas)
{
    return 1;
}

int func_free_01F346F8(SpIm *spim, int act, int pas)
{
    return func_0016D3F8();
}

int func_free_01F34710(SpIm *spim, int act, int pas)
{
    return func_0016D4D8();
}

/* Is anybody with them? */
int func_free_01F34728(SpIm *spim, int act, int pas)
{
    int i;

    for (i = CP_SHINJI; i < CP_MAX; i++) {
        if (i == act)
            continue;
        if (func_free_01F4F248(i, act))
            return 1;
    }
    return 0;
}

int func_free_01F34788(SpIm *spim, int act, int pas)
{
    return !fcAIStateIM0776IntervalGet(act);
}

int func_free_01F347A8(SpIm *spim, int act, int pas)
{
    return !fcAIStateIM0777IntervalGet(act);
}

int func_free_01F347C8(SpIm *spim, int act, int pas)
{
    return func_free_01F34828(act, 0x2E2);
}

int func_free_01F347E8(SpIm *spim, int act, int pas)
{
    return func_free_01F34828(act, 0xD7);
}

int func_free_01F34808(SpIm *spim, int act, int pas)
{
    return func_free_01F34828(act, 0xF1);
}

/* Not what they did last, for others than the player. */
int func_free_01F34828(int cid, int number)
{
    if (cid == func_00159D20())
        return 1;
    return fcAIStatePrevInitalIMGet(cid) != number;
}

int func_free_01F34880(SpIm *spim, int act, int pas)
{
    return func_00164CA0(0xA4B);
}

int func_free_01F34898(SpIm *spim, int act, int pas)
{
    return func_free_01F3EB58() != 9;
}

int func_free_01F348C0(SpIm *spim, int act, int pas)
{
    return func_001657F0(act) >= func_00167E10(pas);
}

int func_free_01F34908(SpIm *spim, int act, int pas)
{
    char list[0x50];

    return func_free_01F0DB50(act, list) > 0;
}

int func_free_01F34930(SpIm *spim, int act, int pas)
{
    return 1;
}

int func_free_01F34938(SpIm *spim, int act, int pas)
{
    int ok = 1;

    if (!pas)
        return func_free_01F39A58(act, 0xDD);
    if (act == func_00159D20()) {
        if (!func_001682D0(act, pas))
            ok = 0;
    } else if (pas == func_00159D20()) {
        ok = func_001682D0(pas, act) != 0;
    }
    return ok;
}

int func_free_01F349F0(SpIm *spim, int act, int pas)
{
    return 0;
}
