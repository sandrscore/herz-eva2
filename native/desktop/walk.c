/* Walking with the mouse: a click on the floor of a room marks the place, and the player's character goes
 * there. The way is found here. The steps are the game's own, as this only turns the stick, so whatever
 * stops or interrupts someone who walks by hand does so here too. */
#include "common.h"
#include "../../src/prog/free/fmmap.h"
#include "../../src/prog/free/fm3dpath.h"
#include "desktop_pointer.h"

/* The floor in squares of 5 cm. Rooms of one flat lie on one plan, and each has a layer of its own. */
enum { CELL = 5, MOST = 420000, LAYERS = 8, BUCKETS = 256, POINTS = 64 };
/* From the worst on. EXIT: leads elsewhere. DOOR: to a room of this flat. TIGHT: next to a wall */
enum { WALL, EXIT, DOOR, PERSON, TIGHT, FLOOR };
enum { SOMEONE = 1, LEAVE };                     /* in plan.person. LEAVE: only a way out from there */
enum { NEAR = 40, SNAP = NEAR / CELL };         /* cm: how far beside the floor a click still counts */

typedef struct Spot { float x, z; } Spot;

static struct {
    int x0, z0, w, h, layers, size;             /* cm, squares */
    int map[LAYERS];
    unsigned char kind[MOST], gate[MOST], person[MOST];
    int dist[MOST], from[MOST], next[MOST], prev[MOST];
    int bucket[BUCKETS];
} plan;

typedef struct Walk {
    int on, map;                                /* the map the points are for */
    Spot goal, point[POINTS], was;
    int count, at, crossing;                    /* crossing: the last point is in a door */
    int frame, idle, stuck, tries;              /* idle: pictures since the game last let the player walk */
    float step;
} Walk;

static Walk walk;

static struct { HHObject *obj; int age, left; Spot at; } mark;

DesktopPick desktop_aim;

/* From the PS2's pixels, with the distance w or on the floor */
static int unproject(float (*m)[4], float x, float y, float w, float *out)
{
    float a[3][4], d;
    int i, k, n;

    for (i = 0; i < 3; i++) {                   /* m[0] X + m[1] Y + m[2] Z + m[3] = (x w, y w, w) */
        int to = i < 2 ? i : 3;

        for (k = 0; k < 3; k++)
            a[i][k] = m[k][to];
        a[i][3] = (i == 0 ? x : i == 1 ? y : 1.0f) * w - m[3][to];
    }
    if (w <= 0.0f) {                            /* Y is 0 and w is not known */
        for (i = 0; i < 3; i++) {
            a[i][1] = -(i == 0 ? x : i == 1 ? y : 1.0f);
            a[i][3] = -m[3][i < 2 ? i : 3];
        }
    }
#define DET(p, q, r) (a[0][p] * (a[1][q] * a[2][r] - a[1][r] * a[2][q]) - a[0][q] * (a[1][p] * a[2][r] - a[1][r] * a[2][p]) \
                      + a[0][r] * (a[1][p] * a[2][q] - a[1][q] * a[2][p]))
    d = DET(0, 1, 2);
    if (d == 0.0f)
        return 0;
    out[0] = DET(3, 1, 2) / d;
    out[1] = DET(0, 3, 2) / d;
    out[2] = DET(0, 1, 3) / d;
#undef DET
    if (w > 0.0f)
        return 1;
    d = out[1];
    out[1] = 0.0f;
    return d > 0.0f;                            /* before the camera */
}

static int cell_of(int layer, float x, float z)
{
    int i = (int)floorf((x * 100.0f - plan.x0) / CELL), j = (int)floorf((z * 100.0f - plan.z0) / CELL);

    return i < 0 || j < 0 || i >= plan.w || j >= plan.h ? -1 : (layer * plan.h + j) * plan.w + i;
}

static Spot spot_of(int cell)
{
    Spot s;

    s.x = (plan.x0 + (cell % plan.w + 0.5f) * CELL) / 100.0f;
    s.z = (plan.z0 + (cell / plan.w % plan.h + 0.5f) * CELL) / 100.0f;
    return s;
}

static int around(int v, int most) { return v < 0 ? 0 : v > most ? most : v; }

/* The squares of an outline. The game's test says what is outside: for things in a room that is where nobody
 * can walk, also when it is all that is not on their floor. For a way out it is what does not lead there.
 * The game stops who comes in at the edge, but not someone who is inside, as in the shop's door: they can leave. */
