#include "common.h"
#include "fmmap.h"

extern void func_0010FEE0(int id);
struct LightLeak {
    HHObject *first, *second, *root;
    HHLight *light;
    int index;
};

struct LeakParams {
    float x, y, z;
    int angle;
    float width, length;
    float min_scale, max_scale;
    int map;
    int scale, first, second;
};

extern struct {
    HHObject *callback;
    int morning, rain;
    LightLeak leaks[8];
} D_free_01FD9AF8;
extern struct MansionLight {
    int map, id;
} D_free_01F8B318[5];
extern LeakParams D_free_01F8B188[8];
extern LightLeak D_free_01FD9B04[8];

const char D_free_01FB1710[] __attribute__((aligned(8))) = "fvmape01.c";
const char D_free_01FB1720[] __attribute__((aligned(8))) = "cnt < FVMAPE01_LIGHTLEAK_NUM";

static inline void object_pos_set(HHObject *object, float x, float y, float z)
{
    object->pos[0] = x;
    object->pos[1] = y;
    object->pos[2] = z;
    object->flags |= 0x440000;
}

static inline void object_width_set(HHObject *object, float scale)
{
    object->scale[0] = scale;
    object->flags |= 0x440000;
    object->flags = (object->flags & ~0x200000) |
        ((object->scale[0] != 1.0f || object->scale[1] != 1.0f || object->scale[2] != 1.0f) << 21);
}

static inline void object_length_set(HHObject *object, float scale)
{
    object->scale[2] = scale;
    object->flags |= 0x440000;
    object->flags = (object->flags & ~0x200000) |
        ((object->scale[0] != 1.0f || object->scale[1] != 1.0f || object->scale[2] != 1.0f) << 21);
}

extern int D_free_01F8B308[];

static inline void create_leaks(void)
{
    int i, cid, idle;
    D_free_01FD9AF8.rain = D_free_01FD9AF8.morning = -1;
    for (i = 0; i < 8; i++) {
        LightLeak *leak = &D_free_01FD9AF8.leaks[i];
        LeakParams *params = &D_free_01F8B188[i];
        leak->root = hhObjectCreate();
        hhObjectEulerSet(leak->root, 0, params->angle, 0);
        object_pos_set(leak->root, params->x, params->y, params->z);
        object_width_set(leak->root, params->width);
        object_length_set(leak->root, params->length);
        leak->light = func_00117E70();
        leak->first = NULL;
        if (params->first)
            leak->first = hhObjectGetByID(0x223000);
        if (leak->first) {
            _fvMotionPlay("fvMapEffectMansionInit", leak->first, 0);
            func_001213D8(leak->first, 1);
            func_00123280(leak->first, 1);
            func_001229B8(leak->first, 2, 0);
            func_0011E130((HHModel *)leak->first, 3, leak->light);
            func_001214E0(leak->first, leak->root);
        }
        leak->second = NULL;
        if (*(D_free_01F8B308 + params->second))
            leak->second = hhObjectGetByID(*(D_free_01F8B308 + params->second));
        if (leak->second) {
            func_001213D8(leak->second, 1);
            func_00123280(leak->second, 1);
            func_001229B8(leak->second, 2, 0);
            func_0011E130((HHModel *)leak->second, 3, leak->light);
            func_001214E0(leak->second, leak->root);
        }
    }
    D_free_01FD9AF8.callback = func_001171F8(func_free_01F5FF10, NULL, NULL);
    idle = 1;
    for (cid = PID_BEGIN; cid < PID_MAX; cid++) {
        switch (fcAIStateActionGet(cid)) {
        case 0xE2:
        case 0xE3:
        case 0xE5:
        case 0xE6:
        case 0xE7:
        case 0x244:
        case 0x247:
            idle = 0;
            break;
        }
    }
    if (idle)
        func_free_01F4A238(5, 2);
    idle = 1;
    for (cid = PID_BEGIN; cid < PID_MAX; cid++)
        if (fcAIStateActionGet(cid) == 0x259)
            idle = 0;
    if (idle) {
        func_free_01F4A2A8(0x72, 2, 0);
        func_free_01F4A2A8(0x74, 2, 0);
    }
    idle = 1;
    for (cid = PID_BEGIN; cid < PID_MAX; cid++)
        if (fcAIStateActionGet(cid) == 0x253)
            idle = 0;
    if (idle) {
        func_free_01F4A2A8(0x70, 2, 0);
        func_free_01F4A2A8(0x73, 2, 0);
    }
}

void fvMapEffectMansionInit(void)
{
    create_leaks();
    return;
}

static inline void release_leaks(void)
{
    int i;
    if (D_free_01FD9AF8.callback) {
        func_001172A0(D_free_01FD9AF8.callback);
        D_free_01FD9AF8.callback = NULL;
    }
    for (i = 0; i < 8; i++) {
        LightLeak *leak = &D_free_01FD9AF8.leaks[i];
        if (leak->second)
            hhObjectDestroy(leak->second);
        if (leak->first)
            hhObjectDestroy(leak->first);
        if (leak->root)
            hhObjectDestroy(leak->root);
        if (leak->light)
            hhObjectDestroy((HHObject *)leak->light);
    }
    if (D_free_01FD9AF8.morning >= 0) {
        func_0010FEE0(D_free_01FD9AF8.morning);
        D_free_01FD9AF8.morning = -1;
    }
    if (D_free_01FD9AF8.rain >= 0) {
        func_0010FEE0(D_free_01FD9AF8.rain);
        D_free_01FD9AF8.rain = -1;
    }
    func_free_01F4A238(20, 2);
}

