#include "common.h"
#include "fmmap.h"

/* A person goes from one map to another. */
#define CHANGE_ASSERT(line, e) ((e) ? (void)0 : func_001051D0("fmchange.c", line, #e))

typedef struct ChangeEnv {
    int how;                        /* how the person came */
    char pad4[0xA];
    char busy;                      /* +0x0E */
    char padF[0x11];
    int x20;
    char pad24[0xDAC];
    int from;                       /* +0xDD0 */
    int to;
} ChangeEnv;

/* What happens on leaving and on entering a map; not zero: that is all for now. */
typedef int (*ChangeFunc)(int cid, int from, int to);
struct MapHandler {
    ChangeFunc leave, enter;
};

int fm_change_map02_on_enter(int cid, int from, int to);
int fm_change_map19_on_enter(int cid, int from, int to);
extern HHTask *D_001D838C;

#define func_free_01F441C0 ((ChangeFunc)func_free_01F441C0)
#define func_free_01F441C8 ((ChangeFunc)func_free_01F441C8)
#define func_free_01F44208 ((ChangeFunc)func_free_01F44208)
#define func_free_01F44230 ((ChangeFunc)func_free_01F44230)
#define func_free_01F44258 ((ChangeFunc)func_free_01F44258)
#define func_free_01F44280 ((ChangeFunc)func_free_01F44280)
#define func_free_01F442A0 ((ChangeFunc)func_free_01F442A0)
#define func_free_01F44468 ((ChangeFunc)func_free_01F44468)
MapHandler D_free_01F86BD8[33] = {
    { func_free_01F441C0, func_free_01F441C8 },  /* 0 */
    { func_free_01F441C0, func_free_01F441C8 },
    { func_free_01F44360, fm_change_map02_on_enter },
    { func_free_01F441C0, func_free_01F441C8 },
    { func_free_01F441C0, func_free_01F441C8 },
    { func_free_01F441C0, func_free_01F441C8 },
    { func_free_01F441C0, func_free_01F441C8 },
    { func_free_01F44230, func_free_01F441C8 },
    { func_free_01F441C0, func_free_01F441C8 },
    { func_free_01F441C0, func_free_01F441C8 },
    { func_free_01F441C0, func_free_01F441C8 },  /* 10 */
    { func_free_01F441C0, func_free_01F441C8 },
    { func_free_01F441C0, func_free_01F441C8 },
    { func_free_01F441C0, func_free_01F441C8 },
    { func_free_01F441C0, func_free_01F441C8 },
    { func_free_01F441C0, func_free_01F441C8 },
    { func_free_01F441C0, func_free_01F441C8 },
    { func_free_01F441C0, func_free_01F441C8 },
    { func_free_01F441C0, func_free_01F441C8 },
    { func_free_01F44468, fm_change_map19_on_enter },
    { func_free_01F44258, func_free_01F441C8 },  /* 20 */
    { func_free_01F441C0, func_free_01F44208 },
    { func_free_01F441C0, func_free_01F441C8 },
    { func_free_01F441C0, func_free_01F441D0 },
    { func_free_01F441C0, func_free_01F441C8 },
    { func_free_01F441C0, func_free_01F441C8 },
    { func_free_01F441C0, func_free_01F441C8 },
    { func_free_01F441C0, func_free_01F441C8 },
    { func_free_01F441C0, func_free_01F441C8 },
    { func_free_01F441C0, func_free_01F441C8 },
    { func_free_01F441C0, func_free_01F441C8 },  /* 30 */
    { func_free_01F441C0, func_free_01F44280 },
    { func_free_01F441C0, func_free_01F442A0 },
};
#undef func_free_01F441C0
#undef func_free_01F441C8
#undef func_free_01F44208
#undef func_free_01F44230
#undef func_free_01F44258
#undef func_free_01F44280
#undef func_free_01F442A0
#undef func_free_01F44468

/* How many people fit. */
static struct {
    int map, max;
} limits[3] = {
    { 12, 3 }, { 10, 3 }, { 39, 16 },
};

int func_free_01F43E30(int cid, int map)
{
    return fm_chara_mapchange_forced(cid, map, 1, 1);
}

void func_free_01F43E50(int cid, int map)
{
    fm_chara_mapchange_forced(cid, map, 0, 0);
}

