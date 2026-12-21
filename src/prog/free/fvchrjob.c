#include "common.h"
#include "fvmap.h"

extern int D_free_01F8B860, D_free_01F8B864;
extern void (*D_free_01F8B868[])(int);

void func_free_01F62E00(void)
{
    int cid;
    for (;;) {
        for (cid = 1; cid <= 16; cid++)
            func_free_01F62A88(cid)->notified = 0;
        hhTaskTrans();
    }
}

static inline void update_characters(void)
{
    int cid;
    func_0012E410("Free3DUpdate");
    for (cid = 1; cid <= 16; cid++) {
        if (func_free_01F62A88(cid)->body)
            func_free_01F62EA0(cid);
    }
    func_0012E5E0("Free3DUpdate");
}

void fv_chara_job_update(HHObject *self, void *work)
{
    update_characters();
    return;
}

static inline void update_look_state(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    D_free_01F8B868[env->look_state](cid);
}

void func_free_01F62EA0(int cid)
{
    update_look_state(cid);
    return;
}

void func_free_01F62EE0(void)
{
}

void func_free_01F62EE8(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    int diff = angle_delta(env->look_angle, fmCharaRotGet(cid));
    func_free_01F67208(cid, env->look_frame, diff / 2);
    func_free_01F67410(cid, env->look_frame);
    env->look_state = 2;
}

void func_free_01F62F80(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    if (!func_free_01F67118(cid, env->look_frame)) {
        if (++env->look_frame >= 2)
            env->look_state = 3;
        else
            env->look_state = 1;
    }
}

void fv_chara_job_look_reqbody(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    int speed = 0x444;
    int delta, i, left, motion, limit, distance;
    if (!func_free_01F4D2A8(cid))
        speed = 0x4FA;
    func_free_01F65EE0(cid, env->look_angle);
    func_free_01F65F40(cid, speed);
    distance = angle_delta(env->look_angle, fmCharaRotGet(cid));
    distance = distance < 0 ? -distance : distance;
    for (i = 0; i < 2; i++) {
        func_free_01F67208(cid, i, 0);
        if (distance) {
            int rate = func_free_01F67228(cid, i) * speed / distance;
            rate = rate < 0 ? -rate : rate;
            func_free_01F67300(cid, i, rate);
        } else {
            func_free_01F67410(cid, i);
        }
    }
    delta = angle_delta(fmCharaRotGet(cid), env->look_angle);
    if (func_free_01F4D2A8(cid)) {
        left = 0x4A0;
        motion = 0x500;
    } else {
        left = 0x490;
        motion = 0x4F0;
    }
    if (delta <= 0)
        motion = left;
    limit = func_free_01F52598();
    if (-limit < delta && delta < limit)
        motion = 0;
    if (motion)
        func_free_01F4B708(cid, motion, __FUNCTION__);
    env->look_state = 4;
}

void fv_chara_job_look_chkbody(int cid)
{
    if (func_free_01F66000(cid)) {
        func_free_01F4B708(cid, 0x30, __FUNCTION__);
        func_free_01F62A88(cid)->look_state = 5;
    }
}

static inline void finish_look(int cid)
{
    fmCharaLookSettingDiscard(cid);
}

void fv_chara_job_look_finish(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    env->look_state = 0;
    if (env->motion) {
        func_free_01F4B708(cid, env->motion, __FUNCTION__);
        env->motion = 0;
    }
    finish_look(cid);
    return;
}

void func_free_01F63270(void)
{
    int cid;
    for (cid = 1; cid <= 16; cid++) {
        CharaEnv *env = func_free_01F62A88(cid);
        if (env->body) {
            func_0012E410("Free3DUpdate ChrJobDelay");
            func_free_01F639D8(cid);
            func_free_01F63428(cid);
            func_free_01F63980(cid);
            if (env->visible) {
                func_free_01F63FB0(cid);
                func_free_01F63620(cid);
                func_free_01F637F0(cid);
            }
            func_free_01F63340(cid);
            func_free_01F67800(cid);
            func_free_01F63A38(cid);
            func_free_01F63E08(cid);
            func_0012E5E0("Free3DUpdate ChrJobDelay");
        }
    }
}

void func_free_01F63340(int cid)
{
    HHObject *node = func_free_01F62968(cid);
    if (node) {
        CharaEnv *env = func_free_01F62A88(cid);
        int step = angle_delta(env->desired_yaw, env->yaw);
        int speed;
        if (step > 0x8000)
            step -= 0x10000;
        if (step < -0x8000)
            step += 0x10000;
        speed = env->turn_speed;
        if (step < -speed)
            step = -speed;
        if (step > speed)
            step = speed;
        if (step) {
            env->yaw += step;
            hhObjectEulerSet(node, 0, env->yaw, 0);
        } else {
            env->turn_frame = 0;
        }
    }
}

