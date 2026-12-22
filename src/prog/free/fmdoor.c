#include "common.h"
#include "fmmap.h"

/* Doors between the rooms of one map. */
#define KIND(motion) (((motion) & 0xFFFFFF) >> 4)

typedef int DoorProc(int cid);

/* Where a person stands to open each kind of door: centimetres. */
typedef struct DoorSpot {
    short x, y, z;
} DoorSpot;

#define func_free_01F6D510(cid) ((DoorSpot *)func_free_01F6D510(cid))

int func_free_01F48958(int id);
int func_free_01F48978(int id);
int func_free_01F492A8(int id);
int func_free_01F49028(int cid);
int fm_doorproc_dooropen(int cid);
int fm_doorproc_doormotionipwait(int cid);
int func_free_01F49168(int cid);
int fm_doorproc_gimmickwait(int cid);
int fm_doorproc_motionwait(int cid);
int fm_doorproc_end(int cid);
int func_free_01F492A0(int cid);

static float door_width[] = {
    35.0f, 35.0f, 35.0f, 35.0f, 37.5f, 35.0f, 35.0f, 35.0f, 35.0f, 35.0f, 35.0f, 35.0f, 35.0f, 35.0f, 35.0f, 35.0f, 32.5f,
};

static DoorProc *doorproc[] = {
    func_free_01F49028, fm_doorproc_dooropen, fm_doorproc_doormotionipwait, func_free_01F49168, fm_doorproc_gimmickwait,
    fm_doorproc_motionwait, fm_doorproc_end, func_free_01F492A0, NULL,
};

/* Can the door one stands at be used? */
int func_free_01F488E0(int cid)
{
    Vec4 pos;
    GimmickSpot *spot;
    Gimmick *door;
    int map = func_free_01F4D128(cid);

    fmCharaPosGet(cid, &pos);
    door = func_free_01F6FDA0(map, &pos, cid);
    if (door && func_free_01F70268(door, &spot, 1))
        return func_free_01F48958(door->kind);
#ifdef EVA2_DESKTOP    /* PS2: the 0 just tested is still in the result register */
    return 0;
#endif
}

int func_free_01F48958(int id)
{
    return func_free_01F48978(func_free_01F492A8(id));
}

int func_free_01F48978(int id)
{
    int state, wanted, ok;

    if (!func_free_01F69530(id))
        return 0;
    if (!func_free_01F49300(id))
        return 0;
    state = func_free_01F6A8A8(id);
    wanted = func_free_01F6A8D8(id);
    ok = 0;
    switch (state) {
    case 1:
        if (wanted == 0)
            ok = 1;
        break;
    case 0:
        ok = 1;
        break;
    case 2:
        ok = wanted == state;
        break;
    }
    return ok;
}

/* Is the door shut, and nobody behind it? */
int func_free_01F48A28(int id)
{
    Vec4 pos;
    int state, wanted, ok;

    id = func_free_01F492A8(id);
    if (!func_free_01F69530(id))
        return 0;
    ok = 0;
    state = func_free_01F6A8A8(id);
    wanted = func_free_01F6A8D8(id);
    switch (state) {
    case 1:
        if (wanted == 2)
            ok = 1;
        break;
    case 2:
        ok = wanted == 0;
        break;
    }
    switch (id) {
    case 0x33:
        if (func_free_01F62730(func_00159D20())) {
            fmCharaPosGet(func_00159D20(), &pos);
            if (pos.x > 2.55f)
                ok = 0;
        }
        break;
    case 0x2F:
    case 0x60:
        if (func_free_01F62730(func_00159D20())) {
            fmCharaPosGet(func_00159D20(), &pos);
            if (pos.z < -3.3f)
                ok = 0;
        }
        break;
    }
    return ok;
}

