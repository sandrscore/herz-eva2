#include "common.h"
#include "fvmap.h"
#ifdef EVA2_DESKTOP
#include "desktop_light.h"
#endif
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

extern int D_free_01F8BAA0[2];

/* The light that falls on people, by map, room and time of day. */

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

int func_free_01F647A0(int cid, int source, int map, Vec4 *pos, Vec4 *color)
{
    struct LightSample light;
    color->z = color->y = color->x = 1.0f;
    if (func_free_01F42B48(map) != 1) {
        map = fmCharaPrevMap(cid);
        if (func_free_01F42B48(map) == 1)
            source = map;
        else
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

/* A vector at any address. */
typedef struct { Vec4 v; } __attribute__((packed)) UnalignedVec4;

static inline void move_point_light(HHObject *node, Vec4 *pos)
{
    node->flags |= 0x440000;
    *(UnalignedVec4 *)node->pos = *(UnalignedVec4 *)pos;
}

void func_free_01F64CD8(int cid, HHObject *object, int index, int map, float weight)
{
    Vec4 position;
    float r = 0, g = 0, b = 0, power = 0;
    CharaEnv *env = func_free_01F62A88(cid);
    int i;
    if (object) {
        struct PointLightTable { LightColor colors[48][5]; } *lights = object->userparam;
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
        move_point_light(env->point_lights[index], &position);
    }
    for (i = 0; i < env->model_count; i++) {
        func_0011E7C0(env->models[i], index, weight);
        func_0011E710(env->models[i], index, env->point_lights[index], (int)env->body);
    }
}

static inline void add_direction(Vec4 *direction, Vec4 *dir)
{
    direction->x += dir->x;
    direction->y += dir->y;
    direction->z += dir->z;
    direction->w += dir->w;
}

#ifdef EVA2_DESKTOP
/* The game's main light on people hangs on the camera in every room. With enhanced lighting it comes from the room's
 * windows by day and from the ceiling otherwise, with some of the camera's left so that faces do not go dark. */
static const struct { int first, last; float x, y, z, area; } window_lights[] = {
    {1, 1, 3.45f, 1.2f, -1.62f, 3.0f},      /* Misato's living room */
    {1, 1, 3.45f, 1.2f, 0.48f, 3.0f},
    {3, 5, 3.45f, 1.2f, 5.42f, 2.9f},       /* Shinji's room */
    {6, 6, 3.56f, 1.3f, -4.28f, 2.6f},      /* Misato's */
    {10, 10, 3.0f, 1.7f, -0.1f, 6.7f},      /* offices */
    {27, 27, 3.0f, 1.7f, -0.1f, 6.7f},
    {12, 12, -2.9f, 1.7f, -0.1f, 6.7f},
    {21, 21, 3.6f, 1.7f, -2.6f, 4.8f},      /* the classroom */
    {21, 21, 3.6f, 1.7f, 1.5f, 4.8f},
    {23, 23, 2.66f, 1.3f, -3.1f, 10.0f},    /* the store */
    {23, 23, 2.66f, 1.3f, 1.2f, 10.0f},
};

static void place_main_light(int map, Vec4 *pos, Vec4 *dir, float *r, float *g, float *b)
{
    float day = (func_free_01F5CF98(map, 1) + func_free_01F5CF98(map, 2) + func_free_01F5CF98(map, 3)) / 1000.0f;
    float x = 0.0f, y = 0.0f, z = 0.0f, open = 0.0f, size, bright;
    int i;

    for (i = 0; i < (int)(sizeof(window_lights) / sizeof(window_lights[0])); i++) {
        float dx = window_lights[i].x - pos->x, dy = window_lights[i].y + 0.5f - 1.2f, dz = window_lights[i].z - pos->z;
        float far2 = dx * dx + dy * dy + dz * dz + 0.5f, far = sqrtf(far2), part;

        if (map < window_lights[i].first || map > window_lights[i].last)
            continue;
        part = window_lights[i].area * (fabsf(dx) / far * 0.8f + 0.2f) / far2;
        open += part;
        x -= dx / far * part;
        y -= dy / far * part;
        z -= dz / far * part;
    }
    size = sqrtf(dir->x * dir->x + dir->y * dir->y + dir->z * dir->z);
    if (size < 0.001f)
        return;
    if (open > 0.0f) {
        float ceiling = 1.0f - day;

        x = x / open * day;
        y = y / open * day - ceiling;
        z = z / open * day;
        bright = 1.0f + day * (func_001523F0(0.75f + open * 0.6f, 0.75f, 1.6f) - 1.0f);
    } else {
        y = -1.0f;
        bright = 1.0f;
    }
    dir->x = x + dir->x / size * 0.35f;
    dir->y = y + dir->y / size * 0.35f;
    dir->z = z + dir->z / size * 0.35f;
    *r *= bright;
    *g *= bright;
    *b *= bright;
}
#endif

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
#ifdef EVA2_DESKTOP
        if (desktop_lighting())
            place_main_light(map, &pos, &env->direction, &r, &g, &b);
#endif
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
