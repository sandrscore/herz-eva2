#include "common.h"
#include "fmmap.h"
#ifdef EVA2_DESKTOP
#include "desktop_light.h"
extern int D_003846C4, D_003176E0;       /* gmsave.c: frames for a minute, and of this one */
#endif

/* Each map has one ambient light and three directional lights. */
struct MapLights {
    int count;
    unsigned char mode;
    char pad5[3];
    HHObject *task;
    HHObject *object[64];
    HHLight *ambient[48];
    HHLight *directional[48][3];
    int on[48];
    int level[48];
};

struct LightEdit {
    HHLight *light;
    LightColor *color;
};

extern float func_001B5360(float x);                                 /* asinf */
extern struct MapLights D_free_01FD94C8;
extern unsigned char D_free_01FD94CC;
extern HHLight *D_free_01FD95D4[], *D_free_01FD9694[][3];
extern int D_free_01FD98D4[], D_free_01FD9994[];
extern HHObject *D_free_01FD9A58;
extern int D_free_01F8AED0[8][2], D_free_01F8AF10[];

static inline void map_light_set_callback(HHObject *self, void (*callback)(HHObject *, void *, int, int))
{
    if (self->note_func)
        func_001433A8("[警告] イベント処理コールバックを上書きします。\n");
    self->note_func = callback;
    self->notemask |= 2;
}

#define SET_LIGHT_COMPONENT(edit, component, value) do { \
    *(edit)->color = (edit)->light->work->color; \
    (edit)->color->component = (value) / 1000.0f; \
    hhLightColorSet((edit)->light, &(edit)->color->r); \
} while (0)

void func_free_01F5BD68(void)
{
    int i, j, cid;
    LightColor color;
    Vec4 dir;

    D_free_01FD94C8.count = 0;
    for (j = 1; j < 48; j++) {
        color.r = 0;
        color.g = 0;
        color.b = 0;
        D_free_01FD94C8.ambient[j] = func_00117E70();
        hhLightColorSet(D_free_01FD94C8.ambient[j], &color.r);
    }
    D_free_01FD94C8.directional[0][0] = NULL;
    D_free_01FD94C8.directional[0][1] = NULL;
    D_free_01FD94C8.directional[0][2] = NULL;
    for (i = 1; i < 48; i++) {
        for (j = 0; j < 3; j++) {
            D_free_01FD94C8.directional[i][j] = func_00117E70();
            color.r = 0;
            color.g = 0;
            color.b = 0;
            color.a = 1.0f;
            dir.x = 0;
            dir.y = 0;
            dir.z = 0;
            hhLightColorSet(D_free_01FD94C8.directional[i][j], &color.r);
            func_00117DB0(D_free_01FD94C8.directional[i][j], 0);
            hhLightDirectionSet(D_free_01FD94C8.directional[i][j], &dir.x);
        }
    }
    D_free_01FD94C8.task = func_001171F8(func_free_01F5C968, NULL, NULL);
    func_free_01F5C578(1);
    for (i = 1; i < 48; i++)
        D_free_01FD94C8.on[i] = 0;
    if (func_free_01F6D6D8(4) > 0) {
        for (cid = PID_BEGIN; cid < PID_MAX; cid++) {
            i = func_free_01F4D128(cid);
            if (i >= 3)
                continue;
            if (i <= 0)
                continue;
            func_free_01F5C4C8(i, 1);
        }
    }
}

void func_free_01F5BF48(void)
{
    int i, j;
#ifdef EVA2_DESKTOP
    static const float none[5];
    desktop_light_room(0, 0, none);
#endif
    if (D_free_01FD94C8.task) {
        func_001172A0(D_free_01FD94C8.task);
        D_free_01FD94C8.task = NULL;
    }
    for (j = 0; j < 48; j++) {
        if (D_free_01FD94C8.ambient[j])
            hhObjectDestroy((HHObject *)D_free_01FD94C8.ambient[j]);
    }
    for (i = 1; i < 48; i++)
        for (j = 0; j < 3; j++)
            hhObjectDestroy((HHObject *)D_free_01FD94C8.directional[i][j]);
}

void func_free_01F5C018(void)
{
    int i;
    D_free_01FD94C8.count = 0;
    for (i = 63; i >= 0; i--)
        D_free_01FD94C8.object[i] = NULL;
}

typedef struct MapLightEntry {
    float r, g, b, power;
    char pad10[0x40];
} MapLightEntry;

void func_free_01F5C058(void)
{
    int i, map = func_free_01F59880();
    for (i = 0; i < 64; i++) {
        HHObject *object = D_free_01FD94C8.object[i];
        if (object && object->userparam) {
            MapLightEntry *entry = (MapLightEntry *)object->userparam + map;
            LightColor color;
            color.r = entry->r;
            color.g = entry->g;
            color.b = entry->b;
            color.a = 1;
            hhLightColorSet((HHLight *)object, &color.r);
            func_00117DB0((HHLight *)object, entry->power);
        }
    }
}

