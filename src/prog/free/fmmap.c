#include "common.h"
#include "fmmap.h"

/* The maps as the logic sees them. A map's floor is a mesh of triangles. */
#define MAXSPOT 0x400
#define RGB_LINK 0xFFFF0000
#define RGB_FACE 0x200000FF

/* The places where things are used from: map and triangle. */
struct MapSpot {
    int map;
    int tri;
};

extern MapSpot D_free_01FD3528[MAXSPOT];
extern int D_free_01FD5528;
extern int D_free_01FD552C, D_free_01FD5530;
#define spots D_free_01FD3528
#define spot_count D_free_01FD5528
#define entered7 D_free_01FD552C            /* the last person to enter map 7 */
#define entered20 D_free_01FD5530           /* and map 20 */

unsigned char D_free_01F86020[0x38] = {
    0, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
    0, 0, 0, 0, 0, 0, 0, 0,
};

static struct {
    int map, x, z;
} extra[2] = {
    { 14, -195, -65 }, { 14, 195, -65 },
};

ZoneFilter D_free_01F86070 = { { 0, 1, 1, 0 }, NULL };

void func_free_01F41150(void)
{
    int end;
    int cid;

    entered7 = 0;
    entered20 = 0;
    for (cid = CP_SHINJI; cid < CP_MAX; cid++)
        func_free_01F41DC0(func_free_01F4D128(cid), cid);
    func_free_01F411B0();
    GM_NO_SIBCALL(end);
}

/* Gathers the spots. */
void func_free_01F411B0(void)
{
    GimmickSpot *spot;
    int i;

    spot_count = 0;
    for (spot = func_free_01F6F3B8(); spot->on; spot++)
        func_free_01F41248(func_free_01F6FF70(spot->thing[0])->map, spot->pos[0].x, spot->pos[0].z);
    for (i = 0; i < 2; i++)
        func_free_01F41248(extra[i].map, extra[i].x, extra[i].z);
}

void func_free_01F41248(int map, int x, int z)
{
    if (spot_count < MAXSPOT) {
        Vec4 pos;
        MapSpot *spot = &spots[spot_count];
        int i;

        pos.x = x / 100.0f;
        pos.z = z / 100.0f;
        spot->map = map;
        spot->tri = func_free_01F6C988(map, &pos);
        if (spot->tri >= 0) {
            for (i = 0; i < spot_count; i++) {
                if (spot->map == spots[i].map && spot->tri == spots[i].tri)
                    break;
            }
            if (i >= spot_count)
                spot_count++;
        }
    }
}

void func_free_01F41380(void)
{
}

void func_free_01F41388(int map, int on)
{
    int end;

    func_free_01F5C4C8(map, on);
    GM_NO_SIBCALL(end);
}

int func_free_01F413A8(int map)
{
    int r = 1;

    if (func_free_01F41410(map))
        r = func_free_01F5C528(map);
    return r;
}

void func_free_01F413F0(void)
{
    int end;

    func_free_01F5C540();
    GM_NO_SIBCALL(end);
}

int func_free_01F41410(int map)
{
    return D_free_01F86020[map];
}

void func_free_01F41428(int map)
{
    func_free_01F59718(map);
    func_free_01F79D48(map);
}

/* Off the floor. */
int func_free_01F41450(int map, Vec4 *pos)
{
    if (func_free_01F6C938(map, pos) < 0)
        return 1;
    return 0;
}

/* Is the position inside a thing on the map? */
int func_free_01F41470(int map, Vec4 *pos)
{
    int ids[128];
    Vec4 door;
    MapArea area;
    int i, n, x, z;

    if (!func_free_01F58F50(map))
        return 0;
    n = func_free_01F694B8(ids, 128);
    x = (int)floorf(pos->x * 100.0f + 0.5f);
    z = (int)floorf(pos->z * 100.0f + 0.5f);
    for (i = 0; i < n; i++) {
        if (!func_free_01F6AF60(ids[i], &door)) {
            func_free_01F49BA8(&door, &area);
            if (func_free_01F6E460(x, z, &area, area.pt)) {
                func_001433A8("ギミック %d と衝突してます。\n", ids[i]);
                return 1;
            }
        }
    }
    return 0;
}

int func_free_01F415B0(int map, Vec4 *pos)
{
    return func_free_01F6D228(map, pos);
}

void func_free_01F415C8(int map, Vec4 *pos)
{
    func_free_01F415E8(map, pos, &D_free_01F86070);
}

/* Any position on the map that the filter lets pass; any at all when there is none. */
int func_free_01F415E8(int map, Vec4 *pos, ZoneFilter *filter)
{
    MapMesh mesh;
    int *list;
    int i, n;
    int r = func_free_01F49D28(map, &mesh);

    if (r)
        return r;
    n = mesh.count;
    if (n <= 0)
        return 1;
    n = func_free_01F418A0(map, &mesh, &list);
    r = 1;
    while (n > 0) {
        i = func_0010CC00(n);
        n--;
        if (list[i] >= 0) {
            func_free_01F6CF58(&mesh, list[i], pos);
            if (!func_free_01F419F0(map, pos, filter)) {
                r = 0;
                break;
            }
        }
        if (n > 0)
            list[i] = list[n];
    }
    func_0014A530(list);
    if (r) {
        func_free_01F41AF8(&mesh, pos);
        r = 0;
    }
    return r;
}

