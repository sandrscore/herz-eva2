#include "common.h"
#include "fmmap.h"

/* Motion and gaze callbacks for a character with a live model. */
struct MotionWait {
    int result;
    int waiting;
};

int fm3DOnMotion(int cid, int motion)
{
    func_free_01F30240(cid, __FUNCTION__);
    fmCharaMotionControl(cid, func_free_01F66720(cid), 0);
    return 0;
}

int func_free_01F4F620(int cid, int motion)
{
    int done = 1;
    if ((motion & 0xFFFFFF) == (func_free_01F66720(cid) & 0xFFFFFF))
    {
        int part = motion >> 24;
        done = part < (func_free_01F66720(cid) >> 24);
    }
    return done;
}

void func_free_01F4F690(int result, MotionWait *wait)
{
    wait->result = result;
    wait->waiting = 0;
}

int func_free_01F4F6A0(int cid)
{
    MotionWait wait;
    if (!func_free_01F670F8(cid))
        return 0;
    /* The callback supplies the result before clearing waiting. */
    wait.waiting = 1;
    func_free_01F66910(cid, func_free_01F4F690, &wait);
    while (wait.waiting && func_free_01F62730(cid))
        hhTaskTrans();
    func_free_01F66910(cid, NULL, NULL);
    return wait.result;
}

int func_free_01F4F728(int cid)
{
    return func_free_01F66A58(cid);
}

int func_free_01F4F740(int cid)
{
    return func_free_01F667B0(cid);
}

int func_free_01F4F758(int cid)
{
    return func_free_01F66778(cid);
}

int func_free_01F4F770(int cid)
{
    func_free_01F666C8(cid);
    return 0;
}

int func_free_01F4F790(int cid, int rot)
{
    func_free_01F65EE0(cid, rot);
    return 0;
}

int func_free_01F4F7B0(int cid)
{
    fmCharaRotSet(cid, func_free_01F65E18(cid));
    return 0;
}

int func_free_01F4F7E8(int cid)
{
    return func_free_01F66000(cid);
}

int func_free_01F4F800(int cid, Vec4 *pos)
{
    func_free_01F65BC8(cid, pos);
    return 0;
}

int func_free_01F4F820(int cid, int rot)
{
    func_free_01F65D98(cid, rot);
    return 0;
}

static inline int angle_delta(int target, int current)
{
    int d = (target & 0xFFFF) - (current & 0xFFFF);
    if (d < -0x8000)
        d += 0x10000;
    if (d > 0x8000)
        d -= 0x10000;
    return d;
}

/* Classify the distance in centimetres, taking the player's facing into account. */
int func_free_01F4F840(int cid, int other, int ignore_angle)
{
    int dist = func_free_01F4BD50(cid, other);
    int target = func_free_01F4E388(cid, other);
    int angle = angle_delta(target, fmCharaRotGet(cid));
    if (angle < 0)
        angle = -angle;
    if (cid != func_00159D20())
        ignore_angle = 1;
    if (ignore_angle)
        angle = 0;
    if (dist < 20)
        return 5;
    if (dist < 75 && angle < 0x2AAA)
        return 1;
    if (dist >= 75 && dist < 150 && angle < 0x2000)
        return 2;
    if (dist >= 150 && dist < 225 && angle < 0x1555)
        return 3;
    if (dist >= 225 && dist < 450 && angle < 0x5554)
        return 4;
    return 5;
}

int func_free_01F4F970(int cid, int other)
{
    return func_free_01F4F840(cid, other, 0);
}

int func_free_01F4F988(int cid, int other)
{
    Vec4 a, b;
    float x, z;
    if (!func_free_01F590A0(func_free_01F4D128(cid), func_free_01F4D128(other)))
        return -1;
    fmCharaPosGet(cid, &a);
    fmCharaPosGet(other, &b);
    x = a.x - b.x;
    z = a.z - b.z;
    return sqrtf(x * x + z * z) * 100.0f;
}

#ifdef NON_MATCHING /* absolute value branches and division registers differ */
static inline void set_yaw_speed(int cid, int part, int speed)
{
    func_free_01F67300(cid, part, speed);
}

/* Scale the slower axis so both turns finish together. */
void func_free_01F4FA60(int cid, int part, int yaw, int pitch)
{
    int x, y, dx, dy, limit, speed, step;
    func_free_01F67208(cid, part, yaw);
    func_free_01F67430(cid, part, pitch);
    x = func_free_01F67228(cid, part);
    y = func_free_01F67450(cid, part);
    dx = angle_delta(yaw, x);
    limit = func_free_01F67358(cid, part);
    dx = abs(dx);
    dx = MIN(limit, dx);
    dy = angle_delta(pitch, y);
    dy = abs(dy);
    limit = func_free_01F674C0(cid, part);
    dy = MIN(limit, dy);
    if (dy < dx) {
        func_free_01F67410(cid, part);
        speed = func_free_01F67320(cid, part);
        step = 0;
        if (dx)
            step = dy * speed / dx;
        func_free_01F67468(cid, part, step);
        return;
    }
    func_free_01F67578(cid, part);
    speed = func_free_01F67488(cid, part);
    if (dy)
        speed = dx * speed / dy;
    else
        speed = 0;
    set_yaw_speed(cid, part, speed);
    return;
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fm3don", func_free_01F4FA60);
#endif

int func_free_01F4FC48(int cid, int part)
{
    return !func_free_01F67118(cid, part);
}

int func_free_01F4FC68(int cid, int part)
{
    return func_free_01F67240(cid, part);
}

int fm3DOnLookSet(int cid, int angle)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    env->look[2].active = 3;
    env->look[2].angle = angle;
    func_free_01F66050(cid, angle);
    return 0;
}

int func_free_01F4FCD8(int cid)
{
    return !func_free_01F660F0(cid);
}

int func_free_01F4FCF8(int cid)
{
    return func_free_01F66720(cid);
}

void func_free_01F4FD10(int cid, int visible)
{
    func_free_01F66158(cid, visible);
}

int func_free_01F4FD28(int cid, int other, int node, int offset)
{
    Vec4 pos;
    int rc = func_free_01F65D18(other, node, &pos);
    if (!rc)
        rc = func_free_01F4EEC8(cid, &pos, offset);
    else
        return rc;
    return rc;
}
