#include "common.h"
#include "im.h"
#include "shell.h"

/* Who sits (stands, lies) where: each person can hold one of the map's spots. */
#define MAXLOCATE 32
#define LOCATE_ASSERT(line, e) ((e) ? (void)0 : func_001051D0("fclocate.c", line, #e))
#define LOCATE_ASSERTMSG(line, e, ...) ((e) ? (void)0 : func_001501B0(#e, "fclocate.c", line, __VA_ARGS__))

typedef struct IVec4 { int x, y, z, w; } __attribute__((aligned(16))) IVec4;

typedef struct LocateBack {
    Vec4 pos;
    int rot;
} LocateBack;

/* What the player sees from there. */
typedef struct LocateView {
    int on;
    int used;                       /* +0x04 */
    Vec4 pos;                       /* +0x10 */
    IVec4 rot;                      /* +0x20 */
    int camera;                     /* +0x30 the one before */
    int dark;                       /* +0x34 */
} LocateView;

static inline void copyVec(Vec4 *dst, Vec4 *src)
{
    __builtin_memcpy(dst, src, sizeof(Vec4));
}

static inline void copyInt(int *dst, int *src)
{
    *dst = *src;
}

/* Where a map can be walked on: for each outline a centre and its corners. */
typedef struct Polygons {
    unsigned short last;            /* outlines - 1 */
    unsigned short count[1];        /* corners of each */
} Polygons;

typedef struct LocateWork {
    GimmickSpot *locate[CP_MAX];
    LocateBack back[CP_MAX];        /* +0x50 where to stand when leaving */
    LocateView view[CP_MAX];        /* +0x270 */
    LocateBack player;              /* +0x6B0 where the player came from */
} LocateWork;

extern LocateWork D_free_01FD2BC0;
#define my D_free_01FD2BC0

int func_free_01F3B998(int cid, GimmickSpot *locate)
{
    Vec4 pos;
    float x, z;

    switch (locate->id) {
    case 224:
    case 225:
        return 0;
    }
    fmCharaPosGet(cid, &pos);
    x = locate->pos[cid].x / 100.0f - pos.x;
    z = locate->pos[cid].z / 100.0f - pos.z;
    if (sqrtf(x * x + z * z) < 0.3f)
        return 1;
    return 0;
}

/* Returns 1 when the spot is taken. */
int func_free_01F3BA88(int cid, GimmickSpot *locate)
{
    int i, map;

    for (i = CP_SHINJI; i < CP_MAX; i++) {
        if (my.locate[i] == locate)
            return 1;
    }
    if (locate->attr & 2)
        return 0;
    if (cid == func_00159D20()) {
        map = func_00159538(cid);
        for (i = CP_SHINJI; i < CP_MAX; i++) {
            if (cid == i)
                continue;
            if (map == func_00159538(i) && func_free_01F3B998(i, locate))
                return 1;
        }
    }
    return 0;
}

/* Sorts them by distance. */
void func_free_01F3BB80(int cid, GimmickSpot **list, int count)
{
    Vec4 pos;
    int x, z, i, j;

    fmCharaPosGet(cid, &pos);
    x = pos.x * 100.0f;
    z = pos.z * 100.0f;
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            GimmickSpot *a = list[i];
            GimmickSpot *b = list[j];
            int ax = a->pos[cid].x - x;
            int az = a->pos[cid].z - z;
            int bx = b->pos[cid].x - x;
            int bz = b->pos[cid].z - z;

            if (ax * ax + az * az > bx * bx + bz * bz) {
                list[i] = b;
                list[j] = a;
            }
        }
    }
}

void func_free_01F3BCA8(int cid, GimmickSpot *locate)
{
    func_001433A8("LocateKeep(%s)=%p[ID=%d]\n", func_0015C110(cid), locate, locate->id);
    LOCATE_ASSERTMSG(217, my.locate[cid]==NULL, "cid:(%d) id:(%d)", cid, my.locate[cid]->id);
    LOCATE_ASSERT(218, locate!=NULL);
    my.locate[cid] = locate;
    my.back[cid].rot = locate->rot;
    my.back[cid].pos.x = locate->pos[cid].x / 100.0f;
    my.back[cid].pos.y = 0;
    my.back[cid].pos.z = locate->pos[cid].z / 100.0f;
    my.view[cid].on = locate->view;
    my.view[cid].used = 0;
    my.view[cid].dark = (locate->attr >> 3) & 1;
    my.view[cid].pos.x = locate->viewpos[0] / 100.0f;
    my.view[cid].pos.y = locate->viewpos[1] / 100.0f;
    my.view[cid].pos.z = locate->viewpos[2] / 100.0f;
    my.view[cid].rot.x = locate->viewrot[0] * 182;
    my.view[cid].rot.y = locate->viewrot[1] * 182;
    my.view[cid].rot.z = locate->viewrot[2] * 182;
    if (cid == func_00159D20()) {
        fmCharaPosGet(cid, &my.player.pos);
        my.player.rot = fmCharaRotGet(cid);
    }
}

