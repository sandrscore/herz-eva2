#include "common.h"
#include "fmmap.h"

/* Going from one map to another. */
struct MapSwitch {
    int map;
    int from;                       /* +0x04 */
    int reset;                      /* +0x08 */
    int *opt;                       /* +0x0C */
    int oldkind;                    /* +0x10 */
    int leave;                      /* +0x14 the old map can be left */
    int kind;                       /* +0x18 */
    int enter;                      /* +0x1C */
};

/* How it is done for a kind of map. */
typedef struct MapKind {
    void (*enter)(MapSwitch *sw);
    void (*leave)(MapSwitch *sw);
    void (*start)(MapSwitch *sw);
    int (*can_enter)(int map);
    int (*can_leave)(int map);
} MapKind;

typedef struct MapNow {
    int map;
    int prev;
    int kind;
} MapNow;

extern int func_free_01F7A068(int map);
extern int func_free_01F7A070(int map);
extern MapNow D_free_01FD5538;
extern int D_free_01FD5544;
#define my D_free_01FD5538
#define busy D_free_01FD5544

static MapKind kinds[3] = {
    { (void (*)(MapSwitch *))func_free_01F43988, (void (*)(MapSwitch *))func_free_01F43988, (void (*)(MapSwitch *))func_free_01F43988,
      (int (*)(int))func_free_01F43990, (int (*)(int))func_free_01F43990 },
    { (void (*)(MapSwitch *))func_free_01F43868, (void (*)(MapSwitch *))func_free_01F438F8, (void (*)(MapSwitch *))func_free_01F43930,
      (int (*)(int))func_free_01F58E58, (int (*)(int))func_free_01F58ED8 },
    { (void (*)(MapSwitch *))func_free_01F43958, (void (*)(MapSwitch *))func_free_01F43970, (void (*)(MapSwitch *))func_free_01F43988,
      (int (*)(int))func_free_01F7A068, (int (*)(int))func_free_01F7A070 },
};
static int kindof[8] = { 0, 1, 2, 0, 1, 2, 0, 0 };
static int normal[2] = { 1, 0 };

void func_free_01F43570(void)
{
    busy = 0;
    my.kind = 0;
    my.prev = 0;
    my.map = 0;
}

void func_free_01F43590(void)
{
}

void func_free_01F43598(int map)
{
    int end;

    func_free_01F435B8(map, 1);
    GM_NO_SIBCALL(end);
}

void func_free_01F435B8(int map, int pause)
{
    int end;

    func_free_01F435D8(map, pause, 0);
    GM_NO_SIBCALL(end);
}

void func_free_01F435D8(int map, int pause, int reset)
{
    MapSwitch sw;
    int old = func_0015AAE0();

    if (pause) {
        func_0015AAD0(1);
        fcAIStateNPCPauseStart();
    }
    sw.map = map;
    sw.from = my.map;
    sw.opt = normal;
    sw.reset = reset;
    sw.oldkind = my.kind;
    sw.leave = kinds[sw.oldkind].can_leave(map);
    sw.kind = func_free_01F43838(map);
    sw.enter = kinds[sw.kind].can_enter(map);
    func_free_01F43738(&sw);
    if (pause) {
        func_free_01F31218();
        func_0015AAD0(old);
    }
}

void func_free_01F436E0(int map, int *opt)
{
    MapSwitch sw;

    sw.map = map;
    sw.from = my.map;
    sw.opt = opt;
    sw.oldkind = my.kind;
    sw.leave = 1;
    sw.kind = func_free_01F43838(map);
    sw.enter = 1;
    func_free_01F43738(&sw);
}

void func_free_01F43738(MapSwitch *sw)
{
    busy = 1;
    if (sw->leave)
        kinds[sw->oldkind].leave(sw);
    if (sw->enter)
        kinds[sw->kind].enter(sw);
    func_free_01F58DA0(sw->map);
    kinds[sw->kind].start(sw);
    my.kind = func_free_01F43838(sw->map);
    my.prev = my.map;
    my.map = sw->map;
    busy = 0;
}

int func_free_01F43838(int map)
{
    int kind = func_free_01F42B48(map);

    return kindof[kind];
}

void func_free_01F43868(MapSwitch *sw)
{
    func_0017ABA0();
    func_free_01F61898(sw->map, sw->from);
    func_free_01F61900(sw->map, sw->from);
    func_free_01F58BF0(sw->map, sw->opt);
    fmCharaOnMapSwitch(sw->map);
    func_free_01F686F8(sw->map);
    func_free_01F4A1A0(sw->map);
    if (sw->reset)
        func_free_01F4D478();
    hhTaskTrans();
    func_free_01F51CA0();
    func_free_01F4D608();
    func_0017AC88();
}

void func_free_01F438F8(MapSwitch *sw)
{
    int end;

    func_free_01F58178(0);
    func_free_01F69250();
    func_free_01F626F0();
    func_free_01F58E00();
    GM_NO_SIBCALL(end);
}

void func_free_01F43930(MapSwitch *sw)
{
    func_free_01F627C8(func_00159D20());
    func_free_01F58178(1);
}

void func_free_01F43958(MapSwitch *sw)
{
    func_free_01F79D80(sw->map);
}

void func_free_01F43970(MapSwitch *sw)
{
    func_free_01F79E10();
}

void func_free_01F43988(void)
{
}

int func_free_01F43990(void)
{
    return 0;
}

int func_free_01F43998(void)
{
    return busy;
}

int func_free_01F439A8(void)
{
    return my.map;
}

int func_free_01F439B8(void)
{
    return my.prev;
}
