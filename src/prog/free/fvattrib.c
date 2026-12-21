extern char D_free_01FB41E0[], D_free_01FB41F8[];
#include "common.h"
#include "fmmap.h"

extern int D_free_01FE9810;
extern HHObject *D_free_01FE9BB0, *D_free_01FE9BB4;
extern struct ThingKind *D_free_01FE99AC;
extern struct GimmickSpot *D_free_01FE99B0;

struct PolygonList {
    unsigned short count, sizes[1];
};

struct MeshData {
    short vertices, triangles;
    MapTri tri[1];
};

extern struct PolygonList *D_free_01FE9818[];
extern unsigned short *D_free_01FE9898[], *D_free_01FE9A60[];
typedef struct ColorPoint {
    short x, z;
    unsigned char r, g, b, a;
} ColorPoint;

struct MapBoundary {
    short x0, z0, x1, z1;
    short map, x, z, other_map, other_x, other_z;
    char pad14[12];
};

struct BoundaryHit {
    int distance;
    MapPoint point;
};

extern struct MapBoundary *D_free_01FE9BA4;

extern void *D_free_01FE9BAC;
extern unsigned short *D_free_01FE9918[];
extern struct MeshData *D_free_01FE99E0[];
extern void *D_free_01FE9BA8;
extern struct BlendRow { unsigned char value[32]; } *D_free_01FE9998;
extern unsigned char (*D_free_01FE99A0)[32], *D_free_01FE99A8;
extern struct SpeedRow { unsigned short value[32]; } *D_free_01FE999C;
extern MapRecord *D_free_01FE99A4;
extern char *D_free_01F8D5D0[];
extern char (*D_free_01FE99B8)[24], (*D_free_01FE9B10[])[112];
extern int *D_free_01FE9AE0[];
extern struct ObjectInfo *D_free_01FE99B4;
extern void *D_free_01FE99BC;
extern void *D_free_01FE99C0;
extern void *D_free_01FE99C4;
extern void *D_free_01FE99C8;
extern void *D_free_01FE99CC;
extern void *D_free_01FE99D8;
extern void *D_free_01FE99D4;
extern void *D_free_01FE99D0;
extern void *D_free_01FE9994;
extern struct LightCurve *D_free_01FE9B24;
extern void *D_free_01FE9B28[];
extern void *D_free_01FE9AF4;
extern int *D_free_01FE9AF8[];

void func_free_01F6BB78(int *points, int *weights)
{
    int x = points[6] - points[0];
    int ax = points[1] - points[0];
    int bx = points[2] - points[0];
    int ay = points[4] - points[3];
    int by = points[5] - points[3];
    int y = points[7] - points[3];

    weights[2] = ax * by - bx * ay;
    weights[0] = x * by - bx * y;
    weights[1] = -x * ay + ax * y;
}

struct Barycentric {
    int u, v, area;
};

int func_free_01F6BBE8(struct Barycentric *weights)
{
    struct Barycentric w;
    if (weights->area == 0)
        return 0;
    w = *weights;
    if (w.area < 0) {
        w.area = -w.area;
        w.u = -w.u;
        w.v = -w.v;
    }
    if (w.u < 0 || w.u > w.area || w.v < 0 || w.v > w.area || w.u + w.v > w.area)
        return 0;
    return 1;
}

void func_free_01F6BC80(void)
{
    int archive;

    func_free_01F6C668();
    archive = hhFileArchiveLoad("map/mapdata.har");
    func_0015B928(archive);
    func_free_01F6BD60(archive);
    D_free_01FE9810 = archive;
}

void func_free_01F6BCD0(void)
{
    func_free_01F6C618();
    func_free_01F6C668();
    func_00114F88(D_free_01FE9810);
}

static inline void load_map_attributes(int archive)
{
    func_free_01F6C618();
    func_free_01F6C668();
    func_00114F88(D_free_01FE9810);
    D_free_01FE9810 = archive;
    func_free_01F6BD60(archive);
    func_free_01F31E50();
    func_free_01F31B28();
}

void func_free_01F6BD00(int archive)
{
    load_map_attributes(archive);
    return;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvattrib", D_free_01FB41E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvattrib", D_free_01FB41F8);

static inline int file_id(int group, int kind, int number)
{
    return (group << 24) | (kind << 16) | (number & 0xFFFF);
}
#define MAP_FILE(kind, number) file_id(2, kind, number)

static inline void load_map_files(int archive)
{
    int i;
    for (i = 0; i < 31; i++) {
        D_free_01FE9898[i] = func_free_01F6F348(archive, MAP_FILE(2, i));
        D_free_01FE9818[i] = func_free_01F6F348(archive, MAP_FILE(1, i));
        D_free_01FE9918[i] = func_free_01F6F348(archive, MAP_FILE(3, i));
        D_free_01FE99E0[i] = func_free_01F6F348(archive, MAP_FILE(6, i));
        D_free_01FE9A60[i] = func_free_01F6F348(archive, MAP_FILE(4, i));
        D_free_01FE9B28[i] = func_free_01F6F348(archive, MAP_FILE(8, i + 0x100));
    }
    D_free_01FE9BA8 = func_free_01F6F348(archive, MAP_FILE(6, 99));
    D_free_01FE9BAC = func_free_01F6F348(archive, MAP_FILE(1, 99));
    D_free_01FE99AC = func_free_01F6F390(archive, MAP_FILE(7, 1), D_free_01FB41E0);
    D_free_01FE99B0 = func_free_01F6F390(archive, MAP_FILE(7, 2), D_free_01FB41F8);
    D_free_01FE99C8 = func_free_01F6F390(archive, MAP_FILE(8, 31), "game/spdata.dat");
    D_free_01FE99CC = func_free_01F6F390(archive, MAP_FILE(8, 32), "game/tpdata.dat");
    D_free_01FE99C0 = func_free_01F6F390(archive, MAP_FILE(8, 13), "game/eventry.fmd");
    D_free_01FE99D8 = func_free_01F6F390(archive, MAP_FILE(8, 35), "game/rndmove.fmd");
    D_free_01FE9998 = func_free_01F6F348(archive, MAP_FILE(8, 0));
    D_free_01FE99B8 = func_free_01F6F348(archive, MAP_FILE(8, 36));
    D_free_01FE99BC = func_free_01F6F348(archive, MAP_FILE(8, 37));
    D_free_01FE999C = func_free_01F6F348(archive, MAP_FILE(8, 3));
    D_free_01FE9AF4 = func_free_01F6F348(archive, MAP_FILE(8, 4));
    D_free_01FE9994 = func_free_01F6F348(archive, MAP_FILE(8, 6));
    D_free_01FE99B4 = func_free_01F6F348(archive, MAP_FILE(8, 7));
    D_free_01FE9B10[0] = func_free_01F6F348(archive, MAP_FILE(8, 8));
    D_free_01FE9B10[1] = func_free_01F6F348(archive, MAP_FILE(8, 9));
    D_free_01FE9B10[2] = func_free_01F6F348(archive, MAP_FILE(8, 10));
    D_free_01FE9B10[3] = func_free_01F6F348(archive, MAP_FILE(8, 11));
    D_free_01FE9B10[4] = func_free_01F6F348(archive, MAP_FILE(8, 27));
    D_free_01FE9B24 = func_free_01F6F348(archive, MAP_FILE(8, 12));
    D_free_01FE99C4 = func_free_01F6F348(archive, MAP_FILE(8, 14));
    D_free_01FE99A0 = func_free_01F6F348(archive, MAP_FILE(8, 15));
    D_free_01FE99A4 = func_free_01F6F348(archive, MAP_FILE(8, 17));
    D_free_01FE99A8 = func_free_01F6F348(archive, MAP_FILE(8, 18));
    D_free_01FE9AF8[0] = func_free_01F6F348(archive, MAP_FILE(8, 19));
    D_free_01FE9AF8[1] = func_free_01F6F348(archive, MAP_FILE(8, 20));
    D_free_01FE9AF8[2] = func_free_01F6F348(archive, MAP_FILE(8, 21));
    D_free_01FE9AF8[3] = func_free_01F6F348(archive, MAP_FILE(8, 22));
    D_free_01FE9AF8[4] = func_free_01F6F348(archive, MAP_FILE(8, 28));
    D_free_01FE9AE0[0] = func_free_01F6F348(archive, MAP_FILE(8, 23));
    D_free_01FE9AE0[1] = func_free_01F6F348(archive, MAP_FILE(8, 24));
    D_free_01FE9AE0[2] = func_free_01F6F348(archive, MAP_FILE(8, 25));
    D_free_01FE9AE0[3] = func_free_01F6F348(archive, MAP_FILE(8, 26));
    D_free_01FE9AE0[4] = func_free_01F6F348(archive, MAP_FILE(8, 29));
    D_free_01FE9BA4 = func_free_01F6F348(archive, MAP_FILE(8, 30));
    D_free_01FE99D0 = func_free_01F6F348(archive, MAP_FILE(8, 33));
    D_free_01FE99D4 = func_free_01F6F348(archive, MAP_FILE(8, 34));
    func_free_01F6C390();
    func_free_01F6C380();
    func_free_01F6C388();
}