static void fill_area(int layer, struct PolygonList *area, MapPoint *points, Vec4 *player, int gate, int kind)
{
    int x0 = 0x7FFF, z0 = 0x7FFF, x1 = -0x8000, z1 = -0x8000, i, j, k, fence, inside;
    int px = (int)floorf(player->x * 100.0f + 0.5f), pz = (int)floorf(player->z * 100.0f + 0.5f);
    MapPoint *p = points;

    for (k = 0; k <= area->count; k++, p++)
        for (i = 0; i < area->sizes[k]; i++) {
            p++;
            x0 = p->x < x0 ? p->x : x0, x1 = p->x > x1 ? p->x : x1;
            z0 = p->z < z0 ? p->z : z0, z1 = p->z > z1 ? p->z : z1;
        }
    inside = kind == WALL && func_free_01F6E460(px, pz, area, points);
    fence = kind == WALL && !inside && func_free_01F6E460(x0 - 1000, z0 - 1000, area, points);
    x0 = around((x0 - plan.x0) / CELL, plan.w - 1), x1 = around((x1 - plan.x0) / CELL, plan.w - 1);
    z0 = around((z0 - plan.z0) / CELL, plan.h - 1), z1 = around((z1 - plan.z0) / CELL, plan.h - 1);
    if (fence)
        x0 = z0 = 0, x1 = plan.w - 1, z1 = plan.h - 1;
    for (j = z0; j <= z1; j++)
        for (i = x0; i <= x1; i++) {
            int cell = (layer * plan.h + j) * plan.w + i;

            if (plan.kind[cell] != WALL &&
                !func_free_01F6E460(plan.x0 + i * CELL + CELL / 2, plan.z0 + j * CELL + CELL / 2, area, points) == (kind != WALL)) {
                if (inside) {
                    plan.person[cell] = LEAVE;
                    continue;
                }
                plan.kind[cell] = kind;
                plan.gate[cell] = gate;
            }
        }
}

static int side_of(MapPoint *a, MapPoint *b, int x, int z)
{
    int d = (b->x - a->x) * (z - a->z) - (b->z - a->z) * (x - a->x);

    return d > 0 ? 1 : d < 0 ? -1 : 0;
}

static void fill_floor(int layer, MapMesh *mesh)
{
    int t, i, j;

    for (t = 0; t < mesh->count; t++) {
        MapPoint *a = &mesh->pt[mesh->tri[t].pt[0]], *b = &mesh->pt[mesh->tri[t].pt[1]], *c = &mesh->pt[mesh->tri[t].pt[2]];
        int x0 = a->x < b->x ? a->x : b->x, x1 = a->x > b->x ? a->x : b->x;
        int z0 = a->z < b->z ? a->z : b->z, z1 = a->z > b->z ? a->z : b->z;

        x0 = c->x < x0 ? c->x : x0, x1 = c->x > x1 ? c->x : x1;
        z0 = c->z < z0 ? c->z : z0, z1 = c->z > z1 ? c->z : z1;
        for (j = (z0 - plan.z0) / CELL; j <= (z1 - plan.z0) / CELL && j < plan.h; j++)
            for (i = (x0 - plan.x0) / CELL; i <= (x1 - plan.x0) / CELL && i < plan.w; i++) {
                int x = plan.x0 + i * CELL + CELL / 2, z = plan.z0 + j * CELL + CELL / 2;
                int p = side_of(a, b, x, z), q = side_of(b, c, x, z), r = side_of(c, a, x, z);

                if ((p >= 0 && q >= 0 && r >= 0) || (p <= 0 && q <= 0 && r <= 0))
                    plan.kind[(layer * plan.h + j) * plan.w + i] = FLOOR;
            }
    }
}

static int layer_of(int map)
{
    int i;

    for (i = 0; i < plan.layers; i++)
        if (func_free_01F6FAE8(plan.map[i]) == func_free_01F6FAE8(map))
            return i;
    return -1;
}

extern Zone *D_free_01FD8808[16];

