#include "common.h"
#include "fmmap.h"

/* A gimmick is a map object that a person can use or carry. */
#define CHECK_CID(line) ASSERT_AT("fmgimic.c", line, (cid >= PID_BEGIN) && (cid <PID_MAX))
#define COUNT(a) ((int)(sizeof(a) / sizeof((a)[0])))

typedef struct GimmickState {
    unsigned char local[CP_MAX];
    unsigned char cid, state, users;
} GimmickState;

struct GimmickPos {
    float x, y, z, w;
};

extern GimmickState D_free_01FD5590[347];
extern short D_free_01FD70B0[CP_MAX];
extern short D_free_01FD70D8[CP_MAX];
extern GimmickPos D_free_01FD7100[347];
extern int D_free_01FD86B0[CP_MAX][3];

static int replaceable[] = {
    60, 12, 11, 13, 66, 23, 24, 25, 39, 322, 46, 97, 7, 9
};

static struct {
    int action, base;
} actions[] = {
    { 345, 341 }, { 346, 341 }, { 347, 341 }, { 350, 341 }, { 215, 212 },
    { 596, 212 }, { 492, 212 }, { 495, 212 }, { 498, 212 }, { 209, 212 },
    { 210, 212 }, { 211, 212 }, { 213, 212 }, { 217, 212 }, { 218, 212 },
    { 219, 212 }, { 220, 212 }, { 599, 593 }, { 501, 500 }, { 507, 239 },
    { 241, 239 }, { 776, 239 }, { 777, 239 }, { 883, 239 }, { 766, 239 },
    { 767, 239 }, { 768, 239 }, { 769, 239 }, { 770, 239 }, { 771, 239 },
    { 772, 239 }, { 773, 239 }, { 776, 239 }, { 777, 239 }, { 870, 239 },
    { 875, 239 }, { 883, 239 }, { 906, 239 }, { 907, 239 }, { 927, 239 },
    { 928, 239 },
};

static inline void remember_object(int id, int cid)
{
    func_free_01F4A458(id, cid);
}

static inline void forget_object(int id, int cid)
{
    func_free_01F4A5B0(id, cid);
}

static inline void attach_object(int id, int cid)
{
    func_free_01F69898(id, cid);
}

static inline void begin_use(int id, int cid)
{
    func_free_01F6ABB8(id, cid);
}

static inline void begin_pose(int id, int cid)
{
    func_free_01F6AE08(id, cid);
}

static inline void move_object(int id, GimmickPos *pos)
{
    func_free_01F6AA78(id, pos);
}

static inline void update_object(int id, int state, int cid)
{
    func_free_01F69EC0(id, state, cid);
}

void func_free_01F4A0E0(void)
{
    int cid, id;
    func_001BD148(D_free_01FD5590, 0, sizeof(D_free_01FD5590));
    for (cid = PID_BEGIN; cid < PID_MAX; cid++) {
        D_free_01FD70B0[cid] = -1;
        D_free_01FD70D8[cid] = -1;
    }
    for (id = 1; id < COUNT(D_free_01FD7100); id++) {
        struct ObjectInfo *obj = func_free_01F6D868(id);
        D_free_01FD7100[id].x = obj->x;
        D_free_01FD7100[id].y = obj->y;
        D_free_01FD7100[id].z = obj->z;
    }
}

void func_free_01F4A198(void)
{
}

/* Restore the objects people were carrying when the map was loaded. */
void func_free_01F4A1A0(int map)
{
    int cid, i;
    for (cid = PID_BEGIN; cid < PID_MAX; cid++) {
        if (func_free_01F62730(cid)) {
            for (i = 0; i < 3; i++) {
                if (D_free_01FD86B0[cid][i])
                    func_free_01F4A438(D_free_01FD86B0[cid][i], cid);
            }
        }
    }
}

void func_free_01F4A238(int id, int state)
{
    D_free_01FD5590[id].state = state;
    switch (state) {
    case 1:
        D_free_01FD5590[id].users++;
        break;
    case 2:
        D_free_01FD5590[id].users--;
        break;
    }
}

/* Keep EE as from encoding the local state load in its lui slot. */
__asm__(".align 3");
void func_free_01F4A2A8(int id, int state, int cid)
{
    if (state == 5)
        state = D_free_01FD5590[id].local[cid];
    id = func_free_01F4A8F8(id, cid);
    D_free_01FD5590[id].state = state;
    D_free_01FD5590[id].cid = cid;
    if (func_free_01F69530(id))
        update_object(id, state, cid);
    return;
}

void func_free_01F4A370(int id, int state, int cid)
{
    D_free_01FD5590[id].local[cid] = state;
}

unsigned char func_free_01F4A398(int id)
{
    return D_free_01FD5590[id].state;
}

int func_free_01F4A3B8(int id)
{
    return func_free_01F6D868(id)->kind == 1;
}

void func_free_01F4A3E0(int id, int cid)
{
    id = func_free_01F4A8F8(id, cid);
    if (func_free_01F62730(cid))
        func_free_01F4A438(id, cid);
    remember_object(id, cid);
    return;
}

void func_free_01F4A438(int id, int cid)
{
    attach_object(id, cid);
    return;
}

void func_free_01F4A458(int id, int cid)
{
    int i;
    for (i = 0; i < 3; i++) {
        if (D_free_01FD86B0[cid][i] == id)
            return;
    }
    for (i = 0; i < 3; i++) {
        if (!D_free_01FD86B0[cid][i]) {
            D_free_01FD86B0[cid][i] = id;
            break;
        }
    }
}