void func_free_01F6BD60(int archive)
{
    load_map_files(archive);
    return;
}

void func_free_01F6C278(void)
{
    ThingKind *thing, *p;
    GimmickSpot *spot, *q;
    int n = 0;
    for (p = D_free_01FE99AC; p->map; p++)
        n++;
    thing = func_0014A740(sizeof(*thing), n + 128);
    func_001BCF94(thing, D_free_01FE99AC, n * sizeof(*thing));
    if (D_free_01FE99AC)
        func_0014A530(D_free_01FE99AC);
    D_free_01FE99AC = thing;

    n = 0;
    for (q = D_free_01FE99B0; q->on; q++)
        n++;
    spot = func_0014A740(sizeof(*spot), n + 128);
    func_001BCF94(spot, D_free_01FE99B0, n * sizeof(*spot));
    if (D_free_01FE99B0)
        func_0014A530(D_free_01FE99B0);
    D_free_01FE99B0 = spot;
}

void func_free_01F6C380(void)
{
}

void func_free_01F6C388(void)
{
}

extern struct RegionPatch {
    int map, area, corner, point;
    MapPoint value;
} D_free_01F8D2A0[];

void func_free_01F6C390(void)
{
    int i, j;

    for (i = 0; i < 34; i++) {
        short *data = (short *)*(D_free_01FE9898 + D_free_01F8D2A0[i].map);
        if (data) {
            int count = data[0];
            short *offset = data + 1;
            short *area = NULL;
            struct PolygonList *polygon;
            MapPoint *points;

            j = 0;
            if (count > 0) {
                do {
                    int id;
                    area = (short *)((char *)data + offset[j]);
                    id = *area;
                    area += 2;
                    if (id == D_free_01F8D2A0[i].area)
                        break;
                } while (++j < count);
            }
            if (j == count)
                continue;
            polygon = (struct PolygonList *)area;
            points = (MapPoint *)((char *)polygon + sizeof(short) * (polygon->count + 2));
            for (j = 0; j < D_free_01F8D2A0[i].corner; j++)
                points += polygon->sizes[j] + 1;
            if (D_free_01F8D2A0[i].point < 0) {
                for (j = 0; j <= polygon->sizes[D_free_01F8D2A0[i].corner]; j++)
                    func_001433A8("%4d: <%6d, %6d, %6d, %6d>\n", j, points[j].x, points[j].z, points[j].attr, points[j].x6);
            } else {
                int x, z;
                points[D_free_01F8D2A0[i].point] = D_free_01F8D2A0[i].value;
                x = points[1].x;
                z = points[1].z;
                for (j = 2; j <= polygon->sizes[D_free_01F8D2A0[i].corner]; j++) {
                    if (points[j].x < x)
                        x = points[j].x;
                    if (points[j].z < z)
                        z = points[j].z;
                }
                points[0].x = x - 10;
                points[0].z = z - 9;
            }
        }
    }
}

void func_free_01F6C618(void)
{
    if (D_free_01FE9BB0)
        hhObjectDestroy(D_free_01FE9BB0);
    if (D_free_01FE9BB4)
        hhObjectDestroy(D_free_01FE9BB4);
}

void func_free_01F6C668(void)
{
    int i;

    D_free_01FE99AC = NULL;
    D_free_01FE99B0 = NULL;
    D_free_01FE9998 = NULL;
    D_free_01FE99B8 = NULL;
    D_free_01FE99BC = NULL;
    for (i = 0; i < 31; i++) {
        D_free_01FE9918[i] = NULL;
        D_free_01FE9818[i] = NULL;
        D_free_01FE9898[i] = NULL;
        D_free_01FE99E0[i] = NULL;
        D_free_01FE9A60[i] = NULL;
    }
    D_free_01FE9BB0 = NULL;
}

void *func_free_01F6C708(int mapno)
{
    void *list = NULL;

    mapno = func_free_01F6FAE8(mapno);
    if (mapno >= 1 && mapno <= 30)
        list = D_free_01FE9818[mapno];
    return list;
}

MapPoint *func_free_01F6C748(int mapno)
{
    MapPoint *result = NULL;
    unsigned short *p = func_free_01F6C708(func_free_01F6FAE8(mapno));

    if (p)
        result = (MapPoint *)((char *)p + sizeof(short) * (p[0] + 2));
    return result;
}

unsigned short *func_free_01F6C798(void)
{
    return D_free_01FE9BAC;
}

void *func_free_01F6C7A8(void)
{
    unsigned short *p = func_free_01F6C798();
    void *result = NULL;

    if (p)
        result = (char *)p + sizeof(short) * (p[0] + 2);
    return result;
}

unsigned short *func_free_01F6C7E0(int mapno)
{
    mapno = func_free_01F6FAE8(mapno);
    if (mapno < 1 || mapno > 30)
        func_001051D0("fvattrib.c", 0x312, "mapno >= eFMMAP_FREE_BEGIN && mapno <= eFMMAP_FREE_END");
    return D_free_01FE9918[mapno];
}

void *func_free_01F6C840(int mapno)
{
    unsigned short *p = func_free_01F6C7E0(func_free_01F6FAE8(mapno));

    return (char *)p + sizeof(short) * (p[0] + 2);
}

/* The triangle indices precede the vertices in the map collision data. */
void func_free_01F6C878(struct MeshData *data, MapMesh *mesh)
{
    mesh->x0 = data->vertices;
    mesh->count = data->triangles;
    mesh->tri = data->tri;
    mesh->pt = (MapPoint *)(mesh->tri + mesh->count);
}

int func_free_01F6C8B0(int mapno, MapMesh *mesh)
{
    struct MeshData *data;

    mapno = func_free_01F6FAE8(mapno);
    data = D_free_01FE99E0[mapno];

    if (!data)
        return 1;
    func_free_01F6C878(data, mesh);
    return 0;
}

