#include "common.h"
#include "fmmap.h"

extern HHObject *D_free_01FD9BA8[PID_MAX], *D_free_01FD9BF0[PID_MAX], *D_free_01FD9C34;
extern struct ShadowLight {
    int map, id;
} D_free_01F8B360[4];

void func_free_01F60850(void)
{
    int i;
    D_free_01FD9C34 = func_001171F8(func_free_01F60988, NULL, NULL);
    hhObjectUpdatePrioSet(D_free_01FD9C34, 193);
    for (i = PID_BEGIN; i < PID_MAX; i++) {
        D_free_01FD9BA8[i] = NULL;
        D_free_01FD9BF0[i] = NULL;
    }
}

void func_free_01F608C8(void)
{
    int i;
    if (D_free_01FD9C34) {
        func_001172A0(D_free_01FD9C34);
        D_free_01FD9C34 = NULL;
    }
    for (i = PID_BEGIN; i < PID_MAX; i++) {
        if (D_free_01FD9BA8[i]) {
            hhObjectDestroy(D_free_01FD9BA8[i]);
            D_free_01FD9BA8[i] = NULL;
        }
        if (D_free_01FD9BF0[i]) {
            hhObjectDestroy(D_free_01FD9BF0[i]);
            D_free_01FD9BF0[i] = NULL;
        }
    }
}

void func_free_01F60988(HHObject *self, void *work)
{
    func_free_01F609A8();
    func_free_01F610A8();
}

void func_free_01F609A8(void)
{
    int cid;
    for (cid = PID_BEGIN; cid < PID_MAX; cid++) {
        if (func_free_01F62730(cid) && !D_free_01FD9BA8[cid])
            func_free_01F60A50(cid);
        else if (!func_free_01F62730(cid) && D_free_01FD9BA8[cid])
            func_free_01F60C98(cid);
        if (D_free_01FD9BA8[cid])
            func_free_01F60CF8(cid);
    }
}

static inline void create_reflection(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    HHObject *node, *copy;
    int id;
    HHObject *shadow;
    HHObject *root;
    D_free_01FD9BF0[cid] = hhObjectCreate();
    D_free_01FD9BA8[cid] = hhObjectGetByID(func_free_01F62D98(cid));
    func_001213D8(D_free_01FD9BA8[cid], 1);
    root = D_free_01FD9BF0[cid];
    root->flags |= 0x440000;
    root->scale[0] = -1.0f;
    root->scale[1] = 1.0f;
    root->scale[2] = 1.0f;
    root->flags = (root->flags & ~0x200000) |
        ((root->scale[0] != 1.0f || root->scale[1] != 1.0f || root->scale[2] != 1.0f) << 21);
    shadow = hhObjectNodeFindByName(D_free_01FD9BA8[cid], "SHDW");
    if (shadow)
        func_00123280(shadow, 0);
    node = env->body;
    id = 0xF000;
    do {
        if (!func_001214A8(D_free_01FD9BA8[cid], node->id)) {
            HHObject *part = hhObjectCreate();
            hhObjectGroupMasterSet(part, D_free_01FD9BA8[cid]);
            if (!node->id) {
                node->id = part->id = id++;
            } else
                part->id = node->id;
        }
        node = func_00122A38(node);
    } while (node != env->body);
    do {
        copy = func_001214A8(D_free_01FD9BA8[cid], node->id);
        if (node && func_001234C8(node) != func_001234C8(copy)) {
            if (!func_001234C8(node))
                func_001214E0(copy, NULL);
            else
                func_001214E0(copy, func_001214A8(D_free_01FD9BA8[cid], func_001234C8(node)->id));
        }
        node = func_00122A38(node);
    } while (node != env->body);
    node = hhObjectCreate();
    hhObjectGroupMasterSet(node, D_free_01FD9BA8[cid]);
    func_001214E0(node, D_free_01FD9BF0[cid]);
    func_001214E0(D_free_01FD9BA8[cid], node);
}

void func_free_01F60A50(int cid)
{
    create_reflection(cid);
    return;
}

void func_free_01F60C98(int cid)
{
    hhObjectDestroy(D_free_01FD9BA8[cid]);
    hhObjectDestroy(D_free_01FD9BF0[cid]);
    D_free_01FD9BA8[cid] = NULL;
    D_free_01FD9BF0[cid] = NULL;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvmape19", func_free_01F60CF8);

void func_free_01F610A8(void)
{
    int i;
    for (i = 0; i < 4; i++)
        func_free_01F6AB00(D_free_01F8B360[i].id, func_free_01F5CF98(D_free_01F8B360[i].map, 0) * 128 / 1000);
}