void func_free_01F4A4F0(int id, int cid)
{
    id = func_free_01F4A8F8(id, cid);
    if (func_free_01F62730(cid))
        func_free_01F4A548(id, cid);
    forget_object(id, cid);
    return;
}

void func_free_01F4A548(int id, int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    int i;
    for (i = 0; i < 3; i++) {
        if (id == env->slot[i].thing)
            env->slot[i].state = 2;
    }
}

void func_free_01F4A5B0(int id, int cid)
{
    int i;
    for (i = 0; i < 3; i++) {
        if (D_free_01FD86B0[cid][i] == id) {
            D_free_01FD86B0[cid][i] = 0;
            break;
        }
    }
}

void func_free_01F4A610(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    int i;
    for (i = 0; i < 3; i++) {
        if (env->slot[i].thing)
            env->slot[i].state = 2;
    }
    for (i = 2; i >= 0; i--)
        D_free_01FD86B0[cid][i] = 0;
}

void func_free_01F4A6A8(int cid, int id)
{
    CHECK_CID(422);
    D_free_01FD70B0[cid] = func_free_01F4A8F8(id, cid);
    begin_use(D_free_01FD70B0[cid], cid);
    return;
}

void func_free_01F4A728(int cid, int reset)
{
    CHECK_CID(439);
    if (D_free_01FD70B0[cid] >= 0) {
        if (reset)
            func_free_01F6ABF0(D_free_01FD70B0[cid]);
        func_free_01F6AB78(D_free_01FD70B0[cid], 0);
        D_free_01FD70B0[cid] = -1;
    }
}

void func_free_01F4A7C0(int cid, int id)
{
    CHECK_CID(464);
    D_free_01FD70D8[cid] = func_free_01F4A8F8(id, cid);
    begin_pose(D_free_01FD70D8[cid], cid);
    return;
}

void func_free_01F4A840(int cid)
{
    CHECK_CID(481);
    if (D_free_01FD70D8[cid] >= 0) {
        func_free_01F6AE68(D_free_01FD70D8[cid]);
        D_free_01FD70D8[cid] = -1;
    }
}

int func_free_01F4A8B0(int id)
{
    int cid;
    for (cid = PID_BEGIN; cid < PID_MAX; cid++) {
        if (D_free_01FD70D8[cid] == id)
            return cid;
    }
    return 0;
}

int func_free_01F4A8F8(int id, int cid)
{
    int next;
    if (!cid)
        return id;
    next = fm_gimmick_id_rewrite_by_chara(id, cid);
    if (next == id)
        next = func_free_01F4A9E0(next, cid);
    else
        return next;
    return next;
}

int fm_gimmick_id_rewrite_by_chara(int id, int cid)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    int i;
    for (i = 0; i < 4; i++) {
        if (env->rewrite[i].from && env->rewrite[i].from == id) {
            func_001433A8("chara rewrite: %d to %d\n", id, env->rewrite[i].to);
            return env->rewrite[i].to;
        }
    }
    return id;
}

/* Resolve a generic object against the places available for this action. */
int func_free_01F4A9E0(int id, int cid)
{
    GimmickSpot *list[32];
    int i, j, k, n, action;
    int candidate;

    for (j = 0; j < COUNT(replaceable); j++) {
        if (id == replaceable[j])
            break;
    }
    if (j == COUNT(replaceable))
        return id;
    action = fcAIStateActionGet(cid);
    for (i = 0; i < COUNT(actions); i++) {
        if (action == actions[i].action)
            action = actions[i].base;
    }
    n = func_free_01F49598(cid, action, list, COUNT(list));
    if (!n)
        return id;
    candidate = 0;
    for (i = 0; i < n; i++) {
        for (j = 0; j < list[i]->objects; j++) {
            struct ObjectInfo *g;
            candidate = list[i]->object[j];
            g = func_free_01F6D868(candidate);
            for (k = 0; k < COUNT(g->replaces); k++) {
                if (g->replaces[k])
                    break;
            }
            if (k == COUNT(g->replaces))
                break;
            for (k = 0; k < COUNT(g->replaces); k++) {
                if (id == g->replaces[k])
                    goto done;
            }
            candidate = 0;
        }
    }
done:
    if (!candidate)
        return id;
    id = candidate;
    return id;
}

int func_free_01F4ABF0(int id)
{
    if (id >= 126 && id < 156)
        return 1;
    if (id >= 156 && id < 186)
        return 1;
    if (id >= 186 && id < 216)
        return 1;
    if (id >= 216 && id < 246)
        return 1;
    if (id >= 246 && id < 254)
        return 1;
    if (id >= 254 && id < 262)
        return 1;
    if (id >= 262 && id < 270)
        return 1;
    if (id >= 270 && id < 278)
        return 1;
    if (id >= 278 && id < 286)
        return 1;
    if (id >= 286 && id < 316)
        return 1;
    return 0;
}

void func_free_01F4AC78(int id, GimmickPos *pos)
{
    func_free_01F4ACB8(id, pos);
    move_object(id, pos);
    return;
}

void func_free_01F4ACB8(int id, GimmickPos *pos)
{
    D_free_01FD7100[id] = *pos;
}

void func_free_01F4AD08(int id, GimmickPos *pos)
{
    *pos = D_free_01FD7100[id];
}
