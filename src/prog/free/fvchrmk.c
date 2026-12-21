#include "common.h"
#include "fmmap.h"
extern int D_free_01F8CF80[][5];
struct PartDefaults { unsigned char first[16], second[16]; };

struct PartQuery {
    int cid;
    HHObject *object;
    unsigned int index;
    HHObject *part[2];
    unsigned int request[2];
};

typedef struct PartAction {
    void (*apply)(PartQuery *);
    int motion;
    int sync;
} PartAction;

extern PartAction D_free_01F8BBC0[];
extern int D_free_01F8BBC4[][3];
extern int D_free_01FE0A84;

static inline void update_character_joints(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    JointNode *node = env->joint;
    int i;

    for (i = 1; i >= 0; i--, node++)
        func_free_01F67878(node, env);
    node = &env->joint[2];
    func_free_01F67930(node, env);
    func_free_01F67AE0(node, env);
}

void func_free_01F67800(int cid)
{
    update_character_joints(cid);
    return;
}

void func_free_01F67878(JointNode *node, CharaEnv *env)
{
    if (node->active) {
        func_free_01F678E8(&node->axis[0], node);
        func_free_01F678E8(&node->axis[1], node);
        func_free_01F67AE0(node, env);
    }
}

void func_free_01F678E8(JointConstraint *axis, JointNode *node)
{
    func_free_01F67968(axis, node);
    func_free_01F67998(axis, node);
    func_free_01F67A88(axis, node);
}

void func_free_01F67930(JointNode *node, CharaEnv *env)
{
    if (node->active) {
        JointNode *parent = &env->joint[node->parent];
        node->axis[1].current = -parent->axis[1].current;
    }
}

void func_free_01F67968(JointConstraint *axis, JointNode *node)
{
    if (axis->target > axis->limit)
        axis->target = axis->limit;
    if (axis->target < -axis->limit)
        axis->target = -axis->limit;
}

