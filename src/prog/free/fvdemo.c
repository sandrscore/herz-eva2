#include "common.h"
#include "fmmap.h"
struct DemoPart {
    int id, active;
};

struct DemoArea {
    float x0, z0, x1, z1;
    struct DemoPart *parts[12];
    int active;
};

extern struct DemoArea *D_free_01FE9BD0;

extern const char *D_free_01F8D608[][6];
extern HHObject *D_free_01FE9BC0, *D_free_01FE9BEC, *D_free_01FE9BF0;
extern struct {
    short index, count;
    int x4;
    void *data;
} D_free_01FE9BC8;
extern void func_001101D0(int bank);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvdemo", D_free_01FB43F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvdemo", D_free_01FB4408);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvdemo", func_free_01F70698);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvdemo", func_free_01F70800);

void func_free_01F709A8(void *thing)
{
    GimmickSpot *spots[32];
    if (func_free_01F70268(thing, spots, 32))
        func_free_01F709D8(spots[0]);
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvdemo", func_free_01F709D8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvdemo", func_free_01F70B80);

int func_free_01F70DE0(int id)
{
    return id == 3 ? 5 : id;
}

void func_free_01F70DF0(int group, int index)
{
    func_00161CF8(0, D_free_01F8D608[group][index]);
}

void func_free_01F70E28(HHObject *object, int *timer)
{
    if (--*timer <= 0) {
        func_0012A5B0(0, 0, 0);
        func_0012A5B0(0, 1, 0);
        hhObjectDestroy(object);
        D_free_01FE9BC0 = NULL;
    }
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvdemo", func_free_01F70E90);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvdemo", D_free_01FB4490);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvdemo", D_free_01FB44A8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvdemo", D_free_01FB4578);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvdemo", D_free_01FB45B0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvdemo", D_free_01FB45D0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvdemo", D_free_01FB45F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvdemo", D_free_01FB4608);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvdemo", D_free_01FB4628);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvdemo", D_free_01FB4640);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvdemo", D_free_01FB4658);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvdemo", D_free_01FB4668);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvdemo", D_free_01FB4678);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvdemo", func_free_01F710B8);

static inline void stop_demo(HHObject *object)
{
    *(int *)object->userparam = 0;
    hhObjectDestroy(object);
    func_001213D8(object, 0);
    func_00139178(func_00139138(), 0);
    func_001382D8();
    func_001101D0(-1);
}

void func_free_01F717E8(HHObject *object)
{
    stop_demo(object);
    return;
}

float func_free_01F71848(float x, float z, float origin_x, float origin_z, float angle)
{
    return func_001B51E8(angle) * (x - origin_x) - cosf(angle) * (z - origin_z);
}

void func_free_01F718C0(int index)
{
    int i;
    D_free_01FE9BD0[index].active = 1;
    for (i = 0; i < 12; i++) {
        if (D_free_01FE9BD0[index].parts[i])
            D_free_01FE9BD0[index].parts[i]->active = 1;
    }
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvdemo", func_free_01F71920);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvdemo", func_free_01F71A30);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvdemo", func_free_01F71DA0);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvdemo", func_free_01F72178);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvdemo", func_free_01F72770);

void func_free_01F72BC8(void)
{
    D_free_01FE9BEC = hhPrimCreate(10);
    D_free_01FE9BF0 = func_001171F8(func_free_01F72178, NULL, NULL);
    hhObjectUpdatePrioSet(D_free_01FE9BF0, 196);
    D_free_01FE9BC8.count = 0;
    D_free_01FE9BC8.data = NULL;
}

void func_free_01F72C28(void)
{
    func_free_01F72C70();
    hhObjectDestroy(D_free_01FE9BEC);
    D_free_01FE9BF0->flags &= ~0x1000;
    hhObjectDestroy(D_free_01FE9BF0);
    hhTaskTrans();
}

void func_free_01F72C70(void)
{
    D_free_01FE9BC8.count = 0;
    func_0014A530(D_free_01FE9BC8.data);
    D_free_01FE9BC8.data = NULL;
}

void func_free_01F72CA8(int enabled)
{
    if (enabled)
        D_free_01FE9BF0->flags &= ~0x1000;
    else {
        D_free_01FE9BF0->flags |= 0x1000;
        func_001213D8(D_free_01FE9BEC, 0);
    }
}