struct PointLights {
    LightColor colors[32][5];       /* by map */
};

static inline LightColor *point_light(struct PointLights *lights, int map, int index)
{
    return &lights->colors[map][index];
}

static inline void set_point_light(struct PointLights *lights, int map, int index, const LightColor *color)
{
    lights->colors[map][index] = *color;
}

extern const LightColor D_free_01FB0E90, D_free_01FB0EA0, D_free_01FB0EB0;

void func_free_01F5C120(HHObject *object, int kind, short *value)
{
    struct PointLights *lights = object->userparam;
    int map;
    if (!lights) {
        lights = func_0014A740(sizeof(*lights), 1);
        object->userparam = lights;
        map_light_set_callback(object, func_free_01F5C390);
    }
    if (kind != 12)
        return;
    map = *value++;
    *point_light(lights, map, *value) = *(LightColor *)(value + 1);
    if (map == 14) {
        set_point_light(lights, 14, 0, &D_free_01FB0E90);
        set_point_light(lights, 14, 1, &D_free_01FB0EA0);
        set_point_light(lights, 14, 2, &D_free_01FB0EB0);
        set_point_light(lights, 14, 3, &D_free_01FB0E90);
        set_point_light(lights, 14, 4, &D_free_01FB0EB0);
    }
    if (map == 15) {
        set_point_light(lights, 14, 0, &D_free_01FB0E90);
        set_point_light(lights, 14, 1, &D_free_01FB0EA0);
        set_point_light(lights, 14, 2, &D_free_01FB0EB0);
        set_point_light(lights, 14, 3, &D_free_01FB0E90);
        set_point_light(lights, 14, 4, &D_free_01FB0EB0);
    }
}

void func_free_01F5C390(HHObject *self, void *param, int mask, int arg)
{
    if (mask != 2)
        return;
    if (self->userparam)
        func_0014A530(self->userparam);
}

void func_free_01F5C3C0(HHObject *self, int id)
{
    D_free_01FD94C8.object[D_free_01FD94C8.count++] = self;
    if (!self->userparam) {
        self->userparam = func_0014A740(0xA00, 1);
        map_light_set_callback(self, func_free_01F5C390);
    }
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB0E90);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB0EA0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB0EB0);

HHObject *func_free_01F5C450(int index)
{
    if (index < 0 || index >= D_free_01FD94C8.count)
        func_001051D0("fvmaplgt.c", 0x16D, "index >= 0 && index < _env.DirchrNum");
    return D_free_01FD94C8.object[index];
}

void func_free_01F5C4C8(int map, int on)
{
    int i;

    D_free_01FD94C8.on[map] = on;
    for (i = 0; i < 8; i++)
        if (D_free_01F8AED0[i][0] == map)
            D_free_01FD94C8.on[D_free_01F8AED0[i][1]] = on;
}

int func_free_01F5C528(int map)
{
    return D_free_01FD98D4[map];
}

void func_free_01F5C540(void)
{
    int i;

    for (i = 47; i >= 0; i--)
        D_free_01FD94C8.on[i] = 0;
}

void func_free_01F5C578(int mode)
{
    D_free_01FD94CC = mode;
}

static inline void apply_current_ambient(HHObject *model)
{
    func_free_01F5C5B8(model, func_free_01F59880());
}

void func_free_01F5C588(HHObject *model)
{
    apply_current_ambient(model);
    return;
}

static inline void apply_map_ambient(HHObject *model, int map)
{
    map = func_free_01F5D0C8(func_free_01F6FAE8(map));
    func_0011E130((HHModel *)model, 3, D_free_01FD95D4[map]);
}

void func_free_01F5C5B8(HHObject *model, int map)
{
    apply_map_ambient(model, map);
    return;
}

static inline void read_current_ambient(float *r, float *g, float *b)
{
    func_free_01F5C658(func_free_01F59880(), r, g, b);
}

void func_free_01F5C608(float *r, float *g, float *b)
{
    read_current_ambient(r, g, b);
    return;
}

void func_free_01F5C658(int map, float *r, float *g, float *b)
{
    LightColor color = D_free_01FD95D4[map]->work->color;

    *r = color.r;
    *g = color.g;
    *b = color.b;
}

void func_free_01F5C6B0(HHLight *light, int map)
{
    LightColor color;

    if (map == 15)
        map = 14;
    color = D_free_01FD95D4[map]->work->color;
    hhLightColorSet(light, &color.r);
}

static inline void apply_current_directional(HHObject *model)
{
    func_free_01F5C740(model, func_free_01F59880());
}

void func_free_01F5C710(HHObject *model)
{
    apply_current_directional(model);
    return;
}

static inline void apply_map_directional(HHObject *model, int map)
{
    map = func_free_01F5D0C8(func_free_01F6FAE8(map));
    func_0011E130((HHModel *)model, 0, D_free_01FD94C8.directional[map][0]);
    func_0011E130((HHModel *)model, 1, D_free_01FD94C8.directional[map][1]);
    func_0011E130((HHModel *)model, 2, D_free_01FD94C8.directional[map][2]);
}