int func_free_01F6C900(MapMesh *mesh)
{
    if (!D_free_01FE9BA8)
        return 1;
    func_free_01F6C878(D_free_01FE9BA8, mesh);
    return 0;
}

int func_free_01F6C938(int mapno, void *pos)
{
    MapMesh mesh;

    if (func_free_01F6C8B0(func_free_01F6FAE8(mapno), &mesh))
        return -1;
    return func_free_01F6ECA8(&mesh, pos);
}

int func_free_01F6C988(int mapno, void *pos)
{
    MapMesh mesh;

    if (func_free_01F6C8B0(func_free_01F6FAE8(mapno), &mesh))
        return -1;
    return func_free_01F6EE20(&mesh, pos);
}

int func_free_01F6C9D8(int mapno, int x, int z, void *out)
{
    float pos[3];

    pos[0] = x / 100.0f;
    pos[1] = 0;
    pos[2] = z / 100.0f;
    return func_free_01F6CA48(func_free_01F6FAE8(mapno), pos, out);
}

int func_free_01F6CA48(int mapno, Vec4 *pos, float *out)
{
    MapMesh mesh;
    int index;

    mapno = func_free_01F6FAE8(mapno);
    if (func_free_01F6C8B0(mapno, &mesh))
        return 1;
    index = func_free_01F6C938(mapno, pos);
    if (index < 0)
        index = func_free_01F6C988(mapno, pos);
    {
        int x = pos->x * 100.0f;
        int z = pos->z * 100.0f;
        MapPoint *pt = mesh.pt;
        MapTri *tri = &mesh.tri[index];
        int bx = pt[tri->pt[1]].x - pt[tri->pt[0]].x, bz = pt[tri->pt[1]].z - pt[tri->pt[0]].z;
        int cx = pt[tri->pt[2]].x - pt[tri->pt[0]].x, cz = pt[tri->pt[2]].z - pt[tri->pt[0]].z;
        int dx = x - pt[tri->pt[0]].x, dz = z - pt[tri->pt[0]].z;
        int denom = bx * cz - cx * bz;
        float u, v, w;

        if (!denom)
            return 1;
        u = (float)(dx * cz - cx * dz) / denom;
        v = (float)(-dx * bz + bx * dz) / denom;
        if (u + v > 1.0f) {
            float d = v - u;
            u = (1.0f - d) * 0.5f;
            v = (d + 1.0f) * 0.5f;
        }
        if (u < 0.0f) {
            u = 0.0f;
            v = func_001523F0(v, 0.0f, 1.0f);
        }
        if (v < 0.0f) {
            u = func_001523F0(u, 0.0f, 1.0f);
            v = 0.0f;
        }
        w = 1.0f - u - v;
        out[0] = (((ColorPoint *)pt)[tri->pt[0]].r * w + ((ColorPoint *)pt)[tri->pt[1]].r * u + ((ColorPoint *)pt)[tri->pt[2]].r * v) / 255.0f;
        out[1] = (((ColorPoint *)pt)[tri->pt[0]].g * w + ((ColorPoint *)pt)[tri->pt[1]].g * u + ((ColorPoint *)pt)[tri->pt[2]].g * v) / 255.0f;
        out[2] = (((ColorPoint *)pt)[tri->pt[0]].b * w + ((ColorPoint *)pt)[tri->pt[1]].b * u + ((ColorPoint *)pt)[tri->pt[2]].b * v) / 255.0f;
    }
    return 0;
}

int func_free_01F6CD60(int mapno, int tri, Vec4 *pos, int flags)
{
    MapPoint point;

    int result = func_free_01F6CDF8(func_free_01F6FAE8(mapno), tri, &point, flags);

    if (!result) {
        pos->x = point.x / 100.0f;
        pos->y = 0.0f;
        pos->z = point.z / 100.0f;
    }
    return result;
}

int func_free_01F6CDF8(int mapno, int tri, MapPoint *point, int flags)
{
    MapMesh mesh;
    int result = func_free_01F6C8B0(func_free_01F6FAE8(mapno), &mesh);

    if (result)
        return result;
    return func_free_01F6CE60(&mesh, tri, point, flags);
}

/* Use the shared edge when heading to an adjacent triangle. */
int func_free_01F6CE60(MapMesh *mesh, int index, MapPoint *out, int next)
{
    MapTri *tri = &mesh->tri[index];
    int i, count = 0, skip = -1;

    out->x = 0;
    out->z = 0;
    for (i = 0; i < 3; i++)
        if (tri->next[i] == next)
            skip = (i + 2) % 3;

    for (i = 0; i < 3; i++) {
        if (i != skip) {
            MapPoint *p = &mesh->pt[tri->pt[i]];

            out->x += p->x;
            out->z += p->z;
            count++;
        }
    }
    if (count > 1) {
        out->x /= count;
        out->z /= count;
    }
    return 0;
}

void func_free_01F6CF58(MapMesh *mesh, int index, Vec4 *pos)
{
    MapTri *tri = &mesh->tri[index];
    MapPoint *p[3];

    p[0] = &mesh->pt[tri->pt[0]];
    p[1] = &mesh->pt[tri->pt[1]];
    p[2] = &mesh->pt[tri->pt[2]];

    pos->x = (p[0]->x + p[1]->x + p[2]->x) / 300.0f;
    pos->y = 0.0f;
    pos->z = (p[0]->z + p[1]->z + p[2]->z) / 300.0f;
    pos->w = 0.0f;
}

struct MapEntrance {
    unsigned char from, to, count, pad;
    struct {
        short x, z;
    } point[1];
};


/* Pick a random entrance point from each matching record. */
int func_free_01F6D008(int from, int to, Vec4 *pos)
{
    struct MapEntrance *entry = D_free_01FE9994;
    int i, found = 0;

    while (entry->count) {
        if (entry->from == from && entry->to == to) {
            for (i = 0; i < entry->count; i++) {
                if (!func_0010CC00(i + 1)) {
                    pos->x = entry->point[i].x / 100.0f;
                    pos->y = 0.0f;
                    pos->z = entry->point[i].z / 100.0f;
                    found = 1;
                }
            }
        }
        entry = (struct MapEntrance *)&entry->point[entry->count];
    }
    return found;
}

int func_free_01F6D158(int mapno, void *pos, int exclude)
{
    void *data = NULL;

    mapno = func_free_01F6FAE8(mapno);
    if (mapno >= 1 && mapno <= 30)
        data = D_free_01FE9A60[mapno];
    return func_free_01F6EF50(data, pos, exclude);
}

int func_free_01F6D1B0(int mapno, void *pos)
{
    void *data = NULL;
    int result[2];

    mapno = func_free_01F6FAE8(mapno);
    if (mapno >= 1 && mapno <= 30)
        data = D_free_01FE9A60[mapno];
    if (!data)
        return -1;
    if (!func_free_01F6F060(data, pos, -1, result))
        return result[0];
    return -1;
}

__asm__(".align 3");
int func_free_01F6D228(int mapno, void *pos)
{
    void *data = NULL;

    mapno = func_free_01F6FAE8(mapno);
    if (mapno >= 1 && mapno <= 30)
        data = D_free_01FE9898[mapno];
    return func_free_01F6EF50(data, pos, -1);
}