/* What stops a step in the room, as in func_free_01F53130 */
static void fill_things(int layer, Vec4 *player)
{
    int ids[128], i, n = func_free_01F694B8(ids, 128);
    int map = plan.map[layer];
    MapArea area;

    for (i = 0; i < 16; i++)
        if (D_free_01FD8808[i] && func_free_01F590A0(map, D_free_01FD8808[i]->map))
            fill_area(layer, (struct PolygonList *)&D_free_01FD8808[i]->area, D_free_01FD8808[i]->area.pt, player, 0, WALL);
    for (i = 0; i < n; i++)
        if (!func_free_01F497B0(ids[i], &area))
            fill_area(layer, (struct PolygonList *)&area, area.pt, player, 0, WALL);
    if (map == 23 && func_free_01F61560(0) && func_free_01F61588(0)) {
        ((MapMesh *)func_free_01F61560(0))->x0 = 0;
        fill_area(layer, func_free_01F61560(0), func_free_01F61588(0), player, 0, WALL);
    }
}

struct Route { unsigned char in, out; unsigned short count; unsigned char *to, *open; };     /* fmrouter.c */

extern int func_00165700(void);

/* Where a way out of a map leads, as in func_free_01F43C18 and fm_chara_mapchange_forced */
static int leads_to(int map, int gate)
{
    Route *route = func_free_01F43DD0(map);
    int to = gate < route->count ? route->to[gate] : map;

    return to == 5 && !func_00165700() ? 3 : to;
}

extern unsigned short *D_free_01FE9898[];

/* The ways out, as in func_free_01F6EF50 */
static void fill_gates(int layer, int cid, Vec4 *player)
{
    int map = plan.map[layer], i, to;
    short *data = (short *)D_free_01FE9898[func_free_01F6FAE8(map)];
    Route *route;

    if (!data)
        return;
    for (i = 0; i < data[0]; i++) {
        short *area = (short *)((char *)data + data[1 + i]);
        struct PolygonList *list = (struct PolygonList *)(area + 2);

        to = leads_to(map, area[0]);
        if (to <= 0 || to == map)
            continue;
        fill_area(layer, list, (MapPoint *)((char *)list + sizeof(short) * (list->count + 2)), player, area[0] + 1,
                  layer_of(to) >= 0 && func_free_01F42CC0(to, cid) ? DOOR : EXIT);
    }
}

static void fill_edges(int layer)
{
    int first = layer * plan.w * plan.h, i, j, k;

    for (j = 0; j < plan.h; j++)
        for (i = 0; i < plan.w; i++) {
            int cell = first + j * plan.w + i;

            if (plan.kind[cell] != FLOOR)
                continue;
            for (k = 0; k < 9; k++) {
                int x = i + k % 3 - 1, z = j + k / 3 - 1;

                if (x < 0 || z < 0 || x >= plan.w || z >= plan.h || plan.kind[first + z * plan.w + x] == WALL)
                    break;
            }
            if (k < 9)
                plan.kind[cell] = TIGHT;
        }
}

/* People can be pushed past, but the way around them is better. */
static void fill_people(int layer, int cid)
{
    enum { R = 45 / CELL };
    int who, i, j;
    Vec4 pos;

    for (who = PID_BEGIN; who < PID_MAX; who++) {
        int cell;

        if (who == cid || !func_free_01F590A0(func_free_01F4D128(who), plan.map[layer]))
            continue;
        fmCharaPosGet(who, &pos);
        cell = cell_of(layer, pos.x, pos.z);
        if (cell < 0)
            continue;
        for (j = -R; j <= R; j++)
            for (i = -R; i <= R; i++) {
                int x = cell % plan.w + i, z = cell / plan.w % plan.h + j;

                if (i * i + j * j <= R * R && x >= 0 && z >= 0 && x < plan.w && z < plan.h)
                    plan.person[(layer * plan.h + z) * plan.w + x] |= SOMEONE;
            }
    }
}