void func_free_01F5C740(HHObject *model, int map)
{
    apply_map_directional(model, map);
    return;
}

void func_free_01F5C7D8(HHLight *light, int map, int index)
{
    LightColor color = D_free_01FD9694[map][index]->work->color;
    float dir[4], power;

    func_00117CD8(D_free_01FD9694[map][index], dir);
    power = D_free_01FD9694[map][index]->work->power;
    hhLightColorSet(light, &color.r);
    hhLightDirectionSet(light, dir);
    func_00117DB0(light, power);
}

HHObject *func_free_01F5C890(int map, int index, Vec4 *pos)
{
#ifdef EVA2_DESKTOP
    /* The game never sets this. Any fixed value picks the first lit light, as on the PS2. */
    Vec4 origin = {0}, d;
#else
    Vec4 origin, d;
#endif
    HHObject *nearest = NULL;
    float best = 6.8056469327705772e+38f;
    int i;
    for (i = 0; i < D_free_01FD94C8.count; i++) {
        HHObject *object = D_free_01FD94C8.object[i];
        struct PointLightTable { LightColor colors[48][5]; } *lights;
        float distance;
        if (!object)
            continue;
        lights = object->userparam;
        if (!lights)
            continue;
        if (lights->colors[map][index].a <= 0.0f)
            continue;
        d.x = pos->x - origin.x;
        d.y = pos->y - origin.y;
        d.z = pos->z - origin.z;
        distance = d.x * d.x + d.y * d.y + d.z * d.z;
        if (distance < best) {
            best = distance;
            nearest = object;
        }
    }
    return nearest;
}

static inline void update_lights(void)
{
    func_0012E410("Free3DUpdate");
    func_free_01F5C9B8();
    func_free_01F5CA40();
    func_free_01F5CBA8();
    func_0012E5E0("Free3DUpdate");
}

#ifdef EVA2_DESKTOP
/* The sun follows the game's clock and its own times of day. The clock goes on once a second or so, but the sun
 * moves with every frame. The levels go by minutes too, so they follow evenly, unless the room or the time is another. */
static void send_sun(void)
{
    int map = func_free_01F59880(), i;
    float part = (float)D_003176E0 / (D_003846C4 + 1), minute = func_0015AF80() + (part < 1.0f ? part : 1.0f);
    static float level[5], last;
    static int was;

    for (i = 0; i < 5; i++) {
        float now = map > 0 ? func_free_01F5CF98(map, i) / 1000.0f : 0.0f;

        level[i] = map != was || minute < last || minute > last + 1.5f ? now : level[i] + (now - level[i]) * 0.05f;
    }
    was = map;
    last = minute;
    desktop_light_room(map > 0 ? map : 0, minute, level);
}
#endif

void func_free_01F5C968(HHObject *self, void *work)
{
    update_lights();
#ifdef EVA2_DESKTOP
    send_sun();
#endif
    return;
}

void func_free_01F5C9B8(void)
{
    int i;

    for (i = 1; i < 48; i++) {
        int delta = D_free_01FD94C8.on[i] ? 66 : -66;

        D_free_01FD94C8.level[i] += delta;
        D_free_01FD94C8.level[i] = func_001523D8(D_free_01FD94C8.level[i], 0, 1000);
    }
}

void func_free_01F5CA40(void)
{
    signed char maps[48];
    int current = func_free_01F59880();
    int i, count;
    if (current < 0)
        return;
    count = func_free_01F58FD0(current, maps, 48);
    for (i = 0; i < count; i++) {
        HHLight *light = D_free_01FD94C8.ambient[func_free_01F5D0C8(maps[i])];
        if (light) {
            float r = 0, g = 0, b = 0;
            int j;
            int map = func_free_01F5D068(maps[i]);
            for (j = 0; j < 5; j++) {
                LightColor *color = func_free_01F6D570(map, j);
                float weight = func_free_01F5CF98(map, j) / 1000.0f;
                r += color->r * weight;
                g += color->g * weight;
                b += color->b * weight;
            }
            hhLightColorRGBSet(light, r, g, b);
        }
    }
}

struct MapLightSet {
    LightColor ambient;
    struct {
        LightColor color;
        WorldPos direction;
    } source[3];
};

static inline void vec_normalize(float *out, float *in)
{
    sceVu0Normalize(out, in);
}