int func_free_01F6D278(int map, int id, void *out)
{
    float *pos = out;
    short *data;
    map = func_free_01F6FAE8(map);
    data = (short *)D_free_01FE9898[map];
    if (!data)
        return 1;
    {
        int count = data[0];
        short *offset = data + 1;
        int x = 0, z = 0;
        int i, j;
        for (i = 0; i < count; i++) {
            short *area = (short *)((char *)data + offset[i]);
            if (area[0] == id) {
                unsigned short *polygon = (unsigned short *)(area + 2);
                MapPoint *points = (MapPoint *)((char *)polygon + sizeof(short) * (polygon[0] + 2));
                int corners = polygon[1];
                for (j = 0; j < corners; j++) {
                    x += points[j + 1].x;
                    z += points[j + 1].z;
                }
                if (polygon[1]) {
                    x /= corners;
                    z /= corners;
                }
                pos[0] = x / 100.0f;
                pos[1] = 0;
                pos[2] = z / 100.0f;
                return 0;
            }
        }
    }
    return 1;
}

int func_free_01F6D3C0(int cid, unsigned int kind)
{
    return D_free_01FE9998[kind].value[cid - 1];
}

void func_free_01F6D3E0(int cid, unsigned int kind, int value)
{
    D_free_01FE9998[kind].value[cid - 1] = value;
}

float func_free_01F6D400(int cid, unsigned int kind)
{
    return D_free_01FE999C[kind].value[cid - 1] / 1000.0f;
}

void func_free_01F6D440(int cid, unsigned int kind, int value)
{
    D_free_01FE999C[kind].value[cid - 1] = value;
}

void *func_free_01F6D460(int index)
{
    return D_free_01FE99A0[index];
}

MapRecord *func_free_01F6D478(int id)
{
    MapRecord *p = D_free_01FE99A4;
    MapRecord *found = NULL;

    while (p->id) {
        if (p->id == id) {
            found = p;
            break;
        }
        p++;
    }
    return found;
}

char *func_free_01F6D4C0(int index)
{
    return func_free_01F6D4E8(D_free_01FE99A8[index]);
}

char *func_free_01F6D4E8(int kind)
{
    char *name = NULL;

    if (kind >= 1 && kind <= 2)
        name = D_free_01F8D5D0[kind];
    return name;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvattrib", D_free_01FB42C0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvattrib", D_free_01FB42C8);

void *func_free_01F6D510(int cid)
{
    if (cid < 1 || cid > 16)
        func_001051D0("fvattrib.c", 0x5D0, "cid >= PID_BEGIN && cid < PID_MAX");
    return D_free_01FE99B8[cid];
}

void *func_free_01F6D570(int mapno, int kind)
{
    void *p = NULL;

    mapno = func_free_01F6FAE8(mapno);
    if (mapno > 0)
        p = D_free_01FE9B10[kind][mapno - 1];
    return p;
}

void *func_free_01F6D5C8(int index)
{
    return func_free_01F6D610(index, D_free_01FE9AF4);
}

void *func_free_01F6D5E8(int index, int kind)
{
    return func_free_01F6D610(index, D_free_01FE9AF8[kind]);
}

void *func_free_01F6D610(int index, int *data)
{
    return (char *)data + (data[1] * 32 + 8) * (index - 1);
}

void *func_free_01F6D630(int index, int mapno, int kind)
{
    return func_free_01F6D680(index, func_free_01F6FAE8(mapno), D_free_01FE9AE0[kind]);
}

void *func_free_01F6D680(int index, int mapno, int *data)
{
    char *row;

    mapno = func_free_01F6FAE8(mapno);
    row = (char *)data + (data[0] * 32 + 8) * (index - 1);
    return row + 8 + (mapno - 1) * 32;
}

/* Interpolate one channel of the daily lighting curve between samples. */
struct LightCurve {
    unsigned char channels, count;
    short pad;
    short value[1];
};


int func_free_01F6D6D8(int kind)
{
    int result;

    if (D_001D3914 == 0 || D_001D3914 == 5 || D_001D3914 == 7) {
        int minute, frame, rate, step, index, elapsed;
        int base, total, low, high, k, next;

        if (!D_free_01FE9B24)
            return 0;
        minute = func_0015AF80();
        frame = func_0015AFB0();
        rate = func_0015AB90();
        base = kind * D_free_01FE9B24->count;
        step = 1440 / (D_free_01FE9B24->count - 1);
        index = minute / step;
        total = step * rate;
        elapsed = minute * rate + frame;
        k = base + index;
        next = k + 1;
        elapsed -= index * step * rate;
        low = D_free_01FE9B24->value[k];
        high = D_free_01FE9B24->value[next];
        result = low + (high - low) * elapsed / total;
    } else {
        result = kind == 2 ? 1000 : 0;
    }
    return result;
}

struct NpcTable *func_free_01F6D7E8(void)
{
    return D_free_01FE99BC;
}

struct EventEntry *func_free_01F6D7F8(void)
{
    return D_free_01FE99C0;
}

struct AngelEntry *func_free_01F6D808(void)
{
    return D_free_01FE99C4;
}

SpIm *func_free_01F6D818(void)
{
    return D_free_01FE99C8;
}

int func_free_01F6D828(void)
{
    return (int)D_free_01FE99CC;
}

struct RoomTable *func_free_01F6D838(void)
{
    return D_free_01FE99D8;
}

void *func_free_01F6D848(void)
{
    return D_free_01FE99D4;
}

void *func_free_01F6D858(void)
{
    return D_free_01FE99D0;
}

struct ObjectInfo *func_free_01F6D868(int id)
{
    return &D_free_01FE99B4[id - 1];
}

/* Heights of a map's floor: units are centimetres. */
typedef struct HeightPoint {
    short x, y, z;
} HeightPoint;

typedef struct HeightTri {
    short pt[3];
} HeightTri;

struct HeightMesh {
    short points, triangles;
    HeightPoint pt[1];
};

float func_free_01F6D888(int map, Vec4 *pos)
{
    int points[8];
    struct Barycentric weights;
    MapPoint p, a, b, near, nearest;
    struct HeightMesh *mesh;
    HeightPoint *pt;
    HeightTri *tri, *t;
    float best = 0.0f, height, u, v;
    int level;
    int i, j, found;

    map = func_free_01F6FAE8(map);
    if (map < 1 || map > 30)
        return best;
    mesh = D_free_01FE9B28[map];
    if (!mesh)
        return best;
    pt = mesh->pt;
    tri = (HeightTri *)&mesh->pt[mesh->points];
    found = 0;
    p.x = floorf(pos->x * 100.0f + 0.5f);
    p.z = floorf(pos->z * 100.0f + 0.5f);
    for (i = 0; i < mesh->triangles; i++) {
        t = &tri[i];
        points[0] = pt[t->pt[0]].x;
        points[3] = pt[t->pt[0]].z;
        points[1] = pt[t->pt[1]].x;
        points[4] = pt[t->pt[1]].z;
        points[2] = pt[t->pt[2]].x;
        points[5] = pt[t->pt[2]].z;
        points[6] = p.x;
        points[7] = p.z;
        func_free_01F6BB78(points, (int *)&weights);
        if (!func_free_01F6BBE8(&weights))
            continue;
        if (weights.area < 0) {
            weights.area = -weights.area;
            weights.u = -weights.u;
            weights.v = -weights.v;
        }
        u = (float)weights.u / weights.area;
        v = (float)weights.v / weights.area;
        level = pt[tri[i].pt[0]].y * (1.0f - u - v) + pt[tri[i].pt[1]].y * u + pt[tri[i].pt[2]].y * v;
        height = level / 100.0f;
        if (fabs(best) < fabs(height))
            best = height;
        found = 1;
    }
    if (found)
        return best;
    if (map == 6)
        return 0.0f;
    best = -6.8056469327705772e+38f;
    for (i = 0; i < mesh->triangles; i++) {
        int min, prev;
        t = &tri[i];
        prev = 2;
        min = 0x7FFFFFFF;
        for (j = 0; j < 3; prev = j++) {
            int dist;
            a.x = pt[t->pt[j]].x;
            a.z = pt[t->pt[j]].z;
            b.x = pt[t->pt[prev]].x;
            b.z = pt[t->pt[prev]].z;
            dist = func_free_01F6E1F8(&p, &a, &b, &near);
            if (dist < min) {
                nearest = near;
                min = dist;
            }
        }
        if (min < 400) {
            points[6] = nearest.x;
            points[7] = nearest.z;
            func_free_01F6BB78(points, (int *)&weights);
            if (weights.area < 0) {
                weights.area = -weights.area;
                weights.u = -weights.u;
                weights.v = -weights.v;
            }
            u = (float)weights.u / weights.area;
            v = (float)weights.v / weights.area;
            level = pt[tri[i].pt[0]].y * (1.0f - u - v) + pt[tri[i].pt[1]].y * u + pt[tri[i].pt[2]].y * v;
            height = level * sqrtf(400 - min) / 20.0f / 100.0f;
            if (height > best)
                best = height;
        }
    }
    if (best > -6.8056469327705772e+38f)
        return best;
    return 0.0f;
}

