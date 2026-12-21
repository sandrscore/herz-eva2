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

extern unsigned short *D_free_01FE9BAC, *D_free_01FE9918[];
extern struct MeshData *D_free_01FE99E0[], *D_free_01FE9BA8;
extern struct BlendRow { unsigned char value[32]; } *D_free_01FE9998;
extern unsigned char (*D_free_01FE99A0)[32], *D_free_01FE99A8;
extern struct SpeedRow { unsigned short value[32]; } *D_free_01FE999C;
extern MapRecord *D_free_01FE99A4;
extern char *D_free_01F8D5D0[];
extern char (*D_free_01FE99B8)[24], (*D_free_01FE9B10[])[112];
extern int *D_free_01FE9AE0[];
extern struct ObjectInfo *D_free_01FE99B4;
extern struct NpcTable *D_free_01FE99BC;
extern struct EventEntry *D_free_01FE99C0;
extern struct AngelEntry *D_free_01FE99C4;
extern SpIm *D_free_01FE99C8;
extern SpIntercept *D_free_01FE99CC;
extern struct RoomTable *D_free_01FE99D8;
extern void *D_free_01FE99D4;
extern void *D_free_01FE99D0;
extern int *D_free_01FE9AF4, *D_free_01FE9AF8[];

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

INCLUDE_ASM("asm/prog/free/nonmatchings/fvattrib", func_free_01F6BD60);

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

INCLUDE_ASM("asm/prog/free/nonmatchings/fvattrib", func_free_01F6C390);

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

INCLUDE_ASM("asm/prog/free/nonmatchings/fvattrib", func_free_01F6CA48);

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

extern struct MapEntrance *D_free_01FE9994;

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

extern struct LightCurve *D_free_01FE9B24;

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

struct SpotMatch {
    short x0, number;
    GimmickSpot *spot;
};

struct ObjectInfo *func_free_01F6D868(int id)
{
    return &D_free_01FE99B4[id - 1];
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvattrib", func_free_01F6D888);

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

INCLUDE_ASM("asm/prog/free/nonmatchings/fvattrib", func_free_01F6E460);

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

void *func_free_01F6F390(int archive, int id)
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

INCLUDE_ASM("asm/prog/free/nonmatchings/fvattrib", func_free_01F6F3C8);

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

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvattrib", D_free_01FB42F4);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvattrib", func_free_01F6F7F8);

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
