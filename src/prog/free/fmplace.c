#define EVA2_NO_HEADER_STRINGS
#include "common.h"
#include "fmmap.h"

INCLUDE_RODATA("asm/prog/free/nonmatchings/fmplace", D_free_01FAEC10);

int func_free_01F493E8(int cid, int *list)
{
    int i, count = 0;

    for (i = CP_SHINJI; i < CP_MAX; i++) {
        if (func_free_01F590A0(func_free_01F4D128(cid), func_free_01F4D128(i))) {
            *list++ = i;
            count++;
        }
    }
    return count;
}

void *func_free_01F49480(int cid, int id)
{
    int map = func_free_01F4D128(cid);
    void *result;
    Vec4 pos;

    fmCharaPosGet(cid, &pos);
    result = func_free_01F6FFD0(map, &pos, cid, id);
    if (result)
        return result;
    return func_free_01F6FFD0(map, 0, cid, id);
}

int func_free_01F494F8(int cid, int number, GimmickSpot **list, int max)
{
    int count = 0;

    if (cid == func_00159D20()) {
        void *place = func_free_01F49480(cid, number);
        if (place)
            count = func_free_01F70268(place, list, max);
    } else {
        count = func_free_01F49598(cid, number, list, max);
    }
    return count;
}

int func_free_01F49598(int cid, int number, GimmickSpot **list, int max)
{
    ThingKind *things[32];
    GimmickSpot *spots[32];
    Vec4 pos, target, delta;
    int i, j, n, found, count = 0;
    int map = func_free_01F4D128(cid);
    fmCharaPosGet(cid, &pos);
    n = func_free_01F70138(map, cid, number, things, 32);
    for (i = 0; i < n; i++) {
        found = func_free_01F70268(things[i], spots, 32);
        for (j = 0; j < found; j++) {
            target.x = spots[j]->pos[cid].x / 100.0f;
            target.y = 0;
            target.z = spots[j]->pos[cid].z / 100.0f;
            delta.x = pos.x - target.x;
            delta.y = pos.y - target.y;
            delta.z = pos.z - target.z;
            if (sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z) < 0.03f) {
                list[count++] = spots[j];
                if (count >= max)
                    break;
            }
        }
    }
    return count;
}

int func_free_01F49790(int cid, int number)
{
    GimmickSpot *list[32];

    return func_free_01F494F8(cid, number, list, 32);
}

int func_free_01F497B0(int id, MapArea *area)
{
    struct {
        float x0, z0, x1, z1;
    } bounds;
    int action, state;
    if (func_free_01F6AE90(id, &bounds.x0))
        return 1;
    switch (id) {
    case 4:
        action = func_free_01F6A8A8(4);
        state = func_free_01F6A8D8(4);
        if (action == 1 && state == 2) {
            bounds.x0 -= 0.3f;
            bounds.x1 += 0.22f;
            bounds.z0 -= 0.3f;
            bounds.z1 += 0.3f;
        } else {
            bounds.x0 -= 0.2f;
            bounds.x1 += 0.2f;
        }
        break;
    case 1:
        action = func_free_01F6A8A8(1);
        state = func_free_01F6A8D8(1);
        if (action != 1 || state != 2) {
            bounds.x0 += 0.1f;
            bounds.x1 -= 0.1f;
        }
        break;
    case 111:
        action = func_free_01F6A8A8(111);
        state = func_free_01F6A8D8(111);
        if (action != 1 || state != 2) {
            bounds.x0 += 0.1f;
            bounds.x1 -= 0.1f;
        }
        bounds.z0 -= 0.2f;
        bounds.z1 += 0.2f;
        break;
    case 20:
        bounds.x0 -= 0.3f;
        bounds.z0 -= 0.3f;
        bounds.z1 -= 0.27f;
        break;
    case 11:
        bounds.x0 -= 0.2f;
        bounds.x1 += 0.2f;
        bounds.z0 += 0.1f;
        bounds.z1 += 0.7f;
        break;
    case 12:
    case 13:
        bounds.x0 -= 0.2f;
        bounds.x1 += 0.2f;
        bounds.z0 -= 0.2f;
        bounds.z1 += 0.7f;
        break;
    case 98:
        bounds.x0 -= 0.1f;
        bounds.x1 += 0.1f;
        bounds.z0 += 0.1f;
        bounds.z1 += 0.65f;
        break;
    case 46:
        bounds.x0 -= 0.2f;
        bounds.x1 += 0.2f;
        bounds.z0 -= 0.3f;
        bounds.z1 += 0.3f;
        break;
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 76:
    case 77:
    case 78:
    case 79:
    case 80:
    case 86:
    case 87:
    case 88:
    case 89:
    case 90:
        bounds.x0 -= 0.4f;
        bounds.x1 -= 0.2f;
        bounds.z0 += 0.02f;
        bounds.z1 += 0.38f;
        break;
    case 71:
    case 72:
    case 73:
    case 74:
    case 75:
    case 81:
    case 82:
    case 83:
    case 84:
    case 85:
    case 91:
    case 92:
    case 93:
    case 94:
    case 95:
        bounds.x0 += 0.2f;
        bounds.x1 += 0.4f;
        bounds.z0 += 0.02f;
        bounds.z1 += 0.38f;
        break;
    }
    func_free_01F49BA8(&bounds.x0, area);
    return 0;
}