static inline float radian(int rot)
{
    return (((rot + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f;
}

/* Where a person stands behind the door. */
void func_free_01F48B90(Gimmick *door, int cid, Vec4 *out)
{
    GimmickSpot *spot;
    DoorSpot *at;
    int d, width, x, z, rot, motion;
    float c, s;

    func_free_01F70268(door, &spot, 1);
    rot = spot->rot;
    motion = door->x2;
    at = func_free_01F6D510(cid);
    switch (motion) {
    case 0x1B:
        d = at[1].x;
        break;
    case 0x67:
        d = at[3].x;
        break;
    default:
        d = at[0].x;
        break;
    case 0x66:
        d = at[2].x;
        break;
    case 0x1C:
        d = at[0].x;
        break;
    }
    width = door_width[cid];
    c = cosf(radian(rot));
    s = func_001B51E8(radian(rot));
    x = d * c - width * s;
    s = func_001B51E8(radian(rot));
    c = cosf(radian(rot));
    z = d * s + width * c;
    out->y = 0.0f;
    out->x = (spot->pos[cid].x + x) / 100.0f;
    out->z = (spot->pos[cid].z - z) / 100.0f;
}

int fmLocalDoorProc(int cid, int cut)
{
    int failed = fmLocalDoorAuto(cid, cut);

    if (!failed) {
        while (fmLocalDoorUpdate(cid))
            hhTaskTrans();
        func_free_01F30240(cid, __FUNCTION__)->atdoor = 0;
    }
    return failed;
}

int fmLocalDoorAuto(int cid, int cut)
{
    Vec4 pos, to;
    GimmickSpot *spot;
    Gimmick *door;
    GeomEnv *env;
    int id, rot, motion;
    int map = func_free_01F4D128(cid);

    fmCharaPosGet(cid, &pos);
    door = func_free_01F6FDA0(map, &pos, cid);
    if (!door)
        return 1;
    id = func_free_01F492A8(door->kind);
    if (!func_free_01F48958(id) || !func_free_01F70268(door, &spot, 1))
        return 1;
    env = func_free_01F30240(cid, __FUNCTION__);
    env->atdoor = 1;
    env->doorid = id;
    env->door = 0;
    env->cut = cut;
    env->doorignore = fcAIStateTrapIgnoreGet(cid);
    fcAIStateTrapIgnore(cid, -1);
    if (cid == func_00159D20()) {
        func_free_01F74AE8(0);
        func_free_01F755D0(0);
    }
    rot = spot->rot;
    if (cut) {
        func_00169C48(0x5F, 24);
        hhTaskTrans();
        func_free_01F48B90(door, cid, &to);
        fmCharaPosSet(cid, &to);
        fmCharaRotSet(cid, rot);
        env->door = 1;
        motion = func_free_01F4D2A8(cid) ? 0x20 : 0x10;
        func_free_01F4B748(cid, motion, 0, __FUNCTION__);
        hhTaskSleep(func_free_01F6D3C0(cid, KIND(motion)));
        func_00169BE0(__FUNCTION__, 0x5F, 24);
    } else {
        func_free_01F4BA88(cid, rot);
        env->door = 0;
    }
    return 0;
}

int fmLocalDoorUpdate(int cid)
{
    int busy = 0;
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);

    if (doorproc[env->door]) {
        busy = 1;
        env->door = doorproc[env->door](cid);
    }
    return busy;
}

int func_free_01F49028(int cid)
{
    return func_free_01F4BB28(cid) != 0;
}

int fm_doorproc_dooropen(int cid)
{
    Vec4 pos;
    GimmickSpot *spot;
    Gimmick *door;
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    int map = func_free_01F4D128(cid);

    fmCharaPosGet(cid, &pos);
    door = func_free_01F6FDA0(map, &pos, cid);
    func_free_01F70268(door, &spot, 1);
    env->doormotion = door->x2 << 4;
    if (cid == CP_PENPEN) {
        switch (env->doormotion) {
        case 0x660:
            env->doormotion = 0x1B0;
            break;
        case 0x670:
            env->doormotion = 0x1C0;
            break;
        }
    }
    env->doorwait = func_free_01F6D3C0(cid, door->x2);
    func_free_01F4B708(cid, env->doormotion, __FUNCTION__);
    return 2;
}

int fm_doorproc_doormotionipwait(int cid)
{
    int next = 2;
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);

    env->doorwait--;
    if (env->doorwait <= 0)
        next = 3;
    return next;
}

int func_free_01F49168(int cid)
{
    int next = 3;

    if (func_free_01F4B9F8(cid))
        next = 4;
    return next;
}

int fm_doorproc_gimmickwait(int cid)
{
    int next = 4;
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);

    if (func_free_01F6A8D8(env->doorid) == 2)
        next = 5;
    return next;
}

int fm_doorproc_motionwait(int cid)
{
    int motion;
    int next = 5;
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);

    motion = func_free_01F4BA40(cid);
    if (env->doormotion != motion)
        next = 6;
    return next;
}

int fm_doorproc_end(int cid)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);

    fcAIStateTrapIgnore(cid, env->doorignore);
    if (cid == func_00159D20()) {
        func_free_01F74AE8(1);
        func_free_01F755D0(1);
    }
    return 7;
}

int func_free_01F492A0(int cid)
{
    return 8;
}

/* Door 2 is door 0x13 at night. */
int func_free_01F492A8(int id)
{
    if (id == 2 && !func_00165700())
        id = 0x13;
    return id;
}

int func_free_01F492E8(int id)
{
    return func_free_01F492A8(id);
}

int func_free_01F49300(int id)
{
    if (id == 1)
        return func_00165700() != 0;
    return 1;
}

void func_free_01F49328(void)
{
    func_free_01F5AAA0(1);
}

void func_free_01F49340(void)
{
    func_free_01F5AAA0(0);
}

void func_free_01F49358(void)
{
}

/* After a cut: everyone else goes on with what they did. */
void fmOnInterpolateEnd(void)
{
    int i;

    if (func_free_01F31A80()) {
        for (i = 1; i < CP_MAX; i++) {
            if (i != func_00159D20() && func_free_01F62730(i))
                _fmCharaMotionJump(i, func_free_01F4BA40(i), __FUNCTION__);
        }
    }
}
