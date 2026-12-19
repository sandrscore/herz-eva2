#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Events 212 to 215: sitting down in the canteen and getting up. */

/* The chairs' surroundings in the two canteens. */
Zone D_free_01F7CEF8 = {6, {0, 8, {
    {305, -490, 1}, {255, -545, 0}, {245, -535, 0}, {245, -445, 0}, {255, -435, 0},
    {355, -435, 0}, {365, -445, 0}, {365, -535, 0}, {355, -545, 0},
}}};
Zone D_free_01F7CF48 = {3, {0, 8, {
    {32, 575, 1}, {-10, 545, 0}, {-20, 555, 0}, {-20, 595, 0}, {-10, 605, 0},
    {75, 605, 0}, {85, 595, 0}, {85, 555, 0}, {75, 545, 0},
}}};

void func_free_01F0C208(Im *im)
{
    func_free_01F038E8(im, 0);
    func_free_01F052E8(im->act, 0x2000610);
    fcAIStateNextReserve(im->act, 0x255);
}

void func_free_01F0C248(Im *im)
{
    func_free_01F038E8(im, 0);
    func_free_01F01F80(im);
    func_free_01F0C558(im);
}

void func_free_01F0C280(Im *im)
{
    func_free_01F038E8(im, 0);
    func_free_01F052E8(im->act, 0x2000610);
    fcAIStateNextReserve(im->act, 0x255);
}

void func_free_01F0C2C0(Im *im)
{
    int act = im->act;
    Zone *zone = func_free_01F0C840(im);

    if (im->number == 212 && zone != NULL) {
        fmCharaHitcheckExtentionSet(im->act, zone);
        func_free_01F0C620(im, zone);
    }
    fcAIStateModeSet(im->act, 2);
    func_free_01F3BFE8(im->act, im->number);
    func_free_01F3C6B8(im->act);
    func_free_01F052E8(act, act == CP_MISATO ? 0x310 : 0x580);
    fmCharaHitcheckExtentionReset(im->act);
    GM_NO_SIBCALL(im);
}

static inline int map_unit(float x)
{
    return floorf(x * 100.0f + 0.5f);
}

/* Move pos to the nearest point of the map's outlines. */
void func_free_01F0C368(int cid, float *pos)
{
    MapPoint cross, best;
    struct { short x, z; } pt;
    int i, j, d, min;
    int map;
    struct { unsigned short n, count[1]; } *list;
    MapPoint *p, *prev;

    if (!func_free_01F3C630())
        return;
    map = func_free_01F4D128(cid);
    min = 0x7FFFFFFF;
    list = func_free_01F6C708(map);
    p = func_free_01F6C748(map);
    pt.x = map_unit(pos[0]);
    pt.z = map_unit(pos[2]);
    for (i = 0; i < list->n; i++) {
        prev = p + list->count[i];
        p++;
        for (j = 1; j < list->count[i]; j++) {
            d = func_free_01F6E1F8(&pt, p, prev, &cross);
            prev = p++;
            if (d < min) {
                min = d;
                best = cross;
            }
        }
    }
    if (min < 0x7FFFFFFF) {
        pos[0] = best.x / 100.0f;
        pos[2] = best.z / 100.0f;
    }
}

void func_free_01F0C558(Im *im)
{
    int act = im->act;
    Zone *zone = func_free_01F0C840(im);

    if (im->number == 215 && zone != NULL) {
        fmCharaHitcheckExtentionSet(im->act, zone);
        func_free_01F0C620(im, zone);
    }
    func_free_01F052E8(act, act == CP_MISATO ? 0x4000310 : 0x4000580);
    func_free_01F50640(func_free_01F4A8F8(12, act), 0.0f);
    func_free_01F10088(im->act, func_free_01F0C368);
    fmCharaHitcheckExtentionReset(im->act);
    fcAIStateModeSet(im->act, 0);
    GM_NO_SIBCALL(im);
}

static inline void zoneFilterSet(ZoneFilter *f, int a, int b, int c, int d, Zone *zone)
{
    f->on[0] = a; f->on[1] = b; f->on[2] = c; f->on[3] = d; f->zone = zone;
}
static inline void zoneFilterSet1(ZoneFilter *f, Zone *zone)
{
    f->on[0] = 1; f->on[1] = 1; f->on[2] = 1; f->on[3] = 1; f->zone = zone;
}
static inline ZoneFilter zoneFilter(Zone *zone)
{
    ZoneFilter f = {1, 1, 1, 1, zone};
    return f;
}
static inline void posOf(int cid, float *p) { fmCharaPosGet(cid, p); }
static inline void playerPos(float *p) { fmCharaPosGet(func_00159D20(), p); }
static inline int route(int map, float *pos, ZoneFilter *f, float *to) { return func_free_01F41708(map, pos, f, to); }
#ifdef NON_MATCHING /* stack slots and order of the zone filter */
/* Wait until nobody stands in the zone; move the player out of it. */
void func_free_01F0C620(Im *im, Zone *zone)
{
    ZoneFilter f;
    float pos[4], to[4];
    int id[20];
    int i, n, hit, who, map;

    if (im->kind)
        return;
    do {
        do {
            hit = 0;
            hhTaskTrans();
            n = func_00158740(im->act, id, 3);
            for (i = 0; i < n; i++) {
                who = id[i];
                if (!func_free_01F590A0(zone->map, func_free_01F4D128(who)))
                    continue;
                fmCharaPosGet(who, to);
                if (func_free_01F49C98(&zone->area, to)) {
                    hit = 1;
                    break;
                }
            }
        } while (hit);
        who = func_00159D20();
        if (!func_free_01F590A0(zone->map, func_free_01F4D128(who)))
            return;
        fmCharaPosGet(who, to);
        if (!func_free_01F49C98(&zone->area, to))
            return;
    } while (!func_free_01F4AEA0());
    {
        f.on[0] = 1;
        f.on[1] = 1;
        f.on[2] = 1;
        f.zone = zone;
        f.on[3] = 1;

        func_free_01F02B70(im, 1);
        func_00169C48(0x1F, 48);
        map = func_free_01F4D128(func_00159D20());
        posOf(func_00159D20(), pos);
        if (func_free_01F41708(map, pos, &f, to))
            func_free_01F415E8(func_free_01F4D128(func_00159D20()), to, &f);
        fmCharaPosSet(func_00159D20(), to);
        func_00169BE0("im0215_wait_zone_clear", 0x1F, 48);
        func_free_01F02B70(im, 0);
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/im0215", func_free_01F0C620);
#endif

Zone *func_free_01F0C840(Im *im)
{
    switch (func_free_01F4D128(im->act)) {
    case 3:
        return &D_free_01F7CF48;
    case 5:
        return &D_free_01F7CF48;
    case 6:
        return &D_free_01F7CEF8;
    }
    return NULL;
}