int func_free_01F49BA8(float *bounds, MapArea *area)
{
    int x0 = bounds[0] * 100.0f;
    int x1 = bounds[2] * 100.0f;
    int z0 = bounds[1] * 100.0f;
    int z1 = bounds[3] * 100.0f;

    area->attr = 0;
    area->count = 8;
    area->pt[0].x = (x0 + x1) / 2;
    area->pt[0].z = (z0 + z1) / 2;
    area->pt[0].attr = 1;
    area->pt[1].x = x0 + 5;
    area->pt[1].z = z0 - 5;
    area->pt[2].x = x0 - 5;
    area->pt[2].z = z0 + 5;
    area->pt[3].x = x0 - 5;
    area->pt[3].z = z1 - 5;
    area->pt[4].x = x0 + 5;
    area->pt[4].z = z1 + 5;
    area->pt[5].x = x1 - 5;
    area->pt[5].z = z1 + 5;
    area->pt[6].x = x1 + 5;
    area->pt[6].z = z1 - 5;
    area->pt[7].x = x1 + 5;
    area->pt[7].z = z0 + 5;
    area->pt[8].x = x1 - 5;
    area->pt[8].z = z0 - 5;
    return 0;
}

int func_free_01F49C98(MapArea *area, Vec4 *pos)
{
    int x = floorf(pos->x * 100.0f + 0.5f);
    int z = floorf(pos->z * 100.0f + 0.5f);

    return func_free_01F6E460(x, z, area, area->pt);
}

int func_free_01F49D28(int map, MapMesh *mesh)
{
    if (func_free_01F4A030(map) && !func_free_01F6C900(mesh))
        return 0;
    return func_free_01F6C8B0(map, mesh);
}

int func_free_01F49D88(int map, void *point)
{
    MapMesh mesh;

    if (func_free_01F4A030(map) && !func_free_01F49D28(map, &mesh))
        return func_free_01F6ECA8(&mesh, point);
    return func_free_01F6C938(map, point);
}

int func_free_01F49DF8(int map, void *point)
{
    MapMesh mesh;

    if (func_free_01F4A030(map) && !func_free_01F49D28(map, &mesh))
        return func_free_01F6EE20(&mesh, point);
    return func_free_01F6C988(map, point);
}

int func_free_01F49E68(int map, int tri, Vec4 *pos, int flags)
{
    MapMesh mesh;
    MapPoint point;

    if (func_free_01F4A030(map) && !func_free_01F49D28(map, &mesh) && !func_free_01F6CE60(&mesh, tri, &point, flags)) {
        pos->x = point.x / 100.0f;
        pos->y = 0.0f;
        pos->z = point.z / 100.0f;
        return 0;
    }
    return func_free_01F6CD60(map, tri, pos, flags);
}

int func_free_01F49F48(int map, Vec4 *from, Vec4 *to)
{
    MapPoint a, b;

    if (func_free_01F4A030(map)) {
        void *list = func_free_01F6C798();
        MapPoint *points = func_free_01F6C7A8();

        if (list && points) {
            a.x = from->x * 100.0f;
            a.z = from->z * 100.0f;
            b.x = to->x * 100.0f;
            b.z = to->z * 100.0f;
            return func_free_01F6E800(list, points, &a, &b);
        }
    }
    return func_free_01F6E780(map, from, to);
}

int func_free_01F4A030(int map)
{
    if (map == 6) {
        switch (fcAIStateActionGet(CP_MISATO)) {
        case 0x114:
        case 0x116:
        case 0x122:
        case 0x123:
        case 0x124:
        case 0x22F:
        case 0x234:
        case 0x251:
        case 0x257:
            return 1;
        }
    }
    return 0;
}
