/* More conditions of the scripts of fcnpc.c: most say where to go. */
#include "common.h"
#include "prog.h"
#include "im.h"
#include "npc.h"

typedef int NpcCond(int cid, NpcSel *sel, int condition, int arg);

enum { CONDITION_MAX = 64 };

/* For conditions that name a place. */
typedef struct CondPlace {
    unsigned char map;
    unsigned char open;             /* not when it is closed */
    unsigned char never;
    unsigned char inside;           /* only when already there */
    unsigned short who;             /* person bits */
} CondPlace;

/* Minutes of the day. */
typedef struct CondTime {
    unsigned short begin, end;
} CondTime;

static NpcCond func_free_01F36560, func_free_01F365A8, func_free_01F365D8, func_free_01F36608, func_free_01F366B0, func_free_01F36788, func_free_01F368B8,
    func_free_01F36948, func_free_01F36A00, func_free_01F36A40, func_free_01F36A78, func_free_01F36A98, func_free_01F36AB8, func_free_01F36AF0,
    func_free_01F36B28, func_free_01F36B38, func_free_01F36B90, func_free_01F36BB8, func_free_01F36BF8, func_free_01F36C38, func_free_01F36D20,
    func_free_01F36D40, func_free_01F36D68, func_free_01F36D98, func_free_01F36E28, func_free_01F36E40, func_free_01F36E70, func_free_01F36E90,
    func_free_01F36EB0, func_free_01F36ED0, func_free_01F36EF0, func_free_01F36F10, func_free_01F36F30, func_free_01F36F50, func_free_01F36F70;
static int func_free_01F36F90(int cid, int kind, int rank, NpcSel *sel);

static NpcCond *conditionlist[CONDITION_MAX] = {
    NULL, func_free_01F36A78, func_free_01F36AB8, func_free_01F36B28, func_free_01F36788, func_free_01F36788,
    func_free_01F36788, func_free_01F36A00, func_free_01F36560, func_free_01F365A8, func_free_01F365D8, func_free_01F366B0,
    func_free_01F36B38, func_free_01F36B38, func_free_01F36B38, func_free_01F36B38, func_free_01F36B38, func_free_01F36788,
    func_free_01F36788, func_free_01F36788, func_free_01F36788, func_free_01F36788, func_free_01F36AF0, func_free_01F36A98,
    func_free_01F368B8, func_free_01F36B90, func_free_01F36948, func_free_01F36E70, func_free_01F36E90, func_free_01F36EB0,
    func_free_01F36ED0, func_free_01F36EF0, func_free_01F36F10, func_free_01F36F30, func_free_01F36F50, func_free_01F36F70,
    func_free_01F36788, func_free_01F36788, func_free_01F365D8, func_free_01F365A8, func_free_01F36788, func_free_01F36788,
    func_free_01F36608, func_free_01F36BB8, func_free_01F36BF8, func_free_01F36A40, func_free_01F36A00, func_free_01F36608,
    func_free_01F36C38, func_free_01F36D20, func_free_01F36788, func_free_01F36D40, func_free_01F36788, func_free_01F36788,
    func_free_01F36788, func_free_01F36788, func_free_01F366B0, func_free_01F36788, func_free_01F36D20, func_free_01F36788,
    func_free_01F36D68, func_free_01F36D98, func_free_01F36E28, func_free_01F36E40
};