void *func_free_01F6DEC0(int mapno, float *pos, void *out)
{
    int x = pos[0] * 100.0f;
    int z = pos[2] * 100.0f;

    return func_free_01F6DF30(func_free_01F6FAE8(mapno), x, z, out);
}

void *func_free_01F6DF30(int map, int x, int z, struct BoundaryHit *out)
{
    MapPoint point, a, b, nearest, projection, side;
    struct MapBoundary *p, *best = NULL;
    out->distance = 0x7FFFFFFF;
    point.x = x;
    point.z = z;
    map = func_free_01F6FAE8(map);
    for (p = D_free_01FE9BA4; p->map; p++) {
        if (p->map == map || p->other_map == map) {
            int dist;
            a.x = p->x0;
            a.z = p->z0;
            b.x = p->x1;
            b.z = p->z1;
            dist = func_free_01F6E1F8(&point, &a, &b, &nearest);
            if (dist >= 0 && dist <= out->distance) {
                side.x = map == p->map ? p->x : p->other_x;
                side.z = map == p->map ? p->z : p->other_z;
                if (func_free_01F6E1F8(&side, &a, &b, &projection) >= dist) {
                    out->point = nearest;
                    best = p;
                    out->distance = dist;
                }
            }
        }
    }
    return best;
}

void *func_free_01F6E0A8(void)
{
    return D_free_01FE9BA4;
}

int func_free_01F6E0B8(MapPoint *p, MapPoint *a, MapPoint *b, MapPoint *out)
{
    MapPoint ap, ab, bp, projection, delta;
    int dot, length;
    ap.x = p->x - a->x;
    ap.z = p->z - a->z;
    ab.x = b->x - a->x;
    ab.z = b->z - a->z;
    dot = ap.x * ab.x + ap.z * ab.z;
    if (dot < 0)
        return -1;
    bp.x = p->x - b->x;
    bp.z = p->z - b->z;
    if (-(bp.x * ab.x + bp.z * ab.z) < 0)
        return -1;
    length = ab.x * ab.x + ab.z * ab.z;
    if (length == 0.0f)
        return -1;
    projection.x = ab.x * dot / length;
    projection.z = ab.z * dot / length;
    out->x = a->x + projection.x;
    out->z = a->z + projection.z;
    delta.x = ap.x - projection.x;
    delta.z = ap.z - projection.z;
    return delta.x * delta.x + delta.z * delta.z;
}

int func_free_01F6E1F8(MapPoint *p, MapPoint *a, MapPoint *b, MapPoint *out)
{
    MapPoint delta;
    int dist = func_free_01F6E0B8(p, a, b, out);
    if (dist < 0) {
        int other;
        delta.x = a->x - p->x;
        delta.z = a->z - p->z;
        *out = *a;
        dist = delta.x * delta.x + delta.z * delta.z;
        delta.x = b->x - p->x;
        delta.z = b->z - p->z;
        other = delta.x * delta.x + delta.z * delta.z;
        if (other < dist) {
            *out = *b;
            dist = other;
        }
    }
    return dist;
}

float func_free_01F6E2F0(MapPoint *p, MapPoint *a, MapPoint *b, Vec4 *out)
{
    MapPoint ap, ab, bp;
    float scale, x, z, dx, dz;
    int dot, length;
    ap.x = p->x - a->x;
    ap.z = p->z - a->z;
    ab.x = b->x - a->x;
    ab.z = b->z - a->z;
    dot = ap.x * ab.x + ap.z * ab.z;
    if (dot < 0)
        return -1;
    bp.x = p->x - b->x;
    bp.z = p->z - b->z;
    if (-(bp.x * ab.x + bp.z * ab.z) < 0)
        return -1;
    length = ab.x * ab.x + ab.z * ab.z;
    scale = (float)dot / length;
    x = ab.x * scale;
    z = ab.z * scale;
    dx = ap.x - x;
    dz = ap.z - z;
    out->x = (a->x + x) / 100.0f;
    out->z = (a->z + z) / 100.0f;
    return dx * dx + dz * dz;
}

/* Whether a point is outside a region: zero when it is in every outline. */
int func_free_01F6E460(int x, int z, struct PolygonList *area, MapPoint *points)
{
    MapPoint from, to;
    int i, j, k, tries;

    from.x = x;
    from.z = z;
    for (i = 0; i <= area->count; i++) {
        MapPoint *start;
        to = *points++;
        start = points;
        tries = 1;
        if (i == 0 && to.attr == 0)
            tries = 2;
        for (j = 0; j < tries; j++) {
            MapPoint *prev;
            int hits = 0, skip = 0, first = 0;
            int maxx = 0x80000000, maxz = 0x80000000;

            points = start;
            prev = points + area->sizes[i] - 1;
            for (k = 0; k < area->sizes[i]; k++) {
                if (start[k].x > maxx)
                    maxx = start[k].x;
                if (start[k].z > maxz)
                    maxz = start[k].z;
                if (skip) {
                    skip = 0;
                } else if (k != area->sizes[i] - 1 || !first) {
                    switch ((unsigned int)func_free_01F6E8F8(prev, points, &from, &to)) {
                    case 0:
                        break;
                    case 1:
                    case 3:
                        hits++;
                        break;
                    case 2:
                        if (func_free_01F6EBD8(prev, &start[(k + 1) % area->sizes[i]], &from, &to))
                            hits++;
                        if (k)
                            skip = 1;
                        else
                            first = 1;
                        break;
                    }
                }
                prev = points++;
            }
            if (!(hits & 1))
                return 1;
            to.x = maxx + 10;
            to.z = maxz + 10;
        }
    }
    return 0;
}

int func_free_01F6E718(int mapno, MapPoint *from, MapPoint *to)
{
    void *list;
    MapPoint *points;

    mapno = func_free_01F6FAE8(mapno);
    list = func_free_01F6C708(mapno);
    points = func_free_01F6C748(mapno);
    return func_free_01F6E800(list, points, from, to);
}

int func_free_01F6E780(int mapno, Vec4 *from, Vec4 *to)
{
    MapPoint a, b;

    a.x = from->x * 100.0f;
    a.z = from->z * 100.0f;
    b.x = to->x * 100.0f;
    b.z = to->z * 100.0f;
    return func_free_01F6E718(mapno, &a, &b);
}

