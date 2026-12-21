#include "common.h"
#include "fmmap.h"

typedef struct EffectSource {
    struct {
        short x, z;
    } line[2];              /* the doorway */
    struct {
        short map;
        short x, z;
    } side[2];                      /* +0x08 */
    short gimmick;                  /* +0x14 the door in it */
    unsigned short yaw[2];
    char pad1A[6];
} EffectSource;

struct MapEffect {
    EffectSource *source;
    HHObject *model[2], *object[2], *root[2];
    char pad1C[8];
};

extern struct {
    MapEffect effects[4];
    HHObject *callback;
} D_free_01FD9A60;

void fvMapEffectCommonInit(void)
{
    EffectSource *table;
    func_001BD148(&D_free_01FD9A60, 0, sizeof(D_free_01FD9A60));
    table = func_free_01F6E0A8();
    if (table) {
        EffectSource *source;
        int count = 0;
        for (source = table; source->side[0].map; source++) {
            if (func_free_01F58F50(source->side[0].map) || func_free_01F58F50(source->side[1].map)) {
                MapEffect *effect = &D_free_01FD9A60.effects[count];
                int i;
                effect->source = source;
                for (i = 0; i < 2; i++) {
                    effect->root[i] = hhObjectCreate();
                    hhObjectEulerSet(effect->root[i], 0, effect->source->yaw[i], 0);
                    effect->model[i] = hhObjectGetByID(0x223000);
                    _fvMotionPlay(__FUNCTION__, effect->model[i], 0);
                    func_001213D8(effect->model[i], 1);
                    func_00123280(effect->model[i], 0);
                    func_001229B8(effect->model[i], 2, 0);
                    effect->object[i] = hhObjectGetByID(0x224000);
                    func_001213D8(effect->object[i], 1);
                    func_00123280(effect->object[i], 0);
                    func_001229B8(effect->object[i], 2, 0);
                    func_001214E0(effect->model[i], effect->root[i]);
                    func_001214E0(effect->object[i], effect->root[i]);
                    hhObjectGroupMasterSet(effect->root[i], effect->model[i]);
                }
                if (++count >= 4)
                    break;
            }
        }
        D_free_01FD9A60.callback = func_00117268(func_free_01F5F470, NULL, NULL);
    }
}

static inline void release_effects(void)
{
    int i, j;
    if (D_free_01FD9A60.callback)
        func_001172A0(D_free_01FD9A60.callback);
    for (i = 0; i < 4; i++) {
        MapEffect *effect = &D_free_01FD9A60.effects[i];
        if (effect->source) {
            for (j = 0; j < 2; j++) {
                if (effect->object[j])
                    hhObjectDestroy(effect->object[j]);
                if (effect->model[j])
                    hhObjectDestroy(effect->model[j]);
            }
        }
    }
    func_001BD148(&D_free_01FD9A60, 0, sizeof(D_free_01FD9A60));
}

void func_free_01F5F380(void)
{
    release_effects();
    return;
}

void func_free_01F5F470(HHObject *self, void *work)
{
    int i;
    for (i = 0; i < 4; i++)
        func_free_01F5F4B8(&D_free_01FD9A60.effects[i]);
}

static inline void light_place(HHObject *object, GimmickPos *pos)
{
    *(GimmickPos *)object->pos = *pos;
    object->flags |= 0x440000;
}

static inline void light_width_set(HHObject *object, float scale)
{
    object->scale[0] = scale;
    object->flags |= 0x440000;
    object->flags = (object->flags & ~0x200000) |
        ((object->scale[0] != 1.0f || object->scale[1] != 1.0f || object->scale[2] != 1.0f) << 21);
}

static inline void light_height_set(HHObject *object, float scale)
{
    object->scale[1] = scale;
    object->flags |= 0x440000;
    object->flags = (object->flags & ~0x200000) |
        ((object->scale[0] != 1.0f || object->scale[1] != 1.0f || object->scale[2] != 1.0f) << 21);
}

static inline void light_length_set(HHObject *object, float scale)
{
    object->scale[2] = scale;
    object->flags |= 0x440000;
    object->flags = (object->flags & ~0x200000) |
        ((object->scale[0] != 1.0f || object->scale[1] != 1.0f || object->scale[2] != 1.0f) << 21);
}

void func_free_01F5F4B8(MapEffect *effect)
{
    MapPoint a, b, point, foot;
    GimmickPos center;
    int level[2], alpha[2];
    float width, full, length;
    int visible;
    int i;
    if (!effect->source)
        return;
    a.x = effect->source->line[0].x;
    a.z = effect->source->line[0].z;
    b.x = effect->source->line[1].x;
    b.z = effect->source->line[1].z;
    if (effect->source->gimmick && func_free_01F6B1F8(func_free_01F492E8(effect->source->gimmick), &a.x, &b.x)) {
        func_00123280(effect->model[0], 0);
        func_00123280(effect->model[1], 0);
        return;
    }
    center.x = (a.x + b.x) / 200.0f;
    center.y = 0;
    center.z = (a.z + b.z) / 200.0f;
    width = sqrtf((a.x - b.x) * (a.x - b.x) + (a.z - b.z) * (a.z - b.z)) / 100.0f;
    full = sqrtf((effect->source->line[0].x - effect->source->line[1].x) * (effect->source->line[0].x - effect->source->line[1].x) +
                 (effect->source->line[0].z - effect->source->line[1].z) * (effect->source->line[0].z - effect->source->line[1].z)) / 100.0f;
    level[0] = func_free_01F5CF98(effect->source->side[0].map, 4);
    level[1] = func_free_01F5CF98(effect->source->side[1].map, 4);
    alpha[0] = (level[1] - level[0]) * 80 * width / (full * 1000.0f);
    alpha[1] = (level[0] - level[1]) * 80 * width / (full * 1000.0f);
    if (!func_free_01F597B0()) {
        alpha[0] = 0;
        alpha[1] = 0;
    }
    for (i = 0; i < 2; i++) {
        int map = func_free_01F6FAE8(func_free_01F4D128(func_00159D20()));
        int limit;
        if (alpha[i] > 0 && effect->source->side[i].map == map) {
            limit = func_free_01F5F148(1);
            if (alpha[i] < limit)
                limit = alpha[i];
            func_00123280(effect->model[i], 1);
            func_free_01F581B0(effect->model[i], limit);
        } else {
            func_00123280(effect->model[i], 0);
        }
        if (alpha[i] > 0) {
            limit = func_free_01F5F148(2);
            if (alpha[i] < limit)
                limit = alpha[i];
            func_00123280(effect->object[i], 1);
            func_free_01F581B0(effect->object[i], limit);
        } else {
            func_00123280(effect->object[i], 0);
        }
        light_place(effect->root[i], &center);
        light_width_set(effect->root[i], width);
        point.x = effect->source->side[i].x;
        point.z = effect->source->side[i].z;
        length = func_free_01F6E1F8(&point, &a, &b, &foot);
        length = sqrtf(length) / 100.0f;
        light_length_set(effect->root[i], length);
        if (func_free_01F42B60(effect->source->side[i].map) == 1)
            light_height_set(effect->root[i], 1.9f / 1.8f);
        if (func_free_01F42B60(effect->source->side[i].map) == 3)
            light_height_set(effect->root[i], 1.9f / 1.8f);
    }
}
