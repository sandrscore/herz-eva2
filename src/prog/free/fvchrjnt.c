#include "common.h"
#include "fmmap.h"

/* Two independently controlled joints and a third that follows its parent. */
enum { eFVCHARAJOINTS_MAX = 2 };

extern int D_free_01F8B398[][8];
extern int D_free_01F8B39C[][8];

int func_free_01F67118(int cid, unsigned int joint)
{
    JointNode *node;

    ASSERT_AT("fvchrjnt.c", 0x32, joint < eFVCHARAJOINTS_MAX);
    if (!func_free_01F62948(cid))
        return 0;
    node = func_free_01F67598(cid, joint);
    if (node) {
        int moving = node->axis[0].target != node->axis[0].current;
        if (node->axis[1].target != node->axis[1].current)
            moving = 1;
        return moving;
    }
    return 1;
}

void func_free_01F671B0(int cid, int joint, int on)
{
    func_free_01F67598(cid, joint)->accelerate = on;
}

void func_free_01F671D8(int cid, int joint)
{
    JointNode *node = func_free_01F67598(cid, joint);

    node->axis[0].current = node->axis[0].target;
    node->axis[1].current = node->axis[1].target;
}

void func_free_01F67208(int cid, int joint, int angle)
{
    func_free_01F676B8(cid, joint, 0, angle);
}

int func_free_01F67228(int cid, int joint)
{
    return func_free_01F676E8(cid, joint, 0);
}

int func_free_01F67240(int cid, int joint)
{
    int angle;
    int rot = fmCharaRotGet(cid);
    JointNode *node = func_free_01F67598(cid, joint);
    Vec4 tip, base;

    if (!node->active)
        return rot;
    else {
        func_00121AA8(node->tip, &tip.x);
        func_00121AA8(node->base, &base.x);
        angle = rad2ang(func_001B5378(tip.x - base.x, tip.z - base.z));
    }
    return angle;
}

void func_free_01F67300(int cid, int joint, int speed)
{
    func_free_01F67708(cid, joint, 0, speed);
}

int func_free_01F67320(int cid, int joint)
{
    return func_free_01F67730(cid, joint, 0);
}

void func_free_01F67338(int cid, int joint, int limit)
{
    func_free_01F67750(cid, joint, 0, limit);
}

int func_free_01F67358(int cid, int joint)
{
    return func_free_01F67778(cid, joint, 0);
}

void func_free_01F67370(int cid, int joint)
{
    func_free_01F67798(cid, joint, 0);
}

int func_free_01F67388(int cid, int joint)
{
    return func_free_01F677B8(cid, joint, 0);
}

void func_free_01F673A0(int cid, int joint, int frames)
{
    func_free_01F677D8(cid, joint, 0, frames);
}

/* Keep the old assembler from corrupting the following HI16 relocation. */
__asm__(".align 3");

void func_free_01F673C0(int cid, int joint)
{
    CharaEnv *env = func_free_01F62A88(cid);

    func_free_01F67750(cid, joint, 1, D_free_01F8B39C[env->model][0]);
}

void func_free_01F67410(int cid, int joint)
{
    func_free_01F67708(cid, joint, 0, 455);
}

void func_free_01F67430(int cid, int joint, int angle)
{
    func_free_01F676B8(cid, joint, 1, angle);
}

int func_free_01F67450(int cid, int joint)
{
    return func_free_01F676E8(cid, joint, 1);
}

void func_free_01F67468(int cid, int joint, int speed)
{
    func_free_01F67708(cid, joint, 1, speed);
}

int func_free_01F67488(int cid, int joint)
{
    return func_free_01F67730(cid, joint, 1);
}

void func_free_01F674A0(int cid, int joint, int limit)
{
    func_free_01F67750(cid, joint, 1, limit);
}

int func_free_01F674C0(int cid, int joint)
{
    return func_free_01F67778(cid, joint, 1);
}

void func_free_01F674D8(int cid, int joint)
{
    func_free_01F67798(cid, joint, 1);
}

int func_free_01F674F0(int cid, int joint)
{
    return func_free_01F677B8(cid, joint, 1);
}

void func_free_01F67508(int cid, int joint, int frames)
{
    func_free_01F677D8(cid, joint, 1, frames);
}

void func_free_01F67528(int cid, int joint)
{
    CharaEnv *env = func_free_01F62A88(cid);

    func_free_01F67750(cid, joint, 1, D_free_01F8B398[env->model][0]);
}

void func_free_01F67578(int cid, int joint)
{
    func_free_01F67708(cid, joint, 1, 182);
}

JointNode *func_free_01F67598(int cid, int joint)
{
    CharaEnv *env;
    JointNode *node;

    ASSERT_AT("fvchrjnt.c", 0x1AD, joint >= 0 && joint < eFVCHARAJOINTS_MAX);
    env = func_free_01F62A88(cid);
    node = &env->joint[joint];
    ASSERT_AT("fvchrjnt.c", 0x1B1, node != NULL);
    return node;
}

JointConstraint *func_free_01F67628(int cid, int joint, int axis)
{
    JointConstraint *constraint = NULL;
    JointNode *node = func_free_01F67598(cid, joint);

    switch (axis) {
    case 0:
        constraint = &node->axis[0];
        break;
    case 1:
        constraint = &node->axis[1];
        break;
    default:
        ASSERT_AT("fvchrjnt.c", 0x1CD, 0);
        break;
    }
    ASSERT_AT("fvchrjnt.c", 0x1D1, constraint != NULL);
    return constraint;
}

void func_free_01F676B8(int cid, int joint, int axis, int angle)
{
    JointConstraint *constraint = func_free_01F67628(cid, joint, axis);

    constraint->target = angle;
    constraint->frames = 0;
}

int func_free_01F676E8(int cid, int joint, int axis)
{
    return func_free_01F67628(cid, joint, axis)->current;
}

void func_free_01F67708(int cid, int joint, int axis, int speed)
{
    func_free_01F67628(cid, joint, axis)->speed = speed;
}

int func_free_01F67730(int cid, int joint, int axis)
{
    return func_free_01F67628(cid, joint, axis)->speed;
}

void func_free_01F67750(int cid, int joint, int axis, int limit)
{
    func_free_01F67628(cid, joint, axis)->limit = limit;
}

int func_free_01F67778(int cid, int joint, int axis)
{
    return func_free_01F67628(cid, joint, axis)->limit;
}

void func_free_01F67798(int cid, int joint, int axis)
{
    func_free_01F67628(cid, joint, axis)->frames = 0;
}

int func_free_01F677B8(int cid, int joint, int axis)
{
    return func_free_01F67628(cid, joint, axis)->frames;
}

void func_free_01F677D8(int cid, int joint, int axis, int frames)
{
    func_free_01F67628(cid, joint, axis)->frames = frames;
}
