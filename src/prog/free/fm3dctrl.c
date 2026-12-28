#include "common.h"
#include "fmmap.h"
#include "fm3dpath.h"
#include "desktop_pointer.h"
typedef int (*PathTarget)(int, PathRequest *, Vec4 *);
extern PathTarget D_free_01F8A2B8[];
struct MoveHit {
    int found;
    Vec4 start, end;
};

/* What stopped a step, and where it ends. */
struct MoveResult {
    struct MoveHit hit;
    int chara;                      /* +0x30 someone was in the way */
    Vec4 pos;                       /* +0x40 */
};

/* The space a person takes up, from the head to between the feet. */
struct CharaBody {
    Vec4 head, feet;
    MapArea area;                   /* +0x20 */
    float radius;                   /* +0x6C */
    int valid;
    float distance;                 /* +0x74 */
    int hit;
    int x7C;
};
extern Zone *D_free_01FD8808[16];
extern float D_free_01FD87A8[PID_MAX];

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
        if (phase > 2)
            DESKTOP_WALK_STOP();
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
                done = 0;
                phase = 0;
                hhTaskTrans();
            }
            break;
        case 4:
            func_free_01F78828();
            hhTaskTrans();
            phase = 0;
            break;
        case 5:
            fmWarningPopup();
            hhTaskTrans();
            phase = 0;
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

static inline float point_distance(Vec4 *a, Vec4 *b)
{
    Vec4 d;
    d.x = a->x - b->x;
    d.y = a->y - b->y;
    d.z = a->z - b->z;
    return sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
}

/* Which way the followed camera moves, by the camera's name. */
typedef struct CameraMode {
    const char *name;
    int mode;
} CameraMode;
extern int D_free_01F8A2A0;
extern CameraMode D_free_01F8A2A8[2];

/* How the reference point follows the camera: 0 smoothly, 1 only when the
 * stick turns far enough after a cut, 2 both. */
static inline int camera_mode(void)
{
    int mode = D_free_01F8A2A0;
    char *name = func_free_01F5BD30();
    int i;
    if (name) {
        for (i = 0; i < 2; i++) {
            if (!func_001BE594(name, D_free_01F8A2A8[i].name)) {
                mode = D_free_01F8A2A8[i].mode;
                break;
            }
        }
    }
    return mode;
}

static inline int stick_direction(MoveStick *stick, Vec4 *pos)
{
    return -(stick->angle + rad2ang(func_001B5378(pos->z - D_free_01FD8790.z, pos->x - D_free_01FD8790.x)));
}

static inline void approach(Vec4 *pos, Vec4 *goal, float frames)
{
    pos->x += (goal->x - pos->x) / frames;
    pos->y += (goal->y - pos->y) / frames;
    pos->z += (goal->z - pos->z) / frames;
}

static inline void vec4_along(Vec4 *out, Vec4 *from, Vec4 *to, float t)
{
    out->x = from->x + (to->x - from->x) * t;
    out->y = from->y + (to->y - from->y) * t;
    out->z = from->z + (to->z - from->z) * t;
    out->w = from->w + (to->w - from->w) * t;
}

static inline int angle_between(int a, int b)
{
    int d = angle_delta(a, b);
    if (d < 0)
        d = -d;
    return d;
}

/* Walk with the stick: turn on the spot first, then step every frame until
 * the stick is released, a button is pressed or the map is left. */