int func_free_01F6E800(void *data, MapPoint *point, MapPoint *from, MapPoint *to)
{
    struct PolygonList *list = data;
    int i, j;

    for (i = 0; i <= *(unsigned short *)data; i++) {
        MapPoint *prev;

        point++;
        prev = point + list->sizes[i] - 1;
        for (j = 0; j < list->sizes[i]; j++) {
            int hit = func_free_01F6E8F8(prev, point, from, to);

            if (hit) {
                if ((unsigned int)hit < 4)
                    return 1;
            }
            prev = point++;
        }
    }
    return 0;
}

int func_free_01F6E8F8(MapPoint *a, MapPoint *b, MapPoint *c, MapPoint *d)
{
    MapPoint ab, cd, ac;
    int denom, u, v;

    ab.x = b->x - a->x;
    ab.z = b->z - a->z;
    cd.x = d->x - c->x;
    cd.z = d->z - c->z;
    denom = cd.x * ab.z - ab.x * cd.z;
    if (!denom)
        return 0;
    ac.x = c->x - a->x;
    ac.z = c->z - a->z;
    u = cd.x * ac.z - ac.x * cd.z;
    v = ab.x * ac.z - ac.x * ab.z;
    if (denom < 0) {
        u = -u;
        v = -v;
        denom = -denom;
    }
    if ((v == 0 || v == denom) && u >= 0 && u <= denom)
        return 3;
    if ((u == 0 || u == denom) && v >= 0 && v <= denom)
        return 2;
    if (u > 0 && u < denom && v > 0 && v < denom)
        return 1;
    return 0;
}

int func_free_01F6EA28(MapPoint *a, MapPoint *b, MapPoint *c, MapPoint *d, Vec4 *pos)
{
    MapPoint ab, cd, ac;
    int denom, u, v;

    ab.x = b->x - a->x;
    ab.z = b->z - a->z;
    cd.x = d->x - c->x;
    cd.z = d->z - c->z;
    denom = cd.x * ab.z - ab.x * cd.z;
    if (!denom)
        return 0;
    ac.x = c->x - a->x;
    ac.z = c->z - a->z;
    u = cd.x * ac.z - ac.x * cd.z;
    v = ab.x * ac.z - ac.x * ab.z;
    if (denom < 0) {
        u = -u;
        v = -v;
        denom = -denom;
    }
    if (u < 0 || u > denom || v < 0 || v > denom)
        return 0;
    pos->x = c->x + floorf((float)(cd.x * v) / denom + 0.5f);
    pos->z = c->z + floorf((float)(cd.z * v) / denom + 0.5f);
    return 1;
}

int func_free_01F6EBD8(MapPoint *a, MapPoint *b, MapPoint *c, MapPoint *d)
{
    MapPoint ab, cd, ac;
    int denom, u;

    ab.x = b->x - a->x;
    ab.z = b->z - a->z;
    cd.x = d->x - c->x;
    cd.z = d->z - c->z;
    denom = cd.x * ab.z - ab.x * cd.z;
    if (!denom)
        return 0;
    ac.x = c->x - a->x;
    ac.z = c->z - a->z;
    u = cd.x * ac.z - ac.x * cd.z;
    if (denom < 0) {
        u = -u;
        denom = -denom;
    }
    if (u >= 0 && u <= denom)
        return 1;
    return 0;
}

/* Locate a point in the floor mesh using barycentric coordinates. */
int func_free_01F6ECA8(MapMesh *mesh, Vec4 *pos)
{
    int x = floorf(pos->x * 100.0f + 0.5f);
    int z = floorf(pos->z * 100.0f + 0.5f);
    MapPoint *pt = mesh->pt;
    int i;

    for (i = 0; i < mesh->count; i++) {
        MapTri *tri = &mesh->tri[i];
        int bx = pt[tri->pt[1]].x - pt[tri->pt[0]].x, bz = pt[tri->pt[1]].z - pt[tri->pt[0]].z;
        int cx = pt[tri->pt[2]].x - pt[tri->pt[0]].x, cz = pt[tri->pt[2]].z - pt[tri->pt[0]].z;
        int dx = x - pt[tri->pt[0]].x, dz = z - pt[tri->pt[0]].z;
        int denom = bx * cz - cx * bz;
        int u = dx * cz - cx * dz;
        int v = -dx * bz + bx * dz;

        if (!denom)
            continue;
        if (denom < 0) {
            u = -u;
            v = -v;
            denom = -denom;
        }
        if (u >= 0 && u <= denom && v >= 0 && v <= denom && u + v <= denom)
            return i;
    }
    return -1;
}

/* Find the nearest nondegenerate triangle by its centre. */
int func_free_01F6EE20(MapMesh *mesh, Vec4 *pos)
{
    MapPoint *pt = mesh->pt;
    int min = 0x7FFFFFFF, found = -1;
    int i = 0;
    int x = pos->x * 100.0f;
    int z = pos->z * 100.0f;

    for (; i < mesh->count; i++) {
        MapTri *tri = &mesh->tri[i];
        int bx = pt[tri->pt[1]].x - pt[tri->pt[0]].x, bz = pt[tri->pt[1]].z - pt[tri->pt[0]].z;
        int cx = pt[tri->pt[2]].x - pt[tri->pt[0]].x, cz = pt[tri->pt[2]].z - pt[tri->pt[0]].z;
        int dist;

        if (bx * cz != cx * bz) {
            int dx = (pt[tri->pt[0]].x + pt[tri->pt[1]].x + pt[tri->pt[2]].x) / 3 - x;
            int dz = (pt[tri->pt[0]].z + pt[tri->pt[1]].z + pt[tri->pt[2]].z) / 3 - z;

            dist = dx * dx + dz * dz;
            if (dist < min) {
                min = dist;
                found = i;
            }
        }
    }
    return found;
}

int func_free_01F6EF50(short *data, Vec4 *pos, int preferred)
{
    int x, z, count, i;
    int found;
    short *offset;

    if (!data)
        return -1;
    x = pos->x * 100.0f;
    z = pos->z * 100.0f;
    count = data[0];
    offset = data + 1;
    found = -1;
    i = 0;
    if (count > 0) {
        do {
            short *area = (short *)((char *)data + offset[i]);
            int id = *area;
            unsigned short *polygon = (unsigned short *)(area += 2);
            void *points = (char *)polygon + sizeof(short) * (polygon[0] + 2);

            if (!func_free_01F6E460(x, z, polygon, points)) {
                if (preferred == id) {
                    found = id;
                    break;
                }
                if (found < 0)
                    found = id;
            }
        } while (++i < count);
    }
    return found;
}

int func_free_01F6F060(short *data, Vec4 *pos, int preferred, int *result)
{
    MapPoint point, nearest;
    int i, count;
    result[0] = func_free_01F6EF50(data, pos, preferred);
    if (result[0] >= 0) {
        result[1] = 0;
        return 0;
    }
    {
        short *offset;
        result[1] = 0x7FFFFFFF;
        result[0] = -1;
        point.x = pos->x * 100.0f;
        point.z = pos->z * 100.0f;
        count = data[0];
        offset = data + 1;
        for (i = 0; i < count; i++) {
            short *area = (short *)((char *)data + offset[i]);
            int id = *area;
            unsigned short *polygon = (unsigned short *)(area + 2);
            MapPoint *points = (MapPoint *)((char *)polygon + sizeof(short) * (polygon[0] + 2));
            MapPoint *prev = &points[polygon[1]];
            MapPoint *current = points + 1;
            int j, best = 0x7FFFFFFF;
            for (j = 0; j < polygon[1]; j++) {
                int dist = func_free_01F6E1F8(&point, current, prev, &nearest);
                if (dist < best)
                    best = dist;
                prev = current++;
            }
            if (best < result[1]) {
                result[0] = id;
                result[1] = best;
            }
        }
    }
    return 0;
}