static int make_plan(int cid)
{
    signed char maps[32];
    MapMesh mesh;
    Vec4 player;
    int map = func_free_01F4D128(cid), n = func_free_01F58FD0(map, maps, 32), i, k, x1 = -0x8000, z1 = -0x8000;

    fmCharaPosGet(cid, &player);
    plan.layers = 0;
    plan.x0 = plan.z0 = 0x7FFF;
    for (i = -1; i < n && plan.layers < LAYERS; i++) {
        int m = i < 0 ? map : maps[i];

        if (func_free_01F42B48(m) != 1 || layer_of(m) >= 0 || func_free_01F49D28(m, &mesh))
            continue;
        plan.map[plan.layers++] = m;
        for (k = 0; k < mesh.count * 3; k++) {
            MapPoint *p = &mesh.pt[mesh.tri[k / 3].pt[k % 3]];

            plan.x0 = p->x < plan.x0 ? p->x : plan.x0, x1 = p->x > x1 ? p->x : x1;
            plan.z0 = p->z < plan.z0 ? p->z : plan.z0, z1 = p->z > z1 ? p->z : z1;
        }
    }
    if (!plan.layers || plan.map[0] != map)
        return 0;
    plan.x0 -= NEAR, plan.z0 -= NEAR;
    plan.w = (x1 + NEAR - plan.x0) / CELL + 1, plan.h = (z1 + NEAR - plan.z0) / CELL + 1;
    if (plan.w * plan.h > MOST)
        return 0;
    if (plan.layers > MOST / (plan.w * plan.h))
        plan.layers = MOST / (plan.w * plan.h);
    plan.size = plan.w * plan.h * plan.layers;
    func_001BD148(plan.kind, WALL, plan.size);
    func_001BD148(plan.gate, 0, plan.size);
    func_001BD148(plan.person, 0, plan.size);
    for (i = 0; i < plan.layers; i++) {
        if (func_free_01F49D28(plan.map[i], &mesh))
            continue;
        fill_floor(i, &mesh);
        fill_things(i, &player);
        fill_edges(i);
        fill_gates(i, cid, &player);
        fill_people(i, cid);
    }
    return 1;
}

/* The closest square that is no wall, at most `reach` away */
static int nearest(int cell, int reach, int reached)
{
    int i, j, best = -1, least = reach * reach + 1;
    int x = cell % plan.w, z = cell / plan.w % plan.h, first = cell / (plan.w * plan.h) * plan.w * plan.h;

    for (j = -reach; j <= reach; j++)
        for (i = -reach; i <= reach; i++) {
            int to = first + (z + j) * plan.w + x + i;

            if (x + i < 0 || z + j < 0 || x + i >= plan.w || z + j >= plan.h || i * i + j * j >= least ||
                plan.kind[to] == WALL || (reached && plan.dist[to] < 0))
                continue;
            least = i * i + j * j;
            best = to;
        }
    return best;
}

static void unqueue(int cell)
{
    int b = plan.dist[cell] % BUCKETS;

    if (plan.prev[cell] >= 0)
        plan.next[plan.prev[cell]] = plan.next[cell];
    else
        plan.bucket[b] = plan.next[cell];
    if (plan.next[cell] >= 0)
        plan.prev[plan.next[cell]] = plan.prev[cell];
}

static void reach(int cell, int from, int dist)
{
    if (plan.dist[cell] >= 0) {
        if (plan.dist[cell] <= dist)
            return;
        unqueue(cell);
    }
    plan.dist[cell] = dist;
    plan.from[cell] = from;
    plan.next[cell] = plan.bucket[dist % BUCKETS];
    plan.prev[cell] = -1;
    if (plan.next[cell] >= 0)
        plan.prev[plan.next[cell]] = cell;
    plan.bucket[dist % BUCKETS] = cell;
}