void func_free_01F5CBA8(void)
{
    signed char maps[48];
    int current = func_free_01F59880();
    float dir[4];
    int count, i;
    if (current < 0)
        return;
    count = func_free_01F58FD0(current, maps, 48);
    for (i = 0; i < count; i++) {
        int j;
        for (j = 0; j < 3; j++) {
            HHLight *light = D_free_01FD94C8.directional[func_free_01F5D0C8(maps[i])][j];
            if (light) {
                float r = 0, g = 0, b = 0, power;
                int k;
                int map = func_free_01F5D068(maps[i]);
                dir[2] = dir[1] = dir[0] = 0;
                for (k = 0; k < 5; k++) {
                    struct MapLightSet *table = func_free_01F6D570(map, k);
                    float weight = func_free_01F5CF98(map, k);
                    r += table->source[j].color.r * weight / 1000.0f;
                    g += table->source[j].color.g * weight / 1000.0f;
                    b += table->source[j].color.b * weight / 1000.0f;
                    dir[0] += table->source[j].direction.x * weight / 1000.0f;
                    dir[1] += table->source[j].direction.y * weight / 1000.0f;
                    dir[2] += table->source[j].direction.z * weight / 1000.0f;
                    power = table->source[j].color.a * weight / 1000.0f;
                }
                vec_normalize(dir, dir);
                hhLightDirectionSet(light, dir);
                hhLightColorRGBSet(light, r, g, b);
                func_00117DB0(light, power);
            }
        }
    }
}

void func_free_01F5CE40(void)
{
    signed char maps[48];
    Vec4 dir, angles;
    int current, i, count;
    if (!func_free_01F5A790(&angles, NULL))
        return;
    current = func_free_01F59880();
    if (current < 0)
        return;
    count = func_free_01F58FD0(current, maps, 48);
    for (i = 0; i < count; i++) {
        HHLight *light = D_free_01FD94C8.directional[func_free_01F5D0C8(maps[i]) + 1][0];
        if (light) {
            func_00117CD8(light, &dir.x);
            func_free_01F58910(&dir, -rad2ang(angles.x));
            func_free_01F58870(&dir, -rad2ang(angles.y));
            hhLightDirectionSet(light, &dir.x);
        }
    }
}

int func_free_01F5CF98(int map, int kind)
{
    int level;

    if (D_free_01F8AF10[map])
        return kind == 4 ? 1000 : 0;
    level = func_free_01F6D6D8(kind);
    if (kind == 0)
        level = level * (1000 - D_free_01FD9994[map]) / 1000;
    if (kind == 4)
        level = level * D_free_01FD9994[map] / 1000;
    return level;
}

int func_free_01F5D068(int map)
{
    if (map == 35) {
        int current = func_free_01F59880();

        switch (current) {
        case 3:
        case 4:
        case 5:
            map = 37;
            break;
        case 6:
            map = 36;
            break;
        }
    }
    return func_free_01F5D0C8(map);
}

int func_free_01F5D0C8(int map)
{
    switch (map) {
    case 15:
        map = 14;
        break;
    case 27:
        map = 10;
        break;
    case 44:
        map = 45;
        break;
    }
    return map;
}

struct MapLightMarker {
    HHObject **objects;
    HHObject *marker;
};

static inline void draw_light_marker(int index, struct MapLightMarker *view)
{
    short v[6];
    Vec4 pos;
    int x, z;
    func_0012B458(view->marker);
    func_0012B7A0(view->marker);
    pos = *(Vec4 *)view->objects[index]->pos;
    x = pos.x * 100.0f;
    z = pos.z * 100.0f;
    v[0] = x;
    v[1] = z;
    v[2] = x - 50;
    v[3] = z - 50;
    v[4] = x + 50;
    v[5] = z - 50;
    hhPrimAddFTri(view->marker, v, 0x800000FF);
    func_0012B4A8(view->marker);
}

void func_free_01F5D110(int index, struct MapLightMarker *view)
{
    draw_light_marker(index, view);
    return;
}

void func_free_01F5D1D8(int value, LightEdit *edit)
{
    SET_LIGHT_COMPONENT(edit, r, value);
}

void func_free_01F5D240(int value, LightEdit *edit)
{
    SET_LIGHT_COMPONENT(edit, g, value);
}

void func_free_01F5D2A8(int value, LightEdit *edit)
{
    SET_LIGHT_COMPONENT(edit, b, value);
}

static inline void set_light_power(int value, LightEdit *edit)
{
    func_00117DB0(edit->light, value / 1000.0f);
}

void func_free_01F5D310(int value, LightEdit *edit)
{
    set_light_power(value, edit);
    return;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB0F10);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB0F18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB0F20);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB0F28);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB0F30);

static inline int light_level(float value)
{
    return -floorf(-(value * 1000.0f));
}

static inline void light_color_get(HHLight *light, LightColor *out)
{
    *out = light->work->color;
}

static inline void color_get(LightColor *in, LightColor *out)
{
    *out = *in;
}

