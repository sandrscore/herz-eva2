#include "common.h"
#include "fmmap.h"

/* Who may go where. */
#define MAPDB_ASSERT(line, e) ((e) ? (void)0 : func_001051D0("fmmapdb.c", line, #e))
#define MAPS 42

static inline void mapdb_fail(int line)
{
    func_001051D0("fmmapdb.c", line, "0");
}

typedef int (*AccessFunc)(int map, int cid);

/* The rule for each person (column) on each map. */
unsigned char D_free_01F862A8[MAPS][16] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },        /* 0 */
    { 3, 3, 3, 3, 3, 1, 1, 3, 1, 1, 1, 3, 3, 3, 3, 1 },
    { 3, 3, 3, 3, 3, 1, 1, 3, 1, 1, 1, 3, 3, 3, 3, 1 },
    { 7, 7, 7, 7, 7, 1, 1, 7, 1, 1, 1, 7, 7, 7, 7, 1 },
    { 8, 8, 8, 8, 8, 1, 1, 8, 1, 1, 1, 8, 8, 8, 8, 1 },
    { 8, 8, 8, 8, 8, 1, 1, 8, 1, 1, 1, 8, 8, 8, 8, 1 },
    { 3, 3, 3, 3, 3, 1, 1, 3, 1, 1, 1, 3, 3, 3, 3, 1 },
    { 10, 10, 10, 10, 10, 1, 1, 10, 1, 1, 1, 10, 10, 10, 10, 1 },
    { 1, 1, 1, 1, 1, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 2, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1 },
    { 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 2, 2, 1, 5, 1, 2 },        /* 10 */
    { 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 2, 2, 1, 5, 1, 2 },
    { 2, 2, 2, 1, 2, 2, 1, 2, 2, 2, 2, 2, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 2, 2, 1, 5, 1, 2 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 2, 2, 1, 5, 1, 2 },
    { 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 2, 2, 1, 5, 1, 2 },
    { 1, 3, 1, 1, 3, 3, 1, 3, 1, 1, 3, 1, 3, 3, 3, 3 },
    { 1, 11, 1, 1, 11, 11, 1, 11, 1, 1, 11, 1, 11, 11, 11, 11 },        /* 20 */
    { 1, 3, 3, 1, 3, 1, 1, 1, 1, 1, 1, 1, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 3, 3, 3, 1, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9 },
    { 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 2, 2, 1, 5, 1, 2 },
    { 2, 2, 2, 1, 2, 2, 1, 2, 2, 2, 2, 2, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },        /* 30 */
    { 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2 },
    { 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 2, 2, 1, 5, 1, 2 },
    { 1, 1, 1, 1, 1, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3 },
    { 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4 },
    { 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },        /* 40 */
    { 1, 3, 1, 1, 3, 3, 1, 3, 1, 1, 3, 1, 3, 3, 3, 3 },
};

unsigned char D_free_01F86548[MAPS] = {
    0, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1,
    1, 2, 6, 1, 1, 1, 1, 1, 1, 4, 1, 1, 1, 1, 1, 3,
    3, 2, 2, 3, 5, 5, 5, 5, 5, 7,
};

/* The place that each map is part of. */
unsigned char D_free_01F86578[MAPS] = {
    0, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 2, 8, 8, 8, 8, 7,
    2, 8, 2, 8, 8, 8, 8, 8, 8, 3,
};

int D_free_01F865A8[48] = {
    3, 3, 3, 3, 3, 3, 3, 3, 6, 3, 12, 3, 3, 6, 6, 3,
    3, 3, 3, 3, 12, 3, 6, 3, 3, 24, 3, 3, 3, 3, 3, 3,
    3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
};

AccessFunc D_free_01F86668[12] = {
    (AccessFunc)func_free_01F42E88, (AccessFunc)func_free_01F42E90, (AccessFunc)func_free_01F42E98, (AccessFunc)func_free_01F42EA0,
    (AccessFunc)func_free_01F42F18, func_free_01F42F90, (AccessFunc)func_free_01F42FB0, (AccessFunc)func_free_01F42FB8,
    (AccessFunc)func_free_01F42FF0, (AccessFunc)func_free_01F43028, (AccessFunc)func_free_01F42EA0, (AccessFunc)func_free_01F42EA0,
};

int D_free_01F86698[CP_MAX] = { 0, 1, 2, 4, 0, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 3 };

int func_free_01F42B48(int map)
{
    return D_free_01F86548[map];
}

unsigned char func_free_01F42B60(unsigned int map)
{
    int area = 0;

    if (map < MAPS)
        area = D_free_01F86578[map];
    return area;
}

/* The people whose home this is. */
int func_free_01F42B80(int map, int *list, int max)
{
    int cid, n = 0;

    for (cid = CP_SHINJI; cid < CP_MAX; cid++) {
        if (func_001586E0(cid) == map) {
            *list++ = cid;
            n++;
            if (n >= max)
                break;
        }
    }
    return n;
}

int func_free_01F42C10(int map)
{
    int list[CP_MAX];

    return func_free_01F42B80(map, list, CP_MAX);
}