int fm_3dctrl_at_walk(int cid)
{
    MoveStick stick;
    struct MoveResult result;
    Vec4 pos, behind, eye;
    int gate, normal, map, now;
    GeomEnv *env;
    int i, angle, delta, turn, speed, motion, frames, moved, last_angle, camera;

    normal = !func_free_01F4D2A8(cid);
    env = func_free_01F30240(cid, __FUNCTION__);
    func_free_01F5A4C8(1);
    map = func_free_01F4D128(cid);
    fmCharaPosGet(cid, &pos);
    gate = func_free_01F415B0(map, &pos);
    stick.radius = 0;
    {
        int view = func_free_01F5A328();
        if (D_free_01FD87A0 <= 0)
            D_free_01FD87A0 = view < 0 ? 60 : 0;
    }
    func_free_01F51F30(&stick);
    func_free_01F51CC8(&stick);
    func_free_01F51D88(&stick, cid);
    angle = stick_direction(&stick, &pos);
    delta = angle_delta(angle, fmCharaRotGet(cid));
    if (delta > -0x1554 && delta < 0x1554) {
        fm_3dctrl_motion(cid, &stick);
    } else {
        for (i = 0; i < 2; i++) {
            func_free_01F67208(cid, i, delta);
            while (func_free_01F67118(cid, i)) {
                func_free_01F67300(cid, i, D_free_01FD8804);
                func_free_01F67388(cid, i);
                hhTaskTrans();
                func_free_01F51CC8(&stick);
                if (stick.radius < 50)
                    break;
                func_free_01F51D88(&stick, cid);
            }
        }
    }
    speed = func_free_01F52448(cid);
    func_free_01F4BA88(cid, angle);
    func_free_01F65F40(cid, speed);
    turn = delta = angle_delta(fmCharaRotGet(cid), angle);
    if (func_free_01F4D2A8(cid))
        motion = turn > 0 ? 0x500 : 0x4A0;
    else
        motion = turn > 0 ? 0x4F0 : 0x490;
    if (delta > -D_free_01FD8800 && delta < D_free_01FD8800)
        motion = 0x10;
    frames = func_free_01F6D3C0(cid, 0x4F);
    for (i = 0; i < 2; i++) {
        func_free_01F67208(cid, i, 0);
        func_free_01F671B0(cid, i, 0);
    }
    while (1) {
        func_free_01F51CC8(&stick);
        angle = stick_direction(&stick, &pos);
        turn = delta = angle_delta(fmCharaRotGet(cid), angle);
        for (i = 0; i < 2; i++) {
            int step = speed;
            if (delta) {
                step = func_free_01F67228(cid, i) * speed / turn;
                if (step < 0)
                    step = -step;
            }
            func_free_01F67300(cid, i, step);
        }
        if (delta >= -0x1554 && delta <= 0x1554)
            break;
        if (func_free_01F4BB28(cid))
            break;
        if (stick.radius < 50)
            break;
        func_free_01F51D88(&stick, cid);
        if (motion) {
            func_free_01F4B748(cid, motion, frames, __FUNCTION__);
            motion = 0;
        }
        hhTaskTrans();
    }
    moved = 0;
    camera = func_free_01F5A328();
    last_angle = stick.angle;
    eye = D_free_01FD8790;
    while (1) {
        int event, mode, hit, next, dest, radius;
        int buttons = func_0012A358(0);
        if (buttons & 0xF0FC)
            return 3;
        if (buttons & 0x900)
            return 4;
        if (func_free_01F4AD58())
            return 5;
        event = func_free_01F3B348();
        if (event) {
            _fcAIStateIMArgGet(cid, __FUNCTION__)->go.next = event;
            return 7;
        }
        mode = camera_mode();
        switch (mode) {
        case 0:
            func_free_01F5A480(&eye);
            if (point_distance(&D_free_01FD8790, &eye) > 0.01f)
                approach(&D_free_01FD8790, &eye, 80.0f);
            break;
        case 1:
            now = func_free_01F5A328();
            if (camera != now)
                moved = 1;
            camera = now;
            if (moved && angle_between(last_angle, stick.angle) >= 0x1FFF) {
                moved = 0;
                func_free_01F5A480(&D_free_01FD8790);
                last_angle = stick.angle;
            }
            break;
        case 2:
            now = func_free_01F5A328();
            if (camera != now)
                moved = 1;
            camera = now;
            if (moved && angle_between(last_angle, stick.angle) >= 0x1555) {
                moved = 0;
                func_free_01F5A480(&eye);
                last_angle = stick.angle;
            }
            if (point_distance(&D_free_01FD8790, &eye) > 0.01f)
                approach(&D_free_01FD8790, &eye, 40.0f);
            break;
        }
        func_free_01F51CC8(&stick);
        if (stick.radius < 50)
            break;
        func_free_01F51D88(&stick, cid);
        fm_3dctrl_motion(cid, &stick);
        fmCharaPosGet(cid, &pos);
        vec4_along(&behind, &D_free_01FD8790, &pos, -100.0f);
        radius = stick.radius;
        angle = stick_direction(&stick, &pos);
        hit = func_free_01F525C8(cid, angle, radius, normal, &result);
        next = func_free_01F415B0(map, &result.pos);
        if (next >= 0) {
            if (next != gate) {
                dest = func_free_01F43C18(cid, map, next);
                if (dest != map) {
                    if (func_free_01F42B48(dest) != 1) {
                        if (!fm_3dctrl_out3dmap(cid, dest)) {
                            env->move_start = result.pos;
                            return 2;
                        }
                    } else {
                        fmCharaPosSet(cid, &result.pos);
                        env->move_start = result.pos;
                        return 2;
                    }
                    func_free_01F51CC8(&stick);
                    hit = 0;
                }
            }
        } else {
            gate = -1;
        }
        if (hit) {
            env->move_start = result.pos;
            fmCharaPosSet(cid, &result.pos);
            speed = func_free_01F52448(cid);
            func_free_01F4BA88(cid, angle);
            func_free_01F65F40(cid, speed);
        }
        if (func_free_01F51BD8())
            return 8;
    }
    func_free_01F65D98(cid, func_free_01F65E18(cid));
    for (i = 0; i < 2; i++) {
        func_free_01F67300(cid, i, 0x16C);
        func_free_01F67208(cid, i, 0);
    }
    frames = func_free_01F6D3C0(cid, 0x5E);
    func_free_01F4B748(cid, 0x30, frames, __FUNCTION__);
    while (frames-- > 0) {
        if (func_free_01F51BD8())
            return 8;
    }
    func_free_01F5A480(&D_free_01FD8790);
    return 0;
}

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
    DESKTOP_WALK_FRAME();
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
    DESKTOP_WALK_FRAME();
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
    DESKTOP_WALK_HAND(stick);
    DESKTOP_WALK_STICK(stick);
    func_free_01F51F68(stick);
    DESKTOP_WALK_STICK(stick);         /* that may have changed the camera */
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

