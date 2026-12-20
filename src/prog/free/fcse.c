#include "common.h"
#include "im.h"

/* The sounds people make during an event, heard according to how near the player is. */
typedef enum Reach {
    REACH_NONE,
    REACH_MAP,                      /* on the same map */
    REACH_AREA,                     /* in the same part of the base */
    REACH_ALL,
    REACH_DEST                      /* as REACH_AREA, by the map the person is going to */
} Reach;

typedef struct SeKind {
    int se;                         /* 0x8000: goes on until stopped */
    int reach;
} SeKind;

static SeKind sounds[] = {
    { 0, 0 },
    { 0x103C, 1 },
    { 0x903D, 2 },
    { 0x103E, 2 },
    { 0x103F, 2 },
    { 0x1040, 1 },
    { 0x1041, 1 },
    { 0x1042, 2 },
    { 0x1043, 2 },
    { 0x1044, 1 },
    { 0x1045, 1 },         /* 10 */
    { 0x1046, 1 },
    { 0x1047, 1 },
    { 0x1048, 2 },
    { 0x1049, 2 },
    { 0x104A, 2 },
    { 0x104B, 2 },
    { 0x104C, 2 },
    { 0x104D, 2 },
    { 0x104E, 4 },
    { 0x104F, 2 },         /* 20 */
    { 0x1050, 2 },
    { 0x1051, 2 },
    { 0x1052, 2 },
    { 0x9053, 1 },
    { 0x9054, 1 },
    { 0x1055, 1 },
    { 0x1056, 1 },
    { 0x1057, 2 },
    { 0x1058, 1 },
    { 0x9059, 2 },         /* 30 */
    { 0x105A, 4 },
    { 0x105B, 2 },
    { 0x105C, 2 },
    { 0x105D, 2 },
    { 0x105E, 2 },
    { 0x105F, 2 },
    { 0x1060, 2 },
    { 0x1061, 2 },
    { 0x1062, 2 },
    { 0x1063, 2 },         /* 40 */
    { 0x1064, 2 },
    { 0x1065, 2 },
    { 0x9066, 2 },
    { 0x1067, 2 },
};

static char archive[] = "sound/mapse.har";

typedef struct SeSlot {
    int cid;
    int kind;                       /* 0: free */
    int wait;                       /* frames before it starts */
    int length;                     /* frames before it stops */
    int handle;
} SeSlot;

typedef struct SeWork {
    int timer;
    int stop;
    SeSlot slot[CP_MAX];
} SeWork;

extern SeWork D_free_01FD32D8;
#define my D_free_01FD32D8

int func_free_01F3D1A0(void)
{
    int i;

    for (i = 0; i < CP_MAX; i++) {
        if (my.slot[i].kind == 0)
            return i;
    }
    return -1;
}

int func_free_01F3D1E8(int cid, int kind)
{
    int i;

    for (i = 0; i < CP_MAX; i++) {
        if (my.slot[i].kind != 0 && my.slot[i].cid == cid && my.slot[i].kind == kind)
            return i;
    }
    return -1;
}

/* How far from the player: 0 the player, 1 the same map, 2 the same area, 3 elsewhere. */
int func_free_01F3D238(int cid, int kind)
{
    int player = func_00159D20();

    if (player == cid)
        return 0;
    if (my.stop)
        return 3;
    else {
        int map[2];
        int area[2];

        if (sounds[kind].reach == REACH_DEST) {
            map[0] = func_free_01F4D128(player);
            map[1] = fmCharaMapChangeDestGet(cid);
        } else {
            map[0] = func_free_01F4D128(player);
            map[1] = func_free_01F4D128(cid);
        }
        if (map[0] == map[1])
            return 1;
        area[0] = func_free_01F42B60(map[0]);
        area[1] = func_free_01F42B60(map[1]);
        return area[0] == area[1] ? 2 : 3;
    }
}

void func_free_01F3D318(int i)
{
    int kind = my.slot[i].kind;

    switch (func_free_01F3D238(my.slot[i].cid, kind)) {
    case 0:
        if (sounds[kind].reach > 0)
            my.slot[i].handle = func_0010FBB0(sounds[kind].se);
        break;
    case 1:
        if (sounds[kind].reach >= 2)
            my.slot[i].handle = func_0010FBB0(sounds[kind].se);
        break;
    case 2:
        if (sounds[kind].reach >= 3)
            my.slot[i].handle = func_0010FBB0(sounds[kind].se);
        break;
    }
    if (sounds[kind].se & 0x8000)
        my.slot[i].wait = -1;
    else
        func_001BD148(&my.slot[i], 0, sizeof(my.slot[i]));
}

void func_free_01F3D4C0(int i)
{
    if (my.slot[i].handle != -1)
        func_0010FEE0(my.slot[i].handle);
    func_001BD148(&my.slot[i], 0, sizeof(my.slot[i]));
}

void func_free_01F3D528(void)
{
    int i;

    for (i = 0; i < CP_MAX; i++) {
        if (my.slot[i].kind != 0) {
            if (my.slot[i].wait == 0)
                func_free_01F3D318(i);
            if (my.slot[i].wait > 0)
                my.slot[i].wait--;
        }
        if (my.slot[i].kind != 0) {
            if (my.slot[i].length == 0)
                func_free_01F3D4C0(i);
            if (my.slot[i].length > 0)
                my.slot[i].length--;
        }
    }
}

void func_free_01F3D610(void)
{
    void *p = func_0014A420(func_00146D40(archive));

    if (p) {
        int har;

        func_0014A530(p);
        har = hhFileArchiveLoad(archive);
        func_0010F818(1);
        func_00114F88(har);
    } else {
        func_0010F818(1);
    }
    func_001BD148(&my, 0, sizeof(my));
    my.timer = func_00148D98(func_free_01F3D528);
}

void func_free_01F3D6A8(void)
{
    func_00148E00(my.timer);
    func_001BD148(&my, 0, sizeof(my));
    func_0010F9E8();
}

/* A sound, after some frames. */
void func_free_01F3D6E8(int cid, int kind, int wait)
{
    int i;

    if (kind == 0)
        return;
    i = func_free_01F3D1E8(cid, kind);
    if (i != -1)
        return;
    i = func_free_01F3D1A0();
    if (i == -1)
        return;
    my.slot[i].cid = cid;
    my.slot[i].kind = kind;
    my.slot[i].wait = wait;
    my.slot[i].length = -1;
    my.slot[i].handle = -1;
}

void func_free_01F3D788(int cid, int kind)
{
    func_free_01F3D6E8(cid, kind, 0);
}

/* Stops a sound, after some frames. */
void func_free_01F3D7A0(int cid, int kind, int length)
{
    if (kind != 0) {
        int i = func_free_01F3D1E8(cid, kind);

        if (i != -1)
            (my.slot + i)->length = length;
    }
}

void func_free_01F3D7F0(int cid, int kind)
{
    func_free_01F3D7A0(cid, kind, 0);
}

void func_free_01F3D808(void)
{
    my.stop = 1;
}

void func_free_01F3D818(void)
{
    my.stop = 0;
}
