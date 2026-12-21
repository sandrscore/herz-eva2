#include "common.h"
#include "fmmap.h"
#include "fm3dpath.h"
extern float D_free_01FB0240;
extern char D_free_01FB0570[], D_free_01FB0580[];
extern int (*D_free_01F8A758[])(int, PathState *, TraceDriver *);
extern char D_free_01FB0318[];
extern float D_free_01FB03E8;
extern MapPath D_free_01F8A580[];

struct TraceDriver {
    int (*init)(int, Vec4 *, PathState *);
    int (*trace)(int, Vec4 *, Vec4 *, PathState *);
    int (*exit)(int, PathState *);
    float (*speed)(int);
};

struct MapPath {
    int from, to;
    PathPoint *points;
    int count;
};

struct RouteNode {
    int distance, visited, next, cost;
};

extern struct TraceDriver D_free_01F8A6F8[];
extern void *D_free_01FD8848, *D_free_01FD884C;
extern int (*D_free_01F8A770[])(int, Vec4 *, PathState *, const char *);
extern int (*D_free_01F8A780[])(int, PathState *);

int func_free_01F53F68(int cid, PathRequest *request, Vec4 *goal)
{
    struct GimmickSpot *spot = func_free_01F70500(request->x18);
    if (spot) {
        goal->x = spot->pos[cid].x / 100.0f;
        goal->y = 0.0f;
        goal->z = spot->pos[cid].z / 100.0f;
    } else {
        func_free_01F53F00(cid, request, goal);
    }
    return 0;
}

static inline float path_distance(Vec4 *a, Vec4 *b)
{
    Vec4 d;
    d.x = a->x - b->x;
    d.y = a->y - b->y;
    d.z = a->z - b->z;
    return sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
}

static inline int deg2ang(int a)
{
    return a * 65536 / 360;
}

struct ExitSpot {
    int map, gate;
    Vec4 pos;
    int rot;
};

int func_free_01F54020(int cid, PathRequest *request, Vec4 *goal)
{
    struct ExitSpot exits[2] = {
        { 1, 2, { -1.7f, 0.0f, -0.7f, 1.0f }, deg2ang(270) },
        { 2, 1, { -1.7f, 0.0f, -0.7f, 1.0f }, deg2ang(90) },
    };
    Vec4 pos, spot;
    int gates[8];
    int map = func_free_01F4D128(cid);
    int gate = 0;
    int count = func_free_01F439F8(map, request->map, cid, gates);
    int i;
    float closest;
    Gimmick *door;
    request->flags &= ~1;
    if (count <= 0) {
        request->map = map;
        func_free_01F53F00(cid, request, goal);
        return 0;
    }
    closest = 6.8056469327705772e+38f;
    fmCharaPosGet(cid, &pos);
    for (i = 0; i < count; i++) {
        int id = gates[i];
        if (!func_free_01F6D278(map, id, &spot)) {
            float distance = path_distance(&spot, &pos);
            if (distance < closest) {
                *goal = spot;
                closest = distance;
                gate = func_free_01F43C18(cid, map, id);
            }
        }
    }
    for (i = 0; i < 2; i++) {
        if (map == exits[i].map && gate == exits[i].gate) {
            *goal = exits[i].pos;
            request->rot = exits[i].rot;
            break;
        }
    }
    door = func_free_01F6FDA0(map, goal, cid);
    if (door && !((unsigned char *)door)[0x15]) {
        GimmickSpot *spots[1];
        func_free_01F48B90(door, cid, goal);
        if (func_free_01F70268(door, spots, 1) > 0) {
            request->flags |= 5;
            request->rot = spots[0]->rot;
        }
    }
    return gate;
}

int func_free_01F54360(int cid, PathState *state, int driver)
{
    Vec4 from, to;
    if (driver) {
        state->driver = driver;
        return 0;
    }

    from.x = state->from_x / 100.0f;
    from.y = 0.0f;
    from.z = state->from_z / 100.0f;
    to.x = state->to_x / 100.0f;
    to.y = 0.0f;
    to.z = state->to_z / 100.0f;
    state->driver = func_free_01F54430(&from, &to, fmCharaRotGet(cid));
    return 0;
}

int func_free_01F54430(Vec4 *from, Vec4 *to, int rotation)
{
    int driver = 1;
    float distance = path_distance(from, to);
    int angle = rad2ang(func_001B5378(to->x - from->x, to->z - from->z));
    int delta = angle_delta(angle, rotation);
    switch ((delta & 0xFFFF) >> 13) {
    case 0: case 1: case 2: case 6: case 7:
        if (distance < 1.0f)
            driver = 5;
        break;
    case 3: case 4: case 5:
        if (distance < 1.0f)
            driver = 2;
        break;
    }
    return driver;
}

int func_free_01F545C0(int cid, PathState *state, int map, Vec4 *goal)
{
    return func_free_01F54810(cid, state, map, goal);
}

void fmAutoMoveInit(int cid)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    env->in_motion = 1;
    env->failure = 0;
}

void fmAutoMoveDone(int cid, int failure)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    env->failure = failure;
    env->in_motion = 0;
}

float func_free_01F54640(int map, Vec4 *pos)
{
    Vec4 goal;
    float closest = D_free_01FB0240;
    int cid;
    for (cid = 1; cid <= 16; cid++) {
        if (fmCharaMoveCheck(cid) && func_free_01F590A0(((PathState *)frShellGeomPathenvGet(cid))->request.map, map) && func_free_01F54748(cid, (PathPoint *)&goal)) {
            float distance = path_distance(pos, &goal);
            if (distance < closest)
                closest = distance;
        }
    }
    return closest;
}

