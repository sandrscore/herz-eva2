#include "common.h"
#include "fmmap.h"
#include "fvdemo.h"
struct DemoPart {
    int id, active;
};
#include "spim.h"
extern const char *D_free_01F8D5F8[];

struct DemoArea {
    float x0, z0, x1, z1;
    struct DemoPart *parts[12];
    int active;
};

extern struct DemoArea *D_free_01FE9BD0;

extern const char *D_free_01F8D608[][6];
extern HHObject *D_free_01FE9BC0, *D_free_01FE9BEC, *D_free_01FE9BF0;
extern struct {
    unsigned short area_count;
    short count;
    int x4;
    struct DemoArea *data;
} D_free_01FE9BC8;
extern void func_001101D0(int bank);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvdemo", D_free_01FB43F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvdemo", D_free_01FB4408);

#ifdef NON_MATCHING /* Cursor copy and loop alignment differ. */
static inline int choose_map_thing(ThingKind *p)
{
    int menu, index;
    menu = func_0014DAB0(0x4000, 50, 22, 8, -1);
    for (; p->map; p++) {
        if (!func_free_01F58F50(p->map)) {
            func_0014DD50(menu, "＜現在編集できません＞");
        } else {
            switch (p->type) {
            case 1:
                func_0014DD50(menu, "DOOR %4d map %d (%5d,%5d-%5d,%5d)\n", p->kind, p->map, p->x0, p->y0, p->x1, p->y1);
                break;
            case 2:
                func_0014DD50(menu, "IM   %4d map %d (%5d,%5d-%5d,%5d)\n", p->number, p->map, p->x0, p->y0, p->x1, p->y1);
                break;
            }
        }
    }
    func_0014DD50(menu, "追加");
    index = func_0014DDF8(menu, 0);
    func_0014DC50(menu);
    return index;
}

ThingKind *func_free_01F70698(void)
{
    ThingKind *start = func_free_01F6F3A8();
    int index = choose_map_thing(start);
    if (index < 0)
        return NULL;
    return &start[index];
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvdemo", func_free_01F70698);
#endif

void func_free_01F70800(void *thing)
{
    ThingKind *p = thing;
    int x, z;
    if (!p->map) {
        int menu = func_0014DAB0(0x4000, 50, 19, 8, -1);
        SpIm *events = func_free_01F31E78();
        int i, index;
        for (i = 0; i < func_free_01F31E68(); i++) {
            int number = events[i].number;
            func_0014DD50(menu, "%3d:%s\n", number, func_free_01F3AC18(number));
        }
        index = func_0014DDF8(menu, 0);
        func_0014DC50(menu);
        if (index < 0)
            return;
        p->map = func_free_01F4D128(func_00159D20());
        p->type = 2;

        p->number = events[index].number;
        p->mask = 0xFFFF;
    }
    if (func_free_01F58F50(p->map)) {
        short temp;
        x = p->x0;
        z = p->y0;
        func_free_01F20750(&x, &z);
        p->x0 = x;
        p->y0 = z;
        func_free_01F20750(&x, &z);
        p->x1 = x;
        p->y1 = z;
        if (p->x1 < p->x0) {
            temp = p->x0;
            p->x0 = p->x1;
            p->x1 = temp;
        }
        if (p->y0 > p->y1) {
            temp = p->y0;
            p->y0 = p->y1;
            p->y1 = temp;
        }
    }
}

void func_free_01F709A8(void *thing)
{
    GimmickSpot *spots[32];
    if (func_free_01F70268(thing, spots, 32))
        func_free_01F709D8(spots[0]);
}

void func_free_01F709D8(GimmickSpot *spot)
{
    float pos[3];
    int angles[3];
    switch (func_0015B610(D_free_01F8D5F8, 10, 10)) {
    case 0:
        pos[0] = spot->viewpos[0] / 100.0f;
        pos[1] = spot->viewpos[1] / 100.0f;
        pos[2] = spot->viewpos[2] / 100.0f;
        angles[0] = spot->viewrot[0] * 182;
        angles[1] = spot->viewrot[1] * 182;
        angles[2] = spot->viewrot[2] * 182;
        func_free_01F5BA50(pos, angles);
        spot->view = 1;
        spot->viewpos[0] = floorf(pos[0] * 100.0f + 0.5f);
        spot->viewpos[1] = floorf(pos[1] * 100.0f + 0.5f);
        spot->viewpos[2] = floorf(pos[2] * 100.0f + 0.5f);
        spot->viewrot[0] = angles[0] / 182;
        spot->viewrot[1] = angles[1] / 182;
        spot->viewrot[2] = angles[2] / 182;
        break;
    case 1:
        spot->view = 0;
        break;
    }
}

#ifdef NON_MATCHING /* Triangle vertex buffer address is recomputed. */
static inline void draw_spot_marker(HHObject *self, short *tri, GimmickSpot *spot, int i, int color)
{
    tri[0] = spot->pos[i].x + 5;
    tri[1] = spot->pos[i].z;
    tri[2] = spot->pos[i].x;
    tri[3] = spot->pos[i].z + 5;
    tri[4] = spot->pos[i].x - 5;
    tri[5] = spot->pos[i].z;
    hhPrimAddFTri(self, tri, color);
}

void func_free_01F70B80(HHObject *self)
{
    GimmickSpot *spots[16];
    ThingKind *p;
    func_0012B458(self);
    func_0012B7A0(self);
    for (p = func_free_01F6F3A8(); p->map; p++) {
        if (func_free_01F58F50(p->map)) {
            int color = p->type == 1 ? 0x8000FF00 : 0x80008000;
            int count, i, j;
            hhPrimAddFLine(self, p->x0, p->y0, p->x0, p->y1, color);
            hhPrimAddFLine(self, p->x0, p->y1, p->x1, p->y1, color);
            hhPrimAddFLine(self, p->x1, p->y1, p->x1, p->y0, color);
            hhPrimAddFLine(self, p->x1, p->y0, p->x0, p->y0, color);
            count = func_free_01F70268(p, spots, 16);
            for (i = 0; i < count; i++) {
                short tri[6];
                for (j = 1; j < CP_MAX; j++) {
                    if (spots[i]->pos[j].x != spots[i]->pos[0].x ||
                        spots[i]->pos[j].z != spots[i]->pos[0].z)
                        draw_spot_marker(self, tri, spots[i], j, 0x80FF0000);
                }
                draw_spot_marker(self, tri, spots[i], 0, 0x80800000);
            }
        }
    }
    func_0012B4A8(self);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvdemo", func_free_01F70B80);
#endif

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

extern float D_free_01F8E3B8;

void func_free_01F71920(void)
{
    int cid;
    for (cid = 1; cid <= 16; cid++) {
        if (func_free_01F62730(cid)) {
            Vec4 pos;
            int i, visible;
            func_free_01F65C58(cid, &pos);
            visible = 0;
            for (i = 0; i < D_free_01FE9BC8.area_count; i++) {
                struct DemoArea *area = &D_free_01FE9BC8.data[i];
                if (area->active && pos.x - D_free_01F8E3B8 < area->x1 &&
                    pos.x + D_free_01F8E3B8 > area->x0 && -pos.z - D_free_01F8E3B8 < area->z0 &&
                    D_free_01F8E3B8 - pos.z > area->z1) {
                    visible = 1;
                    break;
                }
            }
            func_free_01F66158(cid, visible);
        }
    }
}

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