int func_free_01F6F1E0(int map, int tri, Vec4 *pos)
{
    MapMesh mesh;
    MapPoint point, vertices[3], nearest;
    int dist[3];
    int i, best;
    MapTri *triangle;
    if (func_free_01F6C8B0(map, &mesh))
        return -1;
    point.x = pos->x * 100.0f;
    point.z = pos->z * 100.0f;
    triangle = &mesh.tri[tri];
    for (i = 0; i < 3; i++) {
        vertices[i].x = mesh.pt[triangle->pt[i]].x;
        vertices[i].z = mesh.pt[triangle->pt[i]].z;
    }
    dist[0] = func_free_01F6E1F8(&point, &vertices[0], &vertices[1], &nearest);
    dist[1] = func_free_01F6E1F8(&point, &vertices[1], &vertices[2], &nearest);
    dist[2] = func_free_01F6E1F8(&point, &vertices[2], &vertices[0], &nearest);
    best = dist[0] < dist[1] ? dist[0] : dist[1];
    return best < dist[2] ? best : dist[2];
}

void *func_free_01F6F348(int archive, int id)
{
    void *data = NULL;

    if (func_00115038(archive, id))
        data = func_00115A78(id);
    return data;
}

/* The name is where the data came from before it was archived. */
void *func_free_01F6F390(int archive, int id, const char *name)
{
    return func_free_01F6F348(archive, id);
}

struct ThingKind *func_free_01F6F3A8(void)
{
    return D_free_01FE99AC;
}

struct GimmickSpot *func_free_01F6F3B8(void)
{
    return D_free_01FE99B0;
}

#define MAP_RGBA(r, g, b, a) ((r) | ((unsigned)(a) << 24) | (((b) << 16) | ((g) << 8)))

static inline void create_map_primitive(HHObject **slot)
{
    HHObject *obj, *scaled;
    *slot = hhPrimCreate(10);
    func_00122A40(*slot, 0);
    func_001213D8(*slot, 1);
    obj = *slot;
    obj->flags |= 0x440000;
    obj->pos[0] = 0.0f;
    obj->pos[1] = 0.0f;
    obj->pos[2] = 0.0f;
    hhObjectEulerSet(*slot, 0x4000, 0, 0);
    scaled = *slot;
    scaled->flags |= 0x440000;
    scaled->scale[0] = 0.01f;
    scaled->scale[1] = 0.01f;
    scaled->scale[2] = 0.01f;
    scaled->flags = (scaled->flags & ~0x200000) |
        ((scaled->scale[0] != 1.0f || scaled->scale[1] != 1.0f || scaled->scale[2] != 1.0f) << 21);
    func_001229B8(*slot, 2, 2);
    func_0012B7A0(*slot);
}