void func_free_01F5D350(HHLight *light, LightColor *color)
{
    LightEdit edit;
    LightColor current, unset;
    float power;
    int win, editor;
    edit.light = light;
    edit.color = color ? color : &unset;
    light_color_get(light, &current);
    if (edit.color)
        color_get(edit.color, &current);
    power = light->work->power;
    win = func_0014C5D0(10, 50, 5, 1, -1);
    func_0014C6B0(win, "赤　  %4d", light_level(current.r));
    editor = func_0014F398(100, 100);
    func_0014F5E8(editor, 0);
    func_0014F610(editor, 1000);
    func_0014F638(editor, light_level(current.r));
    func_0014F730(editor, (void (*)(int, void *))func_free_01F5D1D8, &edit);
    func_0014F758(editor);
    func_0014F500(editor);
    func_0014C760(win);
    func_0014C6B0(win, "緑　  %4d", light_level(current.g));
    editor = func_0014F398(100, 100);
    func_0014F5E8(editor, 0);
    func_0014F610(editor, 1000);
    func_0014F638(editor, light_level(current.g));
    func_0014F730(editor, (void (*)(int, void *))func_free_01F5D240, &edit);
    func_0014F758(editor);
    func_0014F500(editor);
    func_0014C760(win);
    func_0014C6B0(win, "青　  %4d", light_level(current.b));
    editor = func_0014F398(100, 100);
    func_0014F5E8(editor, 0);
    func_0014F610(editor, 1000);
    func_0014F638(editor, light_level(current.b));
    func_0014F730(editor, (void (*)(int, void *))func_free_01F5D2A8, &edit);
    func_0014F758(editor);
    func_0014F500(editor);
    func_0014C760(win);
    func_0014C6B0(win, "距離 %5d", light_level(power));
    editor = func_0014F398(100, 100);
    func_0014F5E8(editor, 0);
    func_0014F610(editor, 99999);
    func_0014F638(editor, light_level(power));
    func_0014F730(editor, (void (*)(int, void *))func_free_01F5D310, &edit);
    func_0014F758(editor);
    func_0014F500(editor);
    func_0014C610(win);
}

void func_free_01F5D698(HHLight *light)
{
    func_free_01F5D350(light, NULL);
}

extern const char *D_free_01F8AFD8[];
extern int D_free_01F8AFF0;
extern struct MapArchive {
    const char *archive;
    char pad4[28];
} D_free_01F8A798[48];

typedef struct ColorPoint {
    short x, z;
    unsigned char r, g, b, a;
} ColorPoint;

static inline float point_distance(Vec4 *a, Vec4 *b)
{
    Vec4 d;
    d.x = a->x - b->x;
    d.y = a->y - b->y;
    d.z = a->z - b->z;
    return sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
}

static inline void place_overlay(HHObject *self)
{
    self->pos[0] = 256.0f;
    self->pos[1] = 204.0f;
    self->flags |= 0x440000;
    self->scale[0] = self->scale[1] = self->scale[2] = 0.25f;
    self->flags = (self->flags & ~0x200000) |
        ((self->scale[0] != 1.0f || self->scale[1] != 1.0f || self->scale[2] != 1.0f) << 21);
}