int fm_chara_mapchange_forced(int myself, int dstmap, int leave, int enter)
{
    ChangeEnv *env;
    int map;

    CHANGE_ASSERT(139, myself >= PID_BEGIN && myself <= PID_LAST);
    CHANGE_ASSERT(140, dstmap >= 0);
    env = (ChangeEnv *)func_free_01F30240(myself, __FUNCTION__);
    map = func_free_01F4D128(myself);
    env->busy = 1;
    env->x20 = -1;
    env->from = map;
    env->to = dstmap;
    if (!func_00165700() && dstmap == 5)
        dstmap = 3;
    if ((leave || enter) && myself != func_00159D20() && func_free_01F44038(myself, dstmap))
        return 1;
    if (leave && func_free_01F44010(map)->leave(myself, map, dstmap)) {
        env->busy = 0;
        return 1;
    }
    if (enter) {
        map = func_free_01F4D128(myself);
        if (func_free_01F44010(dstmap)->enter(myself, map, dstmap)) {
            env->busy = 0;
            return 1;
        }
    }
    env->busy = 0;
    env->how = func_00152E90(myself);
    func_00152EB0(myself, dstmap);
    return 0;
}

MapHandler *func_free_01F44010(unsigned int map)
{
    if (map >= 33)
        map = 0;
    return &D_free_01F86BD8[map];
}

/* Is the map full? */
int func_free_01F44038(int cid, int map)
{
    int list[CP_MAX];
    int i, n, max;

    if (map == 7 || map == 20) {
        if (func_free_01F4D168(map, list) > 0)
            return 1;
    }
    if (func_free_01F590A0(func_free_01F4D128(cid), map))
        return 0;
    n = func_free_01F440F0(map);
    max = 5;
    for (i = 0; i < 3; i++) {
        if (map == limits[i].map)
            max = limits[i].max;
    }
    if (n < max)
        return 0;
    return 1;
}

/* How many are there or go there, without the player. */
int func_free_01F440F0(int map)
{
    int cid, n = 0;

    for (cid = CP_SHINJI; cid < CP_MAX; cid++) {
        if (cid == func_00159D20())
            continue;
        if (func_free_01F590A0(map, func_free_01F4D128(cid))) {
            n++;
        } else {
            switch (fcAIStateActionGet(cid)) {
            case 576:
            case 605:
            case 606:
            case 607:
            case 608:
            case 610:
            case 611:
            case 612:
            case 613:
            case 614:
            case 615:
            case 616:
                if (func_free_01F590A0(map, fmCharaMoveDestMapGet(cid)))
                    n++;
                break;
            }
        }
    }
    return n;
}

int func_free_01F441C0(void)
{
    return 0;
}

int func_free_01F441C8(void)
{
    return 0;
}

int func_free_01F441D0(int cid, int from, int to)
{
    if (from == 23)
        return 0;
    if (from == 25)
        return 0;
    func_free_01F78860(cid);
    return 0;
}

int func_free_01F44208(int cid, int from)
{
    if (from == 31)
        func_free_01F40860(cid, 8);
    return 0;
}

int func_free_01F44230(void)
{
    func_free_01F41DC0(7, 0);
    return 0;
}

int func_free_01F44258(void)
{
    func_free_01F41DC0(20, 0);
    return 0;
}

int func_free_01F44280(int cid)
{
    func_00167710(cid);
    return 0;
}

int func_free_01F442A0(int cid)
{
    func_00167710(cid);
    return 0;
}

int fm_change_map02_on_enter(int cid, int from, int to)
{
    if (!D_001D838C)
        return 0;
    if (!func_free_01F312C8(cid)) {
        if (func_free_01F16BE8(cid, from, to)) {
            ((ChangeEnv *)func_free_01F30240(cid, __FUNCTION__))->how = 2;
            return 1;
        }
        func_free_01F0EBE0(cid, from, to);
    }
    return 0;
}

int func_free_01F44360(int cid, int from, int to)
{
    if (to != 31)
        return 0;
    if (!D_001D838C)
        return 0;
    if (!func_free_01F312C8(cid))
        func_free_01F18798(cid, from, 31);
    return 0;
}

int fm_change_map19_on_enter(int cid, int from, int to)
{
    if (!D_001D838C)
        return 0;
    if (!func_free_01F312C8(cid) && func_free_01F12DF8(cid, from, to)) {
        ChangeEnv *env = (ChangeEnv *)func_free_01F30240(cid, __FUNCTION__);

        env->how = func_00152E90(cid);
        return 1;
    }
    return 0;
}

int func_free_01F44468(void)
{
    return 0;
}