void func_free_01F3BEB0(void)
{
    func_001BD148(&my, 0, sizeof(my));
}

void func_free_01F3BED8(void)
{
    func_001BD148(&my, 0, sizeof(my));
}

/* How many spots the event has on the person's map. */
int func_free_01F3BF00(int cid, int number)
{
    return func_free_01F49790(cid, number);
}

/* How many of them are taken. */
int func_free_01F3BF18(int cid, int number)
{
    GimmickSpot *list[MAXLOCATE];
    int i, max, used;

    max = func_free_01F3BF00(cid, number);
    if (max == 0)
        func_001433A8("☆ fcLocateFind(%d,%d) > 座席が取得できません！\n", cid, number);
    LOCATE_ASSERT(322, max<MAXLOCATE);
    func_free_01F494F8(cid, number, list, max);
    used = 0;
    for (i = 0; i < max; i++) {
        if (func_free_01F3BA88(cid, list[i]))
            used++;
    }
    return used;
}

/* Takes the nearest free spot for the event. */
int func_free_01F3BFE8(int cid, int number)
{
    GimmickSpot *list[MAXLOCATE];
    char title[48];
    int i, max;

    func_001433A8("〓 fcLocateKeep. cid:(%2d) adr:(%p)\n", cid, my.locate[cid]);
    func_free_01F3AB68(number, title);
    func_001433A8("fcLocateKeep(%s,%s(%d))\n", func_0015B9A8(cid), title, number);
    LOCATE_ASSERTMSG(363, my.locate[cid]==NULL, "cid:(%d) imnow:(%d)", cid, fcAIStateLastIMGet(cid));
    max = func_free_01F3BF00(cid, number);
    if (max == 0) {
        func_001433A8("☆ fcLocateKeep(%d,%d) > 座席が確保できません！\n", cid, number);
        return 0;
    }
    func_free_01F494F8(cid, number, list, max);
    func_free_01F3BB80(cid, list, max);
    for (i = 0; i < max; i++) {
        if (!func_free_01F3BA88(cid, list[i])) {
            func_free_01F3BCA8(cid, list[i]);
            return 1;
        }
    }
    func_001433A8("☆ fcLocateKeep(%d,%d) max = %d> 空きが無い！\n", cid, number, max);
    return 0;
}

void func_free_01F3C190(int cid, int gimmick)
{
    GimmickSpot *locate = func_free_01F70500(gimmick);

    LOCATE_ASSERT(416, locate!=NULL);
    if (!func_free_01F3BA88(cid, locate))
        func_free_01F3BCA8(cid, locate);
}

void fcLocateFree(int cid)
{
    if (my.locate[cid]) {
        if (cid == func_00159D20() && func_free_01F3C630(cid)) {
            Vec4 old, pos, d;
            int fade = !func_free_01F5A358();

            fmCharaPosGet(cid, &old);
            pos = old;
            func_free_01F3C3D0(cid, &pos, 0);
            d.x = pos.x - old.x;
            d.y = pos.y - old.y;
            d.z = pos.z - old.z;
            if (sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) > 0)
                fade = 1;
            if (my.view[cid].used)
                fade = 0;
            if (fade)
                func_00169C48(63, 48);
            fmCharaPosSet(cid, &pos);
            if (fade)
                func_00169BE0(__FUNCTION__, 63, 48);
        }
        if (my.view[cid].used)
            func_free_01F3C8E8(cid, 0);
        my.locate[cid] = NULL;
    }
}

/* Puts the player back where one can walk. */
void func_free_01F3C3D0(int cid, Vec4 *pos, void *unused)
{
    MapPoint out, best, me;
    Polygons *polygons;
    MapPoint *pt, *prev;
    int map, dist, min, i, j;

    if (!func_free_01F41450(func_free_01F4D128(cid), pos)) {
        func_001433A8("fc_locate_player_comeback: %d 問題なし。\n", cid);
        return;
    }
    map = func_free_01F4D128(cid);
    polygons = func_free_01F6C708(map);
    pt = func_free_01F6C748(map);
    min = 0x7FFFFFFF;
    me.x = floorf(pos->x * 100.0f + 0.5f);
    me.z = floorf(pos->z * 100.0f + 0.5f);
    for (i = 0; i <= polygons->last; i++) {
        prev = &pt[polygons->count[i]];
        pt++;
        for (j = 0; j < polygons->count[i]; j++) {
            dist = func_free_01F6E1F8(&me, pt, prev, &out);
            prev = pt;
            if (dist < min) {
                min = dist;
                best = out;
            }
            pt++;
        }
    }
    if (min < 0x7FFFFFFF) {
        pos->x = best.x / 100.0f;
        pos->z = best.z / 100.0f;
        func_001433A8("fc_locate_player_comeback:%d を (%d, %d) に復帰しました。\n", cid, best.x, best.z);
    }
}