#ifdef NON_MATCHING /* The original applies a second angle wrap before limiting speed. */
void func_free_01F67998(JointConstraint *axis, JointNode *node)
{
    int delta = (axis->target & 0xFFFF) - (axis->current & 0xFFFF);
    int speed;

    if (delta < -0x8000)
        delta += 0x10000;
    if (delta > 0x8000)
        delta -= 0x10000;
    if (node->accelerate) {
        speed = (axis->frames + 1) * 182 / 8;
        if (delta < -speed)
            delta = -speed;
        if (delta > speed)
            delta = speed;
    }
    if (delta < -axis->speed)
        delta = -axis->speed;
    if (delta > axis->speed)
        delta = axis->speed;
    if (delta) {
        axis->current += delta;
        axis->frames++;
    } else {
        axis->frames = 0;
        node->accelerate = 0;
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrmk", func_free_01F67998);
#endif

void func_free_01F67A88(JointConstraint *axis, JointNode *node)
{
    int delta = 0;

    if (axis->current > axis->limit)
        delta = axis->limit - axis->current;
    if (axis->current < -axis->limit)
        delta = axis->current - axis->limit;
    if (delta < -axis->speed)
        delta = -axis->speed;
    if (delta > axis->speed)
        delta = axis->speed;
    if (delta)
        axis->current += delta;
}

static inline void apply_joint_rotation(JointNode *node, CharaEnv *env)
{
    if (node->active && node->enabled && node->object)
        hhObjectEulerSet(node->object, node->axis[0].current, -node->axis[1].current, 0);
}

void func_free_01F67AE0(JointNode *node, CharaEnv *env)
{
    apply_joint_rotation(node, env);
    return;
}

void func_free_01F67B30(int cid, unsigned int motion)
{
    PartQuery query;
    func_free_01F67B80(&query, cid, motion);
    func_free_01F67C78(&query);
    func_free_01F67EC0(cid, motion);
}

void func_free_01F67B80(PartQuery *query, int cid, unsigned int motion)
{
    MapRecord *record;
    struct PartDefaults *defaults;
    int first, second;
    CharaEnv *env;
    if (D_free_01FE0A84)
        return;
    first = 0;
    second = 0;
    record = func_free_01F6D478(motion);
    if (record) {
        first = record->data[cid - 1];
        second = record->data[cid + 15];
    }
    defaults = func_free_01F6D460((motion & 0xFFFFFF) >> 4);
    if (!first)
        first = defaults->first[cid - 1];
    if (!second)
        second = defaults->second[cid - 1];
    env = func_free_01F62A88(cid);
    if (first == env->query[0])
        first = 0;
    else
        env->query[0] = first;
    if (second == env->query[1])
        second = 0;
    else
        env->query[1] = second;
    query->cid = cid;
    query->part[0] = env->parts[0];
    query->part[1] = env->parts[1];
    query->request[0] = first;
    query->request[1] = second;
}

void func_free_01F67C78(PartQuery *query)
{
    int i;

    for (i = 0; i < 2; i++) {
        query->index = query->request[i];
        if (query->index < 56) {
            query->object = query->part[i];
            D_free_01F8BBC0[query->index].apply(query);
        } else {
            func_free_01F2F718("fvchrmk.c", 0xA8, "PID %d Parts %d Query %d is not defined.\n", query->cid, i, query->index);
        }
    }
}

void func_free_01F67D68(PartQuery *query)
{
}

#define PLAY_PART(query, motion) do { \
    func_free_01F67E10((query)->object, motion, (query)->cid); \
} while (0)

void func_free_01F67D70(PartQuery *query)
{
    PLAY_PART(query, D_free_01F8BBC4[query->index][0]);
}

#ifdef NON_MATCHING /* The motion increment and character load are swapped. */
void func_free_01F67DB0(PartQuery *query)
{
    int motion = D_free_01F8BBC4[query->index][0];

    if (func_free_01F4D2A8(query->cid))
        motion += 3;
    PLAY_PART(query, motion);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrmk", func_free_01F67DB0);
#endif

static inline void play_part_motion(HHObject *object, int motion, int cid)
{
    if (!func_free_01F585B0(object, motion)) {
        float speed = func_001277E8(func_free_01F62948(cid));
        int id = object->id;

        object->id = 0;
        func_00127490(object, motion);
        object->id = id;
        func_00127648(object);
        func_001229B8(object, 8, 0);
        func_00127828(object, speed);
        func_free_01F67EB8(object);
    }
}

void func_free_01F67E10(HHObject *object, int motion, int cid)
{
    play_part_motion(object, motion, cid);
    return;
}

void func_free_01F67EB8(HHObject *object)
{
}

#define SYNC_PART(part, frame) do { \
    func_00127320(part, frame); \
    func_00127648(part); \
} while (0)

void func_free_01F67EC0(int cid, unsigned int motion)
{
    CharaEnv *env = func_free_01F62A88(cid);
    int frame = hhObjectMotionMarkerFrameGet(func_free_01F62948(cid), motion >> 24);

    if (D_free_01F8BBC0[env->query[0]].sync) {
        SYNC_PART(env->parts[0], frame);
    }
    if (D_free_01F8BBC0[env->query[1]].sync) {
        SYNC_PART(env->parts[1], frame);
    }
}

void func_free_01F67F88(int cid, int first)
{
    CharaEnv *env = func_free_01F62A88(cid);
    PartQuery query;

    query.cid = cid;
    query.part[0] = env->parts[0];
    query.part[1] = env->parts[1];
    query.request[0] = first;
    query.request[1] = env->query[1];
    func_free_01F67C78(&query);
}

void func_free_01F67FE0(int cid, int second)
{
    CharaEnv *env = func_free_01F62A88(cid);
    PartQuery query;

    query.cid = cid;
    query.part[0] = env->parts[0];
    query.request[0] = env->query[0];
    query.part[1] = env->parts[1];
    query.request[1] = second;
    func_free_01F67C78(&query);
}

void func_free_01F68038(void)
{
    D_free_01FE0A84 = 1;
}

void func_free_01F68048(void)
{
    D_free_01FE0A84 = 0;
}

static inline void replace_part_textures(HHObject *object, int cid, int variant)
{
    TextureSubset *src, *dst;
    HHObject *node;
    if ((unsigned)(cid - 1) >= 16 || (unsigned)variant >= 4)
        return;
    src = func_free_01F681D8(cid, variant);
    if (!src)
        return;
    dst = func_free_01F681D8(cid, D_free_01F8CF80[cid][variant]);
    if (!dst)
        return;
    node = func_free_01F68450(object, cid, variant);
    if (node)
        func_free_01F68260((HHModel *)node, src, dst);
}

void func_free_01F68058(HHObject *object, int cid, int variant)
{
    replace_part_textures(object, cid, variant);
    return;
}