int func_free_01F54748(int cid, PathPoint *out)
{
    PathState *state = frShellGeomPathenvGet(cid);
    union { Vec4 v; PathPoint point; } tmp;
    PathPoint *src = NULL;
    int result;
    switch ((int)state->request.kind) {
    case 0:
        break;
    case 1:
        src = &state->positions[state->count];
        break;
    case 2:
        src = (PathPoint *)&state->request.pos;
        break;
    case 3:
        func_free_01F53F68(cid, &state->request, &tmp.v);
        src = &tmp.point;
        break;
    }
    result = 0;
    if (src) {
        *out = *src;
        result = 1;
    }
    return result;
}

int func_free_01F54810(int cid, PathState *state, int map, Vec4 *goal)
{
    PathPoint pos, entrance;
    int current = func_free_01F4D128(cid);
    fmCharaPosGet(cid, &pos);
    if (state->request.flags & 0x10) {
        int previous = fmCharaPrevMap(cid);
        MapPath *path;
        current = func_free_01F4D128(cid);
        path = func_free_01F554B8(current, previous);
        if (path) {
            pos = path->points[0];
            entrance = path->points[path->count - 1];
            fmCharaPosSet(cid, &entrance);
        } else {
            int gate = func_free_01F439C8(current, previous, cid);
            if (gate >= 0)
                func_free_01F6D278(current, gate, &pos);
        }
    }
    state->result = map;
    return func_free_01F54960(cid, &pos, goal, state);
}

