#include "common.h"
#include "fmmap.h"

/* The ways from map to map. */
#define ROUTER_ASSERT(line, e) ((e) ? (void)0 : func_001051D0("fmrouter.c", line, #e))
#define MAPS 42

struct Route {
    unsigned char in;               /* the way to the rest of the same area */
    unsigned char out;              /* and to the other areas */
    unsigned short count;
    unsigned char *to;              /* the map behind each way out */
    unsigned char *open;            /* can others than the player use it */
};

static unsigned char to1[] = { 1, 2, 4, 5, 6 };
static unsigned char to2[] = { 2, 1, 7, 31 };
static unsigned char to3[] = { 3, 1 };
static unsigned char to4[] = { 4, 1 };
static unsigned char to5[] = { 5, 1 };
static unsigned char to6[] = { 6, 1 };
static unsigned char to7[] = { 7, 2 };
static unsigned char to8[] = { 8, 32 };
static unsigned char to9[] = { 9, 32, 32 };
static unsigned char to10[] = { 10, 32 };
static unsigned char to11[] = { 11, 32 };
static unsigned char to12[] = { 12, 32 };
static unsigned char to13[] = { 13, 32 };
static unsigned char to14[] = { 14, 32, 32, 32 };
static unsigned char to15[] = { 15, 32, 32, 32 };
static unsigned char to16[] = { 16, 32 };
static unsigned char to17[] = { 17, 32 };
static unsigned char to18[] = { 18, 32 };
static unsigned char to19[] = { 19, 31, 20 };
static unsigned char to20[] = { 20, 19 };
static unsigned char to21[] = { 21, 31, 31, 31, 21, 21 };
static unsigned char to22[] = { 22, 31 };
static unsigned char to23[] = { 23, 31 };
static unsigned char to24[] = { 24, 31 };
static unsigned char to25[] = { 31 };
static unsigned char to27[] = { 27, 32 };
static unsigned char to31[] = { 31, 2, 32, 19, 21, 23, 33 };
static unsigned char to32[] = { 31, 31, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 26, 34 };
static unsigned char to33[] = { 31, 31 };
static unsigned char to34[] = { 32, 32 };
static unsigned char to39[] = { 32, 32 };
static unsigned char to26[] = { 32, 32, 32 };
static unsigned char to41[] = { 31, 19 };
static unsigned char open1[] = { 1, 1, 1, 1, 1 };
static unsigned char open2[] = { 1, 1, 1, 1 };
static unsigned char open3[] = { 1, 1 };
static unsigned char open4[] = { 1, 1 };
static unsigned char open5[] = { 1, 1 };
static unsigned char open6[] = { 1, 1 };
static unsigned char open7[] = { 1, 1 };
static unsigned char open8[] = { 1, 1 };
static unsigned char open9[] = { 1, 1, 1 };
static unsigned char open10[] = { 1, 1 };
static unsigned char open11[] = { 1, 1 };
static unsigned char open12[] = { 1, 1 };
static unsigned char open13[] = { 1, 1 };
static unsigned char open14[] = { 1, 0, 1, 1 };
static unsigned char open15[] = { 1, 0, 1, 1 };
static unsigned char open16[] = { 1, 1 };
static unsigned char open17[] = { 1, 1 };
static unsigned char open18[] = { 1, 1 };
static unsigned char open19[] = { 1, 1, 1 };
static unsigned char open20[] = { 1, 1 };
static unsigned char open21[] = { 1, 1, 1, 1, 0, 0 };
static unsigned char open22[] = { 1, 1 };
static unsigned char open23[] = { 1, 1 };
static unsigned char open24[] = { 1, 1 };
static unsigned char open25[] = { 1 };
static unsigned char open31[] = { 1, 1, 1, 1, 1, 1, 1 };
static unsigned char open32[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static unsigned char open33[] = { 1, 1 };
static unsigned char open34[] = { 1, 1 };
static unsigned char open39[] = { 1, 1 };
static unsigned char open26[] = { 1, 1, 1 };
static unsigned char open27[] = { 1, 1 };
static unsigned char open41[] = { 1, 1 };

static Route routes[MAPS] = {
    { 0, 0, 0, NULL, NULL },
    { 1, 1, 5, to1, open1 },
    { 1, 3, 4, to2, open2 },
    { 1, 1, 2, to3, open3 },
    { 1, 1, 2, to4, open4 },
    { 1, 1, 2, to5, open5 },
    { 1, 1, 2, to6, open6 },
    { 1, 1, 2, to7, open7 },
    { 1, 1, 2, to8, open8 },
    { 1, 1, 3, to9, open9 },
    { 1, 1, 2, to10, open10 },
    { 1, 1, 2, to11, open11 },
    { 1, 1, 2, to12, open12 },
    { 1, 1, 2, to13, open13 },
    { 1, 1, 4, to14, open14 },
    { 1, 1, 4, to15, open15 },
    { 1, 1, 2, to16, open16 },
    { 1, 1, 2, to17, open17 },
    { 1, 1, 2, to18, open18 },
    { 1, 1, 3, to19, open19 },
    { 1, 1, 2, to20, open20 },
    { 2, 2, 6, to21, open21 },
    { 1, 1, 2, to22, open22 },
    { 1, 1, 2, to23, open23 },
    { 1, 1, 2, to24, open24 },
    { 0, 0, 1, to25, open25 },
    { 1, 1, 3, to26, open26 },
    { 1, 1, 2, to27, open27 },
    { 0, 0, 0, NULL, NULL },
    { 0, 0, 0, NULL, NULL },
    { 0, 0, 0, NULL, NULL },
    { 1, 1, 7, to31, open31 },
    { 1, 1, 15, to32, open32 },
    { 1, 1, 2, to33, open33 },
    { 1, 1, 2, to34, open34 },
    { 0, 0, 0, NULL, NULL },
    { 0, 0, 0, NULL, NULL },
    { 0, 0, 0, NULL, NULL },
    { 0, 0, 0, NULL, NULL },
    { 1, 1, 2, to39, open39 },
    { 0, 0, 0, NULL, NULL },
    { 1, 1, 2, to41, open41 },
};

/* Maps between which there is a loading time differ in this. */
unsigned char D_free_01F86BB0[40] = {
    0, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 3, 3, 4, 4, 5, 6, 7, 2, 2, 8, 8, 8, 9,
    2, 11, 12, 13, 13, 13, 13, 13,
};

/* The first way out that leads to the map, or -1. */
int func_free_01F439C8(int now, int dst, int cid)
{
    int list[8];

    return func_free_01F439F8(now, dst, cid, list) < 0 ? -1 : list[0];
}

int func_free_01F439F8(int nowmap, int dstmap, int cid, int *list)
{
    Route *route;
    int i, n;

    ROUTER_ASSERT(77, nowmap > 0 && nowmap < 255);
    ROUTER_ASSERT(78, dstmap > 0 && dstmap < 255);
    ROUTER_ASSERT(79, cid >= PID_BEGIN && cid <= PID_LAST);
    if (!func_free_01F42CC0(dstmap, cid))
        return -1;
    dstmap = func_free_01F6FAE8(dstmap);
    route = func_free_01F43DD0(nowmap);
    if (!func_free_01F43CC0(nowmap, dstmap))
        dstmap = func_free_01F43B98(nowmap, dstmap);
    n = 0;
    ROUTER_ASSERT(99, route != NULL);
    for (i = 0; i < route->count; i++) {
        if (route->to[i] == dstmap && (cid == func_00159D20() || route->open[i]))
            list[n++] = i;
    }
    return n;
}

/* The next map on the way. */
int func_free_01F43B98(int now, int dst)
{
    Route *route = func_free_01F43DD0(now);

    func_free_01F43CC0(now, dst);
    if (func_free_01F42B60(now) == func_free_01F42B60(dst))
        dst = route->to[route->in];
    else
        dst = route->to[route->out];
    return dst;
}

int func_free_01F43C18(int myself, int map, int gateway)
{
    Route *route;

    ROUTER_ASSERT(162, myself >= PID_BEGIN && myself <= PID_LAST);
    ROUTER_ASSERT(163, gateway >= 0);
    route = func_free_01F43DD0(func_free_01F4D128(myself));
    if (gateway < route->count)
        return route->to[gateway];
    return map;
}

int func_free_01F43CC0(int now, int dst)
{
    Route *route = func_free_01F43DD0(now);
    int i;

    for (i = 0; i < route->count; i++) {
        if (route->to[i] == dst)
            return 1;
    }
    return 0;
}

int func_free_01F43D28(int myself)
{
    ROUTER_ASSERT(211, myself >= PID_BEGIN && myself <= PID_LAST);
    return func_free_01F43DD0(func_free_01F4D128(myself))->count;
}

int func_free_01F43D80(unsigned int map1, unsigned int map2)
{
    if (map1 == 31)
        return 0;
    if (map2 == 31)
        return 0;
    if (map1 >= 40)
        return 1;
    if (map2 >= 40)
        return 1;
    return D_free_01F86BB0[map1] != D_free_01F86BB0[map2];
}

Route *func_free_01F43DD0(int mapno)
{
    ROUTER_ASSERT(312, mapno > 0 && mapno < 255);
    return &routes[mapno];
}
