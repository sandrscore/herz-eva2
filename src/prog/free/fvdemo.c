#include "common.h"
#include "fmmap.h"
#include "fvdemo.h"
/* An object of the map that is hidden while no visible area shows it. */
struct DemoPart {
    HHObject *object;
    int active;
    int name;                       /* four characters */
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
/* A doorway between two areas. */
struct DemoDoor {
    float x0, z0, x1, z1;
    unsigned char from, to;         /* +0x10 */
    unsigned char gimmick, open;    /* a door that must be open, if any */
};

/* What can be seen from a point: everything between two angles. */
struct DemoView {
    float x, z, left, right;
};

/* A part that is only visible from one side. */
struct DemoLink {
    struct DemoPart *part;          /* the file holds its name */
    int side;
};

extern struct {
    unsigned short area_count;
    unsigned short door_count;
    unsigned short part_count, link_count;
    struct DemoArea *data;
    struct DemoDoor *door;
    struct DemoPart *part;
    struct DemoLink *link;
    float origin_x, origin_z, scale; /* +0x18 for the debug map */
} D_free_01FE9BC8;
extern void func_001101D0(int bank);

/* A sound played by a motion note, with the pad vibration that goes with it. */
struct DemoSound {
    int se;
    int small, big, time;           /* +0x04 vibration */
    int x10;
    int loop;                       /* +0x14 keeps playing until note 0x109 */
};

extern struct DemoSound D_free_01F8D650[];

/* The caller ignores the result. */
#define set_vibration ((void (*)(int, int, int))func_0012A5B0)
extern int D_free_01FE9BB8, D_free_01FE9BBC;

static inline int object_visible(HHObject *obj)
{
    unsigned long long flags = *(unsigned long long *)&obj->i100;

    return (flags & (0x30ULL << 32)) == (0x10ULL << 32);
}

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

void func_free_01F70E90(HHObject *self, void *param, int mask)
{
    int i;
    if (!object_visible(self) || mask != 8)
        return;
    for (i = 0; i < hhObjectNoteCurrentCountGet(self); i++) {
        if (((unsigned short *)hhObjectNoteCurrentDataGet(self, i))[0] == 0x108) {
            int id = ((unsigned short *)hhObjectNoteCurrentDataGet(self, i))[1];
            if (!func_0017C548(2) && D_free_01F8D650[id].time) {
                if (!D_free_01FE9BC0)
                    D_free_01FE9BC0 = func_001171F8((void (*)(HHObject *, void *))func_free_01F70E28, NULL, &D_free_01FE9BBC);
                set_vibration(0, 0, D_free_01F8D650[id].small);
                set_vibration(0, 1, D_free_01F8D650[id].big);
                D_free_01FE9BBC = D_free_01F8D650[id].time;
            }
            if (D_free_01F8D650[id].loop)
                D_free_01FE9BB8 = func_0010FBB0(D_free_01F8D650[id].se | 0x8000);
            else
                func_0010FBB0(D_free_01F8D650[id].se);
        } else if (((unsigned short *)hhObjectNoteCurrentDataGet(self, i))[0] == 0x109) {
            if (D_free_01FE9BB8 != -1) {
                func_0010FEE0(D_free_01FE9BB8);
                D_free_01FE9BB8 = -1;
            }
        }
    }
}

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

static inline int other_side(struct DemoDoor *door, int area)
{
    int other = door->to;
    if (door->from != area)
        other = door->from;
    return other;
}

void func_free_01F71A30(int area, struct DemoView here)
{
    int i;
    for (i = 0; i < D_free_01FE9BC8.door_count; i++) {
        if (D_free_01FE9BC8.door[i].open && (D_free_01FE9BC8.door[i].from == area || D_free_01FE9BC8.door[i].to == area)) {
            struct DemoDoor *entry = &D_free_01FE9BC8.door[i];
            struct DemoView next;
            struct DemoDoor door = *entry;
            float a, b, c, d, temp;
            int other;
            next = here;
            if (door.z0 == door.z1 && door.z0 < here.z) {
                temp = door.x0;
                door.x0 = door.x1;
                door.x1 = temp;
            } else if (door.x0 == door.x1 && door.x0 < here.x) {
                temp = door.z0;
                door.z0 = door.z1;
                door.z1 = temp;
            }
            a = func_free_01F71848(door.x0, door.z0, here.x, here.z, next.left);
            b = func_free_01F71848(door.x1, door.z1, here.x, here.z, next.left);
            c = func_free_01F71848(door.x0, door.z0, here.x, here.z, next.right);
            d = func_free_01F71848(door.x1, door.z1, here.x, here.z, next.right);
            if ((a <= 0 && d >= 0) || (a <= 0 && b >= 0 && c >= 0 && d <= 0) ||
                (a >= 0 && b <= 0 && c <= 0 && d >= 0)) {
                if (a * b > 0 && a <= 0 && d >= 0)
                    next.left = func_001B5378(door.z1 - next.z, door.x1 - next.x);
                if (c * d > 0 && a <= 0 && d >= 0)
                    next.right = func_001B5378(door.z0 - next.z, door.x0 - next.x);
                other = other_side(&door, area);
                if (!D_free_01FE9BC8.data[other].active) {
                    func_free_01F718C0(other);
                    func_free_01F71A30(other, next);
                }
            }
        }
    }
}

static inline float demo_map_x(float x)
{
    return (x - D_free_01FE9BC8.origin_x) * D_free_01FE9BC8.scale + 512.0f - 128.0f;
}

static inline float demo_map_z(float z)
{
    return (z - D_free_01FE9BC8.origin_z) * D_free_01FE9BC8.scale + 448.0f - 128.0f;
}

void func_free_01F71DA0(HHObject *self, struct DemoView *view)
{
    HHObject *camera;
    float x, z;
    int i;
    func_0012B458(self);
    func_0012B7A0(self);
    for (i = 0; i < D_free_01FE9BC8.area_count; i++) {
        short line[10], rect[4];
        int x0 = demo_map_x(D_free_01FE9BC8.data[i].x0);
        int x1 = demo_map_x(D_free_01FE9BC8.data[i].x1);
        int z0 = demo_map_z(-D_free_01FE9BC8.data[i].z0);
        int z1 = demo_map_z(-D_free_01FE9BC8.data[i].z1);
        line[0] = x0;
        line[6] = x0;
        line[8] = x0;
        line[1] = z0;
        line[3] = z0;
        line[9] = z0;
        line[2] = x1;
        line[4] = x1;
        line[5] = z1;
        line[7] = z1;
        hhPrimAddFLines(self, line, 0xFF000000, 5);
        if (D_free_01FE9BC8.data[i].active) {
            rect[0] = line[0] + 1;
            rect[1] = line[1] + 1;
            rect[2] = line[4] - 1;
            rect[3] = line[5] - 1;
            hhPrimAddFRect(self, rect, 0x40800000);
        }
    }
    for (i = 0; i < D_free_01FE9BC8.door_count; i++) {
        if (D_free_01FE9BC8.door[i].open)
            hhPrimAddFLine(self, demo_map_x(D_free_01FE9BC8.door[i].x0), demo_map_z(-D_free_01FE9BC8.door[i].z0),
                           demo_map_x(D_free_01FE9BC8.door[i].x1), demo_map_z(-D_free_01FE9BC8.door[i].z1), 0xFF808080);
    }
    camera = func_free_01F5A680();
    x = demo_map_x(camera->pos[0]);
    z = demo_map_z(camera->pos[2]);
    hhPrimAddFLine(self, x, z, x + cosf(view->left) * 256.0f, z - func_001B51E8(view->left) * 256.0f, 0xFF008000);
    hhPrimAddFLine(self, x, z, x + cosf(view->right) * 256.0f, z - func_001B51E8(view->right) * 256.0f, 0xFF008000);
    func_0012B4A8(self);
}

static inline float ang2rad(int angle)
{
    return ((angle & 0xFFFF) - 0x8000) * PI / 32768.0f;
}

static inline float deg2rad(int deg)
{
    return deg * PI / 180.0f;
}

void func_free_01F72178(void)
{
    float quat[4];
    Vec4 euler;
    struct DemoView view;
    char name[8];
    HHObject *camera;
    int i, yaw, half, current, row;
    char *page;
    float left, right;
    if (D_free_01FE9BC8.door_count == 0) {
        func_001213D8(D_free_01FE9BEC, 0);
        return;
    }
    if (!func_free_01F597B0())
        return;
    camera = func_free_01F5A680();
    if (!camera)
        return;
    func_00111B08((HHCamera *)camera);
    hhObjectQuatGet(camera, quat);
    func_00133318(&euler.x, quat);
    half = rad2ang(func_00112CA8((HHCamera *)camera) * 0.5f + deg2rad(5));
    yaw = rad2ang(euler.y);
    left = ang2rad(yaw - half + 0x4000);
    right = ang2rad(yaw + half + 0x4000);
    for (i = 0; i < D_free_01FE9BC8.part_count; i++)
        D_free_01FE9BC8.part[i].active = 0;
    for (i = 0; i < D_free_01FE9BC8.area_count; i++)
        D_free_01FE9BC8.data[i].active = 0;
    for (i = 0; i < D_free_01FE9BC8.door_count; i++) {
        if (D_free_01FE9BC8.door[i].gimmick)
            D_free_01FE9BC8.door[i].open = !func_free_01F48958(D_free_01FE9BC8.door[i].gimmick);
        else
            D_free_01FE9BC8.door[i].open = 1;
    }
    view.x = camera->pos[0];
    view.z = -camera->pos[2];
    view.left = left;
    view.right = right;
    current = -1;
    for (i = 0; i < D_free_01FE9BC8.area_count; i++) {
        if (D_free_01FE9BC8.data[i].x0 <= camera->pos[0] && D_free_01FE9BC8.data[i].z1 <= -camera->pos[2] &&
            camera->pos[0] <= D_free_01FE9BC8.data[i].x1 && -camera->pos[2] <= D_free_01FE9BC8.data[i].z0) {
            func_free_01F718C0(i);
            func_free_01F71A30(i, view);
            current = i;
        }
    }
    if (current == -1) {
        for (i = 0; i < D_free_01FE9BC8.area_count; i++)
            func_free_01F718C0(i);
    }
    for (i = 0; i < D_free_01FE9BC8.link_count; i++) {
        struct DemoLink *link = &D_free_01FE9BC8.link[i];
        if (!link->part)
            continue;
        switch (link->side) {
        case 0:
            if (view.left > 0 && view.right > 0)
                link->part->active = 0;
            break;
        case 1:
            if (view.left < 0 && view.right < 0)
                link->part->active = 0;
            break;
        case 2:
            if ((view.left > PI / 2 || view.left < -PI / 2) && (view.right > PI / 2 || view.right < -PI / 2))
                link->part->active = 0;
            break;
        case 3:
            if (view.left < PI / 2 && view.left > -PI / 2 && view.right < PI / 2 && view.right > -PI / 2)
                link->part->active = 0;
            break;
        }
    }
    row = 2;
    hhDbgPrintBegin("Portal");
    func_001137C8(1, 1, " Portal");
    name[4] = 0;
    for (i = 0; i < D_free_01FE9BC8.part_count; i++) {
        if ((((D_free_01FE9BC8.part[i].object->flags >> 5) ^ 1) & 1) != D_free_01FE9BC8.part[i].active)
            func_00123280(D_free_01FE9BC8.part[i].object, D_free_01FE9BC8.part[i].active);
    }
    page = func_00113638();
    if (page && func_001BE594(page, "Portal") == 0) {
        for (i = 0; i < D_free_01FE9BC8.part_count; i++) {
            if (D_free_01FE9BC8.part[i].active) {
                *(int *)name = D_free_01FE9BC8.part[i].object->id;
                func_001137C8(1, row++, func_free_01F599C8(name));
                if (row > 30)
                    break;
            }
        }
        func_free_01F71DA0(D_free_01FE9BEC, &view);
        func_001213D8(D_free_01FE9BEC, 1);
    } else {
        func_001213D8(D_free_01FE9BEC, 0);
    }
    func_00113620();
}

void func_free_01F72770(void)
{
    HHObject *root;
    int file, size, i, j, k, count;
    float x0, z0, x1, z1;
    struct DemoArea *area;
    func_0014A530(D_free_01FE9BC8.data);
    D_free_01FE9BC8.data = NULL;
    file = func_00114700(0x2080100);
    if (file < 0) {
        D_free_01FE9BC8.door_count = 0;
        return;
    }
    func_001143F0(file, &D_free_01FE9BC8, 8);
    if (D_free_01FE9BC8.door_count == 0) {
        hhFileClose(file);
        return;
    }
    size = D_free_01FE9BC8.area_count * sizeof(struct DemoArea) + D_free_01FE9BC8.door_count * sizeof(struct DemoDoor) +
        D_free_01FE9BC8.part_count * sizeof(struct DemoPart) + D_free_01FE9BC8.link_count * sizeof(struct DemoLink);
    D_free_01FE9BC8.data = func_0014A420(size);
    func_001143F0(file, D_free_01FE9BC8.data, size);
    hhFileClose(file);
    {
        char *data = (char *)D_free_01FE9BC8.data;
        D_free_01FE9BC8.door = (struct DemoDoor *)(data + D_free_01FE9BC8.area_count * sizeof(struct DemoArea));
        D_free_01FE9BC8.link = (struct DemoLink *)(data + (D_free_01FE9BC8.area_count * sizeof(struct DemoArea) + D_free_01FE9BC8.door_count * sizeof(struct DemoDoor)));
        D_free_01FE9BC8.part = (struct DemoPart *)(data + (D_free_01FE9BC8.area_count * sizeof(struct DemoArea) + D_free_01FE9BC8.door_count * sizeof(struct DemoDoor) + D_free_01FE9BC8.link_count * sizeof(struct DemoLink)));
    }
    root = func_free_01F59D48();
    count = 0;
    for (i = 0; i < D_free_01FE9BC8.area_count; i++) {
        for (j = 0; j < 12; j++) {
            if (!D_free_01FE9BC8.data[i].parts[j])
                continue;
            for (k = 0; k <= count; k++) {
                if (k == count) {
                    D_free_01FE9BC8.part[k].name = (int)D_free_01FE9BC8.data[i].parts[j];
                    D_free_01FE9BC8.part[k].object = func_001214A8(root, (int)D_free_01FE9BC8.data[i].parts[j]);
                    D_free_01FE9BC8.part[k].active = 0;
                    D_free_01FE9BC8.data[i].parts[j] = &D_free_01FE9BC8.part[k];
                    count++;
                    break;
                }
                if (D_free_01FE9BC8.part[k].name == (int)D_free_01FE9BC8.data[i].parts[j]) {
                    D_free_01FE9BC8.data[i].parts[j] = &D_free_01FE9BC8.part[k];
                    break;
                }
            }
        }
    }
    for (i = 0; i < D_free_01FE9BC8.link_count; i++) {
        for (j = 0; j < D_free_01FE9BC8.part_count; j++) {
            if ((int)D_free_01FE9BC8.link[i].part == D_free_01FE9BC8.part[j].name) {
                D_free_01FE9BC8.link[i].part = &D_free_01FE9BC8.part[j];
                break;
            }
        }
    }
    x1 = x0 = D_free_01FE9BC8.data[0].x0;
    z1 = z0 = D_free_01FE9BC8.data[0].z0;
    for (i = 0; i < D_free_01FE9BC8.area_count; i++) {
        area = &D_free_01FE9BC8.data[i];
        if (x1 < area->x0)
            x1 = area->x0;
        if (x1 < area->x1)
            x1 = area->x1;
        if (z1 < area->z0)
            z1 = area->z0;
        if (z1 < area->z1)
            z1 = area->z1;
        if (x0 > area->x0)
            x0 = area->x0;
        if (x0 > area->x1)
            x0 = area->x1;
        if (z0 > area->z0)
            z0 = area->z0;
        if (z0 > area->z1)
            z0 = area->z1;
    }
    if (x1 - x0 > z1 - z0)
        D_free_01FE9BC8.scale = 256.0f / (x1 - x0);
    else
        D_free_01FE9BC8.scale = 256.0f / (z1 - z0);
    D_free_01FE9BC8.origin_x = (x1 + x0) * 0.5f;
    D_free_01FE9BC8.origin_z = -(z1 + z0) * 0.5f;
}

void func_free_01F72BC8(void)
{
    D_free_01FE9BEC = hhPrimCreate(10);
    D_free_01FE9BF0 = func_001171F8(func_free_01F72178, NULL, NULL);
    hhObjectUpdatePrioSet(D_free_01FE9BF0, 196);
    D_free_01FE9BC8.door_count = 0;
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
    D_free_01FE9BC8.door_count = 0;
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
