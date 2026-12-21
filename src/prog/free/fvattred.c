#include "common.h"
#include "fmmap.h"
#include "fvdemo.h"
#include "spim.h"
extern const char *D_free_01F8D5F8[];

/* The map editor's events, doors and gimmick spots. */

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvattred", D_free_01FB43F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvattred", D_free_01FB4408);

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
INCLUDE_ASM("asm/prog/free/nonmatchings/fvattred", func_free_01F70698);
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
INCLUDE_ASM("asm/prog/free/nonmatchings/fvattred", func_free_01F70B80);
#endif

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvattred", D_free_01FB4490);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvattred", D_free_01FB44A8);
