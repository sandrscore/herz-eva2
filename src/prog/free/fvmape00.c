#include "common.h"
#include "fmmap.h"

typedef struct EffectSource {
    char pad0[8];
    short map;
    char padA[4];
    short other;
    char pad10[6];
    unsigned short yaw[2];
    char pad1A[6];
} EffectSource;

typedef struct MapEffect {
    EffectSource *source;
    HHObject *model[2], *object[2], *root[2];
    char pad1C[8];
} MapEffect;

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
        for (source = table; source->map; source++) {
            if (func_free_01F58F50(source->map) || func_free_01F58F50(source->other)) {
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

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmape00", func_free_01F5F4B8);