int func_free_01F54960(int cid, PathPoint *pos, Vec4 *goal, PathState *state)
{
    int timer, i;
    int result = fm_auto_find_init(cid, pos, goal, state);
    if (result)
        return result;
    timer = func_0015B8C0();
    result = func_free_01F54C48(state);
    func_0015B8E8(timer);
    timer = func_0015B8C0();
    fm_auto_find_point_convert(state);
    func_free_01F55208(cid, state);
    func_free_01F55398(cid, state);
    func_free_01F55640(cid, state);
    fm_auto_find_path_extend(cid, state);
    func_free_01F55798(cid, state);
    func_0015B8E8(timer);
    for (i = 0; i <= state->count; i++)
        ;
    return result;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/fm3dpath", D_free_01FB0240);

int fm_auto_find_init(int cid, Vec4 *pos, PathPoint *goal, PathState *state)
{
    PathPoint to = *goal;
    int map = func_free_01F4D128(cid);
    if ((state->result == map || !state->result) && state->request.count > 0)
        to = state->request.path[0];
    state->cid = cid;
    state->count = 0;
    state->map = func_free_01F4D128(cid);
    state->from_x = pos->x * 100.0f;
    state->from_z = pos->z * 100.0f;
    state->to_x = goal->x * 100.0f;
    state->to_z = goal->z * 100.0f;
    state->end_tri = func_free_01F49D88(state->map, &to);
    if (state->end_tri < 0) {
        state->end_tri = func_free_01F49DF8(state->map, &to);
        if (state->end_tri < 0)
            return 1;
    }
    if (func_free_01F49D28(state->map, &state->mesh))
        return 1;
    state->start_tri = func_free_01F49D88(state->map, pos);
    if (state->start_tri >= 0)
        return 0;
    {
        int tri = func_free_01F49DF8(state->map, pos);
        state->start_tri = tri;
        if (state->start_tri < 0)
            return 1;
        if (func_free_01F6F1E0(state->map, state->start_tri, pos) < 900)
            return 0;
        {
            GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
            if (env->last_cell >= 0) {
                state->start_tri = env->last_cell;
                return 0;
            }
            state->start_tri = tri;
        }
    }
    return 0;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/fm3dpath", D_free_01FB0318);

int func_free_01F54C48(PathState *state)
{
    if (state->start_tri == state->end_tri) {
        state->route[0] = state->end_tri;
        state->count = 1;
        return 0;
    }
    {
        RouteNode *nodes = func_0014A420(state->mesh.count * sizeof(RouteNode));
        int tri;
        func_free_01F54D70(state, nodes);
        func_free_01F54F30(state, nodes);
        state->count = 0;
        tri = state->start_tri;
        for (;;) {
            int next;
            if (state->count > state->mesh.count)
                func_001051D0(D_free_01FB0318, 0x19E, "env->length <= env->ambdata.trinum");
            state->route[state->count] = tri;
            next = nodes[tri].next;
            state->count++;
            if (tri == next)
                break;
            tri = next;
        }
        if (state->count >= 63)
            func_001051D0(D_free_01FB0318, 0x1A8, "env->length < AUTO_PATH_MAX");
        func_0014A530(nodes);
    }
    return 0;
}

int func_free_01F54D70(PathState *state, RouteNode *nodes)
{
    int i, j;
    MapTri *tri = state->mesh.tri;
    for (i = 0; i < state->mesh.count; i++) {
        RouteNode *node = &nodes[i];
        node->distance = 0x7FFFFFFF;
        node->visited = 0;
        node->next = -1;
        node->cost = 10;
        for (j = 0; j < 3; j++)
            if (tri[i].next[j] >= 0)
                nodes[i].cost--;
    }
    if (state->cid) {
        int list[17];
        Vec4 pos;
        int map = func_free_01F4D128(state->cid);
        int n = func_free_01F4D168(state->map, list);
        for (i = 0; i < n; i++) {
            int cell;
            fmCharaPosGet(list[i], &pos);
            cell = func_free_01F6C938(map, &pos);
            if (cell >= 0)
                nodes[cell].cost += 15;
        }
    }
    if (state->map != 6) {
        MapSpot *spots = func_free_01F41E00();
        int n = func_free_01F41E10();
        for (i = 0; i < n; i++)
            if (state->map == spots[i].map)
                nodes[spots[i].tri].cost += 20;
    }
    return 0;
}

int func_free_01F54F30(PathState *state, RouteNode *nodes)
{
    short end = state->end_tri;
    int current;
    short count = state->mesh.count;
    nodes[end].distance = 0;
    nodes[end].visited = 1;
    nodes[end].next = end;
    current = end;
    do {
        int i, best;
        MapTri *tri = &state->mesh.tri[current];
        for (i = 0; i < 3; i++) {
            int next = tri->next[i];
            if (next >= 0 && !nodes[next].visited) {
                int distance = nodes[current].distance + nodes[next].cost;
                if (distance < nodes[next].distance) {
                    nodes[next].distance = distance;
                    nodes[next].next = current;
                }
            }
        }
        current = -1;
        best = 0x7FFFFFFF;
        for (i = 0; i < state->mesh.count; i++) {
            if (!nodes[i].visited && nodes[i].distance < best) {
                best = nodes[i].distance;
                current = i;
            }
        }
        if (current < 0)
            break;
        nodes[current].visited = 1;
    } while (!nodes[state->start_tri].visited);
    return 0;
}

int fm_auto_find_point_convert(PathState *state)
{
    GeomEnv *env;
    int i;
    fmCharaPosGet(state->cid, state->positions);
    env = func_free_01F30240(state->cid, __FUNCTION__);
    for (i = 0; i < state->count; i++) {
        int next = i + 1 < state->count ? state->route[i + 1] : -1;
        func_free_01F49E68(state->map, state->route[i], (Vec4 *)&state->positions[i + 1], next);
        if (state->route[i] == env->last_cell)
            *(WorldPos *)&state->positions[i] = env->last_pos;
        state->positions[i + 1].y = 0;
    }
    state->positions[state->count].x = state->to_x / 100.0f;
    state->positions[state->count].y = 0;
    state->positions[state->count].z = state->to_z / 100.0f;
    return 0;
}

void func_free_01F55208(int cid, PathState *state)
{
    PathPoint pos;
    int current, previous, i;
    MapPath *path;
    if (state->request.flags & 0x10) {
        state->request.flags &= ~0x10;
        previous = fmCharaPrevMap(cid);
        current = func_free_01F4D128(cid);
        fmCharaPosGet(cid, &pos);
        path = func_free_01F554D8(current, previous, &pos, 0);
        if (path) {
            if (state->count + path->count >= 64)
                func_001051D0(D_free_01FB0318, 0x296, "path->length + extpath->pointnum < AUTO_PATH_MAX+1");
            for (i = state->count; i >= 0; i--)
                state->positions[i + path->count - 1] = state->positions[i];
            for (i = 0; i < path->count; i++)
                state->positions[path->count - i - 1] = path->points[i];
            state->count += path->count - 1;
        }
    }
}

void func_free_01F55398(int cid, PathState *state)
{
    PathPoint pos;
    if (state->request.flags & 8) {
        int dest;
        int current = func_free_01F4D128(cid);
        MapPath *path;
        dest = state->result;
        fmCharaPosGet(cid, &pos);
        path = func_free_01F554D8(current, dest, &state->positions[state->count], 1);
        if (path) {
            int i;
            for (i = 0; i < path->count; i++) {
                state->positions[++state->count] = path->points[i];
                if (state->count >= 64)
                    func_001051D0(D_free_01FB0318, 0x2CB, "path->length < AUTO_PATH_MAX+1");
            }
        }
    }
}

MapPath *func_free_01F554B8(int from, int to)
{
    return func_free_01F554D8(from, to, 0, 0);
}

MapPath *func_free_01F554D8(int from, int to, PathPoint *pos, int first)
{
    float closest = D_free_01FB03E8;
    MapPath *result = NULL;
    int i, count = 0;
    for (i = 0; i < 19; i++) {
        MapPath *path = &D_free_01F8A580[i];
        if (path->from == from && path->to == to) {
            if (!pos) {
                if (func_0010CC00(++count) == 0)
                    result = path;
            } else {
                int index = first ? 0 : path->count - 1;
                Vec4 delta;
                float dist;
                delta.x = pos->x - path->points[index].x;
                delta.y = pos->y - path->points[index].y;
                delta.z = pos->z - path->points[index].z;
                dist = sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
                if (dist < closest) {
                    closest = dist;
                    result = path;
                }
            }
        }
    }
    return result;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F55640);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fm3dpath", D_free_01FB03E8);

void fm_auto_find_path_extend(int cid, PathState *state)
{
    int map = func_free_01F4D128(cid);
    if (state->result == map || !state->result) {
        GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
        PathPoint goal;
        int i;
        env->xE60 = state->request.count;
        goal = state->positions[state->count];
        for (i = 0; i < state->request.count; i++) {
            state->positions[state->count] = state->request.path[i];
            env->extra[i] = state->request.path[i];
            state->count++;
        }
        state->positions[state->count] = goal;
    }
}

int func_free_01F55798(int cid, PathState *state)
{
    func_free_01F557D8(cid, state);
    func_free_01F55998(cid, state);
    return 0;
}

int func_free_01F557D8(int cid, PathState *state)
{
    int *keep = func_0014A420(63 * sizeof(int));
    int count = 1;
    int map = func_free_01F4D128(cid);
    Vec4 pos, *from;
    int i, j;
    fmCharaPosGet(cid, &pos);
    from = &pos;
    keep[0] = 0;
    i = 0;
    while (i < state->count) {
        int last;
        last = i + 1;
        for (j = last; j <= state->count; j++) {
            if (func_free_01F49F48(map, from, (Vec4 *)&state->positions[j]) || func_free_01F49D88(map, (Vec4 *)&state->positions[j]) < 0)
                break;
            last = j;
        }
        keep[count++] = last;
        i = last;
        from = (Vec4 *)&state->positions[i];
    }
    if (keep[count - 1] != state->count)
        keep[count++] = state->count;
    for (j = 0; j < count; j++)
        state->positions[j] = state->positions[keep[j]];
    state->count = count - 1;
    func_0014A530(keep);
    return 0;
}

int func_free_01F55998(int cid, PathState *state)
{
    PathPoint *out = func_0014A420(63 * sizeof(PathPoint));
    int count = 1;
    int i;
    out[0] = state->positions[0];
    for (i = 1; i <= state->count; i++) {
        float distance = path_distance((Vec4 *)&state->positions[i], (Vec4 *)&state->positions[i - 1]);
        if (distance > 2.0f) {
            out[count] = state->positions[i];
            out[count].x += (state->positions[i - 1].x - state->positions[i].x) / distance;
            out[count].y += (state->positions[i - 1].y - state->positions[i].y) / distance;
            out[count].z += (state->positions[i - 1].z - state->positions[i].z) / distance;
            count++;
        }
        out[count] = state->positions[i];
        count++;
    }
    for (i = 0; i < count; i++)
        state->positions[i] = out[i];
    state->count = count - 1;
    func_0014A530(out);
    return 0;
}

float func_free_01F55BD8(int cid, Vec4 *goal)
{
    PathState state;
    Vec4 pos;
    float distance = -1.0f;
    int i;
    fmCharaPosGet(cid, &pos);
    func_001BD148(&state, 0, sizeof(state));
    if (func_free_01F54960(cid, &pos, goal, &state))
        return distance;
    distance = 0.0f;
    for (i = 0; i < state.count; i++)
        distance += path_distance((Vec4 *)&state.positions[i], (Vec4 *)&state.positions[i + 1]);
    return distance;
}

static inline void place_at_path_end(int cid, int from, int to)
{
    MapPath *path = func_free_01F554B8(to, from);
    if (path)
        fmCharaPosSet(cid, &path->points[path->count - 1]);
}

void func_free_01F55CF0(int cid, int from, int to)
{
    place_at_path_end(cid, from, to);
    return;
}

extern int D_free_01F8A6B0[17];

void func_free_01F55D40(void)
{
    PathState path;
    int i, test = 0;
    for (i = 0; i < 17; i++) {
        RouteNode *nodes;
        path.map = D_free_01F8A6B0[i];
        path.cid = 1;
        func_free_01F49D28(path.map, &path.mesh);
        nodes = func_0014A420(path.mesh.count * sizeof(RouteNode));
        for (path.start_tri = 0; path.start_tri < path.mesh.count; path.start_tri++) {
            for (path.end_tri = 0; path.end_tri < path.mesh.count; path.end_tri++) {
                int timer = func_0015B8C0();
                int elapsed, tri;
                func_free_01F54D70(&path, nodes);
                func_free_01F54F30(&path, nodes);
                elapsed = func_0015B8E8(timer);
                path.count = 0;
                tri = path.start_tri;
                for (;;) {
                    int next;
                    if (path.count > path.mesh.count)
                        func_001051D0(D_free_01FB0318, 0x46F, "pathenv.length <= pathenv.ambdata.trinum");
                    path.route[path.count] = tri;
                    next = nodes[tri].next;
                    path.count++;
                    if (tri == next)
                        break;
                    tri = next;
                }
                func_001433A8("test %d map %d path %d to %d - valid - spend %d length %d\n",
                              test, path.map, path.start_tri, path.end_tri, elapsed, path.count);
                test++;
            }
        }
        func_0014A530(nodes);
    }
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/fm3dpath", D_free_01FB04A0);

TraceDriver *func_free_01F55F38(PathState *state)
{
    return &D_free_01F8A6F8[state->driver];
}

int func_free_01F55F58(void)
{
    if (func_free_01F31678() && func_free_01F31A80())
        return 1;
    return 0;
}

void func_free_01F55F90(void)
{
    D_free_01FD8848 = func_free_01F6D848();
    D_free_01FD884C = func_free_01F6D858();
}

void func_free_01F55FC0(void)
{
}

static inline void update_auto_move(int cid)
{
    char *name = "Free3DUpdate AutoMove";
    func_0012E410(name);
    func_free_01F56010(cid);
    func_0012E5E0(name);
}

void func_free_01F55FC8(int cid)
{
    update_auto_move(cid);
    return;
}

void func_free_01F56010(int cid)
{
    PathState *state = frShellGeomPathenvGet(cid);
    if (state->driver >= 7)
        func_001051D0(D_free_01FB0570, 0x119, D_free_01FB0580);
    if (state->driver >= 6)
        state->driver = 0;
    if (state->phase >= 5) {
        _fm3DPathTraceUpdateMoveAbort(cid, state, 1);
        return;
    }
    if (!D_free_01F8A758[state->phase](cid, state, func_free_01F55F38(state))) {
        if (++state->phase >= 5)
            _fm3DPathTraceUpdateMoveAbort(cid, state, state->failure);
    }
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/fm3dpath", D_free_01FB0570);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fm3dpath", D_free_01FB0580);

static inline void release_move(int cid, PathState *state, int failure)
{
    if (state->object) {
        hhObjectDestroy(state->object);
        state->object = NULL;
    }
    if (failure) {
        func_free_01F30240(cid, "_fm3DPathTraceUpdateMoveAbort")->xE60 = 0;
        func_free_01F4B708(cid, 0x30, "_fm3DPathTraceUpdateMoveAbort");
    }
    fmAutoMoveDone(cid, failure);
}

void _fm3DPathTraceUpdateMoveAbort(int cid, PathState *state, int failure)
{
    release_move(cid, state, failure);
    return;
}

int func_free_01F56188(int cid, PathState *state)
{
    func_free_01F561B8(cid, state);
    fm3DPathTraceSync(cid);
    return 0;
}

static inline int path_driver(PathState *state)
{
    return state->driver;
}

int func_free_01F561B8(int cid, PathState *state)
{
    fmAutoMoveInit(cid);
    if (state->driver >= 7)
        func_001051D0(D_free_01FB0570, 0x16E, D_free_01FB0580);
    if (state->driver >= 6)
        state->driver = 0;
    state->failure = 0;
    if (path_driver(state) == 2) {
        int last = state->count;
        state->count = 1;
        state->positions[1] = state->positions[last];
    }
    func_free_01F57490(cid, state);
    return 0;
}

int fm3DPathTraceSync(int cid)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    while (env->in_motion)
        hhTaskTrans();
    return 0;
}

int func_free_01F562C8(int cid, PathState *state, TraceDriver *driver)
{
    int result = 0;
    if (state->request.flags & 1) {
        PathPoint goal = state->positions[1];
        if (state != frShellGeomPathenvGet(cid))
            func_001433A8("cid=%d %p %p\n", cid, state, frShellGeomPathenvGet(cid));
        if (state != frShellGeomPathenvGet(cid))
            func_001051D0(D_free_01FB0570, 0x1AA, "path == frShellGeomPathenvGet(cid)");
        result = driver->init(cid, (Vec4 *)&goal, state);
    }
    if (!result) {
        int i;
        func_free_01F57260(cid, state);
        if (state->driver != 2 && !(state->request.flags & 1))
            func_free_01F573E8(cid, state);
        if (state->request.options & 1) {
            int rot = state->request.rot;
            float angle, x, z;
            if (state->driver == 2)
                rot -= 0x8000;
            angle = (((rot + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f;
            x = func_001B51E8(angle);
            state->direction[state->count].x = x;
            state->direction[state->count].y = 0.0f;
            z = cosf(angle);
            state->direction[state->count].z = z;
        }
        func_free_01F57498(cid, state);
        if (!result) {
            for (i = 1; i <= 16; i++)
                state->distance[i] = -1;
            fmCharaPosGet(cid, &state->target);
            state->previous = state->target;
            state->x9A0 = 0;
            state->sample_count = 0;
            func_free_01F41E20(&state->potential);
        }
    }
    return result;
}

#ifdef NON_MATCHING /* The push length lacks a register copy and the sample count is not reloaded. */
static inline float vec_length(Vec4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline float trace_step(int cid, PathState *state, TraceDriver *driver, Vec4 *pos, Vec4 *push, float length, Vec4 *next)
{
    float speed = driver->speed(cid);
    func_001BD148(&state->xB20, 0, sizeof(state->xB20));
    if (length > 0.0f) {
        float scale = speed / length;
        push->x *= scale;
        push->y *= scale;
        push->z *= scale;
        push->w *= scale;
        next->x = pos->x + push->x;
        next->y = pos->y + push->y;
        next->z = pos->z + push->z;
        next->w = pos->w + push->w;
    }
    return speed;
}

int fm_auto_trace_phase_move(int cid, PathState *state, TraceDriver *driver)
{
    PotentialMove move;
    Vec4 pos, next, push;
    int result = 1;
    int tri, slot;
    float speed;
    fmCharaPosGet(cid, &pos);
    if (path_distance(&pos, &state->target) < 1.0f)
        func_free_01F568F0(cid, state, driver);
    next = state->target;
    move.x0 = func_free_01F4D128(cid);
    move.from = pos;
    move.to = next;
    func_free_01F41E60(cid, &move, &state->potential, &push);
    speed = trace_step(cid, state, driver, &pos, &push, vec_length(&push), &next);
    slot = state->sample_count % 16;
    state->samples[slot] = *(WorldPos *)&pos;
    state->sample_speed[slot] = speed;
    state->sample_count++;
    if (path_distance(&next, (Vec4 *)&state->positions[state->count]) < speed) {
        *(PathPoint *)&next = state->positions[state->count];
        result = 0;
    }
    if (func_free_01F57B40(cid, state, &pos, &next)) {
        _fm3DPathTraceUpdateMoveAbort(cid, state, 2);
        return 0;
    }
    func_free_01F57258(state->object, &pos, &next, 0xFF008000);
    driver->trace(cid, &pos, &next, state);
    fmCharaPosSet(cid, &next);
    state->previous = pos;
    tri = func_free_01F6C938(func_free_01F4D128(cid), &state->target);
    if (tri >= 0) {
        GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
        env->last_cell = tri;
        *(Vec4 *)&env->last_pos = next;
    }
    return result;
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", fm_auto_trace_phase_move);
#endif

#ifdef NON_MATCHING /* The two tangent products have their operands swapped. */
static inline float curve_tangent(int t)
{
    t += 10000;
    if (t >= 0 && t < 20001)
        return ((float *)D_free_01FD884C)[t];
    return 0.0f;
}

static inline float curve_position(int t)
{
    t += 10000;
    if (t >= 0 && t < 20001)
        return ((float *)D_free_01FD8848)[t];
    return 0.0f;
}

static inline void vec_scale(Vec4 *out, PathPoint *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
    out->w = in->w * scale;
}

int func_free_01F568F0(int cid, PathState *state, TraceDriver *driver)
{
    Vec4 part[4], sum, delta, pos;
    int fast = 0;
    float limit;
    fmCharaPosGet(cid, &pos);
    state->x908 = 0;
    if (func_free_01F55F58())
        fast = func_00169D30() != 0;
    limit = 0.25f;
    for (; state->point < state->count; state->point++, state->progress = 0) {
        float length = path_distance((Vec4 *)&state->positions[state->point], (Vec4 *)&state->positions[state->point + 1]);
        float tangent, scale, weight;
        int steps = length * 1024.0f;
        if (steps < 0x400)
            steps = 0x400;
        if (steps > 0x4000) {
            if (steps > 0x28000) {
                func_0015B4E8(1);
                func_0015B4E8(0);
            }
            steps = 0x4000;
        }
        tangent = length;
        if (tangent > 1.0f)
            tangent = 1.0f;
        for (; state->progress < steps; state->progress++) {
            int t;
            state->x908++;
            t = state->progress * 10000 / steps;
            {
                float w = tangent * curve_tangent(t);
                vec_scale(&part[0], &state->direction[state->point], w);
            }
            {
                float w = tangent * curve_tangent(t - 10000);
                vec_scale(&part[1], &state->direction[state->point + 1], w);
            }
            weight = curve_position(t);
            scale = weight;
            vec_scale(&part[2], &state->positions[state->point], scale);
            weight = curve_position(t - 10000);
            scale = weight;
            vec_scale(&part[3], &state->positions[state->point + 1], scale);
            sum.x = part[3].x + (part[2].x + (part[0].x + part[1].x));
            sum.y = part[3].y + (part[2].y + (part[0].y + part[1].y));
            sum.z = part[3].z + (part[2].z + (part[0].z + part[1].z));
            sum.w = part[3].w + (part[2].w + (part[0].w + part[1].w));
            delta.x = sum.x - pos.x;
            delta.y = sum.y - pos.y;
            delta.z = sum.z - pos.z;
            delta.w = sum.w - pos.w;
            if (delta.x * delta.x + delta.z * delta.z > limit) {
                state->target = sum;
                return 1;
            }
            if (fast)
                state->progress = steps;
        }
    }
    *(PathPoint *)&state->target = state->positions[state->count];
    return 0;
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F568F0);
#endif

int func_free_01F56D48(int cid, PathState *state, TraceDriver *driver)
{
    int result = 0;
    if (state->request.flags & 2)
        result = driver->exit(cid, state);
    return result;
}

int func_free_01F56D80(int cid, Vec4 *goal, PathState *trace)
{
    return fm_auto_trace_init_driver(cid, goal, trace);
}

int fm_auto_trace_normal_on_trace(int cid, Vec4 *from, Vec4 *to, PathState *state)
{
    Vec4 d;
    int motion = func_free_01F4BA40(cid) & 0xFFFFFF;
    int angle, sum, i;
    if (motion != 0x90 && motion != 0xB0)
        func_free_01F4B708(cid, 0x90, __FUNCTION__);
    d.x = to->x - from->x;
    d.y = 0.0f;
    d.z = to->z - from->z;
    d.w = to->w - from->w;
    if (sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) <= 0)
        return 0;
    angle = rad2ang(func_001B5378(d.x, d.z));
    if (++state->cursor >= 8)
        state->cursor = 0;
    state->angles[state->cursor] = angle;
    sum = 0;
    for (i = 0; i < 8; i++)
        sum += angle_delta(state->angles[i], angle);
    func_free_01F4BA88(cid, angle + sum / 8);
    return 0;
}

int func_free_01F56F60(int cid, PathState *state)
{
    return func_free_01F57800(cid, state);
}

#ifdef NON_MATCHING /* The cid move fills the branch delay slot instead of the getter call slot. */
float func_free_01F56F78(int cid)
{
    float speed = func_free_01F66950(cid);
    if (speed < 0.0f) {
        float (*get)(int);
        if (!func_free_01F4D2A8(cid))
            get = fmCharaWalkNormalSpeedGet;
        else
            get = fmCharaWalkHekomiSpeedGet;
        speed = get(cid);
    }
    if (!func_free_01F62730(cid) || (func_free_01F31678() && func_free_01F31A80()))
        speed *= 8.0f;
    return speed;
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F56F78);
#endif

int fm_auto_trace_back_on_init(int cid, Vec4 *goal, PathState *state)
{
    Vec4 pos;
    int angle;
    func_free_01F4D128(cid);
    fmCharaPosGet(cid, &pos);
    angle = rad2ang(func_001B5378(pos.x - goal->x, pos.z - goal->z));
    if (cid != 16) {
        func_free_01F4BA88(cid, angle);
        func_free_01F4B708(cid, 0x90, __FUNCTION__);
    }
    return 0;
}

int fm_auto_trace_back_on_trace(int cid, int step, Vec4 *pos, PathState *state)
{
    Vec4 *goal = (Vec4 *)&state->positions[state->count];
    func_free_01F4BA88(cid, rad2ang(func_001B5378(pos->x - goal->x, pos->z - goal->z)));
    func_free_01F4B708(cid, 0x260, __FUNCTION__);
    return 0;
}

int func_free_01F57178(int cid, PathState *state)
{
    return func_free_01F56F60(cid, state);
}

float func_free_01F57190(int cid)
{
    float speed = fmCharaBackspeedGet(cid);
    if (!func_free_01F62730(cid))
        speed *= 8.0f;
    return speed;
}

int func_free_01F571E0(void)
{
    return 0;
}

int fm_auto_trace_side_right_on_trace(int cid)
{
    func_free_01F4B708(cid, 0x470, __FUNCTION__);
    return 0;
}

int fm_auto_trace_side_left_on_trace(int cid)
{
    func_free_01F4B708(cid, 0x460, __FUNCTION__);
    return 0;
}

int func_free_01F57238(void)
{
    return 0;
}

float func_free_01F57240(int cid)
{
    return fmCharaSidespeedGet(cid);
}

void func_free_01F57258(HHObject *object, Vec4 *from, Vec4 *to, int color)
{
}

static inline void vec_sub(PathPoint *out, PathPoint *to, PathPoint *from)
{
    out->x = to->x - from->x;
    out->y = to->y - from->y;
    out->z = to->z - from->z;
    out->w = to->w - from->w;
}

static inline void normalize_direction(PathPoint *dir)
{
    float length, scale;
    length = sqrtf(dir->x * dir->x + dir->y * dir->y + dir->z * dir->z);
    if (length < 0.0001f)
        length = 0.0001f;
    scale = 1.0f / length;
    dir->x *= scale;
    dir->y *= scale;
    dir->z *= scale;
    dir->w *= scale;
}

void func_free_01F57260(int cid, PathState *state)
{
    int i;
    for (i = 0; i <= state->count; i++) {
        int end = i < state->count ? i + 1 : state->count;
        int start = i < 0 ? 0 : i;
        vec_sub(&state->direction[i], &state->positions[end], &state->positions[start]);
        normalize_direction(&state->direction[i]);
    }
}

void func_free_01F573E8(int cid, PathState *state)
{
    int rot = fmCharaRotGet(cid);
    int i;
    float angle;
    for (i = 7; i >= 0; i--)
        state->angles[i] = rot;
    state->cursor = 0;
    angle = (((rot + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f;
    state->direction[0].x = func_001B51E8(angle);
    state->direction[0].y = 0.0f;
    state->direction[0].z = cosf(angle);
}

void func_free_01F57490(int cid, PathState *state)
{
}

void func_free_01F57498(int cid, PathState *state)
{
}

int fm_auto_trace_init_driver(int cid, Vec4 *goal, PathState *trace)
{
    int (*step)(int, Vec4 *, PathState *, const char *);
    if (func_free_01F4EFA0(cid))
        return 0;
    step = D_free_01F8A770[trace->init_step];
    if (!step)
        return 0;
    trace->init_step = step(cid, goal, trace, __FUNCTION__);
    return 1;
}

int func_free_01F57528(int cid, Vec4 *goal, PathState *env, const char *who)
{
    Vec4 pos;
    int current, i;
    if (env != frShellGeomPathenvGet(cid))
        func_001433A8("cid=%d %p %p %s\n", cid, env, frShellGeomPathenvGet(cid), who);
    if (env != frShellGeomPathenvGet(cid))
        func_001051D0(D_free_01FB0570, 0x4D0, "env == frShellGeomPathenvGet(cid)");
    fmCharaPosGet(cid, &pos);
    current = fmCharaRotGet(cid);
    env->rotation = rad2ang(func_001B5378(goal->x - pos.x, goal->z - pos.z));
    env->turn_delta = angle_delta(env->rotation, current);
    env->speed = func_free_01F4D2A8(cid) ? 0x444 : 0x4FA;
    env->turn_step = 0;
    for (i = 0; i < 8; i++)
        env->angles[i] = env->rotation;
    env->cursor = 0;
    return 1;
}

int fm_auto_trace_init_turn(int cid, Vec4 *goal, PathState *trace, const char *who)
{
    int diff, limit;
    func_free_01F4BF08(cid, trace->rotation);
    func_free_01F65F40(cid, trace->speed);
    diff = angle_delta(fmCharaRotGet(cid), trace->heading);
    limit = func_free_01F52598();
    if (diff < -limit || diff > limit) {
        int motion;
        if (func_free_01F4D2A8(cid))
            motion = diff > 0 ? 0x500 : 0x4A0;
        else
            motion = diff > 0 ? 0x4F0 : 0x490;
        func_free_01F4B708(cid, motion, __FUNCTION__);
    }
    return 2;
}

int func_free_01F57788(int cid, Vec4 *goal, PathState *trace, const char *who)
{
    int delta = angle_delta(fmCharaRotGet(cid), trace->heading);
    if (delta < 0)
        delta = -delta;
    return delta < 0x2AA8 ? 3 : 2;
}

int func_free_01F57800(int cid, PathState *state)
{
    int (*step)(int, PathState *) = D_free_01F8A780[state->exit_step];
    if (!step)
        return 0;
    state->exit_step = step(cid, state);
    return 1;
}

int fm_auto_trace_exit_2_start(int cid, PathState *state)
{
    func_free_01F4BAE0(cid);
    func_free_01F4B708(cid, 0x30, __FUNCTION__);
    return 3;
}

int func_free_01F57890(int cid, PathState *state)
{
    if (func_free_01F4EFA0(cid))
        return 4;
    return func_free_01F4B960(cid) ? 3 : 4;
}

int func_free_01F578E0(int cid, PathState *state)
{
    if (!(state->request.options & 1))
        return fm_auto_trace_exit_2_start(cid, state);
    if (func_free_01F4D128(cid) != state->request.map)
        return fm_auto_trace_exit_2_start(cid, state);
    func_free_01F4BA88(cid, state->request.rot);
    return func_free_01F57970(cid, state);
}

int func_free_01F57970(int cid, PathState *state)
{
    if (func_free_01F4BB28(cid))
        return fm_auto_trace_exit_2_start(cid, state);
    return 1;
}

int func_free_01F579C8(int cid, PathState *state)
{
    int map = func_free_01F4D128(cid);
    if (!state->result || map == state->result)
        return 0;
    if (func_free_01F55F58() && func_00169D30())
        return 0;
    if (!state->door_started) {
        if (func_free_01F62730(cid)) {
            Vec4 pos;
            ThingKind *door;
            int id;
            fmCharaPosGet(cid, &pos);
            door = func_free_01F6FDA0(map, &pos, cid);
            if (!door)
                return 0;
            id = func_free_01F492E8(door->kind);
            if (func_free_01F48A28(id))
                return 0;
            if (!func_free_01F48958(id))
                return 1;
        }
        if (fmLocalDoorAuto(cid, 0))
            return 0;
        state->door_started = 1;
    }
    return fmLocalDoorUpdate(cid);
}

int func_free_01F57AD0(int cid, PathState *state)
{
    int result = 0;
    int map = func_free_01F4D128(func_00159D20());
    if (map > 32)
        return result;
    if (map < 31)
        return result;
    if (state->result != 31 && state->result != 32)
        return result;
    result = func_0015AAE0() != 0;
    return result;
}

int func_free_01F57B40(int cid, PathState *state, Vec4 *pos, Vec4 *goal)
{
    if (state->request.flags & 0x20) {
        if (func_free_01F57BE0(cid, state, pos, goal) || func_free_01F57EC8(cid, state, pos, goal))
            return 1;
    }
    return func_free_01F57CF8(cid, state, pos, goal) != 0;
}

int func_free_01F57BE0(int cid, PathState *state, Vec4 *pos, Vec4 *goal)
{
    int size;
    int map, limit, other;
    if (fcAIStateActionGet(cid) != 1)
        return 0;
    map = func_free_01F4D128(cid);
    if (func_free_01F6C938(map, pos) < 0)
        return 0;
    if (fcAIStateNearmissStateGet(cid) > 0)
        return 0;
    size = func_free_01F42C98(map);
    limit = func_00152BC8(cid) * size;
    for (other = 1; other <= 16; other++) {
        if (cid != other) {
            int distance = func_free_01F4BD50(cid, other);
            int previous = state->distance[other];
            state->distance[other] = distance;
            if (distance >= 0 && previous >= 0 && distance <= limit && previous > limit) {
                fcAIStateNearmissStateSet(cid, 10);
                fcAIStateNearmissFlagSet(cid, 1);
                return 1;
            }
        }
    }
    return 0;
}

int func_free_01F57CF8(int cid, PathState *state, Vec4 *pos, Vec4 *goal)
{
    int map, i;
    Vec4 other;
    if (fcAIStateActionGet(cid) != 1)
        return 0;
    map = func_free_01F4D128(cid);
    if (map != state->request.map && !(state->request.flags & 4))
        return 0;
    if (path_distance(goal, (Vec4 *)&state->positions[state->count]) > 0.5f)
        return 0;
    for (i = 1; i <= 16; i++) {
        float distance;
        if (i == cid || map != func_free_01F4D128(i))
            continue;
        fmCharaPosGet(i, &other);
        distance = path_distance(&other, (Vec4 *)&state->positions[state->count]);
        if (distance < 0.0f || distance > 0.5f)
            continue;
        return 1;
    }
    return 0;
}

int func_free_01F57EC8(int cid, PathState *state, Vec4 *pos, Vec4 *goal)
{
    int i, j;
    float max, limit;
    if (state->sample_count < 16)
        return 0;
    for (i = 0; i < 15; i++)
        if (state->sample_speed[i] < 0.01f)
            return 0;
    max = 0.0f;
    for (i = 0; i < 15; i++) {
        for (j = i + 1; j < 16; j++) {
            float d = path_distance((Vec4 *)&state->samples[i], (Vec4 *)&state->samples[j]);
            if (max < d)
                max = d;
        }
    }
    limit = func_free_01F55F38(state)->speed(cid) * 1.5f;
    if (max < limit) {
        func_001433A8("\n\n\n\n\n\n\n\n\n\n");
        func_001433A8("【見てはいけない】この表示を見たら教えて下さい【出るはずもない】\n");
        func_001433A8("キャラ %d\n", cid);
        func_001433A8("判定   %f/%f\n", max, limit);
        for (i = 0; i < 15; i++) {
            j = (state->sample_count + i) % 16;
            func_001433A8("座標／速度 (%f, %f) %f\n", state->samples[j].x, state->samples[j].z, state->sample_speed[j]);
        }
        func_001433A8("\n\n\n\n\n\n\n\n\n\n");
        return 1;
    }
    return 0;
}
