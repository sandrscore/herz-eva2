/* Where the others go when nothing is planned: a table by the hour (fcnpcrm.c). */
#include "common.h"
#include "prog.h"
#include "im.h"
#include "npc.h"

#define RM_ASSERT(line, e) ((e) ? (void)0 : func_001051D0("fcnpcrm.c", line, #e))

/* Where one person goes. */
struct RoomList {
    int count;
    struct {
        unsigned char map;          /* 33: home */
        unsigned char pad;
        unsigned short weight;
    } room[1];
};

/* A part of the day. */
struct RoomTime {
    short begin, end;               /* minutes */
    short rate;                     /* +0x04 percent: by this table */
    short pad6;
    int offset[CP_MAX - 1];         /* +0x08 of each person's list, from the end of this */
};

struct RoomTable {
    int count;
    int offset[1];                  /* of each RoomTime, from the end of this */
};

static int func_free_01F37110(int cid, int weighted);
static int func_free_01F372C8(RoomList *list, int cid, int weighted);
static int func_free_01F373C0(int map, int cid);
static int func_free_01F373F0(int cid, int count);
static int func_free_01F37568(int map, int cid);

int func_free_01F37028(int cid)
{
    RoomTime *time = func_free_01F371A8(func_free_01F6D838());
    int mapno = -1;
    int map;

    if (func_0010CC00(100) < time->rate) {
        map = func_free_01F37110(cid, 1);
        if (map > 0)
            return map;
        mapno = func_free_01F373F0(cid, 1);
        if (mapno > 0)
            return mapno;
    }
    if (func_0010CC00(100) < 50)
        mapno = func_free_01F373F0(cid, 3);
    if (mapno < 0)
        mapno = func_free_01F37110(cid, 0);
    if (mapno < 0)
        mapno = 31;
    RM_ASSERT(113, mapno >= 0);
    return mapno;
}

/* By the table. */
static int func_free_01F37110(int cid, int weighted)
{
    RoomTable *table;
    RoomTime *time;
    RoomList *list;

    table = func_free_01F6D838();
    if (!table)
        return -1;
    time = func_free_01F371A8(table);
    if (!time)
        return -1;
    list = func_free_01F37270(time, cid);
    if (!list)
        return -1;
    return func_free_01F372C8(list, cid, weighted);
}

RoomTime *func_free_01F371A8(RoomTable *table)
{
    int now = func_0015AF80();
    RoomTime *found = NULL;
    RoomTime *time;
    int i, offset;

    for (i = 0; i < table->count; i++) {
        offset = table->count * 4 + table->offset[i] + 4;
        time = (RoomTime *)((char *)table + offset);
        if (now >= time->begin && now <= time->end) {
            found = time;
            break;
        }
    }
    return found;
}

RoomList *func_free_01F37270(RoomTime *time, int cid)
{
    int i = cid - PID_BEGIN;
    int offset;

    if (!((cid >= PID_BEGIN) && (cid < PID_MAX))) {
        func_001051D0("fcnpcrm.c", 195, "(cid >= PID_BEGIN) && (cid < PID_MAX)");
        return NULL;
    }
    offset = time->offset[i] + sizeof(RoomTime);
    return (RoomList *)((char *)time + offset);
}

static int func_free_01F372C8(RoomList *list, int cid, int weighted)
{
    int total = 0;
    int best = -1;
    int prev = fmCharaPrevMap(cid);
    int i, map, weight;

    for (i = 0; i < list->count; i++) {
        map = func_free_01F373C0(list->room[i].map, cid);
        if (!func_free_01F37568(map, cid))
            continue;
        weight = weighted ? list->room[i].weight : 1;
        if (map == prev)
            weight = 1;
        total += weight;
        if (func_0010CC00(total) < weight)
            best = map;
    }
    return best;
}

static int func_free_01F373C0(int map, int cid)
{
    if (map == 33)
        map = func_001586E0(cid);
    return map;
}

/* To one of those who come first in its feelings. */
static int func_free_01F373F0(int cid, int count)
{
    static int kind[3] = { 0, 1, 2 };
    int list[20];
    int who[3][3];
    int i, j, n, map;

    if (count >= 4)
        count = 3;
    func_001BD148(who, 0, sizeof(who));
    for (i = 0; i < 3; i++) {
        n = func_00158B68(cid, list, 1, kind[i]);
        n = func_001523D8(n, 0, count);
        for (j = 0; j < n; j++)
            who[j][i] = list[j];
    }
    for (i = 0; i < count * 3; i++) {
        if (!who[0][i])
            continue;
        map = func_free_01F4D128(who[0][i]);
        if (!func_free_01F37568(map, cid))
            continue;
        if (map == 23)
            continue;
        if (func_free_01F42CC0(map, cid) == 1)
            return map;
    }
    return -1;
}

/* May it go there? */
static int func_free_01F37568(int map, int cid)
{
    int prev, here;

    if (func_free_01F42CC0(map, cid) != 1)
        return 0;
    prev = fmCharaPrevMap(cid);
    if (prev != 32 || func_free_01F42B60(func_free_01F4D128(cid)) != 2) {
        if (prev == map)
            return 0;
    }
    here = func_free_01F4D128(cid);
    if (here == map)
        return 0;
    if (!func_free_01F43CC0(here, map))
        return 0;
    return !func_free_01F44038(cid, map);
}