/* The nearest such position. */
int func_free_01F41708(int map, Vec4 *pos, ZoneFilter *filter, Vec4 *out)
{
    MapMesh mesh;
    Vec4 p, d;
    int *list;
    int i, n;
    float min, len;
    int r = func_free_01F49D28(map, &mesh);

    if (r)
        return r;
    n = mesh.count;
    if (n <= 0)
        return 1;
    r = 1;
    n = func_free_01F418A0(map, &mesh, &list);
    min = 6.805647e38f;             /* the largest float of the EE */
    for (i = 0; i < n; i++) {
        if (list[i] >= 0) {
            func_free_01F6CF58(&mesh, list[i], &p);
            if (!func_free_01F419F0(map, &p, filter)) {
                d.x = pos->x - p.x;
                d.y = pos->y - p.y;
                d.z = pos->z - p.z;
                d.w = pos->w - p.w;
                len = d.x * d.x + d.z * d.z;
                if (len < min) {
                    min = len;
                    *out = p;
                    r = 0;
                }
            }
        }
    }
    func_0014A530(list);
    return r;
}

/* The triangles where nobody stands. */
int func_free_01F418A0(int map, MapMesh *mesh, int **out)
{
    int ids[CP_MAX];
    Vec4 pos;
    int i, n, tri, rest;
    int *list = func_0014A420(mesh->count * sizeof(int));

    for (i = 0; i < mesh->count; i++)
        list[i] = i;
    n = func_free_01F4D168(map, ids);
    for (i = 0; i < n; i++) {
        fmCharaPosGet(ids[i], &pos);
        tri = func_free_01F6C938(map, &pos);
        if (tri >= 0)
            list[tri] = -1;
    }
    rest = 0;
    for (i = 0; i < mesh->count; i++) {
        if (list[i] >= 0)
            list[rest++] = list[i];
    }
    *out = list;
    return rest;
}

int func_free_01F419F0(int map, Vec4 *pos, ZoneFilter *filter)
{
    if (filter->on[0] && func_free_01F6D158(map, pos, -1) < 0)
        return 1;
    if (filter->on[1] && func_free_01F6FDA0(map, pos, 0))
        return 1;
    if (filter->on[2]) {
        float r = func_free_01F5F148(10) / 1000.0f;

        if (func_free_01F54640(map, pos) < r)
            return 1;
    }
    if (filter->on[3] && filter->zone && func_free_01F590A0(filter->zone->map, map) && func_free_01F49C98(&filter->zone->area, pos))
        return 1;
    return 0;
}

void func_free_01F41AF8(MapMesh *mesh, Vec4 *pos)
{
    int end;

    func_free_01F6CF58(mesh, func_0010CC00(mesh->count), pos);
    GM_NO_SIBCALL(end);
}

/* Draws the floor and which triangles touch. */
void func_free_01F41B40(HHObject *self)
{
    MapMesh mesh;
    short v[6];
    int i, j, k, x, z, cx, cz;
    int map;

    func_0012B7A0(self);
    map = func_free_01F4D128(func_00159D20());
    func_free_01F6C8B0(map, &mesh);
    for (i = 0; i < mesh.count; i++) {
        MapTri *tri = &mesh.tri[i];

        v[0] = mesh.pt[tri->pt[0]].x;
        v[1] = mesh.pt[tri->pt[0]].z;
        v[2] = mesh.pt[tri->pt[1]].x;
        v[3] = mesh.pt[tri->pt[1]].z;
        v[4] = mesh.pt[tri->pt[2]].x;
        v[5] = mesh.pt[tri->pt[2]].z;
        hhPrimAddFTri(self, v, RGB_FACE);
        cz = cx = 0;
        for (k = 0; k < 3; k++) {
            cx += mesh.pt[tri->pt[k]].x;
            cz += mesh.pt[tri->pt[k]].z;
        }
        cx /= 3;
        cz /= 3;
        for (j = 0; j < 3; j++) {
            if (tri->next[j] >= 0) {
                MapTri *next = &mesh.tri[tri->next[j]];

                z = x = 0;
                for (k = 0; k < 3; k++) {
                    x += mesh.pt[next->pt[k]].x;
                    z += mesh.pt[next->pt[k]].z;
                }
                hhPrimAddFLine(self, cx, cz, x / 3, z / 3, RGB_LINK);
            }
        }
    }
    func_free_01F6F5B8(self, func_free_01F6C708(map), func_free_01F6C748(map));
    func_0012B4A8(self);
}

void func_free_01F41DC0(int map, int cid)
{
    switch (map) {
    case 7:
        entered7 = cid;
        break;
    case 20:
        entered20 = cid;
        break;
    }
}

int func_free_01F41DF8(int map)
{
    return 0;
}

MapSpot *func_free_01F41E00(void)
{
    return spots;
}

int func_free_01F41E10(void)
{
    return spot_count;
}
