/* Walking with the mouse: a click on the floor of a room marks the place, and the player's character goes
 * there. While the button is held, they walk towards the pointer. The way is found here. The steps are the game's own, as this only turns the stick, so whatever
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
    struct { int gate, exit; float x0, z0, x1, z1; } way[16];   /* the ways out of the player's room, in m */
    int ways;
} plan;

typedef struct Walk {
    int on, map;                                /* the map the points are for */
    Spot goal, point[POINTS], was;
    int count, at, crossing;                    /* crossing: the last point is in a door */
    int frame, idle, stuck, tries;              /* idle: pictures since the game last let the player walk */
    float step;
} Walk;

static Walk walk;

static struct { HHObject *obj, *ghost; int age, left, shown; } mark;    /* ghost: seen through what hides the place */

/* The left button. Held for longer than a click, it leads. */
enum { CLICK_TIME = 18 };
static struct {
    int number, time, refused;                  /* refused: the click led nowhere */
    int camera, x, y, keep;                     /* keep: the direction, while the pointer rests after another camera took over */
    float dx, dz, far;                          /* the way to go, and how far in m */
    int plan, aim;                              /* pictures until the way, or the place, is looked for again */
    int aimed;                                  /* on the way to the place under the pointer */
} hold;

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

struct HHScene { HHObject *camera; };
extern Zone *D_free_01FD8808[16];
extern float (*func_00111B20(HHObject *camera))[4];             /* to the screen */

