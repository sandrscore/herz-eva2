#include "common.h"
#include "fmmap.h"
#include "fm3dpath.h"
struct MoveHit {
    int found;
    Vec4 start, end;
};
extern Zone *D_free_01FD8808[16];

/* Stick direction and the last eight frames of input. */
struct MoveStick {
    int angle, run_angle;
    int fast_walk;
    short radius, cursor;
    short history[8];
};

extern Vec4 D_free_01FD8790;
extern int D_free_01FD87A0;
extern int D_free_01FD87F0, D_free_01FD87F4, D_free_01FD87F8, D_free_01FD87FC, D_free_01FD8800, D_free_01FD8804;

int func_free_01F50B80(int cid)
{
    int map;

    func_free_01F53AC0();
    func_free_01F74780();
    map = fm3DManualMove_impl(cid);
    func_free_01F747A0();
    return map;
}

extern int D_free_01FD87EC;

#ifdef NON_MATCHING /* The compiler merges the door and pause transitions instead of pause and warning. */
int fm3DManualMove_impl(int cid)
{
    int phase = 0;
    int done, map, gate, dest;
    Im *im;
    Vec4 pos, *start;
    D_free_01FD87EC = 0;
    hhTaskTrans();
    im = _fcAIStateIMArgGet(cid, __FUNCTION__);
    im->go.next = 0;
    start = &func_free_01F30240(cid, __FUNCTION__)->move_start;
    fmCharaPosGet(cid, start);
    do {
        done = 0;
        switch (phase) {
        case 0:
            phase = fm_3dctrl_at_stop(cid);
            break;
        case 1:
            phase = fm_3dctrl_at_walk(cid);
            break;
        case 2:
            done = 1;
            break;
        case 3:
            im->go.next = 0;
            return 0;
        case 7:
            return 0;
        case 8:
            return func_free_01F4D128(cid);
        case 6:
            if (func_free_01F488E0(cid)) {
                fmLocalDoorProc(cid, 1);
                phase = 0;
                hhTaskTrans();
            }
            break;
        case 4:
            func_free_01F78828();
            phase = 0;
            hhTaskTrans();
            break;
        case 5:
            fmWarningPopup();
            phase = 0;
            hhTaskTrans();
            break;
        }
    } while (!done);
    map = func_free_01F4D128(cid);
    fmCharaPosGet(cid, &pos);
    gate = func_free_01F415B0(map, start);
    dest = 0;
    if (gate >= 0)
        dest = func_free_01F43C18(cid, map, gate);
    if (!dest)
        dest = func_free_01F4D128(cid);
    return dest;
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", fm3DManualMove_impl);
#endif

int fm_3dctrl_at_stop(int cid)
{
    MoveStick stick;
    Vec4 pos;
    int i, map, gate, dest;
    for (i = 0; i < 2; i++) {
        func_free_01F67208(cid, i, 0);
        func_free_01F671B0(cid, i, 0);
    }
    func_free_01F51CC8(&stick);
    if (stick.radius < 50) {
        func_free_01F5A480(&D_free_01FD8790);
        fmCharaPosGet(cid, &pos);
        map = func_free_01F4D128(cid);
        gate = func_free_01F415B0(map, &pos);
        if (gate >= 0) {
            dest = func_free_01F43C18(cid, map, gate);
            switch (dest) {
            case 31: case 32:
                break;
            default:
                if (dest != map)
                    return 2;
            }
        }
        func_free_01F4B708(cid, 0x30, __FUNCTION__);
        fmCharaRotGet(cid);
        func_free_01F4D128(cid);
        for (;;) {
            int event, buttons;
            if (func_free_01F51BD8())
                return 8;
            func_free_01F5A480(&D_free_01FD8790);
            func_free_01F51CC8(&stick);
            if (stick.radius >= 50)
                break;
            event = func_free_01F3B348();
            if (event) {
                _fcAIStateIMArgGet(cid, __FUNCTION__)->go.next = event;
                return 7;
            }
            buttons = func_0012A358(0);
            if (buttons & 0xF0FC)
                return 3;
            if (buttons & 0x900)
                return 4;
            if (func_free_01F4AD58())
                return 5;
        }
    }
    return func_free_01F51BD8() ? 8 : 1;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/fm3dctrl", D_free_01FB0040);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fm3dctrl", D_free_01FB0050);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", fm_3dctrl_at_walk);

void func_free_01F51B28(void)
{
    if (D_001D3910 & 0x20) {
        int angle = fmCharaRotGet(func_00159D20());
        if ((unsigned short)(D_00215808 & 1))
            fmCharaRotSet(func_00159D20(), angle + 182);
        if (D_00215808 & 2)
            fmCharaRotSet(func_00159D20(), angle - 182);
    }
}

int func_free_01F51BD8(void)
{
    int event;

    func_free_01F51B28();
    event = func_free_01F40AF8();
    hhTaskTrans();
    return event > 0;
}

unsigned int fm_3dctrl_motion(int cid, MoveStick *stick)
{
    unsigned int motion;

    if (stick->radius >= 115)
        motion = 0xC0;
    else
        motion = 0x80;
    func_free_01F4B708(cid, motion, __FUNCTION__);
    if (motion != 0xC0) {
        unsigned int id = motion;
        if (stick->fast_walk)
            id = 0x630;
        fmCharaMotionSpeedSet(cid, func_free_01F6D400(cid, id >> 4));
    }
    return motion;
}

void func_free_01F51CA0(void)
{
    func_free_01F5A480(&D_free_01FD8790);
    D_free_01FD87A0 = 0;
}

static inline void read_move_stick(MoveStick *stick)
{
    int held, which, radius, left;

    stick->angle = 0;
    stick->radius = 0;
    held = func_0012A390(0);
    left = func_0012A3C8(0, 0);
    func_0012A3C8(0, 1);
    which = left < 50;
    radius = func_0012A3C8(0, which);
    if (radius >= 50) {
        stick->angle = func_0012A3F8(0, which);
        stick->radius = radius;
    }
    if (stick->radius >= 50 && (held & 2))
        stick->radius = 114;
    func_free_01F51F68(stick);
}

void func_free_01F51CC8(MoveStick *stick)
{
    read_move_stick(stick);
    return;
}

void func_free_01F51D88(MoveStick *stick, int cid)
{
    int i, running;

    func_free_01F51E70(stick, cid);
    func_free_01F51F28(stick, cid);
    running = 0;
    for (i = 0; i < 8; i++) {
        if (stick->history[i] >= 115) {
            running = 1;
            break;
        }
    }
    if (stick->radius >= 115)
        stick->run_angle = stick->angle;
    stick->history[stick->cursor] = stick->radius;
    if (++stick->cursor >= 8)
        stick->cursor = 0;
    if (running && stick->radius < 115) {
        stick->radius = 115;
        stick->angle = stick->run_angle;
    }
}

void func_free_01F51E70(MoveStick *stick, int cid)
{
    stick->fast_walk = 0;
    switch (cid) {
    case CP_GENDO:
    case CP_FUYUTSUKI:
    case CP_KAWORU:
        if (stick->radius >= 115)
            stick->fast_walk = 1;
        stick->radius = 114;
        break;
    case CP_RITSUKO:
        if (func_free_01F62D00(cid, func_free_01F4D128(cid)) == 1) {
            if (stick->radius >= 115)
                stick->fast_walk = 1;
            stick->radius = 114;
        }
        break;
    }
}

void func_free_01F51F28(MoveStick *stick, int cid)
{
}

void func_free_01F51F30(MoveStick *stick)
{
    int i;

    stick->cursor = 0;
    for (i = 7; i >= 0; i--)
        stick->history[i] = 0;
}

void func_free_01F51F68(MoveStick *stick)
{
    Vec4 pos, angles;
    if (stick->radius >= 50 && func_free_01F5A358() && func_free_01F5A790(&angles, NULL)) {
        int yaw, facing, delta;
        fmCharaPosGet(func_00159D20(), &pos);
        yaw = rad2ang(angles.y);
        facing = rad2ang(func_001B5378(pos.z - D_free_01FD8790.z, pos.x - D_free_01FD8790.x));
        delta = angle_delta(yaw, -(stick->angle + facing));
        if (delta < 0)
            delta = -delta;
        if (delta >= 0x4000)
            func_free_01F5A750();
    }
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F520B8);

int fm_3dctrl_out3dmap(int cid, int map)
{
    int count, result;
    if (!func_free_01F42CC0(map, cid))
        return 1;
    fcAIStateNPCPauseStart();
    func_free_01F3B300();
    func_free_01F747F0();
    func_free_01F4B708(cid, 0x30, __FUNCTION__);
    count = func_free_01F789E8(cid);
    result = func_free_01F520B8(cid, count);
    if (count > 0)
        func_free_01F747C0();
    if (result)
        func_free_01F747C0();
    func_free_01F3B318();
    func_free_01F31218();
    return result;
}

int func_free_01F52448(int cid)
{
    MoveStick stick;

    func_free_01F51CC8(&stick);
    if (stick.radius >= 115)
        return func_free_01F4D2A8(cid) ? D_free_01FD87F0 : D_free_01FD87F4;
    return func_free_01F4D2A8(cid) ? D_free_01FD87F8 : D_free_01FD87FC;
}

void func_free_01F524C8(void)
{
    func_free_01F52548(0xCCC);
    func_free_01F52568(0xC16);
    func_free_01F52508(0x888);
    func_free_01F52528(0x7D2);
    func_free_01F52588(0x2AA8);
    func_free_01F525A8(0x5B0);
}

void func_free_01F52508(int value)
{
    D_free_01FD87F8 = value;
}

int func_free_01F52518(void)
{
    return D_free_01FD87F8;
}

void func_free_01F52528(int value)
{
    D_free_01FD87FC = value;
}

int func_free_01F52538(void)
{
    return D_free_01FD87FC;
}

void func_free_01F52548(int value)
{
    D_free_01FD87F0 = value;
}

int func_free_01F52558(void)
{
    return D_free_01FD87F0;
}

void func_free_01F52568(int value)
{
    D_free_01FD87F4 = value;
}

int func_free_01F52578(void)
{
    return D_free_01FD87F4;
}

void func_free_01F52588(int value)
{
    D_free_01FD8800 = value;
}

int func_free_01F52598(void)
{
    return D_free_01FD8800;
}

void func_free_01F525A8(int value)
{
    D_free_01FD8804 = value;
}

int func_free_01F525B8(void)
{
    return D_free_01FD8804;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F525C8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F52820);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fm3dctrl", D_free_01FB0124);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F52A90);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F52E08);

int func_free_01F53130(int cid, int map, Vec4 *goal, struct MoveHit *hit)
{
    int result, cell;
    func_free_01F53208(cid, map, goal, hit);
    func_free_01F53378(cid, map, goal, hit);
    func_free_01F534F8(cid, map, goal, hit);
    cell = func_free_01F6C938(map, goal);
    result = 0;
    if (cell < 0) {
        void *mesh = func_free_01F6C708(map);
        MapPoint *points = func_free_01F6C748(map);
        Vec4 pos;
        fmCharaPosGet(cid, &pos);
        result = func_free_01F53648(&pos, goal, mesh, points, hit);
    }
    return result;
}

int func_free_01F53208(int cid, int map, Vec4 *goal, struct MoveHit *out)
{
    Vec4 pos;
    struct MoveHit hit;
    Vec4 next;
    int x, z, i;
    fmCharaPosGet(cid, &pos);
    x = floorf(goal->x * 100.0f + 0.5f);
    z = floorf(goal->z * 100.0f + 0.5f);
    for (i = 0; i < 16; i++) {
        if (D_free_01FD8808[i] && func_free_01F590A0(map, D_free_01FD8808[i]->map)) {
            MapArea *area = &D_free_01FD8808[i]->area;
            if (func_free_01F6E460(x, z, area, area->pt)) {
                *(WorldPos *)&next = *(WorldPos *)goal;
                if (!func_free_01F53648(&pos, &next, area, area->pt, &hit)) {
                    *goal = next;
                }
            }
        }
    }
    return 0;
}

int func_free_01F53378(int cid, int map, Vec4 *goal, struct MoveHit *out)
{
    int ids[128];
    MapArea area;
    struct MoveHit hit;
    Vec4 next;
    int x, z, count, i;
    Vec4 pos;
    x = floorf(goal->x * 100.0f + 0.5f);
    z = floorf(goal->z * 100.0f + 0.5f);
    count = func_free_01F694B8(ids, 128);
    fmCharaPosGet(cid, &pos);
    for (i = 0; i < count; i++) {
        if (!func_free_01F497B0(ids[i], &area)) {
            if (func_free_01F6E460(x, z, &area, area.pt)) {
                *(WorldPos *)&next = *(WorldPos *)goal;
                if (!func_free_01F53648(&pos, &next, &area, area.pt, &hit)) {
                    *goal = next;
                }
            }
        }
    }
    return 0;
}

int func_free_01F534F8(int cid, int map, Vec4 *goal, struct MoveHit *out)
{
    MapMesh *mesh;
    MapPoint *points;
    struct MoveHit hit;
    Vec4 next, pos;
    int x, z;

    if (map != 23)
        return 0;
    mesh = func_free_01F61560(0);
    if (!mesh)
        return 0;
    points = func_free_01F61588(0);
    if (!points)
        return 0;
    x = floorf(goal->x * 100.0f + 0.5f);
    z = floorf(goal->z * 100.0f + 0.5f);
    mesh->x0 = 0;
    if (func_free_01F6E460(x, z, mesh, points)) {
        *(WorldPos *)&next = *(WorldPos *)goal;
        fmCharaPosGet(cid, &pos);
        if (!func_free_01F53648(&pos, &next, mesh, points, &hit)) {
            *goal = next;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dctrl", func_free_01F53648);

static inline void get_node_position(int cid, Vec4 *pos, const unsigned char *name)
{
    if (func_free_01F62730(cid) && !func_free_01F65CD8(cid, name, pos))
        pos->y = 0;
    else
        fmCharaPosGet(cid, pos);
}

void func_free_01F53A50(int cid, Vec4 *pos, const unsigned char *name)
{
    get_node_position(cid, pos, name);
    return;
}

extern float D_free_01FD87A8[PID_MAX];

int func_free_01F53AC0(void)
{
    int cid;
    struct {
        char pad0[0x74];
        float distance;
        int hit;
        int x7C;
    } check;
    Vec4 player, target;
    int map = func_free_01F4D128(func_00159D20());
    float distance;
    fmCharaPosGet(func_00159D20(), &player);
    distance = func_free_01F5F148(8) / 1000.0f;
    for (cid = PID_BEGIN; cid < PID_MAX; cid++) {
        D_free_01FD87A8[cid] = distance;
        if (cid != func_00159D20() && func_free_01F590A0(func_free_01F4D128(cid), map)) {
            target = player;
            func_001BD148(&check, 0, sizeof(check));
            func_free_01F52A90(cid, &check);
            func_free_01F52E08(cid, &player, &target, &check);
            if (check.hit)
                D_free_01FD87A8[cid] = check.distance;
        }
    }
    return 0;
}

int func_free_01F53BE8(int cid, MovePlan *plan, int flags)
{
    PathRequest request;
    Vec4 goal;
    int map = func_free_01F4D128(cid);
    if (!plan->map)
        plan->map = map;
    if (func_free_01F41DF8(plan->map))
        return -1;
    request.map = plan->map;
    request.kind = plan->kind;
    request.pos = plan->pos;
    request.x18 = plan->x10;
    request.x1C = plan->x4;
    request.flags = flags;
    request.path = plan->path;
    request.count = plan->count;
    request.options = plan->flags;
    request.rot = plan->rot;
    request.x34 = plan->x1C;
    map = func_free_01F53E78(cid, &request, request.map, &goal);
    plan->map = request.map;
    return func_free_01F53CE8(cid, map, &goal, &request);
}

int func_free_01F53CE8(int cid, int map, Vec4 *goal, PathRequest *request)
{
    PathState *state = frShellGeomPathenvGet(cid);
    int from, to, status, result;
    func_free_01F53E00(state, request);
    if (map <= 0)
        state->request.flags |= 2;
    from = func_free_01F42B48(func_free_01F4D128(cid));
    to = func_free_01F42B48(map);
    if (from == 1 && to != 1)
        state->request.flags |= 8;
    status = func_free_01F545C0(cid, state, map, goal);
    result = -1;
    if (!status) {
        if (!func_free_01F54360(cid, state, request->x1C) &&
            state->count > 0 && !func_free_01F561B8(cid, state))
            result = state->result;
    }
    return result;
}

void func_free_01F53E00(PathState *state, PathRequest *request)
{
    func_001BD148(state, 0, sizeof(*state));
    state->request = *request;
}

typedef int (*PathTarget)(int, PathRequest *, Vec4 *);
extern PathTarget D_free_01F8A2B8[];

int func_free_01F53E78(int cid, PathRequest *request, int map, Vec4 *goal)
{
    PathTarget target = D_free_01F8A2B8[request->kind];
    if (func_free_01F4D128(cid) != map)
        target = func_free_01F54020;
    return target(cid, request, goal);
}

int func_free_01F53F00(int cid, PathRequest *request, Vec4 *goal)
{
    int map = func_free_01F4D128(cid);
    request->flags &= ~1;
    func_free_01F415C8(map, goal);
    return 0;
}

int func_free_01F53F50(int cid, PathRequest *request, Vec4 *goal)
{
    *goal = request->pos;
    return 0;
}