void func_free_01F5FE10(void)
{
    release_leaks();
    return;
}

static inline void update_mansion(void)
{
    func_free_01F5FF50();
    func_free_01F5FFE8();
    func_free_01F60088();
    func_free_01F60100();
    func_free_01F60610();
}

void func_free_01F5FF10(HHObject *self, void *work)
{
    update_mansion();
    return;
}

void func_free_01F5FF50(void)
{
    int active = func_0015AF80() - 330 < 121;
    if (D_free_01FD9AF8.morning < 0 && active && !func_free_01F31678())
        D_free_01FD9AF8.morning = func_0010FBB0(0x9065);
    if (D_free_01FD9AF8.morning >= 0 && !active) {
        func_0010FEE0(D_free_01FD9AF8.morning);
        D_free_01FD9AF8.morning = -1;
    }
}

void func_free_01F5FFE8(void)
{
    int active;
    func_0015AF80();
    active = func_free_01F6D6D8(3) == 1000;
    if (D_free_01FD9AF8.rain < 0 && active && !func_free_01F31678())
        D_free_01FD9AF8.rain = func_0010FBB0(0x9066);
    if (D_free_01FD9AF8.rain >= 0 && !active) {
        func_0010FEE0(D_free_01FD9AF8.rain);
        D_free_01FD9AF8.rain = -1;
    }
}

void func_free_01F60088(void)
{
    int i;
    for (i = 0; i < 5; i++)
        func_free_01F6AB00(D_free_01F8B318[i].id, func_free_01F5CF98(D_free_01F8B318[i].map, 0) * 128 / 1000);
}

typedef void (*LeakUpdate)(LightLeak *, LeakParams *);
extern LeakUpdate D_free_01F8B340[], D_free_01F8B348[], D_free_01F8B350[];

void func_free_01F60100(void)
{
    int i;
    for (i = 0; i < 8; i++) {
        LightLeak *leak = &D_free_01FD9B04[i];
        LeakParams *params = &D_free_01F8B188[i];
        int visible = func_free_01F597B0();
        if (leak->first)
            func_001213D8(leak->first, visible);
        if (leak->second)
            func_001213D8(leak->second, visible);
        if (visible) {
            float color[4];
            LeakUpdate update;

            update = D_free_01F8B340[params->scale];
            update(leak, params);
            update = D_free_01F8B348[params->first];
            update(leak, params);
            update = D_free_01F8B350[params->second];
            update(leak, params);
            func_free_01F5C658(params->map, &color[0], &color[1], &color[2]);
            color[0] *= func_free_01F5F148(16) / 1000.0f * func_free_01F5CF98(params->map, 3) / 1000.0f + 1.0f;
            color[1] *= func_free_01F5F148(17) / 1000.0f * func_free_01F5CF98(params->map, 3) / 1000.0f + 1.0f;
            color[2] *= func_free_01F5F148(18) / 1000.0f * func_free_01F5CF98(params->map, 3) / 1000.0f + 1.0f;
            hhLightColorSet(leak->light, color);
        }
    }
}

void func_free_01F60378(LightLeak *leak, LeakParams *params)
{
}

void func_free_01F60380(LightLeak *leak, LeakParams *params)
{
    int level = func_free_01F6D6D8(5);
    float scale = params->min_scale + (params->max_scale - params->min_scale) * level / 1000.0f;
    HHObject *root = leak->root;
    root->flags |= 0x440000;
    root->scale[2] = scale;
    root->flags = (root->flags & ~0x200000) |
        ((root->scale[0] != 1.0f || root->scale[1] != 1.0f || root->scale[2] != 1.0f) << 21);
}

void func_free_01F60450(LightLeak *leak, LeakParams *params)
{
    if (leak->first) {
        int level = func_free_01F5CF98(params->map, 6);
        level = func_free_01F5F148(14) * level / 1000;
        func_free_01F581B0(leak->first, level);
    }
}

void func_free_01F604D8(LightLeak *leak, LeakParams *params)
{
    if (leak->second) {
        int level = func_free_01F5CF98(params->map, 1);
        level += func_free_01F5CF98(params->map, 2);
        level += func_free_01F5CF98(params->map, 3);
        level = func_free_01F5F148(15) * level / 1000;
        func_free_01F581B0(leak->second, level);
    }
}

void func_free_01F60588(LightLeak *leak, LeakParams *params)
{
    if (leak->second) {
        int level = func_free_01F5CF98(params->map, 4);
        func_free_01F581B0(leak->second, level * 45 / 1000 * 7 / 10);
    }
}

#ifdef NON_MATCHING /* The original copies an unwritten fourth color component. */
void func_free_01F60610(void)
{
    float color[4];
    HHLight *light;
    int weight = func_free_01F6D6D8(9);
    int r = func_free_01F5F148(31);
    int g = func_free_01F5F148(32);
    int b = func_free_01F5F148(33);
    int r2 = func_free_01F5F148(34);
    int g2 = func_free_01F5F148(35);
    int b2 = func_free_01F5F148(36);
    color[0] = (r * weight + r2 * (1000 - weight)) / 1000000.0f;
    color[1] = (g * weight + g2 * (1000 - weight)) / 1000000.0f;
    color[2] = (b * weight + b2 * (1000 - weight)) / 1000000.0f;
    color[3] = 0.0f;
    light = func_free_01F69490(115);
    if (light)
        hhLightColorSet(light, color);
    light = func_free_01F69490(116);
    if (light)
        hhLightColorSet(light, color);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvmape01", func_free_01F60610);
#endif