#ifdef NON_MATCHING /* The node pointer and joint use swapped registers in one branch. */
void func_free_01F63428(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    HHObject *body, *object;
    Vec4 pos;
    int moved;
    if (!env)
        return;
    body = func_free_01F62948(cid);
    if (!body)
        return;
    moved = 0;
    env->x7 = 0;
    if (!env->note_index && !func_00127308(body))
        moved = func_001272F0(body) > 0;
    if (env->x2)
        env->x2 = 0;
    if (!env->track)
        return;
    if (moved) {
        env->track = 0;
        object = env->node;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        object->flags |= 0x440000;
        *(WorldPos *)object->pos = *(WorldPos *)&pos;
    } else {
        if (!env->note_index)
            env->x7 = 1;
        func_free_01F635C0(cid, &env->root_pos);
        pos.x = -env->root_pos.x;
        env->node->flags |= 0x440000;
        pos.y = -env->root_pos.y;
        pos.z = -env->root_pos.z;
        *(WorldPos *)env->node->pos = *(WorldPos *)&pos;
        *(WorldPos *)&env->current_pos = *(WorldPos *)&env->previous_pos;
        __builtin_memcpy(&env->previous_pos, &pos, sizeof(pos));
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F63428);
#endif

int func_free_01F635C0(int cid, Vec4 *pos)
{
    CharaEnv *env = func_free_01F62A88(cid);
    HHObject *base;
    if (!env)
        return 1;
    base = hhObjectNodeFindByName(env->body, "BASE");
    if (!base)
        return 1;
    *pos = *(Vec4 *)base->pos;
    return 0;
}

void func_free_01F63620(int cid)
{
    Vec4 eye, pos;
    int enabled = D_free_01F8B864;
    int map = func_free_01F4D128(cid);
    CharaEnv *env;
    int alpha, limit;
    switch (map) {
    case 7:
    case 19:
    case 20:
        if (func_free_01F5A328() > 0)
            enabled = 0;
        break;
    }
    env = func_free_01F62A88(cid);
    if (!env->x65A)
        enabled = 0;
    alpha = func_free_01F5F148(4);
    if (enabled) {
        float x, z, distance;
        eye = *(Vec4 *)((HHObject *)func_00139138()->camera)->pos;
        func_free_01F65C58(cid, &pos);
        x = eye.x - pos.x;
        z = eye.z - pos.z;
        distance = x * x + z * z;
        if (distance < 2.25f) {
            int min;
            distance = sqrtf(distance);
            distance -= 0.3f;
            if (distance < 0)
                distance = 0;
            min = func_free_01F5F148(5);
            alpha = min + (int)((distance / 1.2f) * (func_free_01F5F148(4) - min));
        }
    }
    limit = fmCharaAlphaGet(cid);
    if (limit < alpha)
        alpha = limit;
    env->x658 = alpha;
    if (func_00122C88(func_free_01F62948(cid), 0x4F4D))
        func_free_01F66268(cid, alpha);
}

void func_free_01F637F0(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    int i;
    for (i = 0; i < 3; i++) {
        MotionSlot *slot = &env->slot[i];
        if (slot->object) {
            ObjectInfo *info = func_free_01F6D868(slot->thing);
            int alpha;
            switch (slot->state) {
            case 0:
                slot->x8 += 8;
                if (slot->x8 >= 128) {
                    slot->state = 1;
                    slot->x8 = 128;
                }
                break;
            case 1:
                break;
            case 2:
                slot->x8 -= 8;
                if (slot->x8 <= 0) {
                    slot->x8 = 0;
                    slot->state = 3;
                }
                break;
            case 3:
                func_free_01F69C08(slot->thing, cid);
                break;
            }
            alpha = slot->x8;
            if (!(info->movable & 8))
                alpha = slot->x8 < env->x658 ? slot->x8 : env->x658;
            if (alpha >= 128)
                alpha = 127;
            if (slot->object) {
                func_free_01F581B0(slot->object, alpha);
                func_free_01F582C0(slot->object, 128 - info->alpha);
                func_001213D8(slot->object, alpha != 0);
            }
        }
    }
}

void func_free_01F63980(int cid)
{
    Vec4 pos;
    int map = func_free_01F4D128(cid);
    func_free_01F65C58(cid, &pos);
    pos.y = func_free_01F6D888(map, &pos);
    func_free_01F65BC8(cid, &pos);
}

static inline void sync_turn_node(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    if (env && env->turn_node) {
        int rot = fmCharaRotGet(cid);
        hhObjectEulerSet(env->turn_node, 0, rot, 0);
    }
}

void func_free_01F639D8(int cid)
{
    sync_turn_node(cid);
    return;
}

extern int D_free_01F8B8D0[2], D_free_01F8B8E0[2];
extern struct ShadowPart {
    const unsigned char *name;
    int turned;                     /* measured along the person's own axes */
} *D_free_01F8B8D8[2];

static inline void vec_add(Vec4 *out, Vec4 *a, Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
    out->w = a->w + b->w;
}

static inline void vec_scale(Vec4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    v->w *= scale;
}

static inline void object_scale(HHObject *object, float x, float y, float z)
{
    object->scale[0] = x;
    object->scale[1] = y;
    object->scale[2] = z;
    object->flags |= 0x440000;
    object->flags = (object->flags & ~0x200000) |
        ((object->scale[0] != 1.0f || object->scale[1] != 1.0f || object->scale[2] != 1.0f) << 21);
}

static inline void place_shadow(HHObject *shadow, Vec4 *pos)
{
    shadow->flags |= 0x440000;
    *(WorldPos *)shadow->pos = *(WorldPos *)pos;
}

static inline void quat_matrix(sceVu0FMATRIX m, Vec4 *q)
{
    func_00133068(m, &q->x);
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB22E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB22E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB22F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB22F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB2300);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB2308);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB2310);