/* Dijkstra's algorithm. Returns the last square of the way, or -1. */
static int find_way(int start, Spot *goal)
{
    int i, k, dist, empty = 0, best = -1, own = plan.kind[start] <= DOOR ? plan.gate[start] : 0;
    int room = plan.w * plan.h, wanted = cell_of(0, goal->x, goal->z), least = 0x7FFFFFFF;

    for (i = 0; i < plan.size; i++)
        plan.dist[i] = -1;
    for (i = 0; i < BUCKETS; i++)
        plan.bucket[i] = -1;
    reach(start, -1, 0);
    for (dist = 0; empty < BUCKETS; dist++, empty++) {
        int cell;

        while ((cell = plan.bucket[dist % BUCKETS]) >= 0) {
            int x = cell % plan.w, z = cell / plan.w % plan.h, layer = cell / room;
            int kind = plan.kind[cell], outside = kind == EXIT && (layer || plan.gate[cell] != own);

            empty = 0;
            unqueue(cell);
            if (wanted >= 0 && cell % room == wanted)
                return cell;
            if (kind == DOOR && (layer || plan.gate[cell] != own)) {    /* the game changes to that room's floor here */
                int to = leads_to(plan.map[layer], plan.gate[cell] - 1), there;

                to = layer_of(to);
                there = to < 0 ? -1 : nearest(to * room + cell % room, SNAP, 0);
                if (there >= 0)
                    reach(there, cell, dist + 1);
                continue;
            }
            for (k = 0; k < 9; k++) {
                int i = x + k % 3 - 1, j = z + k / 3 - 1, to = cell + (k / 3 - 1) * plan.w + k % 3 - 1, cost;

                if (k == 4 || i < 0 || j < 0 || i >= plan.w || j >= plan.h || plan.kind[to] == WALL ||
                    (outside && plan.kind[to] != EXIT) || (plan.person[to] & LEAVE && !(plan.person[cell] & LEAVE)))
                    continue;
                if (k % 2 == 0 && (plan.kind[cell + k % 3 - 1] == WALL || plan.kind[cell + (k / 3 - 1) * plan.w] == WALL))
                    continue;                   /* not across a corner */
                cost = k % 2 ? 5 : 7;
                reach(to, cell, dist + cost * (plan.kind[to] == TIGHT ? 3 : 1) * (plan.person[to] ? 8 : 1));
            }
        }
    }
    for (i = 0; wanted >= 0 && i < plan.layers; i++) {      /* beside the floor, or where nobody gets */
        int cell = nearest(i * room + wanted, SNAP, 1);

        if (cell >= 0) {
            Spot s = spot_of(cell);
            int d = (int)(((s.x - goal->x) * (s.x - goal->x) + (s.z - goal->z) * (s.z - goal->z)) * 10000.0f);

            if (d < least)
                least = d, best = cell;
        }
    }
    if (best >= 0)
        *goal = spot_of(best);
    return best;
}

/* The worst square on a straight line */
static int line_kind(int from, int to)
{
    int x = from % plan.w, z = from / plan.w, dx = to % plan.w - x, dz = to / plan.w - z;
    int steps = 2 * ((dx < 0 ? -dx : dx) + (dz < 0 ? -dz : dz)), i, worst = FLOOR;

    for (i = 0; i <= steps; i++) {
        int cell = steps ? (z + (int)floorf((float)dz * i / steps + 0.5f)) * plan.w + x + (int)floorf((float)dx * i / steps + 0.5f) : from;
        int kind = plan.kind[cell];

        if (plan.person[cell] && kind > PERSON)
            kind = PERSON;
        worst = kind < worst ? kind : worst;
    }
    return worst;
}

/* A way from where the player is to walk.goal: the part of it in this room */
static int set_out(int cid)
{
    static int way[4096];
    Vec4 pos;
    int start, cell, n = 0, i, j, room;

    walk.count = walk.at = walk.crossing = 0;
    fmCharaPosGet(cid, &pos);
    if (!make_plan(cid) || (start = cell_of(0, pos.x, pos.z)) < 0 || (start = nearest(start, SNAP, 0)) < 0)
        return 0;
    cell = find_way(start, &walk.goal);
    if (cell < 0)
        return 0;
    room = plan.w * plan.h;
    for (i = cell; i >= 0; i = plan.from[i])
        if (i < room && n < 4096)
            way[n++] = i;
    if (!n || n == 4096)
        return 0;
    walk.crossing = cell >= room || plan.kind[cell] == DOOR;
    walk.map = plan.map[0];
    for (i = n - 1; i > 0 && walk.count < POINTS - 1; i = j) {  /* straight as far as nothing is in the way */
        int worst = FLOOR;

        for (j = i, n = i - 1; n >= 0; n--) {
            int kind = line_kind(way[n + 1], way[n]);

            worst = kind < worst ? kind : worst;
            if (line_kind(way[i], way[n]) >= worst)
                j = n;
            else if (i - n > 200)
                break;
        }
        walk.point[walk.count++] = spot_of(way[j]);
    }
    if (cell < room) {                          /* the exact place */
        walk.count -= walk.count > 0;
        walk.point[walk.count++] = walk.goal;
    }
    fmCharaPosGet(cid, &pos);
    walk.was.x = pos.x, walk.was.z = pos.z;
    walk.stuck = 0;
    walk.step = 0.02f;
    return 1;
}

/* The mark on the floor: the rings of an A.T. Field, in millimetres */
#define RGBA(r, g, b, a) ((r) | (g) << 8 | (b) << 16 | (a) << 24)
enum { RINGS = 3, LEAVES = 12 };

