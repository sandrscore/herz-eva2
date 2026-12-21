#include "common.h"
#include "fmmap.h"
extern float D_free_01FAFCF4;

extern const unsigned char D_free_01FAFC98[];

void fmCharaViewReflection(int cid)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    Vec4 pos;

    fmCharaPosGet(cid, &pos);
    fmCharaPosSet(cid, &pos);
    fmCharaRotSet(cid, env->rot);
}

void func_free_01F4DDB0(int cid, int motion)
{
    fmCharaMotionEndWaitWithTimeout(cid, motion, 600, 600);
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fmview", fmCharaMotionEndWaitWithTimeout);

void func_free_01F4DEF0(int cid, Vec4 *target)
{
    Vec4 pos;

    fmCharaPosGet(cid, &pos);
    func_free_01F4BA88(cid, rad2ang(func_001B5378(target->x - pos.x, target->z - pos.z)));
}

void func_free_01F4DF78(int cid)
{
    while (!func_free_01F4BB28(cid))
        hhTaskTrans();
}

#ifdef NON_MATCHING /* The switch merges the distance and result registers. */
int func_free_01F4DFB8(int cid, int other, int kind)
{
    int distance;
    int result = 0;

    switch (kind) {
    case 1:
        distance = 36;
        break;
    case 2:
        distance = 86;
        break;
    case 3:
        distance = 136;
        break;
    default:
        return result;
    }
    result = func_free_01F4E440(cid, other, distance);
    return result;
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fmview", func_free_01F4DFB8);
#endif

void func_free_01F4E030(int cid, int other, int offset)
{
    Vec4 pos, target;

    fmCharaPosGet(cid, &pos);
    fmCharaPosGet(other, &target);
    func_free_01F4BA88(cid, offset + rad2ang(func_001B5378(target.x - pos.x, target.z - pos.z)));
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fmview", func_free_01F4E0D8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fmview", func_free_01F4E1F0);

int func_free_01F4E388(int cid, int other)
{
    Vec4 pos, target;

    fmCharaPosGet(cid, &pos);
    fmCharaPosGet(other, &target);
    return rad2ang(func_001B5378(target.x - pos.x, target.z - pos.z));
}

static inline void wait_for_current_motion(int cid, const char *caller)
{
    GeomEnv *env = func_free_01F30240(cid, caller);

    func_free_01F4DDB0(cid, env->motion);
}

void fmCharaCurrentMotionEndWait(int cid)
{
    wait_for_current_motion(cid, __FUNCTION__);
    return;
}

int func_free_01F4E440(int cid, int other, int distance)
{
    func_free_01F4E468(cid, other, distance);
    return fmCharaMoveSync(cid);
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fmview", func_free_01F4E468);

INCLUDE_ASM("asm/prog/free/nonmatchings/fmview", func_free_01F4E8C0);

int func_free_01F4EA18(int cid, int other, int x, int y, int z)
{
    Vec4 head;
    if (func_free_01F65CD8(other, D_free_01FAFC98, &head))
        return 1;
    return func_free_01F4EAA0(cid, &head, x, y, z);
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fmview", func_free_01F4EAA0);

int func_free_01F4ECE0(int cid, int part)
{
    func_free_01F4BDC0(cid, part, 0, 0);
    return 0;
}

int func_free_01F4ED08(int cid, int part)
{
    while (!func_free_01F4BE58(cid, part))
        hhTaskTrans();
    return 0;
}

void func_free_01F4ED58(int cid, int other, int offset)
{
    func_free_01F4EA18(cid, other, 0, offset, 0);
}

int func_free_01F4ED78(int cid, int other)
{
    return func_free_01F4EAA0(cid, other, 0, 0, 0);
}

int func_free_01F4ED98(int cid, int angle)
{
    return func_free_01F4BDC0(cid, 0, angle - fmCharaRotGet(cid), 0);
}

int func_free_01F4EDD8(int cid)
{
    return func_free_01F4BE58(cid, 0);
}

void func_free_01F4EDF0(int cid)
{
    func_free_01F4ED08(cid, 0);
}

void func_free_01F4EE08(int cid)
{
    func_free_01F4ECE0(cid, 0);
}

int func_free_01F4EE20(int cid, int other, int offset)
{
    Vec4 pos, target;

    fmCharaPosGet(cid, &pos);
    fmCharaPosGet(other, &target);
    return func_free_01F4BF08(cid, offset + rad2ang(func_001B5378(target.x - pos.x, target.z - pos.z)));
}

int func_free_01F4EEC8(int cid, Vec4 *target, int offset)
{
    Vec4 pos;

    fmCharaPosGet(cid, &pos);
    return func_free_01F4BF08(cid, rad2ang(func_001B5378(target->x - pos.x, target->z - pos.z)) + offset);
}

int func_free_01F4EF60(int cid)
{
    while (!func_free_01F4C018(cid))
        hhTaskTrans();
    return 0;
}

int func_free_01F4EFA0(int cid)
{
    if (!func_free_01F62730(cid))
        return 1;
    if (func_free_01F31678() && func_free_01F31A80())
        return 1;
    return 0;
}

void func_free_01F4EFE8(int cid)
{
    switch (fcAIStateActionGet(cid)) {
    case 0x136:
        func_free_01F4F048(cid);
        return;
    case 0x138:
        func_free_01F4F070(cid);
        break;
    }
}

static inline void set_character_map_lights(int cid, int on)
{
    func_free_01F41388(func_free_01F4D128(cid), on);
}

void func_free_01F4F048(int cid)
{
    set_character_map_lights(cid, 1);
    return;
}

void func_free_01F4F070(int cid)
{
    set_character_map_lights(cid, 0);
    return;
}

extern ZoneFilter D_free_01F89970, D_free_01F89978;

#ifdef NON_MATCHING /* The equal-map branch restores s0 in its delay slot instead of copying cid. */
void func_free_01F4F098(int cid, int map)
{
    Vec4 pos;
    if (func_free_01F4D128(cid) != map) {
        ZoneFilter *filter = cid == func_00159D20() ? &D_free_01F89970 : &D_free_01F89978;
        func_free_01F415E8(func_free_01F4D128(cid), &pos, filter);
        fmCharaWarp(cid, map, &pos, 0);
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fmview", func_free_01F4F098);
#endif

INCLUDE_RODATA("asm/prog/free/nonmatchings/fmview", D_free_01FAFC90);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fmview", D_free_01FAFC98);

int fmCharaMapChangeDestGet(int cid)
{
    int map = -1;
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    if (env->xE)
        map = env->destination;
    return map;
}

int fmCharaGimmickRewriteSet(int cid, int from, int to)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    int i;
    for (i = 0; i < 4; i++) {
        if (!env->rewrite[i].from) {
            env->rewrite[i].from = from;
            env->rewrite[i].to = to;
            return 0;
        }
    }
    return 1;
}

void fmCharaGimmickRewriteClear(int cid)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    int i;
    for (i = 0; i < 4; i++) {
        env->rewrite[i].from = 0;
        env->rewrite[i].to = 0;
    }
}

int func_free_01F4F248(int cid, int other)
{
    Vec4 a, b;
    int map = func_free_01F4D128(cid);
    int other_map = func_free_01F4D128(other);
    fmCharaPosGet(cid, &a);
    fmCharaPosGet(other, &b);
    return func_free_01F4F2C8(map, &a, other_map, &b);
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fmview", func_free_01F4F2C8);

void func_free_01F4F3F0(int cid, Vec4 *target, int offset)
{
    Vec4 pos;

    fmCharaPosGet(cid, &pos);
    fmCharaRotSet(cid, rad2ang(func_001B5378(target->x - pos.x, target->z - pos.z)) + offset);
}

void func_free_01F4F488(int cid, int other, int offset)
{
    Vec4 target;

    fmCharaPosGet(other, &target);
    func_free_01F4F3F0(cid, &target, offset);
}

float func_free_01F4F4D0(int cid, int map, Vec4 *pos)
{
    Vec4 other, d;
    float closest = D_free_01FAFCF4;
    int i;
    for (i = 1; i <= 16; i++) {
        if (i != cid && func_free_01F590A0(func_free_01F4D128(i), map)) {
            float distance;
            fmCharaPosGet(i, &other);
            d.x = pos->x - other.x;
            d.y = pos->y - other.y;
            d.z = pos->z - other.z;
            distance = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
            if (distance < closest)
                closest = distance;
        }
    }
    return closest;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/fmview", D_free_01FAFCF4);