/* Fit the shadow under the parts of the body that cast it. */
void func_free_01F63A38(int cid)
{
    Vec4 low, high, center, pos;
    int angles[3];
    sceVu0FMATRIX part, root, turn;
    Vec4 q;
    CharaEnv *env = func_free_01F62A88(cid);
    struct ShadowPart *parts = D_free_01F8B8D8[env->marker_moved];
    int count = D_free_01F8B8D0[env->marker_moved];
    HHObject *body = func_free_01F62948(cid);
    HHObject *shadow = env->shadow_root;
    float width, depth;
    int i;

    if (!shadow)
        return;
    func_00132EC8(&q.x, 0, -func_free_01F65E18(cid), 0);
    quat_matrix(turn, &q);
    func_001239C0(body, root);
    low.x = 6.8056469327705772e+38f;
    high.x = -6.8056469327705772e+38f;
    low.z = 6.8056469327705772e+38f;
    high.z = -6.8056469327705772e+38f;
    for (i = 0; i < count; i++) {
        HHObject *node = env->shadow_nodes[D_free_01F8B8E0[env->marker_moved] + i];
        if (!node)
            continue;
        func_001239C0(node, part);
        part[3][0] -= root[3][0];
        part[3][2] -= root[3][2];
        if (parts[i].turned)
            sceVu0MulMatrix(part, turn, part);
        if (low.x > part[3][0])
            low.x = part[3][0];
        if (high.x < part[3][0])
            high.x = part[3][0];
        if (low.z > part[3][2])
            low.z = part[3][2];
        if (high.z < part[3][2])
            high.z = part[3][2];
    }
    func_free_01F65C58(cid, &pos);
    switch (env->marker_moved) {
    case 0:
        func_001218B0(env->turn_node, angles);
        vec_add(&center, &high, &low);
        vec_scale(&center, 0.5f);
        func_free_01F58870(&center, -angles[1]);
        center.y = 0;
        vec_add(&pos, &pos, &center);
        break;
    case 1:
        pos.x += (high.x + low.x) * 0.5f;
        pos.z += (high.z + low.z) * 0.5f;
        break;
    }
    pos.y += 0.01f;
    place_shadow(shadow, &pos);
    width = (high.x - low.x) * 4.0f;
    depth = (high.z - low.z) * 4.0f;
    if (width < 1.0f)
        width = 1.0f;
    if (depth < 1.0f)
        depth = 1.0f;
    object_scale(shadow, width, 1.0f, depth);
}

void func_free_01F63E08(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    if (env) {
        int map = func_free_01F4D128(cid);
        int i;
        for (i = 0; i < 3; i++) {
            MotionSlot *slot = &env->slot[i];
            if (slot->object) {
                func_free_01F5C6B0((HHLight *)slot->lights[0], map);
                func_free_01F5C7D8((HHLight *)slot->lights[1], map, 0);
                func_free_01F5C7D8((HHLight *)slot->lights[2], map, 1);
                func_free_01F5C7D8((HHLight *)slot->lights[3], map, 2);
                if (func_free_01F6D868(slot->thing)->light_mode == 1) {
                    int start = 0;
                    int percent, j;
                    if (map != 1)
                        start = 1;
                    percent = func_free_01F5F148(6);
                    for (j = start; j < 4; j++) {
                        float factor = percent / 100.0f;
                        LightColor color = ((HHLight *)slot->lights[j])->work->color;
                        color.r *= factor;
                        color.g *= factor;
                        color.b *= factor;
                        hhLightColorSet((HHLight *)slot->lights[j], &color.r);
                    }
                }
            }
        }
    }
}

void func_free_01F63F90(int enabled)
{
    D_free_01F8B860 = enabled;
}

void func_free_01F63FA0(int enabled)
{
    D_free_01F8B864 = enabled;
}

static inline void update_character_jobs(int cid)
{
    func_free_01F64008(cid);
    func_free_01F649A8(cid);
    func_free_01F64A48(cid);
    func_free_01F64F00(cid);
    func_free_01F65520(cid);
    func_free_01F65720(cid);
    func_free_01F65920(cid);
}

void func_free_01F63FB0(int cid)
{
    update_character_jobs(cid);
    return;
}
