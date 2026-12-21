#include "common.h"
#include "fmmap.h"
#include "im.h"
extern float D_free_01FAFCF4;

extern const unsigned char D_free_01FAFC98[];
extern float func_001B5360(float x);                                 /* asinf */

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

void fmCharaMotionEndWaitWithTimeout(int cid, int motion, int start, int end)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    int timeout = start;
    int loops, previous;
    if (!func_free_01F62730(cid))
        return;
    while (!func_free_01F4EFA0(cid) && func_free_01F4BA40(cid) != motion) {
        hhTaskTrans();
        if (--timeout <= 0)
            return;
    }
    timeout = end;
    loops = env->loops;
    previous = -1;
    for (;;) {
        if (func_free_01F4EFA0(cid) || func_free_01F4BA40(cid) != motion)
            break;
        if (!func_free_01F66778(cid)) {
            int frame = func_free_01F4B918(cid);
            if (previous >= frame)
                break;
            previous = frame;
            if (loops < env->loops)
                break;
            loops = env->loops;
        }
        hhTaskTrans();
        if (--timeout <= 0)
            return;
    }
}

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

int func_free_01F4E0D8(int cid, int distance)
{
    Vec4 pos, other, d;
    int i, map = func_free_01F4D128(cid);
    float limit;
    fmCharaPosGet(cid, &pos);
    limit = distance / 100.0f;
    for (i = 1; i <= 16; i++) {
        /* The original only checks the supplied character. */
        if (i == cid && func_free_01F4D128(i) == map) {
            fmCharaPosGet(i, &other);
            d.x = pos.x - other.x;
            d.y = pos.y - other.y;
            d.z = pos.z - other.z;
            if (sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) < limit)
                return 1;
        }
    }
    return 0;
}

static inline float view_distance(Vec4 *a, Vec4 *b)
{
    Vec4 d;
    d.x = a->x - b->x;
    d.y = a->y - b->y;
    d.z = a->z - b->z;
    return sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
}

int func_free_01F4E1F0(int cid, Vec4 *next, Vec4 *current)
{
    Vec4 other;
    int list[16];
    int i;
    int count = func_free_01F4D168(func_free_01F4D128(cid), list);
    for (i = 0; i < count; i++) {
        if (list[i] != cid) {
            float before, after;
            fmCharaPosGet(list[i], &other);
            before = view_distance(current, &other);
            after = view_distance(next, &other);
            if (after < 20 * 0.01f && after < before)
                return 1;
        }
    }
    return 0;
}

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

static inline void vec_normalize(Vec4 *out, Vec4 *in)
{
    sceVu0Normalize(&out->x, &in->x);
}

static inline float position_distance(Vec4 *a, Vec4 *b)
{
    Vec4 d;
    d.x = a->x - b->x;
    d.y = a->y - b->y;
    d.z = a->z - b->z;
    return sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
}

int func_free_01F4E468(int cid, int other, int distance)
{
    Vec4 best, spot, offset, pos, target;
    int from = func_free_01F4D128(cid);
    int to = func_free_01F4D128(other);
    int i, mode, failed;
    float apart, reach, nearest;
    if (!func_free_01F590A0(from, to))
        return 1;
    fmCharaPosGet(cid, &pos);
    fmCharaPosGet(other, &target);
    apart = position_distance(&pos, &target) * 100.0f;
    if (apart < 0.01f)
        return 1;
    if (from != to && !func_free_01F41450(to, &pos)) {
        func_free_01F43E30(cid, to);
        if (func_free_01F590A0(from, to) && cid == func_00159D20())
            func_free_01F43598(to);
    }
    reach = distance / 100.0f;
    mode = 0;
    if (from == to && apart < reach)
        mode = 2;
    offset.x = pos.x - target.x;
    offset.y = pos.y - target.y;
    offset.z = pos.z - target.z;
    offset.w = pos.w - target.w;
    vec_normalize(&offset, &offset);
    offset.x *= reach;
    offset.y *= reach;
    offset.z *= reach;
    offset.w *= reach;
    failed = 1;
    nearest = 6.8056469327705772e+38f;
    for (i = 0; i < 72; i++) {
        spot = offset;
        func_free_01F58870(&spot, i * 910);
        spot.x = target.x + spot.x;
        spot.y = target.y + spot.y;
        spot.z = target.z + spot.z;
        spot.w = target.w + spot.w;
        if (!func_free_01F4E8C0(cid, to, &spot)) {
            float length = func_free_01F55BD8(cid, &spot);
            if (length >= 0 && length < nearest) {
                nearest = length;
                failed = 0;
                best = spot;
            }
        }
    }
    if (failed) {
        func_001433A8("[警告] キャラからの位置指定移動のターゲットが駄目駄目でした。\n");
        return 1;
    }
    if (mode == 2) {
        MovePlan plan;
        func_001BD148(&plan, 0, sizeof(plan));
        plan.kind = MOVE_SPOT;
        plan.x8 = 0;
        plan.map = to;
        plan.pos = best;
        plan.x4 = mode;
        plan.flags |= 8;
        plan.x1C = other;
        fmCharaMoveAuto(cid, &plan);
    } else {
        MovePlan plan;
        func_001BD148(&plan, 0, sizeof(plan));
        plan.kind = MOVE_SPOT;
        plan.x8 = 0;
        plan.map = to;
        plan.x4 = mode;
        plan.pos = best;
        plan.flags |= 9;
        plan.rot = rad2ang(func_001B5378(target.x - best.x, target.z - best.z));
        plan.x1C = other;
        fmCharaMoveAuto(cid, &plan);
    }
    return 0;
}