/* Shows the map's point lights over its floor plan and edits their colours. */
void func_free_01F5D6B0(HHObject **objects, int count)
{
    struct {
        HHObject **objects;
        HHObject *marker;
        int choice;
    } view;
    MapMesh mesh;
    struct { short x, z; } v[3];
    Vec4 pos, center;
    LightColor color;
    HHObject *plan;
    int i, win, map, kind;
    struct PointLights *lights;
    float power;

    if (!count)
        return;
    while ((kind = func_0015B628(D_free_01F8AFD8, 100, 100, D_free_01F8AFF0)) >= 0) {
        int nearest;
        float closest;
        D_free_01F8AFF0 = kind;
        map = func_free_01F59880();
        plan = hhPrimCreate(10);
        func_001213D8(plan, 1);
        place_overlay(plan);
        view.marker = hhPrimCreate(9);
        func_001213D8(view.marker, 1);
        place_overlay(view.marker);
        func_0012B7A0(plan);
        for (i = 0; i < 48; i++) {
            int j, k;
            if (!D_free_01F8A798[i].archive || func_001BE594(D_free_01F8A798[map].archive, D_free_01F8A798[i].archive))
                continue;
            if (func_free_01F42B48(i) != 1)
                continue;
            if (func_free_01F6C8B0(i, &mesh))
                continue;
            for (j = 0; j < mesh.count; j++) {
                for (k = 0; k < 3; k++) {
                    v[k].x = ((ColorPoint *)mesh.pt)[mesh.tri[j].pt[k]].x;
                    v[k].z = ((ColorPoint *)mesh.pt)[mesh.tri[j].pt[k]].z;
                }
                hhPrimAddFTri(plan, &v[0].x, 0x40605050);
            }
        }
        func_free_01F62A88(func_00159D20());
        for (i = 0; i < count; i++) {
            HHObject *object = objects[i];
            int size = 40, x, z;
            unsigned int shade = 0x60FF0000;
            if (!(((HHLight *)object)->work->power > 0)) {
                size = 30;
                shade = 0x60000000;
            }
            pos = *(Vec4 *)object->pos;
            x = pos.x * 100.0f;
            z = pos.z * 100.0f;
            v[0].x = x;
            v[0].z = z;
            v[1].x = x - size;
            v[1].z = z - size;
            v[2].x = x + size;
            v[2].z = z - size;
            hhPrimAddFTri(plan, &v[0].x, shade);
        }
        nearest = 0;
        func_free_01F65C58(func_00159D20(), &center);
        {
            int x = center.x * 100.0f, z = center.z * 100.0f;
            v[0].x = x;
            v[0].z = z;
            v[1].x = x - 10;
            v[1].z = z + 10;
            v[2].x = x + 10;
            v[2].z = z + 10;
            hhPrimAddFTri(plan, &v[0].x, 0x5000FFFF);
        }
        func_0012B4A8(plan);
        closest = 6.8056469327705772e+38f;
        for (i = 0; i < count; i++) {
            HHObject *object = objects[i];
            pos = *(Vec4 *)object->pos;
            if (((HHLight *)object)->work->power > 0 && point_distance(&pos, &center) < closest) {
                closest = point_distance(&pos, &center);
                nearest = i;
            }
        }
        view.objects = objects;
        view.choice = nearest;
        for (;;) {
            win = func_0014DAB0(10, 50, 17, 1, -1);
            func_0014E2B0(win, (void (*)(int, void *))func_free_01F5D110, &view);
            closest = 6.8056469327705772e+38f;
            for (i = 0; i < count; i++) {
                lights = objects[i]->userparam;
                func_001433A8("Light %3d/%3d - %p %p <%f, %f, %f>\n", i, count, objects[i], lights,
                              lights->colors[map][D_free_01F8AFF0].r, lights->colors[map][D_free_01F8AFF0].g,
                              lights->colors[map][D_free_01F8AFF0].b);
                color.r = lights->colors[map][D_free_01F8AFF0].r;
                color.g = lights->colors[map][D_free_01F8AFF0].g;
                color.b = lights->colors[map][D_free_01F8AFF0].b;
                power = lights->colors[map][D_free_01F8AFF0].a;
                hhLightColorSet((HHLight *)objects[i], &color.r);
                func_00117DB0((HHLight *)objects[i], lights->colors[map][D_free_01F8AFF0].a);
                func_0014DD50(win, "%2d：色 %4d,%4d,%4d 強度 %6d\n", i, light_level(color.r), light_level(color.g),
                              light_level(color.b), light_level(power));
                pos = *(Vec4 *)objects[i]->pos;
                if (point_distance(&pos, &center) < closest)
                    closest = point_distance(&pos, &center);
            }
            i = 0;
            view.choice = func_0014DDF8(win, view.choice);
            func_0014DC50(win);
            if (view.choice < 0)
                break;
            lights = objects[view.choice]->userparam;
            color.r = lights->colors[map][D_free_01F8AFF0].r;
            color.g = lights->colors[map][D_free_01F8AFF0].g;
            color.b = lights->colors[map][D_free_01F8AFF0].b;
            func_free_01F5D350((HHLight *)objects[view.choice], &color);
            lights->colors[map][D_free_01F8AFF0].r = color.r;
            lights->colors[map][D_free_01F8AFF0].g = color.g;
            lights->colors[map][D_free_01F8AFF0].b = color.b;
            lights->colors[map][D_free_01F8AFF0].a = ((HHLight *)objects[view.choice])->work->power;
        }
        for (; i < 64; i++) {
            HHObject *object = D_free_01FD94C8.object[i];
            if (!object)
                continue;
            lights = object->userparam;
            if (!lights)
                continue;
            color = ((HHLight *)object)->work->color;
            power = ((HHLight *)object)->work->power;
            lights->colors[map][D_free_01F8AFF0].r = color.r;
            lights->colors[map][D_free_01F8AFF0].g = color.g;
            lights->colors[map][D_free_01F8AFF0].b = color.b;
            lights->colors[map][D_free_01F8AFF0].a = power;
        }
        hhObjectDestroy(plan);
        hhObjectDestroy(view.marker);
    }
}

void func_free_01F5E060(void)
{
    func_free_01F5D6B0(D_free_01FD94C8.object, D_free_01FD94C8.count);
}

void func_free_01F5E080(int value, float *out)
{
    *out = value / 1000.0f;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB0FC8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB0FE0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1000);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1020);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1040);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1050);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1060);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1078);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1088);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1098);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB10A8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB10B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB10C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB10D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB10E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB10F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1108);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1118);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1128);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1140);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1150);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1168);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1180);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1198);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB11B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB11C8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB11D8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB11F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1200);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1218);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1228);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1240);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1258);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1270);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1288);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB12A0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB12B8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB12D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB12E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB12F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB12F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1300);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1308);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1310);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1318);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1320);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvmaplgt", D_free_01FB1330);

extern const char *D_free_01F8AFD8[], *D_free_01F8AFF8[], *D_free_01F8B098[], *D_free_01F8B0A8[], *D_free_01F8B0B8[];
extern int D_free_01F8B0C4;