/* Is any of them at home? */
int func_free_01F42C30(int map)
{
    int cid;

    for (cid = CP_SHINJI; cid < CP_MAX; cid++) {
        if (func_001586E0(cid) == map && func_free_01F4D128(cid) == map)
            return 1;
    }
    return 0;
}

int func_free_01F42C98(unsigned int map)
{
    int size = 0;

    if (map < 48)
        size = D_free_01F865A8[map];
    return size;
}

int func_free_01F42CC0(int map, int cid)
{
    MAPDB_ASSERT(281, cid >= PID_BEGIN && cid <= PID_LAST);
    if (!(map > 0 && map < 48)) {
        func_001433A8("cid=%d が %d に行こうとした。\n", cid, map);
        mapdb_fail(284);
        return 0;
    }
    if (func_free_01F42E00(map, cid))
        return 0;
    if (func_00164CA0(0xA19) && cid == CP_SHINJI && func_free_01F42B60(map) != CP_SHINJI)
        return 0;
    if (!func_00164CA0(0xA0E) && func_free_01F42B60(map) == 2)
        return 0;
    if (!func_free_01F43080(map, cid))
        return 0;
    return D_free_01F86668[D_free_01F862A8[map][D_free_01F86698[cid]]](map, cid);
}

/* During the lock-down only these can be entered. */
int func_free_01F42E00(int map, int cid)
{
    if (func_00164CA0(0xA17)) {
        switch (map) {
        default:
            return 1;
        case 8:
        case 9:
        case 10:
        case 12:
        case 26:
        case 32:
            if (cid == CP_RITSUKO && map != 12)
                return 1;
            return 0;
        }
    }
    return 0;
}

int func_free_01F42E88(void)
{
    return 0;
}

int func_free_01F42E90(void)
{
    return 0;
}

int func_free_01F42E98(void)
{
    return 1;
}

int func_free_01F42EA0(void)
{
    switch (func_0015C830()) {
    case 1:
    case 2:
    case 3:
        return 1;
    case 0:
    case 4:
    case 5:
        return 0;
    default:
        mapdb_fail(424);
    }
}

int func_free_01F42F18(void)
{
    switch (func_0015C830()) {
    case 1:
    case 2:
    case 3:
        return 0;
    case 0:
    case 4:
    case 5:
        return 1;
    default:
        mapdb_fail(451);
    }
}

int func_free_01F42F90(int map, int cid)
{
    return func_001680F8(cid) != 0;
}

int func_free_01F42FB0(void)
{
    return 1;
}

int func_free_01F42FB8(void)
{
    if (func_0015C830() >= 4)
        return 0;
    return !func_00165700();
}

int func_free_01F42FF0(void)
{
    if (func_0015C830() >= 4)
        return 0;
    return func_00165700() != 0;
}

/* Only the player, and whoever is there. */
unsigned char func_free_01F43028(int map, int cid)
{
    int ok = 1;
    int player = cid == func_00159D20();

    if (func_free_01F4D128(cid) != map)
        ok = player;
    return ok;
}

/* Maps that need a permit. */
int func_free_01F43080(int map, int cid)
{
    switch (cid) {
    case CP_SHINJI:
        if (!func_free_01F43148(map, cid))
            return 0;
        break;
    case CP_REI:
        if (!func_free_01F43270(map, cid))
            return 0;
        break;
    case CP_HIKARI:
        if (!func_free_01F43188(map, cid))
            return 0;
        break;
    case CP_TOJI:
        if (!func_free_01F431F0(map, cid))
            return 0;
        break;
    case CP_KENSUKE:
        if (!func_free_01F43258(map, cid))
            return 0;
        break;
    case CP_KAWORU:
        if (!func_free_01F432B0(map, cid))
            return 0;
        break;
    }
    return 1;
}

int func_free_01F43148(int map, int cid)
{
    switch (map) {
    case 19:
    case 20:
        if (!func_free_01F432C8(cid, 3))
            return 0;
        break;
    }
    return 1;
}

int func_free_01F43188(int map, int cid)
{
    switch (map) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        if (func_free_01F432C8(cid, 2))
            return 1;
        break;
    case 19:
    case 20:
        if (func_free_01F432C8(cid, 3))
            return 1;
        break;
    default:
        return 1;
    }
    return 0;
}

int func_free_01F431F0(int map, int cid)
{
    switch (map) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        if (func_free_01F432C8(cid, 1))
            return 1;
        break;
    case 19:
    case 20:
        if (func_free_01F432C8(cid, 3))
            return 1;
        break;
    default:
        return 1;
    }
    return 0;
}

int func_free_01F43258(int map, int cid)
{
    return func_free_01F431F0(map, cid);
}

int func_free_01F43270(int map, int cid)
{
    switch (map) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        if (!func_free_01F432C8(cid, 1))
            return 0;
        break;
    }
    return 1;
}

int func_free_01F432B0(int map, int cid)
{
    return func_free_01F43148(map, cid);
}

/* Was the person asked by this one, and is it the player or is that one about? */
int func_free_01F432C8(int cid, int by)
{
    if (!((func_001677C8(cid) >> by) & 1))
        return 0;
    if (cid == func_00159D20() || func_00167FF0(by))
        return 1;
    return 0;
}
