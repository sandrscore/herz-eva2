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

static inline void object_pos_set(HHObject *object, float x, float y, float z)
{
    object->pos[0] = x;
    object->pos[1] = y;
    object->pos[2] = z;
    object->flags |= 0x440000;
}

static inline void object_pos_put(HHObject *object, void *pos)
{
    object->flags |= 0x440000;
    __builtin_memcpy(object->pos, pos, sizeof(GimmickPos));
}

static inline void object_pos_move(HHObject *object, GimmickPos *pos)
{
    *(GimmickPos *)object->pos = *pos;
    object->flags |= 0x440000;
}

void func_free_01F60CF8(int cid)
{
    float quat[4];
    Vec4 v;
    CharaEnv *env = func_free_01F62A88(cid);
    HHObject *root = func_free_01F62968(cid);
    HHObject *node, *copy;
    if (root->pos[2] >= -1.18f || !func_free_01F597B0()) {
        func_001213D8(D_free_01FD9BA8[cid], 0);
        return;
    }
    func_001213D8(D_free_01FD9BA8[cid], 1);
    object_pos_set(D_free_01FD9BF0[cid], 4.34f - root->pos[0], root->pos[1], root->pos[2]);
    hhObjectQuatGet(root, quat);
    func_00133318(&v.x, quat);
    v.y = -v.y;
    if (v.y < 0)
        v.y += 2 * PI;
    func_00132EC8(quat, rad2ang(v.x), rad2ang(v.y), rad2ang(v.z));
    hhObjectQuatSet(D_free_01FD9BF0[cid], (HHQuat *)quat);
    node = env->body;
    do {
        copy = func_001214A8(D_free_01FD9BA8[cid], node->id);
        if (copy) {
            v = *(Vec4 *)node->pos;
            object_pos_put(copy, &v);
            hhObjectQuatGet(node, &v.x);
            if (v.x != 0 || v.y != 0 || v.x != 0 || v.z != 0)
                hhObjectQuatSet(copy, (HHQuat *)&v);
            if (copy->objtype == 0x4F4D) {
                hhModelLightAssign((HHModel *)copy, (HHModel *)node);
                hhModelMaterialAssign((HHModel *)copy, (HHModel *)node);
            }
        }
        node = func_00122A38(node);
    } while (node != env->body);
    v = *(Vec4 *)func_001234C8(node)->pos;
    object_pos_move(func_001234C8(D_free_01FD9BA8[cid]), (GimmickPos *)&v);
    hhObjectQuatGet(func_001234C8(env->body), &v.x);
    if (v.x != 0 || v.y != 0 || v.x != 0 || v.z != 0)
        hhObjectQuatSet(D_free_01FD9BA8[cid], (HHQuat *)&v);
}

void func_free_01F610A8(void)
{
    int i;
    for (i = 0; i < 4; i++)
        func_free_01F6AB00(D_free_01F8B360[i].id, func_free_01F5CF98(D_free_01F8B360[i].map, 0) * 128 / 1000);
}