/* Number editor parameters (fcimfunc.c). */
struct GmNumParam {
    int max;
    int value;
    int x, y;
    void (*func)(int value, float *arg);
    float *arg;
};

/* Edits the colours and directions of a map's directional lights. */
void func_free_01F5E0A8(void)
{
    Vec4 angles;
    GmNumParam num;
    int value;
    struct MapLightSet *set;
    int i, choice;

    value = func_0015B628(D_free_01F8AFF8, 50, 50, D_free_01F8B0C4);
    if (value <= 0)
        return;
    D_free_01F8B0C4 = value;
    for (i = 0; i < 3; i++) {
        if (D_free_01FD94C8.directional[D_free_01F8B0C4])
            break;
    }
    if (i == 3)
        return;
    for (;;) {
        int kind = func_0015B610(D_free_01F8AFD8, 100, 100);
        if (kind < 0)
            return;
        choice = 0;
        set = func_free_01F6D570(D_free_01F8B0C4, kind);
        for (;;) {
            HHLight *light;
            float *axes;
            char *text, *p;
            int win = func_0014DAB0(10, 50, 14, 3, -1);
            for (i = 0; i < 3; i++)
                func_0014DD50(win, "%2d：色 %4d,%4d,%4d\n", i, light_level(set->source[i].color.r),
                              light_level(set->source[i].color.g), light_level(set->source[i].color.b));
            choice = func_0014DDF8(win, choice);
            func_0014DC50(win);
            if (choice < 0)
                break;
            light = D_free_01FD94C8.directional[D_free_01F8B0C4][choice];
            if (!light)
                continue;
            win = func_0014C5D0(50, 50, 15, 1, -1);
            axes = &set->source[choice].color.r;
            for (i = 0; i < 3; i++) {
                int editor, result;
                func_0014C760(win);
                func_0014C6B0(win, "%sの補正設定(%d,%d,%d)", D_free_01F8B098[i], light_level(set->source[choice].color.r),
                              light_level(set->source[choice].color.g), light_level(set->source[choice].color.b));
                editor = func_0014F398(100, 100);
                func_0014F5E8(editor, 0);
                func_0014F610(editor, 1000);
                func_0014F638(editor, light_level(axes[i]));
                func_0014F730(editor, (void (*)(int, void *))func_free_01F5E080, &axes[i]);
                result = func_0014F758(editor);
                func_0014F500(editor);
                if (result < 0)
                    break;
            }
            func_0014C610(win);
            switch (func_0015B610(D_free_01F8B0B8, 50, 50)) {
            case 0: {
                Vec4 *dir = (Vec4 *)&set->source[choice].direction;
                if (choice == 3) {
                    func_free_01F5C578(0);
                    if (func_free_01F5A790(&angles, NULL)) {
                        func_free_01F58910(dir, -rad2ang(angles.x));
                        func_free_01F58870(dir, -rad2ang(angles.y));
                    }
                }
                func_free_01F5E8E0(light, (WorldPos *)dir);
                if (choice == 3 && func_free_01F5A790(&angles, NULL)) {
                    func_free_01F58870(dir, rad2ang(angles.y));
                    func_free_01F58910(dir, rad2ang(angles.x));
                }
                break;
            }
            case 1: {
                axes = &set->source[choice].direction.x;
                num.max = 1000;
                num.arg = NULL;
                num.x = 100;
                num.y = 100;
                num.func = func_free_01F5E080;
                win = func_0014C5D0(50, 50, 15, 1, -1);
                for (i = 0; i < 3; i++) {
                    func_0014C760(win);
                    func_0014C6B0(win, "%sの位置設定(%d,%d,%d)", D_free_01F8B0A8[i], light_level(set->source[choice].direction.x),
                                  light_level(set->source[choice].direction.y), light_level(set->source[choice].direction.z));
                    num.value = light_level(axes[i]);
                    num.arg = &axes[i];
                    if (func_0015C168(&num, &value))
                        break;
                    axes[i] = value / 1000.0f;
                }
                func_0014C610(win);
                break;
            }
            }
            func_free_01F5C578(1);
            win = func_0014C5D0(0x4000, 100, 20, 5, -1);
            text = p = func_0016DA78();
            p += func_001BE248(text, "ID：Ｒ   Ｇ   Ｂ  ：Ｘ     Ｙ     Ｚ\n");
            for (i = 0; i < 3; i++)
                p += func_001BE248(p, "%2d：%4d %4d %4d：%6.3f %6.3f %6.3f\n", i, light_level(set->source[i].color.r),
                                   light_level(set->source[i].color.g), light_level(set->source[i].color.b),
                                   set->source[i].direction.x, set->source[i].direction.y, set->source[i].direction.z);
            func_0014C6B0(win, text);
            func_0016DA90(text);
            func_0014C7A0(win);
            func_0014C610(win);
        }
    }
}

extern short D_free_01F8B0C8[];
extern Vec4 D_free_01F8B0E0;