static CondPlace placelist[CONDITION_MAX] = {
    { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF },
    { 23, 0, 0, 0, 0xFFFF }, { 2, 1, 0, 0, 0xFFFF }, { 11, 1, 0, 0, 0xFFFF }, { 31, 0, 0, 0, 0xFFFF },
    { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF }, { 0, 1, 0, 0, 0xFFFF },
    { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF },
    { 0, 0, 0, 0, 0xFFFF }, { 7, 0, 0, 0, 0xB }, { 20, 0, 0, 0, 0x4 }, { 17, 0, 0, 0, 0xFFFF },
    { 7, 1, 0, 0, 0xFFFF }, { 20, 1, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF },
    { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF },
    { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF },
    { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF },
    { 1, 1, 0, 0, 0xFFFF }, { 2, 1, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF },
    { 7, 0, 0, 0, 0xFFFF }, { 21, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF },
    { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF },
    { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF }, { 11, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF },
    { 23, 1, 0, 0, 0xFFFF }, { 1, 0, 1, 0, 0xFFFF }, { 2, 0, 1, 0, 0xFFFF }, { 1, 1, 0, 0, 0xFFFF },
    { 0, 0, 0, 0, 0xFFFF }, { 1, 0, 1, 1, 0xFFFF }, { 23, 0, 0, 1, 0xFFFF }, { 2, 0, 1, 1, 0xFFFF },
    { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 1, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF }, { 0, 0, 0, 0, 0xFFFF }
};

static CondTime timelist[CONDITION_MAX] = {
    { 0, 1440 }, { 0, 1440 }, { 0, 1440 }, { 0, 1440 }, { 0, 1440 }, { 0, 1440 },
    { 0, 1440 }, { 0, 1440 }, { 0, 1440 }, { 0, 1440 }, { 0, 1440 }, { 0, 1440 },
    { 1, 360 }, { 361, 720 }, { 721, 900 }, { 901, 1260 }, { 1261, 1440 }, { 0, 1440 },
    { 0, 1440 }, { 0, 1440 }, { 0, 1440 }, { 0, 1440 }, { 0, 1440 }, { 0, 1440 },
    { 0, 1440 }, { 0, 1440 }, { 0, 1440 }, { 0, 1440 }, { 0, 1440 }, { 0, 1440 },
    { 0, 1440 }, { 0, 1440 }, { 0, 1440 }, { 0, 1440 }, { 0, 1440 }, { 0, 1440 },
    { 0, 1440 }, { 0, 1440 }, { 0, 1440 }, { 0, 1440 }, { 0, 1440 }, { 0, 1440 },
    { 0, 1440 }, { 1120, 1769 }, { 1120, 1769 }, { 0, 1440 }, { 0, 1440 }, { 0, 1440 },
    { 0, 1440 }, { 0, 1440 }, { 0, 1440 }, { 0, 1440 }, { 0, 1440 }, { 1120, 1769 },
    { 0, 1440 }, { 0, 1440 }, { 0, 1440 }, { 1120, 1769 }, { 0, 1440 }, { 0, 1440 },
    { 0, 1440 }, { 1120, 1769 }, { 0, 1440 }, { 0, 1440 }
};

int func_free_01F364D0(int cid, NpcSel *sel, int condition, int arg)
{
    NpcCond *func = NULL;
    int ok = 1;

    if ((unsigned int)condition < CONDITION_MAX)
        func = conditionlist[condition];
    if (func)
        ok = func(cid, sel, condition, arg);
    return ok;
}

int func_free_01F36520(NpcScript *script)
{
    if (script->condition >= CONDITION_MAX) {
        func_001433A8("script->condition(%d) >= (%d)\n", script->condition, CONDITION_MAX);
        return 0;
    }
    return 1;
}

static int func_free_01F36560(int cid, NpcSel *sel, int condition, int arg)
{
    sel->map = func_free_01F43C18(cid, func_free_01F4D128(cid), 0);
    return 1;
}

static int func_free_01F365A8(int cid, NpcSel *sel, int condition, int arg)
{
    sel->map = func_free_01F37028(cid);
    return 1;
}

/* Home. */
static int func_free_01F365D8(int cid, NpcSel *sel, int condition, int arg)
{
    sel->map = func_001586E0(cid);
    return 1;
}

/* The thing for it is on this map. */
static int func_free_01F36608(int cid, NpcSel *sel, int condition, int arg)
{
    Gimmick *list[16];
    int i, n;
    int map = func_free_01F4D128(cid);

    n = func_free_01F6FCA0(arg, cid, list, 16);
    for (i = 0; i < n; i++) {
        if (list[i]->map == map) {
            sel->map = map;
            return 1;
        }
    }
    return 0;
}

