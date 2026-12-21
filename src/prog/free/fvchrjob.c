#include "common.h"
#include "fvmap.h"
extern struct {
    int map;
    float x0, z0, x1, z1;
} D_free_01F8B8E8[];
struct LightSample {
    float intensity, red, green, blue;
    char pad10[16];
};

struct LightList {
    int id, count;
    struct LightSample entries[1];
};

extern int D_free_01F8B860, D_free_01F8B864;
extern void (*D_free_01F8B868[])(int);
extern int D_free_01F8BAA0[2];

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

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F63A38);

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

static inline void move_marker(HHObject *marker, Vec4 *pos)
{
    marker->flags |= 0x440000;
    *(WorldPos *)marker->pos = *(WorldPos *)pos;
}

/* Blend the floor light across a doorway between two maps. */
void func_free_01F64008(int cid)
{
    Vec4 color, near_color, edge_color, other_color, pos, point;
    MapPoint side, a, b, nearest, here;
    struct BoundaryHit hit;
    CharaEnv *env = func_free_01F62A88(cid);
    int map = func_free_01F6FAE8(func_free_01F65B70(cid));
    int found = 0;

    fmCharaPosGet(cid, &pos);
    while (1) {
        int other, brighter, distance, level;
        float edge_power, other_power, near_power, facing, ratio, blend, range;
        struct MapBoundary *wall = func_free_01F6DEC0(map, &pos.x, &hit);
        move_marker(env->marker, &pos);
        env->marker_moved = 0;
        if (!wall || !wall->blended)
            break;
        a.x = wall->x0;
        a.z = wall->z0;
        b.x = wall->x1;
        b.z = wall->z1;
        if (wall->door) {
            int thing = func_free_01F492E8(wall->door);
            if (func_free_01F6A8A8(thing) == 2)
                break;
            if (func_free_01F6B1F8(thing, &a.x, &b.x))
                break;
        }
        side.x = map == wall->map ? wall->x : wall->other_x;
        side.z = map == wall->map ? wall->z : wall->other_z;
        here.x = pos.x * 100.0f;
        here.z = pos.z * 100.0f;
        if (func_free_01F6EBD8(&side, &here, &a, &b))
            map = map == wall->map ? wall->other_map : wall->map;
        other = map == wall->map ? wall->other_map : wall->map;
        point.x = (map == wall->map ? wall->x : wall->other_x) / 100.0f;
        point.z = (map == wall->map ? wall->z : wall->other_z) / 100.0f;
        if (func_free_01F64770(cid, map, &point, &near_color))
            break;
        point.x = (wall->x0 + wall->x1) / 200.0f;
        point.z = (wall->z0 + wall->z1) / 200.0f;
        if (func_free_01F64770(cid, map, &point, &edge_color))
            break;
        if (func_free_01F64770(cid, other, &point, &other_color))
            break;
        edge_power = edge_color.x * edge_color.x + edge_color.y * edge_color.y + edge_color.z * edge_color.z;
        other_power = other_color.x * other_color.x + other_color.y * other_color.y + other_color.z * other_color.z;
        brighter = other;
        if (edge_power < other_power) {
            *(WorldPos *)&edge_color = *(WorldPos *)&other_color;
            edge_power = other_power;
            brighter = map;
        }
        near_power = near_color.x * near_color.x + near_color.y * near_color.y + near_color.z * near_color.z;
        if (edge_power < near_power)
            break;
        if (map != brighter)
            break;
        side.x = map == wall->map ? wall->x : wall->other_x;
        side.z = map == wall->map ? wall->z : wall->other_z;
        distance = func_free_01F6E1F8(&side, &a, &b, &nearest);
        if (distance < hit.distance)
            break;
        if (distance * hit.distance == 0)
            break;
        {
            int wx = b.x - a.x, px = here.x - hit.point.x;
            int wz = b.z - a.z, pz = here.z - hit.point.z;
            int dot = wx * px + wz * pz;
            facing = sqrtf((float)(dot * dot) / (float)((wx * wx + wz * wz) * hit.distance));
        }
        facing = fabsf(facing);
        ratio = hit.distance;
        facing = facing * 0.5f + 0.5f;
        range = distance;
        ratio = sqrtf(ratio / range);
        blend = ratio;
        level = func_free_01F5CF98(map, 4);
        if (level < func_free_01F5CF98(other, 4)) {
            float gap, push;
            {
                int gx = here.x - hit.point.x, gz = here.z - hit.point.z;
                gap = sqrtf(gx * gx + gz * gz);
            }
            push = func_free_01F5F148(3) * (range / 100.0f - gap) / (range / 100.0f);
            point.x = ((here.x - hit.point.x) / gap * push + here.x) / 100.0f;
            point.y = 0;
            point.z = ((here.z - hit.point.z) / gap * push + here.z) / 100.0f;
            move_marker(env->marker, &point);
            env->marker_moved = 1;
            hhObjectEulerSet(env->turn_node, 0, 0, 0);
        }
        if (ratio < facing)
            blend = facing;
        color.x = edge_color.x + (near_color.x - edge_color.x) * blend;
        color.y = edge_color.y + (near_color.y - edge_color.y) * blend;
        color.z = edge_color.z + (near_color.z - edge_color.z) * blend;
        found = 1;
        break;
    }
    if (!found) {
        map = func_free_01F4D128(cid);
        func_free_01F647A0(cid, func_free_01F648B8(map, &pos), map, &pos, &color);
    }
    *(int *)&env->target.w = map;
    func_free_01F62830(cid, color.x, color.y, color.z);
}