/* What stops a step in the room, as in func_free_01F53130 */
static void fill_things(int layer, Vec4 *player)
{
    /* These doors open for who stands before them (fmupdate.c). Until then the way through just takes longer. */
    static const unsigned char open[] = {51, 47, 21, 22, 96, 53};
    int ids[128], i, k, n = func_free_01F694B8(ids, 128);
    int map = plan.map[layer];
    MapArea area;

    for (i = 0; i < 16; i++)
        if (D_free_01FD8808[i] && func_free_01F590A0(map, D_free_01FD8808[i]->map))
            fill_area(layer, (struct PolygonList *)&D_free_01FD8808[i]->area, D_free_01FD8808[i]->area.pt, player, 0, WALL);
    for (i = 0; i < n; i++) {
        for (k = 0; k < (int)sizeof(open) && ids[i] != open[k]; k++)
            ;
        if (k == sizeof(open) && !func_free_01F497B0(ids[i], &area))
            fill_area(layer, (struct PolygonList *)&area, area.pt, player, 0, WALL);
    }                                           /* and the shop has one more area for its door, 51 */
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
    int map = plan.map[layer], i, k, to, kind;
    short *data = (short *)D_free_01FE9898[func_free_01F6FAE8(map)];
    MapPoint *points;

    if (!data)
        return;
    for (i = 0; i < data[0]; i++) {
        short *area = (short *)((char *)data + data[1 + i]);
        struct PolygonList *list = (struct PolygonList *)(area + 2);

        to = leads_to(map, area[0]);
        if (to <= 0 || to == map)
            continue;
        points = (MapPoint *)((char *)list + sizeof(short) * (list->count + 2));
        kind = layer_of(to) >= 0 && func_free_01F42CC0(to, cid) ? DOOR : EXIT;
        fill_area(layer, list, points, player, area[0] + 1, kind);
        if (layer || plan.ways == 16)
            continue;
        plan.way[plan.ways].gate = area[0] + 1, plan.way[plan.ways].exit = kind == EXIT;
        plan.way[plan.ways].x0 = plan.way[plan.ways].z0 = 1000.0f;
        plan.way[plan.ways].x1 = plan.way[plan.ways].z1 = -1000.0f;
        for (k = 1; k <= list->sizes[0]; k++) {
            float x = points[k].x / 100.0f, z = points[k].z / 100.0f;

            plan.way[plan.ways].x0 = x < plan.way[plan.ways].x0 ? x : plan.way[plan.ways].x0;
            plan.way[plan.ways].x1 = x > plan.way[plan.ways].x1 ? x : plan.way[plan.ways].x1;
            plan.way[plan.ways].z0 = z < plan.way[plan.ways].z0 ? z : plan.way[plan.ways].z0;
            plan.way[plan.ways].z1 = z > plan.way[plan.ways].z1 ? z : plan.way[plan.ways].z1;
        }
        plan.ways++;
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
    plan.layers = plan.ways = 0;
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

enum { ANYWHERE = 0x7FFFFFFF };

/* Dijkstra's algorithm. Returns the last square of the way, or -1. Without a goal it goes everywhere
 * that is not farther than so many cm. */
static int find_way(int start, Spot *goal, int far)
{
    int i, k, dist, empty = 0, best = -1, own = plan.kind[start] <= DOOR ? plan.gate[start] : 0;
    int room = plan.w * plan.h, wanted = goal ? cell_of(0, goal->x, goal->z) : -1, least = 0x7FFFFFFF;

    for (i = 0; i < plan.size; i++)
        plan.dist[i] = -1;
    for (i = 0; i < BUCKETS; i++)
        plan.bucket[i] = -1;
    reach(start, -1, 0);
    for (dist = 0; empty < BUCKETS && dist <= far; dist++, empty++) {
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

/* The player's square on a new plan, or -1 */
static int plan_from(int cid)
{
    Vec4 pos;
    int start;

    fmCharaPosGet(cid, &pos);
    if (!make_plan(cid) || (start = cell_of(0, pos.x, pos.z)) < 0)
        return -1;
    start = nearest(start, SNAP, 0);
    if (start >= 0 && plan.kind[start] <= DOOR && func_free_01F415B0(plan.map[0], &pos) < 0) {
        int i, j, least = 0x7FFFFFFF, best = start;             /* at the edge of a way out, as after "No", but not in it */

        for (j = -4; j <= 4; j++)
            for (i = -4; i <= 4; i++) {
                int cell = cell_of(0, pos.x + i * CELL / 100.0f, pos.z + j * CELL / 100.0f);

                if (cell >= 0 && plan.kind[cell] > DOOR && i * i + j * j < least)
                    least = i * i + j * j, best = cell;
            }
        start = best;
    }
    return start;
}

/* Goes the way that was found to a square: the part of it in this room */
static int follow(int cid, int cell)
{
    static int way[4096];
    Vec4 pos;
    int n = 0, i, j, room = plan.w * plan.h;

    walk.count = walk.at = walk.crossing = 0;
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

/* To walk.goal */
static int set_out(int cid)
{
    int start = plan_from(cid), cell = start < 0 ? -1 : find_way(start, &walk.goal, ANYWHERE);

    return cell >= 0 && follow(cid, cell);
}

/* The mark on the floor: the rings of an A.T. Field, in millimetres */
#define RGBA(r, g, b, a) ((r) | (g) << 8 | (b) << 16 | (a) << 24)
enum { RINGS = 3, LEAVES = 12 };

extern char D_00333870[];
extern void func_0013F9C8(void *gs, int a, int b, int c, int d, int e);
extern void func_0013FC20(void *gs, int a, int b, int on);
extern void func_0013FAD8(void *gs, int a, int b, int c, int d, int e, int f, int g, int h);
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

static void mark_rings(HHObject *obj, float in, float out)
{
    int i;

    func_0012B458(obj);
    func_0012B7A0(obj);
    ring(obj, 105.0f * in, 34.0f, 20, 8, 0, 0.45f * out);       /* also seen on a bright floor */
    ring(obj, 105.0f * in, 17.0f, 255, 143, 31, out);
    for (i = 0; i < RINGS; i++) {
        float t = mark.age / 85.0f + i / (float)RINGS;

        t -= floorf(t);
        ring(obj, (105.0f + 150.0f * t) * in, 20.0f - 8.0f * t, 255, 143, 31, out * 0.9f * (1.0f - t) * (t < 0.15f ? t / 0.15f : 1.0f));
    }
    func_0012B4A8(obj);
}

static void mark_update(HHObject *obj, void *work)
{
    float in, out;

    if (++walk.idle > (walk.crossing ? 60 : 4))
        walk.on = 0;
    if ((!walk.on || !mark.shown) && --mark.left <= 0) {
        HHObject *ghost = mark.ghost;

        mark.obj = mark.ghost = NULL;
        hhObjectDestroy(obj);
        if (ghost)
            hhObjectDestroy(ghost);
        return;
    }
    mark.age++;
    in = mark.age < 11 ? mark.age / 11.0f : 1.0f;
    in = 1.0f - (1.0f - in) * (1.0f - in);
    out = mark.left / (float)LEAVES;
    mark_rings(obj, in, out);
    if (mark.ghost)
        mark_rings(mark.ghost, in, out * 0.85f);
}

/* Whether all of it is before the camera. The drawing does not test that, and what is behind it would come out as large
 * polygons across the picture. The same goes for what is too far aside for the GS's coordinates. */
static int mark_ahead(HHObject *obj)
{
    float (*m)[4] = func_00111B20(func_00139138()->camera);
    int i;

    for (i = 0; i < 4; i++) {                   /* the corners of a square around it */
        float x = obj->pos[0] + (i & 1 ? 0.3f : -0.3f), y = obj->pos[1], z = obj->pos[2] + (i & 2 ? 0.3f : -0.3f);
        float w = m[0][3] * x + m[1][3] * y + m[2][3] * z + m[3][3];
        float sx = m[0][0] * x + m[1][0] * y + m[2][0] * z + m[3][0], sy = m[0][1] * x + m[1][1] * y + m[2][1] * z + m[3][1];

        if (w < 0.1f || sx < 0.0f || sx > 4095.0f * w || sy < 0.0f || sy > 4095.0f * w)
            return 0;
    }
    return 1;
}

/* Hidden by what stands before it, but it hides nothing itself */
static void mark_draw(HHObject *obj, void *work)
{
    if (!mark_ahead(obj))
        return;
    func_0013FC20(D_00333870, 0xA8, 0x30, 1);
    func_00109130();
    func_0012A8B8(obj, work);
    func_0013FC20(D_00333870, 0xA8, 0x30, 0);
    func_00109130();
}

static void ghost_draw(HHObject *obj, void *work)
{
    func_0013FAD8(D_00333870, 1, 6, 0, 0, 0, 0, 1, 1);
    mark_draw(obj, work);
    func_0013FAD8(D_00333870, 1, 6, 0, 0, 0, 0, 1, 2);
    func_00109130();
}

static void mark_gone(HHObject *obj, void *param, int mask, int arg)
{
    if (mask == 2 && mark.obj == obj) {
        mark.obj = NULL;
        walk.on = 0;
    }
    if (mask == 2 && mark.ghost == obj)
        mark.ghost = NULL;
}

static HHObject *mark_make(int order, void (*draw)(HHObject *, void *))
{
    HHObject *obj = hhPrimCreate(order);

    func_00122A40(obj, 0);
    hhObjectEulerSet(obj, 0x4000, 0, 0);
    obj->scale[0] = obj->scale[1] = obj->scale[2] = 0.001f;
    obj->flags |= 0x640000;                     /* moved, and has a scale */
    func_001229B8(obj, 2, 0);                   /* its size changes: always draw it */
    obj->note_func = mark_gone;
    obj->notemask |= 2;
    func_00122820(obj, draw);
    func_001213D8(obj, 1);
    return obj;
}

static void mark_place(HHObject *obj)
{
    obj->pos[0] = walk.goal.x, obj->pos[1] = 0.012f, obj->pos[2] = walk.goal.z;
    obj->flags |= 0x440000;
}

static void mark_show(int hidden)
{
    if (!mark.obj) {
        mark.obj = mark_make(0x80, mark_draw);
        func_00122880(mark.obj, mark_update);
    }
    if (hidden && !mark.ghost)
        mark.ghost = mark_make(0x7D, ghost_draw);   /* after the models, which are 0x80 and 0x7E */
    if (!hidden && mark.ghost)
        hhObjectDestroy(mark.ghost);            /* mark_gone clears it */
    mark_place(mark.obj);
    if (mark.ghost)
        mark_place(mark.ghost);
    mark.age = 0;
    mark.left = LEAVES;
    mark.shown = 1;
}

void desktop_walk_stop(void)
{
    walk.on = hold.number = 0;
    desktop_aim.on = 0;
}

/* Where a click leads. Models may hide the floor, so there are several ways to mean a place. */
enum { NOWHERE, SEEN, HIDDEN, WAIT };           /* WAIT for one more picture */
enum { BESIDE = 100 / CELL };                   /* how far from a thing or a wall one may have to stay */

static int visited(int cell) { return cell >= 0 && plan.kind[cell] != WALL && plan.dist[cell] >= 0; }

/* The square of this place that is the shortest way off, in any room */
static int floor_at(float x, float z)
{
    int room = plan.w * plan.h, cell = cell_of(0, x, z), best = -1, i;

    for (i = 0; cell >= 0 && i < plan.layers; i++)
        if (visited(cell + i * room) && (best < 0 || plan.dist[cell + i * room] < plan.dist[best]))
            best = cell + i * room;
    return best;
}

static int nearest_floor(float x, float z, int reach)
{
    int room = plan.w * plan.h, best = -1, i;
    float least = 1000.0f;

    for (i = 0; i < plan.layers; i++) {
        int j = (int)floorf((x * 100.0f - plan.x0) / CELL), k = (int)floorf((z * 100.0f - plan.z0) / CELL), cell;
        float dx, dz;

        j = around(j, plan.w - 1), k = around(k, plan.h - 1);
        cell = nearest((i * plan.h + k) * plan.w + j, reach, 1);
        if (cell < 0)
            continue;
        dx = spot_of(cell).x - x, dz = spot_of(cell).z - z;
        if (sqrtf(dx * dx + dz * dz) < least && sqrtf(dx * dx + dz * dz) < reach * CELL / 100.0f)
            least = sqrtf(dx * dx + dz * dz), best = cell;
    }
    return best;
}

static float within(float at, float low, float high)
{
    float edge = high - low < 0.7f ? (high - low) / 2.0f : 0.35f;

    return at < low + edge ? low + edge : at > high - edge ? high - edge : at;
}

/* Well in a way out, where the player gets to it first: at its very edge the game does not notice */
static int gate_cell(int gate)
{
    int i, way, room = plan.w * plan.h, best = -1, first = -1;
    float least = 1e18f, x, z;

    for (i = 0; i < room; i++)
        if (plan.gate[i] == gate && visited(i) && (first < 0 || plan.dist[i] < plan.dist[first]))
            first = i;
    for (way = 0; way < plan.ways && plan.way[way].gate != gate; way++)
        ;
    if (first < 0 || way == plan.ways)
        return first;
    x = within(spot_of(first).x, plan.way[way].x0, plan.way[way].x1);
    z = within(spot_of(first).z, plan.way[way].z0, plan.way[way].z1);
    for (i = 0; i < room; i++)
        if (plan.gate[i] == gate && visited(i)) {
            float dx = spot_of(i).x - x, dz = spot_of(i).z - z;

            if (dx * dx + dz * dz < least)
                least = dx * dx + dz * dz, best = i;
        }
    return best;
}

/* Beside a person, where the player gets first */
static int person_cell(int who)
{
    enum { R = 65 / CELL };
    int cell, i, j, k, best = -1;
    Vec4 pos;

    fmCharaPosGet(who, &pos);
    for (k = 0; k < plan.layers; k++)
        for (j = -R; j <= R; j++)
            for (i = -R; i <= R; i++) {
                cell = cell_of(k, pos.x + i * CELL / 100.0f, pos.z + j * CELL / 100.0f);
                if (i * i + j * j <= R * R && visited(cell) && !plan.person[cell] && (best < 0 || plan.dist[cell] < plan.dist[best]))
                    best = cell;
            }
    return best;
}

/* Where the line of sight gets into a doorway: the door and the room before and behind it, up to its top */
static int enters(float *eye, float *far, float *x0, float *x1, float *at)
{
    float in = 0.0f, out = 1000.0f;
    int k;

    for (k = 0; k < 3; k++) {
        float way = far[k] - eye[k], a, b;

        if (way > -1e-6f && way < 1e-6f) {
            if (eye[k] < x0[k] || eye[k] > x1[k])
                return 0;
            continue;
        }
        a = (x0[k] - eye[k]) / way, b = (x1[k] - eye[k]) / way;
        in = a < b ? a > in ? a : in : b > in ? b : in;
        out = a < b ? b < out ? b : out : a < out ? a : out;
    }
    *at = in;
    return in < out;
}

static int inside(float *p, float *x0, float *x1)
{
    return p[0] > x0[0] && p[0] < x1[0] && p[1] > x0[1] - 0.1f && p[1] < x1[1] && p[2] > x0[2] && p[2] < x1[2];
}

/* Whether a line of sight goes out through a way out, not in: some cameras stand outside the door */
static int outwards(int way, float *eye, float *far)
{
    int i, room = plan.w * plan.h, first = -1;
    Spot a, b;
    float dx, dz;

    for (i = 0; i < room; i++)
        if (plan.gate[i] == plan.way[way].gate && visited(i) && (first < 0 || plan.dist[i] < plan.dist[first]))
            first = i;
    if (first < 0 || plan.from[first] < 0)
        return 0;
    a = spot_of(plan.from[first]), b = spot_of(first);          /* the step into it */
    dx = a.x < plan.way[way].x0 ? 1.0f : a.x > plan.way[way].x1 ? -1.0f : 0.0f;
    dz = a.z < plan.way[way].z0 ? 1.0f : a.z > plan.way[way].z1 ? -1.0f : 0.0f;
    if (dx == 0.0f && dz == 0.0f)
        dx = b.x - a.x, dz = b.z - a.z;
    return dx * (far[0] - eye[0]) + dz * (far[2] - eye[2]) > 0.0f;
}

/* The way out a click is on, or 0. end: what the click is on. */
static int gate_at(float *eye, float *far, float *end, int start, int exits)
{
    int i, best = 0, own = plan.kind[start] <= DOOR ? plan.gate[start] : 0;
    float at, least = desktop_aim.w < 1e18f ? desktop_aim.w + 0.5f : 1e18f;     /* a shut door stands before it */

    for (i = 0; i < plan.ways; i++) {
        float x0[3], x1[3];

        x0[0] = plan.way[i].x0 - 0.3f, x0[1] = 0.0f, x0[2] = plan.way[i].z0 - 0.3f;
        x1[0] = plan.way[i].x1 + 0.3f, x1[1] = 2.2f, x1[2] = plan.way[i].z1 + 0.3f;
        if (plan.way[i].gate != own && plan.way[i].exit == exits && enters(eye, far, x0, x1, &at) && at < least &&
            ((end && inside(end, x0, x1)) || outwards(i, eye, far)) && gate_cell(plan.way[i].gate) >= 0)
            least = at, best = plan.way[i].gate;
    }
    return best;
}

/* A place as the models' corners are, from the middle of the screen */
static void project(float *out, float x, float y, float z)
{
    float (*m)[4] = desktop_aim.screen;
    float w = m[0][3] * x + m[1][3] * y + m[2][3] * z + m[3][3];

    out[0] = m[0][0] * x + m[1][0] * y + m[2][0] * z + m[3][0] - 2048.0f * w;
    out[1] = m[0][1] * x + m[1][1] * y + m[2][1] * z + m[3][1] - 2048.0f * w;
    out[2] = w;
}

/* Finds the square for the click whose picture has told what is there. */
static int choose(int cid, int *to)
{
    float eye[3], far[3], at[3], hit[3], *end, back, dx, dz;
    int hits = desktop_aim.w < 1e18f, start = plan_from(cid), below, cell, gate, i;

    *to = -1;
    if (start < 0 || !unproject(desktop_aim.screen, desktop_aim.x, desktop_aim.y, 1e-4f, eye) ||
        !unproject(desktop_aim.screen, desktop_aim.x, desktop_aim.y, 1.0f, far))
        return NOWHERE;
    find_way(start, NULL, ANYWHERE);
    below = unproject(desktop_aim.screen, desktop_aim.x, desktop_aim.y, 0.0f, at);
    if (hits)
        unproject(desktop_aim.screen, desktop_aim.x, desktop_aim.y, desktop_aim.w, hit);
    end = hits ? hit : below ? at : NULL;
    if (desktop_aim.who && !desktop_aim.line)
        return (*to = person_cell(desktop_aim.who)) >= 0 ? SEEN : NOWHERE;
    cell = below ? floor_at(at[0], at[2]) : -1;
    if (below && (!hits || hit[1] < 0.1f)) {                    /* the floor itself */
        for (i = 0; cell >= 0 && i < plan.ways; i++)            /* in or just before a way out */
            if (plan.way[i].exit && at[0] > plan.way[i].x0 - 0.3f && at[0] < plan.way[i].x1 + 0.3f && at[2] > plan.way[i].z0 - 0.3f &&
                at[2] < plan.way[i].z1 + 0.3f && (gate = gate_at(eye, far, end, start, 1)) && (*to = gate_cell(gate)) >= 0)
                return SEEN;
        if (cell >= 0) {
            walk.goal.x = at[0], walk.goal.z = at[2];
            *to = cell;
            return SEEN;
        }
    }
    if ((gate = gate_at(eye, far, end, start, 1)) || (gate = gate_at(eye, far, end, start, 0)))
        return (*to = gate_cell(gate)) >= 0 ? SEEN : NOWHERE;
    if (hits && hit[1] >= 0.1f && cell >= 0) {                  /* floor behind something: not if that is a wall */
        if (!desktop_aim.line) {
            for (i = 0; i < 2; i++) {
                project(desktop_aim.from[i], hit[0] + (eye[0] - hit[0]) * 0.02f, 1.75f + 0.3f * i, hit[2] + (eye[2] - hit[2]) * 0.02f);
                project(desktop_aim.to[i], at[0], 1.75f + 0.3f * i, at[2]);
            }
            desktop_aim.line = desktop_aim.on = 1;
            desktop_aim.seen = desktop_aim.blocked = 0;
            return WAIT;
        }
        if (!desktop_aim.blocked) {
            walk.goal.x = at[0], walk.goal.z = at[2];
            *to = cell;
            return HIDDEN;
        }
    }
    if (!hits) {                                                /* no floor is drawn there, but there may be some */
        if (!below)
            return NOWHERE;
        hit[0] = at[0], hit[1] = 0.0f, hit[2] = at[2];
    }
    if (hit[1] > 2.2f)
        return NOWHERE;
    dx = eye[0] - hit[0], dz = eye[2] - hit[2];
    back = sqrtf(dx * dx + dz * dz);
    back = back > 0.1f ? 0.1f / back : 0.0f;                    /* on this side of a wall */
    *to = nearest_floor(hit[0] + dx * back, hit[2] + dz * back, hits ? BESIDE : SNAP);
    return *to >= 0 ? SEEN : NOWHERE;
}

static void clicked(int cid)
{
    Walk before = walk;
    int to, found, beside;

    desktop_aim.on = 0;
    walk.goal.x = 1000.0f;
    found = choose(cid, &to);
    if (found == WAIT) {
        walk = before;
        return;
    }
    if (found != NOWHERE) {
        beside = walk.goal.x == 1000.0f;        /* not the very place of the click: it may be out of sight */
        if (beside)
            walk.goal = spot_of(to);
        walk.tries = 0;
        if (follow(cid, to)) {
            walk.on = 1;
            mark_show(found == HIDDEN || beside);
            return;
        }
    }
    walk = before;                              /* go on to where the last click was */
    hold.refused = 1;
}

/* The direction on the floor in which the pointer is from the player's feet. After a change of the camera the
 * player goes on as before until the pointer moves, as with the stick. */
static void lead_to(Vec4 *pos, int x, int y)
{
    float (*m)[4] = func_00111B20(func_00139138()->camera);
    float w = m[0][3] * pos->x + m[2][3] * pos->z + m[3][3], sx, sy, a, b, c, d, det, at[3];
    int camera = func_free_01F5A328();

    if (hold.time > CLICK_TIME + 1 && camera != hold.camera)
        hold.keep = 1;
    hold.camera = camera;
    if (hold.keep && (x - hold.x) * (x - hold.x) + (y - hold.y) * (y - hold.y) < 10 * 10)
        return;
    hold.keep = 0, hold.x = x, hold.y = y;
    if (w <= 0.0f)
        return;
    sx = (m[0][0] * pos->x + m[2][0] * pos->z + m[3][0]) / w, sy = (m[0][1] * pos->x + m[2][1] * pos->z + m[3][1]) / w;
    a = m[0][0] - sx * m[0][3], b = m[2][0] - sx * m[2][3];     /* how the feet move on the screen */
    c = m[0][1] - sy * m[0][3], d = m[2][1] - sy * m[2][3];
    det = a * d - b * c;
    sx = x + 2048.0f - 256.0f + 0.5f - sx, sy = y + 2048.0f - 224.0f + 0.5f - sy;
    if (det == 0.0f || sx * sx + sy * sy < (hold.dx || hold.dz ? 10 * 10 : 16 * 16)) {
        hold.dx = hold.dz = 0.0f;               /* there */
        return;
    }
    hold.dx = (d * sx - b * sy) / det, hold.dz = (a * sy - c * sx) / det;
    w = sqrtf(hold.dx * hold.dx + hold.dz * hold.dz);
    if (w > 0.0f)
        hold.dx /= w, hold.dz /= w;
    hold.far = 1.6f;                            /* not past the pointer, when that is on near floor */
    if (unproject(m, x + 2048.0f - 256.0f + 0.5f, y + 2048.0f - 224.0f + 0.5f, 0.0f, at)) {
        at[0] -= pos->x, at[2] -= pos->z;
        w = sqrtf(at[0] * at[0] + at[2] * at[2]);
        hold.far = w < hold.far ? w : hold.far;
    }
}

static void aim(int cid, int x, int y)
{
    desktop_aim.x = x + 2048.0f - 256.0f + 0.5f;
    desktop_aim.y = y + 2048.0f - 224.0f + 0.5f;
    desktop_aim.w = 1e19f;
    desktop_aim.skip = cid;
    desktop_aim.seen = desktop_aim.line = desktop_aim.who = 0;
    desktop_aim.on = 1;
}

/* The button is held: to the place under the pointer, as with a click. Once there, or if there is none, a few steps
 * that way at a time, around what is in the way: so the player gets to where the camera does not look yet. Against a
 * wall they stand still. */
static void lead(int cid, Vec4 *pos, int x, int y)
{
    float far, was_x = hold.dx, was_z = hold.dz;
    int start, cell = -1;

    lead_to(pos, x, y);
    if (hold.keep)
        desktop_aim.on = hold.aimed = hold.aim = 0;
    else if (desktop_aim.on && desktop_aim.seen) {
        Walk before = walk;
        int found;

        desktop_aim.on = 0;
        walk.goal.x = 1000.0f;
        found = choose(cid, &cell);
        if (found == WAIT || found == NOWHERE || plan.dist[cell] < 40)
            walk = before, hold.aimed = hold.aimed && found == WAIT;
        else {
            if (walk.goal.x == 1000.0f)
                walk.goal = spot_of(cell);
            walk.tries = 0;
            walk.on = hold.aimed = follow(cid, cell);
        }
        hold.aim = 15;
        cell = -1;
    } else if (!desktop_aim.on && --hold.aim <= 0)
        aim(cid, x, y);
    if (hold.aimed && walk.on)
        return;
    hold.aimed = 0;
    if (!hold.dx && !hold.dz) {
        walk.on = hold.plan = 0;
        return;
    }
    if (--hold.plan > 0 && was_x * hold.dx + was_z * hold.dz > 0.97f && walk.on)
        return;
    hold.plan = 8;
    walk.on = walk.tries = 0;
    start = plan_from(cid);
    if (start < 0)
        return;
    find_way(start, NULL, 400);
    for (far = hold.far; far > 0.1f && cell < 0; far *= 0.6f) {
        cell = nearest_floor(pos->x + hold.dx * far, pos->z + hold.dz * far, 14);
        if (cell >= 0 && plan.dist[cell] > 100 + far * 200.0f)
            cell = -1;                          /* the other side of something */
    }
    if (cell >= 0) {
        walk.goal = spot_of(cell);
        was_x = walk.goal.x - pos->x, was_z = walk.goal.z - pos->z;
        if (was_x * was_x + was_z * was_z > 0.12f * 0.12f && was_x * hold.dx + was_z * hold.dz > 0.0f)
            walk.on = follow(cid, cell);
    }
    if (!walk.on)
        hold.keep = 0;                          /* no farther in that direction */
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
    if (frame - walk.frame > 4) {
        desktop_aim.on = hold.number = 0;
    }
    walk.frame = frame;
    if (desktop_aim.on && desktop_aim.seen && hold.time <= CLICK_TIME)
        clicked(cid);
    if (desktop_hot(HOT_FLOOR, 0, -600, 0, 1712, 448) == 2 && desktop_pointer(&x, &y)) {
        aim(cid, x, y);
        func_001BD148(&hold, 0, sizeof(hold));
        hold.number = desktop_click_held();
    }
    fmCharaPosGet(cid, &pos);
    if (hold.number && desktop_click_held() == hold.number && desktop_pointer(&x, &y)) {
        if (++hold.time > CLICK_TIME) {
            if (hold.time == CLICK_TIME + 1) {
                desktop_aim.on = mark.shown = 0;
                hold.aimed = walk.on;           /* on with the way to the click */
            }
            hold.refused = 0;
            lead(cid, &pos, x, y);
        }
    } else {
        if (hold.time > CLICK_TIME)
            walk.on = desktop_aim.on = 0;       /* let go: stop */
        hold.number = hold.time = 0;
    }
    if (hold.refused && !hold.number) {
        hold.refused = 0;
        func_0010FBB0(0x3E);
    }
    if (!walk.on)
        return;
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
        walk.on = hold.number = 0;
}

/* The stick, as it would be held to go there */
void desktop_walk_stick(int *angle, short *radius)
{
    Vec4 pos;
    float dx, dz;

    fmCharaPosGet(func_00159D20(), &pos);
    if (!walk.on || walk.at >= walk.count)
        return;
    dx = walk.point[walk.at].x - pos.x, dz = walk.point[walk.at].z - pos.z;
    *angle = -(rad2ang(func_001B5378(dx, dz)) + rad2ang(func_001B5378(pos.z - D_free_01FD8790.z, pos.x - D_free_01FD8790.x)));
    *radius = desktop_running() ? 127 : 100;
}