extern char D_00333870[];
extern void func_0013F9C8(void *gs, int a, int b, int c, int d, int e);
extern void func_0013FC20(void *gs, int a, int b, int on);
extern void func_00109130(void);
extern void func_0012A8B8(HHObject *self, void *work);
extern void func_0012C528(HHObject *self, void *pts, int *col, int n);
extern void func_00122820(HHObject *self, void (*on)(HHObject *, void *));
extern void func_00122880(HHObject *self, void (*on)(HHObject *, void *));

/* An octagon whose edges are soft */
static void ring(HHObject *obj, float r, float width, int red, int green, int blue, float alpha)
{
    short p[2][36];
    int color[2][18], i, k;

    for (i = 0; i <= 8; i++) {
        float x = func_001B51E8((i + 0.5f) * PI / 4.0f), z = cosf((i + 0.5f) * PI / 4.0f);

        for (k = 0; k < 2; k++) {
            float out = k ? r + width : r - width;

            p[k][i * 4] = (short)(x * r), p[k][i * 4 + 1] = (short)(z * r);
            p[k][i * 4 + 2] = (short)(x * out), p[k][i * 4 + 3] = (short)(z * out);
            color[k][i * 2] = RGBA(red, green, blue, (int)(alpha * 128.0f));
            color[k][i * 2 + 1] = RGBA(red, green, blue, 0);
        }
    }
    func_0012C528(obj, p[0], color[0], 18);
    func_0012C528(obj, p[1], color[1], 18);
}

static void mark_update(HHObject *obj, void *work)
{
    float in, out, t;
    int i;

    if (++walk.idle > (walk.crossing ? 60 : 4))
        walk.on = 0;
    if (!walk.on && --mark.left <= 0) {
        mark.obj = NULL;
        hhObjectDestroy(obj);
        return;
    }
    mark.age++;
    in = mark.age < 11 ? mark.age / 11.0f : 1.0f;
    in = 1.0f - (1.0f - in) * (1.0f - in);
    out = mark.left / (float)LEAVES;
    func_0012B458(obj);
    func_0012B7A0(obj);
    ring(obj, 105.0f * in, 34.0f, 20, 8, 0, 0.45f * out);       /* also seen on a bright floor */
    ring(obj, 105.0f * in, 17.0f, 255, 143, 31, out);
    for (i = 0; i < RINGS; i++) {
        t = mark.age / 85.0f + i / (float)RINGS;
        t -= floorf(t);
        ring(obj, (105.0f + 150.0f * t) * in, 20.0f - 8.0f * t, 255, 143, 31, out * 0.9f * (1.0f - t) * (t < 0.15f ? t / 0.15f : 1.0f));
    }
    func_0012B4A8(obj);
}

/* Hidden by what stands before it, but it hides nothing itself */
static void mark_draw(HHObject *obj, void *work)
{
    func_0013FC20(D_00333870, 0xA8, 0x30, 1);
    func_00109130();
    func_0012A8B8(obj, work);
    func_0013FC20(D_00333870, 0xA8, 0x30, 0);
    func_00109130();
}

static void mark_gone(HHObject *obj, void *param, int mask, int arg)
{
    if (mask == 2 && mark.obj == obj) {
        mark.obj = NULL;
        walk.on = 0;
    }
}

static void mark_show(void)
{
    HHObject *obj = mark.obj;

    if (!obj) {
        obj = mark.obj = hhPrimCreate(0x80);
        func_00122A40(obj, 0);
        hhObjectEulerSet(obj, 0x4000, 0, 0);
        obj->scale[0] = obj->scale[1] = obj->scale[2] = 0.001f;
        obj->flags |= 0x640000;                 /* moved, and has a scale */
        func_001229B8(obj, 2, 0);               /* its size changes: always draw it */
        obj->note_func = mark_gone;
        obj->notemask |= 2;
        func_00122820(obj, mark_draw);
        func_00122880(obj, mark_update);
        func_001213D8(obj, 1);
    }
    obj->pos[0] = walk.goal.x, obj->pos[1] = 0.012f, obj->pos[2] = walk.goal.z;
    obj->flags |= 0x440000;
    mark.at = walk.goal;
    mark.age = 0;
    mark.left = LEAVES;
}