static int func_free_01F366B0(int cid, NpcSel *sel, int condition, int arg)
{
    int map = func_free_01F4D128(cid);
    int ok;

    if (placelist[condition].open && !func_free_01F43CC0(map, 32))
        return 0;
    ok = 0;
    if (func_free_01F42CC0(14, cid)) {
        ok = 1;
        sel->map = 14;
    }
    if (func_free_01F42CC0(15, cid)) {
        ok = 1;
        sel->map = 15;
    }
    if (!ok)
        return 0;
    return !func_free_01F43D80(map, sel->map);
}

/* The place in the table. */
static int func_free_01F36788(int cid, NpcSel *sel, int condition, int arg)
{
    CondPlace *place = &placelist[condition];
    int goal = place->map;
    int map;

    if (!func_free_01F42CC0(goal, cid))
        return 0;
    if (!((placelist[condition].who >> (cid - 1)) & 1))
        return 0;
    map = func_free_01F4D128(cid);
    if (place->inside && map != goal)
        return 0;
    if (placelist[condition].open && func_free_01F43D80(map, goal))
        return 0;
    if (placelist[condition].never) {
        func_0015AFE0();
        return 0;
    }
    sel->map = goal;
    return 1;
}

/* Where one of them is. */
static int func_free_01F368B8(int cid, NpcSel *sel, int condition, int arg)
{
    int *list = func_00158C08(cid, 7);
    int n = func_00158D50();
    int ok = 0;
    int i;

    for (i = 0; i < n; i++) {
        if (list[i] != cid) {
            sel->map = func_free_01F4D128(list[i]);
            ok = 1;
        }
    }
    return ok;
}

/* Where somebody is, any map. */
static int func_free_01F36948(int cid, NpcSel *sel, int condition, int arg)
{
    int i;
    int goal = 0;
    int n = 0;
    int map = func_free_01F4D128(cid);

    for (i = 1; i < 40; i++) {
        if (!func_free_01F43D80(map, i) && func_00159560(i, NULL) > 0) {
            if (!func_0010CC00(++n))
                goal = i;
        }
    }
    if (!goal)
        return 0;
    sel->map = goal;
    return !func_free_01F43D80(map, goal);
}

static int func_free_01F36A00(int cid, NpcSel *sel, int condition, int arg)
{
    if (func_free_01F4D128(cid) == 31)
        return 0;
    sel->map = 31;
    return 1;
}

/* To the player. */
static int func_free_01F36A40(int cid, NpcSel *sel, int condition, int arg)
{
    sel->map = func_free_01F4D128(func_00159D20());
    return 1;
}

static int func_free_01F36A78(int cid, NpcSel *sel, int condition, int arg)
{
    return func_00165F58(cid, 1) > 0;
}

static int func_free_01F36A98(int cid, NpcSel *sel, int condition, int arg)
{
    return func_00165F58(cid, 2) > 0;
}

static int func_free_01F36AB8(int cid, NpcSel *sel, int condition, int arg)
{
    if (sel->pas)
        return func_00165F58(sel->pas, 1) > 0;
    return 0;
}

static int func_free_01F36AF0(int cid, NpcSel *sel, int condition, int arg)
{
    if (sel->pas)
        return func_00165F58(sel->pas, 8) > 0;
    return 0;
}

static int func_free_01F36B28(int cid, NpcSel *sel, int condition, int arg)
{
    return cid == CP_PENPEN;
}

static int func_free_01F36B38(int cid, NpcSel *sel, int condition, int arg)
{
    int time = func_0015AF80();

    if (time < timelist[condition].begin)
        return 0;
    if (time > timelist[condition].end)
        return 0;
    return 1;
}

static int func_free_01F36B90(int cid, NpcSel *sel, int condition, int arg)
{
    return func_free_01F4D168(cid, 0) >= 2;
}

static int func_free_01F36BB8(int cid, NpcSel *sel, int condition, int arg)
{
    if (!func_free_01F36B38(cid, sel, condition, arg))
        return 0;
    return !func_free_01F413A8(func_free_01F4D128(cid));
}

