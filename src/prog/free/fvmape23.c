#include "common.h"
#include "fmmap.h"

typedef struct EffectArea {
    int active;
    short indices[4];
    short center[4];
    short corners[4][4];
} EffectArea;

extern struct {
    HHObject *callback;
    HHLight *light, *directional;
    EffectArea area;
} D_free_01FD9C48;

void func_free_01F61258(void)
{
    D_free_01FD9C48.light = func_00117E70();
    D_free_01FD9C48.directional = func_00117E70();
    D_free_01FD9C48.callback = func_001171F8(func_free_01F61318, NULL, NULL);
    D_free_01FD9C48.area.active = 0;
}

void func_free_01F612A8(void)
{
    if (D_free_01FD9C48.callback) {
        func_001172A0(D_free_01FD9C48.callback);
        D_free_01FD9C48.callback = NULL;
    }
    if (D_free_01FD9C48.light) {
        hhObjectDestroy((HHObject *)D_free_01FD9C48.light);
        D_free_01FD9C48.light = NULL;
    }
    if (D_free_01FD9C48.directional) {
        hhObjectDestroy((HHObject *)D_free_01FD9C48.directional);
        D_free_01FD9C48.directional = NULL;
    }
}

void func_free_01F61318(HHObject *self, void *work)
{
    func_free_01F61338();
    func_free_01F615B0();
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmape23", func_free_01F61338);

HHLight *func_free_01F61550(void)
{
    return D_free_01FD9C48.directional;
}

void *func_free_01F61560(int index)
{
    EffectArea *area = &D_free_01FD9C48.area;
    if (!area->active)
        return NULL;
    if (index)
        return NULL;
    return area->indices;
}

void *func_free_01F61588(int index)
{
    EffectArea *area = &D_free_01FD9C48.area;
    if (!area->active)
        return NULL;
    if (index)
        return NULL;
    return area->center;
}

#ifdef NON_MATCHING /* The area coordinates are stored in a different order. */
void func_free_01F615B0(void)
{
    EffectArea *area = &D_free_01FD9C48.area;
    area->active = 0;
    if (!func_free_01F48A28(51)) {
        area->active = 1;
        area->indices[0] = 0;
        area->indices[1] = 4;
        area->center[0] = 260;
        area->center[1] = 130;
        area->center[2] = 1;
        area->corners[0][0] = 220;
        area->corners[0][1] = 60;
        area->corners[1][0] = 220;
        area->corners[1][1] = 200;
        area->corners[2][0] = 300;
        area->corners[2][1] = 200;
        area->corners[3][0] = 300;
        area->corners[3][1] = 60;
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvmape23", func_free_01F615B0);
#endif