void desktop_walk_stop(void)
{
    walk.on = 0;
    desktop_aim.on = 0;
}

/* A click, once the picture it was made on has told what is there */
static void clicked(int cid)
{
    float at[3], hit[3];
    int hits = desktop_aim.w < 1e18f;
    Walk before;

    desktop_aim.on = 0;
    before = walk;
    if (unproject(desktop_aim.screen, desktop_aim.x, desktop_aim.y, 0.0f, at) &&
        (!hits || (unproject(desktop_aim.screen, desktop_aim.x, desktop_aim.y, desktop_aim.w, hit) && hit[1] < 0.1f))) {
        walk.goal.x = at[0], walk.goal.z = at[2];
        walk.tries = 0;
        if (set_out(cid)) {
            walk.on = 1;
            mark_show();
            return;
        }
    }
    walk = before;                              /* go on to where the last click was */
    func_0010FBB0(0x3E);
}

/* In every picture in which the player can walk */
void desktop_walk_frame(void)
{
    int cid = func_00159D20(), frame = desktop_walk(1), x, y;
    float dx, dz;
    Vec4 pos;

    walk.idle = 0;
    if (frame == walk.frame)
        return;
    if (frame - walk.frame > 4)
        desktop_aim.on = 0;
    walk.frame = frame;
    if (desktop_aim.on && desktop_aim.seen)
        clicked(cid);
    if (desktop_hot(HOT_FLOOR, 0, -600, 0, 1712, 448) == 2 && desktop_pointer(&x, &y)) {
        desktop_aim.x = x + 2048.0f - 256.0f + 0.5f;
        desktop_aim.y = y + 2048.0f - 224.0f + 0.5f;
        desktop_aim.w = 1e19f;
        desktop_aim.skip = cid;
        desktop_aim.seen = 0;
        desktop_aim.on = 1;
    }
    if (!walk.on)
        return;
    fmCharaPosGet(cid, &pos);
    if (func_free_01F4D128(cid) != walk.map) {              /* through a door */
        if (!walk.crossing || !set_out(cid)) {
            walk.on = 0;
            return;
        }
    } else {
        float moved;

        dx = pos.x - walk.was.x, dz = pos.z - walk.was.z;
        moved = sqrtf(dx * dx + dz * dz);
        walk.was.x = pos.x, walk.was.z = pos.z;
        if (moved > 0.0f)
            walk.step = moved;
        walk.stuck = moved > 0.004f ? 0 : walk.stuck + 1;
        if (walk.stuck > 90 && (++walk.tries > 3 || !set_out(cid))) {   /* turning on the spot takes a while */
            walk.on = 0;
            return;
        }
    }
    dx = walk.goal.x - pos.x, dz = walk.goal.z - pos.z;
    if (walk.stuck > 70 && !walk.crossing && dx * dx + dz * dz < 0.2f * 0.2f)
        walk.at = walk.count;                   /* someone stands there */
    while (walk.at < walk.count) {
        float d;

        dx = walk.point[walk.at].x - pos.x, dz = walk.point[walk.at].z - pos.z;
        d = sqrtf(dx * dx + dz * dz);
        if (d > (walk.at + 1 < walk.count && walk.step < 0.05f ? 0.05f : walk.step))
            break;
        walk.at++;
    }
    if (walk.at == walk.count && !walk.crossing)
        walk.on = 0;                            /* there */
    else if (walk.at == walk.count)
        walk.at--;
}

extern Vec4 D_free_01FD8790;                    /* the camera, as the stick's directions see it (fm3dctrl.c) */

/* The player's own hand on the stick or the keys is stronger. */
void desktop_walk_hand(int radius)
{
    if (radius >= 50)
        walk.on = 0;
}

/* The stick, as it would be held to go there */
void desktop_walk_stick(int *angle, short *radius)
{
    Vec4 pos;
    float dx, dz;

    if (!walk.on || walk.at >= walk.count)
        return;
    fmCharaPosGet(func_00159D20(), &pos);
    dx = walk.point[walk.at].x - pos.x, dz = walk.point[walk.at].z - pos.z;
    *angle = -(rad2ang(func_001B5378(dx, dz)) + rad2ang(func_001B5378(pos.z - D_free_01FD8790.z, pos.x - D_free_01FD8790.x)));
    *radius = desktop_running() ? 127 : 100;
}
