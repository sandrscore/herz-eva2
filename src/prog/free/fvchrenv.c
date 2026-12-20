#include "common.h"
#include "fmmap.h"

#define CHECK_CID(line) \
    ((cid >= PID_BEGIN && cid < PID_MAX) ? (void)0 : \
        func_001051D0("fvchrenv.c", line, "cid >= PID_BEGIN && cid < PID_MAX"))

/* The model root stands one centimetre above the logical position. */
void func_free_01F65BC8(int cid, void *pos)
{
    HHObject *root = func_free_01F62968(cid);
    GimmickPos p = *(GimmickPos *)pos;
    p.y += 0.01f;
    *(GimmickPos *)root->pos = p;
    root->flags |= 0x440000;
}

void func_free_01F65C58(int cid, Vec4 *pos)
{
    HHObject *root;
    CHECK_CID(0x33);
    root = func_free_01F62968(cid);
    *pos = *(Vec4 *)root->pos;
    pos->y -= 0.01f;
}

int func_free_01F65CD8(int cid, const unsigned char *name, void *pos)
{
    unsigned int id = name[0] | ((unsigned)name[3] << 24) | ((name[2] << 16) | (name[1] << 8));
    return func_free_01F65D18(cid, id, pos);
}

int func_free_01F65D18(int cid, int id, void *pos)
{
    HHObject *node;
    CHECK_CID(0x56);
    node = func_free_01F62A08(cid, id);
    if (!node)
        return 1;
    func_00121AA8(node, pos);
    return 0;
}

static inline void set_heading(int cid, int yaw)
{
    CharaEnv *env = func_free_01F62A88(cid);
    env->desired_yaw = yaw;
    env->yaw = yaw;
    hhObjectEulerSet(func_free_01F62968(cid), 0, yaw, 0);
}

void func_free_01F65D98(int cid, int yaw)
{
    CHECK_CID(0x72);
    set_heading(cid, yaw);
    return;
}

int func_free_01F65E18(int cid)
{
    CHECK_CID(0x8A);
    return func_free_01F62A88(cid)->yaw;
}

int func_free_01F65E68(int cid, const unsigned char *name)
{
    int angles[4];
    CHECK_CID(0x9F);
    func_001218B0(hhObjectNodeFindByName(func_free_01F62948(cid), name), angles);
    return angles[1];
}

void func_free_01F65EE0(int cid, int yaw)
{
    CharaEnv *env;
    CHECK_CID(0xB8);
    env = func_free_01F62A88(cid);
    env->desired_yaw = yaw;
    env->turn_frame = 0;
}

void func_free_01F65F40(int cid, int speed)
{
    CHECK_CID(0xCC);
    func_free_01F62A88(cid)->turn_speed = speed;
}

void func_free_01F65FA0(int cid)
{
    func_free_01F65F40(cid, 5 * 65536 / 360);
}

void func_free_01F65FB8(int cid)
{
    check_character(cid);
    while (!func_free_01F66000(cid))
        hhTaskTrans();
}

int func_free_01F66000(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    return angle_delta(env->yaw, env->desired_yaw) == 0;
}

void func_free_01F66050(int cid, int angle)
{
    CharaEnv *env = func_free_01F62A88(cid);
    int delta;
    env->look_angle = angle;
    delta = angle_delta(fmCharaRotGet(cid), angle);
    delta = __builtin_abs(delta);
    if (delta < 0x1554) {
        env->look_state = 3;
    } else {
        env->look_state = 1;
        env->look_frame = 0;
    }
}

int func_free_01F660F0(int cid)
{
    if (!func_free_01F62948(cid))
        return 0;
    return func_free_01F62A88(cid)->look_state != 0;
}

void func_free_01F66130(int cid)
{
    func_free_01F62A88(cid)->look_state = 5;
}

static inline void show_held_objects(CharaEnv *env)
{
    int i;
    for (i = 0; i < 3; i++) {
        HHObject *object = env->slot[i].object;
        if (object)
            func_001213D8(object, env->visible);
    }
}

#ifdef NON_MATCHING /* The body and visibility flag use different saved registers. */
void func_free_01F66158(int cid, int visible)
{
    HHObject *body;
    CharaEnv *env;
    CHECK_CID(0x161);
    body = func_free_01F62948(cid);
    if (body) {
        env = func_free_01F62A88(cid);
        visible = visible != 0;
        env->visible = visible;
        func_001213D8(body, visible);
        show_held_objects(env);
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrenv", func_free_01F66158);
#endif

void func_free_01F66218(int visible)
{
    int cid;
    for (cid = PID_BEGIN; cid < PID_MAX; cid++)
        func_free_01F66158(cid, visible);
}

static inline void set_alpha(int cid, int alpha)
{
    CharaEnv *env = func_free_01F62A88(cid);
    if (env->draw_link) {
        int prio;
        func_001349D0(env->draw_link, alpha);
        prio = env->draw_priority;
        if (alpha < 128)
            prio = 121;
        hhObjectDrawPrioSet(env->draw_link, prio);
    }
}

void func_free_01F66268(int cid, int alpha)
{
    set_alpha(cid, alpha);
    return;
}

void func_free_01F662C8(int cid, int motion)
{
    func_free_01F62A88(cid)->motion = motion;
}

void func_free_01F662F0(int cid, int enabled)
{
    func_free_01F62A88(cid)->x65A = enabled;
}