int func_free_01F520B8(int cid, int count)
{
    char *text = func_00150308();
    int map = func_free_01F4D128(cid);
    int win, result;
    func_001BE248(text, "%sを出ますか？", func_free_01F46260(map));
    switch (map) {
    case 2:
        if (cid == 1 || cid == 2 || cid == 4)
            __builtin_strcpy(text, "外に出かけますか？");
        break;
    case 19:
        if (cid == 3)
            __builtin_strcpy(text, "外に出かけますか？");
        break;
    case 23:
        if (count > 0)
            __builtin_strcpy(text, "未清算の商品を持ったままです。\n商品の清算を済ませるか\n商品を商品棚に戻して下さい。");
        break;
    }
    win = func_0014C5D0(16, 315, 22, 3, -1);
    func_0014CD10(win);
    func_0014C670(win, text);
    func_0014CD38(win);
    if (count > 0) {
        func_0014C7A0(win);
        result = 1;
    } else {
        result = func_0014C9F8(win, 0, 1);
    }
    func_0014C610(win);
    func_00150350(text);
    if (result)
        hhTaskTrans();
    return result;
}

int fm_3dctrl_out3dmap(int cid, int map)
{
    int count, result;
    DESKTOP_WALK_STOP();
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

static inline float ang2rad(int a)
{
    return (((a + 0x8000) & 0xFFFF) - 0x8000) * PI / 32768.0f;
}

int func_free_01F525C8(int cid, int angle, int radius, int normal, struct MoveResult *result)
{
    Vec4 pos, next;
    float speed;
    int map;
    func_001BD148(result, 0, sizeof(*result));
    fmCharaPosGet(cid, &result->pos);
    if (radius < 50)
        return 0;
    speed = func_free_01F66950(cid);
    if (speed < 0.0f) {
        float (*get)(int);
        if (normal)
            get = fmCharaWalkNormalSpeedGet;
        else
            get = fmCharaWalkHekomiSpeedGet;
        speed = get(cid);
        if (radius >= 115)
            speed = fmCharaRunspeedGet(cid);
    }
    fmCharaPosGet(cid, &pos);
    next.x = pos.x + speed * func_001B51E8(ang2rad(angle));
    next.y = 0.0f;
    next.z = pos.z + speed * cosf(ang2rad(-angle));
    next.w = 0.0f;
    map = func_free_01F4D128(cid);
    if (func_free_01F52820(cid, map, &next, result))
        return 0;
    if (func_free_01F53130(cid, map, &next, &result->hit))
        return 0;
    next.y = 0.0f;
    result->pos = next;
    return point_distance(&next, &pos) > 0.00005f;
}

int func_free_01F52820(int cid, int map, Vec4 *goal, struct MoveResult *result)
{
    struct CharaBody body;
    Vec4 pos, target, best;
    int i, nearest = 0;
    float closest, previous, high;
    fmCharaPosGet(cid, &pos);
    closest = 6.8056469327705772e+38f;
    previous = 0.0f;
    for (i = 1; i < 17; i++) {
        if (i != cid && func_free_01F590A0(func_free_01F4D128(i), map)) {
            *(WorldPos *)&target = *(WorldPos *)goal;
            func_001BD148(&body, 0, sizeof(body));
            func_free_01F52A90(i, &body);
            func_free_01F52E08(i, &pos, &target, &body);
            if (body.hit) {
                if (body.distance < closest) {
                    closest = body.distance;
                    nearest = i;
                    best = target;
                    previous = D_free_01FD87A8[i];
                }
                D_free_01FD87A8[i] = body.distance;
            } else {
                high = func_free_01F5F148(8) / 1000.0f;
                D_free_01FD87A8[i] = high;
            }
        }
    }
    if (nearest) {
        float step;
        result->chara = 1;
        *goal = best;
        step = func_free_01F5F148(9) / 1000.0f;
        if (func_free_01F47178(nearest))
            D_free_01FD87A8[nearest] = previous + step;
        else
            D_free_01FD87A8[nearest] = previous - step;
        high = func_free_01F5F148(8) / 1000.0f;
        D_free_01FD87A8[nearest] = func_001523F0(D_free_01FD87A8[nearest], func_free_01F5F148(10) / 1000.0f, high);
    }
    return 0;
}

static inline void vec_add(Vec4 *out, Vec4 *a, Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
    out->w = a->w + b->w;
}

static inline void vec_sub(Vec4 *out, Vec4 *a, Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
    out->w = a->w - b->w;
}

static inline void vec_mul(Vec4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    v->w *= scale;
}

void func_free_01F52A90(int cid, struct CharaBody *body)
{
    Vec4 right, left, along, side, other;
    float length;
    body->radius = D_free_01FD87A8[cid];
    func_free_01F53A50(cid, &body->head, "HEAD");
    func_free_01F53A50(cid, &right, "RFOT");
    func_free_01F53A50(cid, &left, "LFOT");
    vec_add(&body->feet, &right, &left);
    vec_mul(&body->feet, 0.5f);
    vec_sub(&along, &body->feet, &body->head);
    length = sqrtf(along.x * along.x + along.y * along.y + along.z * along.z);
    if (length < 0.05f)
        return;
    vec_mul(&along, body->radius / length);
    other = along;
    side = along;
    func_free_01F58870(&other, 0x4000);
    func_free_01F58870(&side, -0x4000);
    body->valid = 1;
    body->area.attr = 0;
    body->area.count = 4;
    body->area.pt[0].x = floorf((body->feet.x + body->head.x) * 0.5f * 100.0f + 0.5f);
    body->area.pt[0].z = floorf((body->feet.z + body->head.z) * 0.5f * 100.0f + 0.5f);
    body->area.pt[0].attr = 1;
    body->area.pt[1].x = floorf((body->head.x + other.x) * 100.0f + 0.5f);
    body->area.pt[1].z = floorf((body->head.z + other.z) * 100.0f + 0.5f);
    body->area.pt[2].x = floorf((body->feet.x + other.x) * 100.0f + 0.5f);
    body->area.pt[2].z = floorf((body->feet.z + other.z) * 100.0f + 0.5f);
    body->area.pt[3].x = floorf((body->feet.x + side.x) * 100.0f + 0.5f);
    body->area.pt[3].z = floorf((body->feet.z + side.z) * 100.0f + 0.5f);
    body->area.pt[4].x = floorf((body->head.x + side.x) * 100.0f + 0.5f);
    body->area.pt[4].z = floorf((body->head.z + side.z) * 100.0f + 0.5f);
}

void func_free_01F52E08(int cid, Vec4 *from, Vec4 *goal, struct CharaBody *body)
{
    MapPoint p, near1, near2;
    Vec4 *ends[2];
    Vec4 next, delta;
    int i;
    *(WorldPos *)&next = *(WorldPos *)goal;
    body->distance = 0.0f;
    body->hit = 0;
    if (body->valid) {
        MapArea *area = &body->area;
        MapPoint *points = body->area.pt;
        p.x = floorf(goal->x * 100.0f + 0.5f);
        p.z = floorf(goal->z * 100.0f + 0.5f);
        if (func_free_01F6E460(p.x, p.z, area, points)) {
            int d1 = func_free_01F6E0B8(&p, &body->area.pt[1], &body->area.pt[2], &near1);
            int d2 = func_free_01F6E0B8(&p, &body->area.pt[3], &body->area.pt[4], &near2);
            if (d1 < 0)
                d1 = 0x7FFFFFFF;
            if (d2 < 0)
                d2 = 0x7FFFFFFF;
            if (d1 != 0x7FFFFFFF && d2 != 0x7FFFFFFF) {
                int d = d1 < d2 ? d1 : d2;
                MapPoint *near = d1 < d2 ? &near1 : &near2;
                next.x = near->x / 100.0f;
                next.z = near->z / 100.0f;
                body->distance = sqrtf(d) / 100.0f;
                body->hit = 1;
            }
        }
        *goal = next;
    }
    ends[0] = &body->head;
    ends[1] = &body->feet;
    for (i = 0; i < 2; i++) {
        float distance;
        vec_sub(&delta, goal, ends[i]);
        distance = sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
        if (distance > 0.0f && distance <= body->radius) {
            vec_mul(&delta, body->radius / distance);
            vec_add(&next, ends[i], &delta);
            body->distance = distance;
            body->hit = 1;
        }
    }
    *goal = next;
}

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

/* Slide a step along the nearest edge it crosses: 0 when the goal was moved onto one. */
int func_free_01F53648(Vec4 *start, Vec4 *goal, struct PolygonList *area, MapPoint *points, struct MoveHit *hit)
{
    Vec4 from, to, along, edge, side, point, delta, nearest;
    int i, j, clear = 1;
    float best;

    hit->found = 0;
    vec_sub(&delta, start, goal);
    best = (delta.x * delta.x + delta.z * delta.z) * 2.0f;
    for (i = 0; i <= area->count; i++) {
        MapPoint *prev;
        points++;
        prev = points + area->sizes[i] - 1;
        for (j = 0; j < area->sizes[i]; j++) {
            float dot, length, t, distance;
#ifdef __R5900__
            /* Keep goal->w in $f0 during the subtraction. See notes/MATCH_AUDIT.md. */
            register float goalY __asm__("$f1");
#else
            float goalY;
#endif
            from.x = points->x / 100.0f;
            from.z = points->z / 100.0f;
            to.x = prev->x / 100.0f;
            to.z = prev->z / 100.0f;
            prev = points++;
            along.x = goal->x - from.x;
            goalY = goal->y;
            along.y = goalY - from.y;
            along.z = goal->z - from.z;
            along.w = goal->w - from.w;
            vec_sub(&edge, &to, &from);
            dot = along.x * edge.x + along.z * edge.z;
            length = edge.x * edge.x + edge.z * edge.z;
            if (length <= 0)
                continue;
            t = dot / length;
            if (t <= 0 || t >= 1.0f)
                continue;
            side.x = edge.x * t;
            side.z = edge.z * t;
            vec_add(&point, &from, &side);
            vec_sub(&delta, &point, start);
            distance = delta.x * delta.x + delta.z * delta.z;
            if (distance < best) {
                best = distance;
                clear = 0;
                nearest = point;
                hit->found = 1;
                hit->start = from;
                hit->end = to;
            }
        }
    }
    if (clear)
        return 1;
    *goal = nearest;
    return 0;
}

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

int func_free_01F53AC0(void)
{
    int cid;
    struct CharaBody check;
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