void func_free_01F3C5F8(int cid)
{
    if (my.locate[cid])
        fcLocateFree(cid);
}

int func_free_01F3C630(int cid)
{
    Vec4 pos;

    if (my.locate[cid]) {
        fmCharaPosGet(cid, &pos);
        return func_free_01F41450(func_free_01F4D128(cid), &pos);
    }
    return 0;
}

/* The event the person's spot is for, or 0. */
int func_free_01F3C690(int cid)
{
    if (my.locate[cid])
        return my.locate[cid]->id;
    return 0;
}

/* Brings the person to the spot. */
int func_free_01F3C6B8(int cid)
{
    if (my.locate[cid]) {
        if (cid == func_00159D20()) {
            fmCharaMotionRelax(cid);
            func_00169C48(31, 48);
            fmCharaPosSet(cid, &my.back[cid].pos);
            fmCharaRotSet(cid, my.back[cid].rot);
            func_free_01F3C8E8(cid, 1);
            func_00169D08(31, 48);
        } else {
            func_free_01F4BF08(cid, my.back[cid].rot);
            func_free_01F4EF60(cid);
        }
    }
    return 0;
}

void func_free_01F3C788(int cid)
{
    if (my.locate[cid] && cid == func_00159D20())
        func_00169B98(31);
}

int func_free_01F3C7E0(int cid)
{
    GimmickSpot *locate;

    LOCATE_ASSERT(672, my.locate[cid]!=NULL);
    locate = my.locate[cid];
    return func_free_01F6F3A8()[locate->thing[0]].map;
}

void func_free_01F3C850(int cid, Vec4 *pos, int *rot)
{
    if (my.locate[cid]) {
        copyVec(pos, &my.back[cid].pos);
        copyInt(rot, &my.back[cid].rot);
    }
}

void func_free_01F3C898(int cid, Vec4 *pos, int *rot)
{
    if (my.locate[cid]) {
        copyVec(&my.back[cid].pos, pos);
        copyInt(&my.back[cid].rot, rot);
    }
}

/* To the spot's own camera, and back. */
void func_free_01F3C8E8(int cid, int on)
{
    Vec4 pos;
    int camera;

    if (my.locate[cid] && my.view[cid].on) {
        if (!on) {
            my.view[cid].used = 0;
            fmCharaPosGet(cid, &pos);
            camera = func_free_01F6D158(func_00159538(cid), &pos, -1);
            if (camera < 0)
                camera = my.view[cid].camera;
            func_free_01F5A378(camera);
            func_free_01F662F0(cid, 1);
        } else {
            my.view[cid].used = 1;
            my.view[cid].camera = func_free_01F5A328();
            func_free_01F5A6B8(&my.view[cid].pos, &my.view[cid].rot);
            func_free_01F72CA8(my.view[cid].dark);
            func_free_01F662F0(cid, 0);
        }
    }
}

/* Turns the person round. */
void func_free_01F3C9E0(int cid)
{
    if (my.locate[cid])
        fmCharaRotSet(cid, (my.back[cid].rot + 0x8000) % 0x10000);
}

/* Returns 1 when there is a free spot for the event. */
int func_free_01F3CA50(int cid, int number)
{
    int max;

    if (number == 226)
        number = 583;
    if (number == 345)
        number = 341;
    max = func_free_01F3BF00(cid, number);
    return func_free_01F3BF18(cid, number) < max;
}

int func_free_01F3CAB8(int cid)
{
    if (my.locate[cid])
        return my.locate[cid]->id;
    return 0;
}

void func_free_01F3CAE0(int cid)
{
    Vec4 pos;

    if (my.locate[cid]) {
        fmCharaPosGet(cid, &pos);
        pos.x = my.locate[cid]->pos[cid].x / 100.0f;
        pos.z = my.locate[cid]->pos[cid].z / 100.0f;
        fmCharaPosSet(cid, &pos);
        fmCharaDisp(cid, 1);
    }
}

/* Out of sight, at the other place of the spot. */
void func_free_01F3CB98(int cid)
{
    Vec4 pos;

    if (my.locate[cid]) {
        fmCharaDisp(cid, 0);
        fmCharaPosGet(cid, &pos);
        pos.x = my.locate[cid]->out.x / 100.0f;
        pos.z = my.locate[cid]->out.z / 100.0f;
        fmCharaPosSet(cid, &pos);
    }
}

/* Goes to the other place of someone's spot. */
void func_free_01F3CC40(int cid, int other)
{
    Vec4 pos;

    if (my.locate[other]) {
        fmCharaPosGet(other, &pos);
        pos.x = my.locate[other]->out.x / 100.0f;
        pos.z = my.locate[other]->out.z / 100.0f;
        func_free_01F4EEC8(cid, &pos, 0);
        func_free_01F4EF60(cid);
    }
}