static int func_free_01F36BF8(int cid, NpcSel *sel, int condition, int arg)
{
    if (!func_free_01F36B38(cid, sel, condition, arg))
        return 0;
    return !func_free_01F413A8(func_free_01F4D128(cid));
}

/* A thing for it somewhere it may go. */
static int func_free_01F36C38(int cid, NpcSel *sel, int condition, int arg)
{
    Gimmick *list[32];
    int i, n;
    int map = func_free_01F4D128(cid);

    n = func_free_01F6FCA0(arg, cid, list, 32);
    if (!n)
        return 0;
    for (i = 0; i < n; i++) {
        if (func_free_01F42CC0(list[i]->map, cid) == 1 && !func_free_01F43D80(map, list[i]->map)) {
            sel->map = list[i]->map;
            return 1;
        }
    }
    return 0;
}

static int func_free_01F36D20(int cid, NpcSel *sel, int condition, int arg)
{
    return func_free_01F789E8(cid) != 0;
}

static int func_free_01F36D40(int cid, NpcSel *sel, int condition, int arg)
{
    return cid == CP_REI || cid == CP_PENPEN;
}

static int func_free_01F36D68(int cid, NpcSel *sel, int condition, int arg)
{
    if (!func_free_01F36C38(cid, sel, condition, arg))
        return 0;
    return func_0015C8A0() != 0;
}

/* Already at home. */
static int func_free_01F36D98(int cid, NpcSel *sel, int condition, int arg)
{
    int home = func_001586E0(cid);
    int map = func_free_01F4D128(cid);

    if (map != home)
        return 0;
    if (placelist[condition].never) {
        func_0015AFE0();
        return 0;
    }
    sel->map = map;
    return 1;
}

static int func_free_01F36E28(int cid, NpcSel *sel, int condition, int arg)
{
    return func_free_01F36608(cid, sel, condition, arg);
}

/* Alone. */
static int func_free_01F36E40(int cid, NpcSel *sel, int condition, int arg)
{
    int list[20];

    return func_free_01F4D168(func_free_01F4D128(cid), list) == 1;
}

static int func_free_01F36E70(int cid, NpcSel *sel, int condition, int arg)
{
    return func_free_01F36F90(cid, 0, 1, sel);
}

static int func_free_01F36E90(int cid, NpcSel *sel, int condition, int arg)
{
    return func_free_01F36F90(cid, 0, 2, sel);
}

static int func_free_01F36EB0(int cid, NpcSel *sel, int condition, int arg)
{
    return func_free_01F36F90(cid, 0, 3, sel);
}

static int func_free_01F36ED0(int cid, NpcSel *sel, int condition, int arg)
{
    return func_free_01F36F90(cid, 1, 1, sel);
}

static int func_free_01F36EF0(int cid, NpcSel *sel, int condition, int arg)
{
    return func_free_01F36F90(cid, 1, 2, sel);
}

static int func_free_01F36F10(int cid, NpcSel *sel, int condition, int arg)
{
    return func_free_01F36F90(cid, 1, 3, sel);
}

static int func_free_01F36F30(int cid, NpcSel *sel, int condition, int arg)
{
    return func_free_01F36F90(cid, 2, 1, sel);
}

static int func_free_01F36F50(int cid, NpcSel *sel, int condition, int arg)
{
    return func_free_01F36F90(cid, 2, 2, sel);
}

static int func_free_01F36F70(int cid, NpcSel *sel, int condition, int arg)
{
    return func_free_01F36F90(cid, 2, 3, sel);
}

/* To the one who comes first (second, third) in a feeling. */
static int func_free_01F36F90(int cid, int kind, int rank, NpcSel *sel)
{
    int list[20];
    int map;

    sel->map = 0;
    if (func_00158B68(cid, list, 1, kind) < rank)
        return 0;
    map = func_free_01F4D128(list[rank - 1]);
    if (map == 23)
        return 0;
    if (func_free_01F42CC0(map, cid) != 1)
        return 0;
    sel->map = map;
    return 1;
}
