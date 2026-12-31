#include "common.h"
#include "desktop_place.h"
#include "fmmap.h"
#include "fvdemo.h"
/* An object of the map that is hidden while no visible area shows it. */
struct DemoPart {
    HHObject *object;
    int active;
    int name;                       /* four characters */
};
#include "spim.h"

struct DemoArea {
    float x0, z0, x1, z1;
    struct DemoPart *parts[12];
    int active;
};

extern struct DemoArea *D_free_01FE9BD0;

extern HHObject *D_free_01FE9BEC, *D_free_01FE9BF0;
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

/* Which areas of a large map can be seen. */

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

#ifdef EVA2_DESKTOP
/* func_free_01F72178 goes through the doorways a second time with the angle of the wider
 * picture. What it finds then is only drawn: the game's own result is put back. */
static int beside_pass;

static void show_beside(void)
{
    char active[64];
    int i;
    for (i = 0; i < D_free_01FE9BC8.part_count; i++)
        desktop_show_beside(D_free_01FE9BC8.part[i].object, 0);
    if (!desktop_margin() || desktop_flies() || D_free_01FE9BC8.area_count > sizeof(active))
        return;
    for (i = 0; i < D_free_01FE9BC8.area_count; i++)
        active[i] = D_free_01FE9BC8.data[i].active;
    beside_pass = 1;
    func_free_01F72178();
    beside_pass = 0;
    for (i = 0; i < D_free_01FE9BC8.part_count; i++)
        desktop_show_beside(D_free_01FE9BC8.part[i].object, D_free_01FE9BC8.part[i].active);
    for (i = 0; i < D_free_01FE9BC8.area_count; i++)
        D_free_01FE9BC8.data[i].active = active[i];
}
#endif

/* The free camera sees all of the map: this test is made for the places of the game's cameras, and looks neither up nor down
 * nor over walls, so rooms and floors would come and go. */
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
#ifdef EVA2_DESKTOP
    if (!beside_pass)
#endif
    func_00111B08((HHCamera *)camera);
    hhObjectQuatGet(camera, quat);
    func_00133318(&euler.x, quat);
    half = rad2ang(func_00112CA8((HHCamera *)camera) * 0.5f + deg2rad(5));
#ifdef EVA2_DESKTOP
    if (beside_pass) {
        float edge = func_00112CA8((HHCamera *)camera) * 0.5f;
        half = rad2ang(func_001B5378(func_001B51E8(edge) * (256 + desktop_margin()), cosf(edge) * 256.0f) + deg2rad(5));
    }
#endif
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
#ifdef EVA2_DESKTOP
    if (desktop_flies())
        current = -1;
#endif
    if (current == -1) {
        for (i = 0; i < D_free_01FE9BC8.area_count; i++)
            func_free_01F718C0(i);
    }
    for (i = 0; i < D_free_01FE9BC8.link_count; i++) {
        struct DemoLink *link = &D_free_01FE9BC8.link[i];
        if (!link->part)
            continue;
#ifdef EVA2_DESKTOP
        if (desktop_flies())
            continue;
#endif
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
#ifdef EVA2_DESKTOP
    if (beside_pass)
        return;
#endif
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
#ifdef EVA2_DESKTOP
    show_beside();
#endif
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