extern Vec4 D_free_01F89920[5];

int func_free_01F4E8C0(int cid, int map, Vec4 *pos)
{
    Vec4 target, from;
    int i, current;
    float limit;

    if (func_free_01F41450(map, pos) || func_free_01F41470(map, pos))
        return 1;
    limit = func_free_01F5F148(10) / 1000.0f;
    if (func_free_01F54640(map, pos) < limit)
        return 1;
    current = func_free_01F4D128(cid);
    fmCharaPosGet(cid, &from);
    for (i = 0; i < 5; i++) {
        target.x = pos->x + D_free_01F89920[i].x;
        target.y = pos->y + D_free_01F89920[i].y;
        target.z = pos->z + D_free_01F89920[i].z;
        target.w = pos->w + D_free_01F89920[i].w;
        if (!func_free_01F4F2C8(current, &from, map, &target))
            return 1;
    }
    return 0;
}

int func_free_01F4EA18(int cid, int other, int x, int y, int z)
{
    Vec4 head;
    if (func_free_01F65CD8(other, D_free_01FAFC98, &head))
        return 1;
    return func_free_01F4EAA0(cid, &head, x, y, z);
}

static inline int ang2deg(int angle)
{
    return angle * 360 / 65536;
}

static inline int wrap_angle(int d)
{
    if (d < -0x8000)
        d += 0x10000;
    if (d > 0x8000)
        d -= 0x10000;
    return d;
}

int func_free_01F4EAA0(int cid, Vec4 *target, int part, int yaw, int pitch)
{
    Vec4 head;
    float distance;
    int angle, rise, turn;
    if (func_free_01F65CD8(cid, D_free_01FAFC98, &head))
        return 1;
    angle = rad2ang(func_001B5378(target->x - head.x, target->z - head.z));
    turn = ang2deg(wrap_angle(angle - ((func_free_01F4BEB0(cid, part) - 0x8000) & 0xFFFF))) + yaw;
    distance = view_distance(&head, target);
    angle = 0;
    if (distance > 0.01f)
        angle = rad2ang(func_001B5360((target->y - head.y) / distance));
    rise = ang2deg(angle) + pitch;
    if (rise > 180)
        rise -= 360;
    func_free_01F4BDC0(cid, part, turn, rise);
    return 0;
}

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

extern struct {
    int map, x4, x0, z0, x1, z1;
} D_free_01F89980[89];

int func_free_01F4F2C8(int map, Vec4 *from, int other, Vec4 *to)
{
    MapPoint line[2], wall[2];
    int i;
    if (!func_free_01F590A0(map, other))
        return 0;
    line[0].x = from->x * 100.0f;
    line[0].z = from->z * 100.0f;
    line[1].x = to->x * 100.0f;
    line[1].z = to->z * 100.0f;
    for (i = 0; i < 89; i++) {
        if (func_free_01F590A0(map, D_free_01F89980[i].map)) {
            wall[0].x = D_free_01F89980[i].x0;
            wall[0].z = D_free_01F89980[i].z0;
            wall[1].x = D_free_01F89980[i].x1;
            wall[1].z = D_free_01F89980[i].z1;
            if (func_free_01F6E8F8(&line[0], &line[1], &wall[0], &wall[1]))
                return 0;
        }
    }
    return 1;
}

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