void func_free_01F6F3C8(int map)
{
    short *data, *offset;
    int i, count, at;
    unsigned short *polygon;

    if (D_free_01FE9BB0) {
        hhObjectDestroy(D_free_01FE9BB0);
        D_free_01FE9BB0 = NULL;
        return;
    }
    create_map_primitive(&D_free_01FE9BB0);
    data = (short *)D_free_01FE9A60[map];
    if (data) {
        count = data[0];
        offset = data + 1;
        for (i = 0; i < count; i++) {
            polygon = (unsigned short *)((char *)data + offset[i]);
            polygon += 2;
            func_free_01F6F5B8(D_free_01FE9BB0, polygon, (MapPoint *)((char *)polygon + sizeof(short) * (polygon[0] + 2)));
        }
    }
    data = (short *)D_free_01FE9898[map];
    if (data) {
        count = data[0];
        offset = data + 1;
        for (i = 0; i < count; i++) {
            polygon = (unsigned short *)((char *)data + offset[i]);
            polygon += 2;
            func_free_01F6F5B8(D_free_01FE9BB0, polygon, (MapPoint *)((char *)polygon + sizeof(short) * (polygon[0] + 2)));
        }
    }
    func_0012B4A8(D_free_01FE9BB0);
}
#ifdef NON_MATCHING /* Marker color selection and loop spills differ. */
void func_free_01F6F5B8(HHObject *self, unsigned short *polygon, MapPoint *points)
{
    short marker[6];
    int i, j;
    for (i = 0; i <= polygon[0]; i++) {
        MapPoint *prev = points + polygon[i + 1];
        marker[0] = points->x;
        marker[1] = points->z;
        marker[2] = points->x - 5;
        marker[3] = points->z - 20;
        marker[4] = points->x + 5;
        marker[5] = points->z - 20;
        points++;
        hhPrimAddFTri(self, marker, 0xFF00FF00);
        for (j = 0; j < polygon[i + 1]; j++) {
            int color = !j ? 0xFF : 0xFFFF;
            if (!j)
                color |= 0xFFFF0000;
            else
                color |= 0xFF000000;
            hhPrimAddFLine(self, points->x, points->z, prev->x, prev->z, color);
            prev = points++;
        }
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvattrib", func_free_01F6F5B8);
#endif

static inline void reload_map_tables(void)
{
    int size;
    ThingKind *things;
    GimmickSpot *spots;
    size = func_00114A30(D_free_01FB41E0);
    if (size > 0) {
        things = func_0014A420(size);
        if (things) {
            if (D_free_01FE99AC)
                func_0014A530(D_free_01FE99AC);
            D_free_01FE99AC = things;
            hhFileLoadByName(D_free_01FB41E0, things);
        }
    }
    size = func_00114A30(D_free_01FB41F8);
    if (size > 0) {
        spots = func_0014A420(size);
        if (spots) {
            if (D_free_01FE99B0)
                func_0014A530(D_free_01FE99B0);
            D_free_01FE99B0 = spots;
            hhFileLoadByName(D_free_01FB41F8, spots);
        }
    }
    func_free_01F6C278();
}

void func_free_01F6F718(void)
{
    reload_map_tables();
    return;
}

#ifdef NON_MATCHING /* The unused remainder check precedes the message arguments. */
static inline int wrap3(int i)
{
    return i % 3;
}

void func_free_01F6F7F8(int map)
{
    MapMesh mesh;
    struct { short x, z; } marker[3];
    int i, j;
    if (D_free_01FE9BB4) {
        hhObjectDestroy(D_free_01FE9BB4);
        D_free_01FE9BB4 = NULL;
        return;
    }
    map = func_free_01F6FAE8(map);
    create_map_primitive(&D_free_01FE9BB4);
    func_free_01F6C8B0(map, &mesh);
    for (i = 0; i < mesh.x0; i++) {
        ColorPoint *p = (ColorPoint *)(i * 8 + (int)mesh.pt);
        unsigned char r, g, b;
        unsigned int color;
        marker[0].x = p->x;
        marker[0].z = p->z;
        marker[1].x = p->x - 5;
        marker[1].z = p->z - 20;
        marker[2].x = p->x + 5;
        marker[2].z = p->z - 20;
        b = p->b;
        g = p->g;
        r = p->r;
        color = MAP_RGBA(r >> 1, g >> 1, b >> 1, 0x7F);
        func_001433A8("VertexColor [%3d/%3d] (%5d,%5d) %3d %3d %3d\n",
                      i, mesh.x0, p->x, p->z, r, g, b);
        hhPrimAddFTri(D_free_01FE9BB4, (short *)marker, color);
    }
    for (i = 0; i < mesh.count; i++) {
        func_001433A8("Tri %4d: %5d %5d %5d\n", i, mesh.tri[i].next[0], mesh.tri[i].next[wrap3(1)], mesh.tri[i].next[2]);
        for (j = 0; j < 3; j++) {
            hhPrimAddFLine(D_free_01FE9BB4, mesh.pt[mesh.tri[i].pt[j]].x, mesh.pt[mesh.tri[i].pt[j]].z,
                           mesh.pt[mesh.tri[i].pt[(j + 1) % 3]].x, mesh.pt[mesh.tri[i].pt[(j + 1) % 3]].z, 0xFF008000);
        }
    }
    func_0012B4A8(D_free_01FE9BB4);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvattrib", func_free_01F6F7F8);
#endif

int func_free_01F6FAE8(int mapno)
{
    switch (mapno) {
    case 3:
        mapno = 5;
        break;
    case 27:
        mapno = 10;
        break;
    }
    return mapno;
}

int func_free_01F6FB18(int map, Vec4 *pos, int rot, int cid, struct MenuEntry **list, int max)
{
    ThingKind *p;
    int count = 0;
    int mask = (1 << cid) >> 1;
    int x = -floorf(-(pos->x * 100.0f));
    int z = -floorf(-(pos->z * 100.0f));
    for (p = func_free_01F6F3A8(); p->map; p++) {
        if (p->mask & mask) {
            if (map) {
                int current = map;
                if (p->type == 1)
                    current = func_free_01F70DE0(map);
                if (current != p->map || x < p->x0 || x > p->x1 || z < p->y0 || z > p->y1)
                    continue;
            }
            list[count++] = (struct MenuEntry *)p;
            if (count >= max)
                break;
        }
    }
    return count;
}

int func_free_01F6FCA0(int no, int cid, Gimmick **list, int max)
{
    int mask = (1 << cid) >> 1;
    ThingKind *p;
    int count = 0;
    for (p = func_free_01F6F3A8(); p->map; p++) {
        if (p->type == 2 && p->number == no && (p->mask & mask)) {
            list[count++] = (Gimmick *)p;
            if (count >= max)
                break;
        }
    }
    return count;
}

void *func_free_01F6FDA0(int map, Vec4 *pos, int cid)
{
    ThingKind *p;
    int x, z;
    int mask;
    map = func_free_01F70DE0(map);
    mask = (1 << cid) >> 1;
    x = -floorf(-(pos->x * 100.0f));
    z = -floorf(-(pos->z * 100.0f));
    if (!cid)
        mask = 0xFFFF;
    for (p = func_free_01F6F3A8(); p->map; p++) {
        if (p->type == 1 && p->map == map && (p->mask & mask) &&
            x >= p->x0 && x <= p->x1 && z >= p->y0 && z <= p->y1)
            return p;
    }
    return NULL;
}

struct ThingKind *func_free_01F6FEE8(int map, int kind)
{
    struct ThingKind *p;

    map = func_free_01F70DE0(map);
    for (p = func_free_01F6F3A8(); p->map; p++)
        if (p->type == 1 && p->map == map && p->kind == kind)
            return p;
    return NULL;
}

struct ThingKind *func_free_01F6FF70(int id)
{
    struct ThingKind *p;

    for (p = func_free_01F6F3A8(); p->map; p++)
        if (p->id == id)
            return p;
    return NULL;
}

void *func_free_01F6FFD0(int map, Vec4 *pos, int cid, int no)
{
    ThingKind *p;
    int x = 0x80000000, z = 0x80000000;
    int mask = (1 << cid) >> 1;
    if (pos) {
        x = -floorf(-(pos->x * 100.0f));
        z = -floorf(-(pos->z * 100.0f));
    }
    for (p = func_free_01F6F3A8(); p->map; p++) {
        if (p->type != 2 || p->number != no || p->map != map)
            continue;
        if (p->mask && !(p->mask & mask))
            continue;
        if (!pos || (x >= p->x0 && x <= p->x1 && z >= p->y0 && z <= p->y1))
            return p;
    }
    return NULL;
}

int func_free_01F70138(int map, int cid, int no, ThingKind **list, int max)
{
    int mask = (1 << cid) >> 1;
    ThingKind *p;
    int count = 0;
    for (p = func_free_01F6F3A8(); p->map; p++) {
        if (p->type == 2 && p->number == no && p->map == map && (p->mask & mask)) {
            list[count++] = p;
            if (count >= max)
                break;
        }
    }
    return count;
}

int func_free_01F70268(void *thing, GimmickSpot **list, int max)
{
    GimmickSpot *spot;
    int i, count = 0;

    for (spot = func_free_01F6F3B8(); spot->on; spot++) {
        for (i = 0; i < spot->on; i++) {
            if (*(unsigned short *)thing == spot->thing[i]) {
                list[count++] = spot;
                if (count >= max)
                    return count;
            }
        }
    }
    return count;
}

int func_free_01F70320(void *thing)
{
    GimmickSpot *spot;
    int i, count = 0;

    for (spot = func_free_01F6F3B8(); spot->on; spot++)
        for (i = 0; i < spot->on; i++)
            if (*(unsigned short *)thing == spot->thing[i])
                count++;
    return count;
}

int func_free_01F703A8(int map, int cid, struct SpotMatch *list, int max)
{
    GimmickSpot *spot;
    int count = 0, i;
    for (spot = func_free_01F6F3B8(); spot->on; spot++) {
        for (i = 0; i < spot->on; i++) {
            ThingKind *p;
            for (p = func_free_01F6F3A8(); p->map; p++)
                if (p->id == spot->thing[i])
                    break;
            if (p->map && p->map == map && p->type == 2) {
                list[count].number = p->number;
                list[count].spot = spot;
                if (++count >= max)
                    goto done;
            }
        }
    }
done:
    return count;
}

struct GimmickSpot *func_free_01F70500(int id)
{
    struct GimmickSpot *p;

    for (p = func_free_01F6F3B8(); p->on; p++)
        if (p->id == id)
            return p;
    return NULL;
}

extern const char *D_free_01F8D5E0[];
extern void (*D_free_01F8D5F0[])(void *);

static inline void edit_map_things(void)
{
    HHObject *marker = hhPrimCreate(10);
    ThingKind *thing;
    func_00122A40(marker, 0);
    func_001213D8(marker, 1);
    marker->pos[0] = 0;
    marker->pos[1] = 0;
    marker->pos[2] = 0;
    marker->flags |= 0x440000;
    hhObjectEulerSet(marker, 0x4000, 0, 0);
    marker->scale[2] = marker->scale[1] = marker->scale[0] = 0.01f;
    marker->flags |= 0x440000;
    marker->flags = (marker->flags & ~0x200000) |
        ((marker->scale[0] != 1.0f || marker->scale[1] != 1.0f || marker->scale[2] != 1.0f) << 21);
    func_001229B8(marker, 2, 2);
    for (;;) {
        int index;
        func_free_01F70B80(marker);
        thing = func_free_01F70698();
        if (!thing)
            break;
        index = func_0015B610(D_free_01F8D5E0, 10, 10);
        if (index >= 0)
            D_free_01F8D5F0[index](thing);
    }
    hhObjectDestroy(marker);
}

void func_free_01F70560(void)
{
    edit_map_things();
    return;
}