int func_free_01F64770(int cid, int map, Vec4 *pos, Vec4 *color)
{
    return func_free_01F647A0(cid, map, map == 47 ? 23 : map, pos, color);
}

#ifdef NON_MATCHING /* The two map arguments use opposite saved registers. */
int func_free_01F647A0(int cid, int source, int map, Vec4 *pos, Vec4 *color)
{
    struct LightSample light;
    color->z = color->y = color->x = 1.0f;
    if (func_free_01F42B48(map) != 1) {
        map = source = fmCharaPrevMap(cid);
        if (func_free_01F42B48(source) != 1)
            return 1;
    }
    if (func_free_01F6CA48(map, pos, color))
        return 1;
    func_free_01F65310(cid, source, &light);
    color->x *= light.red * light.intensity;
    color->y *= light.green * light.intensity;
    color->z *= light.blue * light.intensity;
    return 0;
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F647A0);
#endif

int func_free_01F648B8(int map, Vec4 *pos)
{
    int i;
    int selected = map;
    for (i = 0; i < 22; i++) {
        if (func_free_01F590A0(map, D_free_01F8B8E8[i].map) &&
            pos->x >= D_free_01F8B8E8[i].x0 && pos->z >= D_free_01F8B8E8[i].z0 &&
            pos->x <= D_free_01F8B8E8[i].x1 && pos->z <= D_free_01F8B8E8[i].z1) {
            selected = D_free_01F8B8E8[i].map;
            break;
        }
    }
    return func_free_01F6FAE8(selected);
}

void func_free_01F649A8(int cid)
{
    Vec4 rgb;
    CharaEnv *env = func_free_01F62A88(cid);
    func_free_01F65448(env->history, 12, &rgb);
    rgb.x = func_001523F0(rgb.x, 0.0f, 1.0f);
    rgb.y = func_001523F0(rgb.y, 0.0f, 1.0f);
    rgb.z = func_001523F0(rgb.z, 0.0f, 1.0f);
    hhLightColorRGBSet((HHLight *)env->shadow, rgb.x, rgb.y, rgb.z);
}