static inline void object_place(HHObject *self, WorldPos *pos)
{
    self->flags |= 0x440000;
    *(WorldPos *)self->pos = *pos;
}

/* Turns a light's direction with the pad. */
void func_free_01F5E8E0(HHLight *light, WorldPos *out)
{
    WorldPos dir, pos;
    char text[128];
    float pitch, heading;
    unsigned int buttons;
    Vec4 *light_arrow;
    HHObject *ring = func_free_01F5ED80();
    int win = func_0014C5D0(310, 20, 8, 3, -1);
    HHObject *marker;
    func_free_01F59880();
    marker = hhPrimCreate(10);
    func_0012B458(marker);
    func_0012B7A0(marker);
    hhPrimAddFTri(marker, D_free_01F8B0C8, 0xFF0000FF);
    func_0012B4A8(marker);
    func_00122A40(marker, 0);
    func_001213D8(marker, 1);
    marker->scale[0] = marker->scale[1] = marker->scale[2] = 0.01f;
    marker->flags |= 0x440000;
    marker->flags = (marker->flags & ~0x200000) |
        ((marker->scale[0] != 1.0f || marker->scale[1] != 1.0f || marker->scale[2] != 1.0f) << 21);
    sceVu0Normalize(&dir.x, &out->x);
    pitch = func_001B5360(dir.y);
    heading = func_001B5378(dir.z, dir.x);
    goto show;
    do {
        buttons = func_0012A390(0);
        if (buttons & 0x4000) {
            pitch += PI / 180.0f;
            if (pitch > PI / 2)
                pitch = PI / 2;
        } else if (buttons & 0x1000) {
            pitch -= PI / 180.0f;
            if (pitch < -PI / 2)
                pitch = -PI / 2;
        }
        if (buttons & 0x2000) {
            heading += PI / 180.0f;
            while (heading >= PI * 2)
                heading -= PI * 2;
        } else if (buttons & 0x8000) {
            heading -= PI / 180.0f;
            while (heading <= -PI * 2)
                heading += PI * 2;
        }
        hhObjectEulerSet(ring, 0, rad2ang(-heading) & 0xFFFF, 0);
        light_arrow = &D_free_01F8B0E0;
        light_arrow->y = func_001B51E8(-pitch);
        if (buttons & 0xF000) {
            dir.y = func_001B51E8(pitch);
            {
                float x = cosf(pitch), z;
                x *= cosf(heading);
                dir.x = x;
                z = cosf(pitch);
                z *= func_001B51E8(heading);
                dir.z = z;
            }
show:
            func_0014C760(win);
            func_001BE248(text, "x:%8.5f\ny:%8.5f\nz:%8.5f", dir.x, dir.y, dir.z);
            func_0014C670(win, text);
        }
        fmCharaPosGet(func_00159D20(), &pos);
        pos.x -= dir.x;
        pos.y = pos.y - dir.y + 0.8f;
        pos.z -= dir.z;
        object_place(marker, &pos);
        hhObjectEulerSet(marker, 0, 0, 0);
        *out = dir;
        hhTaskTrans();
    } while (!(func_0012A358(0) & 0xF0));
    *out = dir;
    func_0014C610(win);
    func_free_01F5EF60(ring);
    hhObjectDestroy(marker);
}

HHObject *func_free_01F5ED80(void)
{
    WorldPos pos;
    HHObject *marker;
    short *points = func_0014A420(30 * 2 * sizeof(short));
    int i;
    for (i = 0; i < 30; i++) {
        float angle = i * (PI * 2) / 29.0f;
        points[2 * i] = cosf(angle) * 1000.0f;
        points[2 * i + 1] = func_001B51E8(angle) * 1000.0f;
    }
    marker = hhPrimCreate(10);
    func_0012B458(marker);
    func_0012B7A0(marker);
    hhPrimAddFLines(marker, points, 0x8000FF00, 30);
    func_0012B4A8(marker);
    func_00122A40(marker, 0);
    fmCharaPosGet(func_00159D20(), &pos);
    pos.y += 0.8f;
    marker->flags |= 0x440000;
    *(WorldPos *)marker->pos = pos;
    hhObjectEulerSet(marker, 0, 0, 0);
    marker->scale[0] = marker->scale[1] = marker->scale[2] = 0.001f;
    marker->flags |= 0x440000;
    marker->flags = (marker->flags & ~0x200000) |
        ((marker->scale[0] != 1.0f || marker->scale[1] != 1.0f || marker->scale[2] != 1.0f) << 21);
    func_001213D8(marker, 1);
    func_0014A530(points);
    return marker;
}

void func_free_01F5EF60(HHObject *self)
{
    hhObjectDestroy(self);
}

void func_free_01F5EF78(void)
{
    D_free_01FD9A58 = NULL;
}

static inline void reset_view(void)
{
    func_free_01F5F078();
}

void func_free_01F5EF88(void)
{
    reset_view();
    return;
}
