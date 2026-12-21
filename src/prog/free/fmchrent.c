#include "common.h"
#include "fmmap.h"
extern float D_free_01FAFB20;

/* Restore the camera and gaze targets after entering the map. */
extern int D_free_01FD8780;
extern void (*D_free_01F891A0[])(int cid);

void func_free_01F4D468(void)
{
    D_free_01FD8780 = 1;
}

static inline void update_reentry_camera(void)
{
    if (D_free_01FD8780) {
        func_free_01F4D4C0();
        D_free_01FD8780 = 0;
    }
    fm_chara_reentry_lookset_setting();
    func_free_01F4D590();
}

void func_free_01F4D478(void)
{
    update_reentry_camera();
    return;
}

void func_free_01F4D4C0(void)
{
    Vec4 pos, eye;
    int camera;

    func_001BD148(&pos, 0, sizeof(pos));
    pos.z = 1.0f;
    camera = func_free_01F6D1B0(func_free_01F4D128(func_00159D20()), &pos);
    if (camera >= 0)
        func_free_01F5A378(camera);
    hhTaskTrans();
    func_free_01F5A480(&eye);
    fmCharaRotSet(func_00159D20(), rad2ang(func_001B5378(eye.x - pos.x, eye.z - pos.z)));
}

void func_free_01F4D590(void)
{
    Vec4 pos;
    int map, camera;

    if (func_free_01F62730(func_00159D20())) {
        map = func_free_01F4D128(func_00159D20());
        fmCharaPosGet(func_00159D20(), &pos);
        camera = func_free_01F6D1B0(map, &pos);
        if (camera >= 0)
            func_free_01F5A378(camera);
    }
}

void func_free_01F4D608(void)
{
    func_free_01F4D590();
}

void fm_chara_reentry_lookset_setting(void)
{
    int cid;

    for (cid = CP_SHINJI; cid < CP_MAX; cid++) {
        GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
        if (func_free_01F62730(cid)) {
            unsigned int kind = env->look[2].active;
            if (kind < 5)
                D_free_01F891A0[kind](cid);
            fmCharaLookSettingDiscard(cid);
        }
    }
}

void func_free_01F4D6C0(int cid)
{
}

static inline void restore_look_person(int cid, const char *caller)
{
    GeomEnv *env = func_free_01F30240(cid, caller);

    func_free_01F4F488(cid, env->look[2].person, 0);
}

void fm_chara_reentry_lookset_person(int cid)
{
    restore_look_person(cid, __FUNCTION__);
    return;
}

static inline void restore_look_target(int cid, const char *caller)
{
    GeomEnv *env = func_free_01F30240(cid, caller);

    func_free_01F4F3F0(cid, &env->look[2].target, 0);
}

void fm_chara_reentry_lookset_target(int cid)
{
    restore_look_target(cid, __FUNCTION__);
    return;
}

static inline void restore_look_angle(int cid, const char *caller)
{
    GeomEnv *env = func_free_01F30240(cid, caller);

    fmCharaRotSet(cid, env->look[2].angle);
}

void fm_chara_reentry_lookset_angle(int cid)
{
    restore_look_angle(cid, __FUNCTION__);
    return;
}

void fm_chara_reentry_lookset_person_node(int cid)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    Vec4 pos;

    if (!func_free_01F65D18(env->look[2].person, env->look[2].node, &pos))
        func_free_01F4F3F0(cid, &pos, env->look[2].offset);
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fmchrent", func_free_01F4D7E0);

float func_free_01F4D9C8(int cid, int map, Vec4 *pos)
{
    Vec4 other, d;
    float closest = D_free_01FAFB20;
    int i;
    for (i = 1; i <= 16; i++) {
        if (i != cid && func_free_01F590A0(map, func_free_01F4D128(i))) {
            float distance;
            fmCharaPosGet(i, &other);
            d.x = other.x - pos->x;
            d.y = other.y - pos->y;
            d.z = other.z - pos->z;
            distance = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
            if (distance < closest)
                closest = distance;
        }
    }
    return closest;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fmchrent", func_free_01F4DAD0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fmchrent", D_free_01FAFB20);

void fm_chara_pos_set(int cid, WorldPos *pos)
{
    int cell;
    fmCharaPosSet(cid, pos);
    cell = func_free_01F6C938(func_free_01F4D128(cid), pos);
    if (cell >= 0) {
        GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
        env->last_pos = *pos;
        env->last_cell = cell;
    }
}