void func_free_01F64A48(int cid)
{
    Vec4 pos;
    CharaEnv *env = func_free_01F62A88(cid);
    int map = func_free_01F648B8(*(int *)&env->target.w, &pos);
    HHObject *light;
    float scale;
    int i, missing, cursor;
    fmCharaPosGet(cid, &pos);
    light = func_free_01F5C890(map, 0, &pos);
    missing = 1;
    for (i = 0; i < 2; i++) {
        if (env->near_light[i] == light) {
            missing = 0;
            break;
        }
    }
    if (missing) {
        for (i = 0; i < 2; i++) {
            if (!env->near_light[i]) {
                env->near_light[i] = light;
                env->near_map[i] = map;
                break;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        if (light && env->near_light[i] == light) {
            env->near_weight[i] += 1.0f / 20.0f;
        } else {
            env->near_weight[i] -= 1.0f / 20.0f;
            if (env->near_weight[i] < 0)
                env->near_light[i] = NULL;
        }
        env->near_weight[i] = func_001523F0(env->near_weight[i], 0.0f, 1.0f);
    }
    cursor = env->scale_cursor;
    scale = 0;
    env->scales[cursor] = func_free_01F62BC8(cid, map);
    for (i = 0; i < 60; i++)
        scale += env->scales[cursor];
    scale /= 60.0f;
    for (i = 0; i < 2; i++)
        func_free_01F64CD8(cid, env->near_light[i], D_free_01F8BAA0[i], env->near_map[i], env->near_weight[i] * scale);
}

#ifdef NON_MATCHING /* The flag update is scheduled between the two position stores and uses other registers. */
static inline void move_point_light(HHObject *node, GimmickPos *pos)
{
    node->flags |= 0x440000;
    __builtin_memcpy(node->pos, pos, 16);
}

void func_free_01F64CD8(int cid, HHObject *object, int index, int map, float weight)
{
    Vec4 position;
    float r = 0, g = 0, b = 0, power = 0;
    CharaEnv *env = func_free_01F62A88(cid);
    int i;
    if (object) {
        struct PointLightTable { LightColor colors[48][5]; } *lights = object->userparam;
        HHObject *node;
        for (i = 0; i < 5; i++) {
            float rate = func_free_01F5CF98(map, i) / 1000.0f;
            r += lights->colors[map][i].r * rate;
            g += lights->colors[map][i].g * rate;
            b += lights->colors[map][i].b * rate;
            power += lights->colors[map][i].a * rate;
        }
        hhLightColorRGBSet(env->point_lights[index], r, g, b);
        func_00117DB0(env->point_lights[index], power);
        position = *(Vec4 *)object->pos;
        node = (HHObject *)env->point_lights[index];
        move_point_light(node, (GimmickPos *)&position);
    }
    for (i = 0; i < env->model_count; i++) {
        func_0011E7C0(env->models[i], index, weight);
        func_0011E710(env->models[i], index, env->point_lights[index], (int)env->body);
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F64CD8);
#endif

static inline void add_direction(Vec4 *direction, Vec4 *dir)
{
    direction->x += dir->x;
    direction->y += dir->y;
    direction->z += dir->z;
    direction->w += dir->w;
}

void func_free_01F64F00(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    int i;
    if (!env->fixed_light) {
        Vec4 color, pos, dir;
        float r = 0, g = 0, b = 0;
        int map, kind;
        GimmickPos *sample;

        func_001BD148(&env->direction, 0, sizeof(Vec4));
        fmCharaPosGet(cid, &pos);
        map = func_free_01F6FAE8(func_free_01F648B8(func_free_01F65B70(cid), &pos));
        for (kind = 0; kind < 5; kind++) {
            Vec4 *direction = &env->direction;
            func_free_01F65100(cid, map, kind, &dir, &color);
            r += color.x;
            g += color.y;
            b += color.z;
            add_direction(direction, &dir);
        }
        sample = &env->colors[env->color_cursor % 12];
        env->color_cursor++;
        sample->x = r;
        sample->y = g;
        sample->z = b;
        func_free_01F65448(env->colors, 12, &env->color);
    }
    hhLightDirectionSet(env->directional, &env->direction.x);
    hhLightColorSet(env->directional, &env->color.x);
    for (i = 0; i < env->model_count; i++)
        func_0011E130(env->models[i], 2, env->directional);
}

struct DirectionalSample {
    float r, g, b, intensity;
    float x, y, z;
    int relative;
};

void func_free_01F65100(int cid, int map, int kind, Vec4 *dir, Vec4 *color)
{
    Vec4 angles;
    struct DirectionalSample *light = func_free_01F6D630(cid, map, kind);
    int level;
    float weight;
    if (!light) {
        func_001BD148(dir, 0, sizeof(*dir));
        func_001BD148(color, 0, sizeof(*color));
        return;
    }
    level = func_free_01F5CF98(map, kind);
    if (level > 0) {
        dir->x = light->x;
        dir->y = light->y;
        dir->z = light->z;
        switch (light->relative) {
        case 1:
            func_free_01F58870(dir, -fmCharaRotGet(cid));
            break;
        case 2:
            if (func_free_01F5A790(&angles, NULL)) {
                func_free_01F58910(dir, -rad2ang(angles.x));
                func_free_01F58870(dir, -rad2ang(angles.y));
            }
            break;
        }
    } else {
        dir->x = dir->y = dir->z = 0;
    }
    weight = level / 1000.0f;
    color->x = light->r * weight;
    color->y = light->g * weight;
    color->z = light->b * weight;
    dir->x *= weight;
    dir->y *= weight;
    dir->z *= weight;
    dir->w *= weight;
}

void func_free_01F65310(int cid, int map, LightSample *out)
{
    int i;
    out->intensity = 0.0f;
    out->red = 0.0f;
    out->green = 0.0f;
    out->blue = 0.0f;
    for (i = 0; i < 5; i++) {
        struct LightList *list = func_free_01F6D5E8(cid, i);
        if (list && map > 0 && map <= list->count) {
            float weight = func_free_01F5CF98(map, i) / 1000.0f;
            out->red += list->entries[map - 1].red * weight;
            out->green += list->entries[map - 1].green * weight;
            out->blue += list->entries[map - 1].blue * weight;
            out->intensity += list->entries[map - 1].intensity * weight;
        }
    }
}

void func_free_01F65448(GimmickPos *samples, int count, Vec4 *rgb)
{
    int i;
    func_001BD148(rgb, 0, sizeof(*rgb));
    for (i = 0; i < count; i++) {
        rgb->x += samples[i].x;
        rgb->y += samples[i].y;
        rgb->z += samples[i].z;
    }
    rgb->x /= count;
    rgb->y /= count;
    rgb->z /= count;
}

void func_free_01F65520(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    HHLight *light;
    float color[4];
    int slot, count, frame, i;

    if (fcAIStateActionGet(cid) != 0x248) {
        env->light_weight = 0.0f;
        return;
    }
    slot = func_free_01F65B18(cid);
    if (slot < 0)
        return;
    light = func_free_01F69490(6);
    if (!light)
        return;
    count = func_free_01F6A968(6);
    if (count <= 0)
        return;
    frame = func_free_01F6A998(6);
    if (frame < 0)
        return;
    frame >>= 16;
    if (func_free_01F6A8A8(6) == 2 && func_free_01F6A8D8(6) == 1) {
        frame++;
        if (frame == count && env->light_weight < 0.5f)
            frame = 0;
    }
    env->light_weight = (float)frame / count;
    color[0] = func_free_01F5F148(11) / 1000.0f;
    color[1] = func_free_01F5F148(12) / 1000.0f;
    color[2] = func_free_01F5F148(13) / 1000.0f;
    hhLightColorSet(light, color);
    func_00117DB0(light, 10.0f);
    for (i = 0; i < env->model_count; i++) {
        func_0011E7C0(env->models[i], slot, env->light_weight);
        func_0011E710(env->models[i], slot, light, (int)env->body);
    }
}

void func_free_01F65720(int cid)
{
    CharaEnv *env;
    HHLight *light;
    float color[4], power;
    int r, g, b, i;
    int slot = func_free_01F65B18(cid);
    if (slot < 0)
        return;
    light = func_free_01F69490(5);
    if (!light)
        return;
    switch (func_free_01F6A8A8(5)) {
    case 1:
        r = 22;
        g = 23;
        b = 24;
        if (func_free_01F6A8D8(5) != 3)
            light = NULL;
        break;
    case 3:
        r = 25;
        g = 26;
        b = 27;
        break;
    case 4:
        r = 19;
        g = 20;
        b = 21;
        break;
    default:
        return;
    }
    color[0] = func_free_01F5F148(r) / 1000.0f;
    color[1] = func_free_01F5F148(g) / 1000.0f;
    color[2] = func_free_01F5F148(b) / 1000.0f;
    power = func_free_01F6D6D8(7) / 1000.0f;
    if (light) {
        hhLightColorSet(light, color);
        func_00117DB0(light, power);
    }
    env = func_free_01F62A88(cid);
    for (i = 0; i < env->model_count; i++) {
        func_0011E7C0(env->models[i], slot, 1.0f);
        func_0011E710(env->models[i], slot, light, (int)env->body);
    }
}

extern struct { int map, id; } D_free_01F8BAA8[];

void func_free_01F65920(int cid)
{
    CharaEnv *env;
    HHLight *light;
    float color[4], power;
    int id = -1;
    int i, slot;
    int map = func_free_01F6FAE8(func_free_01F4D128(cid));
    for (i = 0; i < 3; i++) {
        if (D_free_01F8BAA8[i].map == map) {
            id = D_free_01F8BAA8[i].id;
            break;
        }
    }
    if (id < 0)
        return;
    slot = func_free_01F65B18(cid);
    if (slot < 0)
        return;
    light = func_free_01F69490(id);
    if (!light || func_free_01F6A8A8(id) != 1)
        return;
    color[0] = func_free_01F5F148(28) / 1000.0f;
    color[1] = func_free_01F5F148(29) / 1000.0f;
    color[2] = func_free_01F5F148(30) / 1000.0f;
    power = func_free_01F6D6D8(8) / 1000.0f;
    hhLightColorSet(light, color);
    func_00117DB0(light, power);
    env = func_free_01F62A88(cid);
    for (i = 0; i < env->model_count; i++) {
        func_0011E7C0(env->models[i], slot, 1.0f);
        func_0011E710(env->models[i], slot, light, (int)env->body);
    }
}

int func_free_01F65B18(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    int i;

    for (i = 0; i < 2; i++)
        if (!env->near_light[i])
            return i;
    return -1;
}

int func_free_01F65B70(int cid)
{
    int map = func_free_01F4D128(cid);
    if (func_free_01F42B48(map) != 1)
        map = fmCharaPrevMap(cid);
    return map;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB22E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB22E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB22F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB22F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB2300);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB2308);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB2310);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB2318);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB231C);
