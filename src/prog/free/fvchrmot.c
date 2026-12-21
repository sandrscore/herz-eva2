/* The note switch table at 0x01FB2600 requires 16-byte section alignment. */
__asm__(".section .rodata\n.align 4\n.previous");

#include "common.h"
#include "fmmap.h"

extern void (*D_free_01FE0A7C)(int, int, int);
extern int (*D_free_01FE0A80)(int, int);
extern struct MotionSound {
    int kind, id;
} D_free_01F8BAC0[32];
extern int func_00110320(int se, int vol, int pan);

static inline void start_motion(int cid, int motion, int blend)
{
    func_free_01F66358(cid, motion, blend, 0);
}

void func_free_01F66318(int cid, int motion)
{
    start_motion(cid, motion, -1);
    return;
}

void func_free_01F66338(int cid, int motion, int blend)
{
    start_motion(cid, motion, blend);
    return;
}

void func_free_01F66358(int cid, int motion, int blend, int unused)
{
    HHObject *body = func_free_01F62948(cid);
    CharaEnv *env;
    int previous, clip, marker, i;
    char *name;
    if (!body)
        return;
    env = func_free_01F62A88(cid);
    previous = env->current_motion & 0xFFFFFF;
    env->x520 = 0x80000000;
    env->note_count = 0;
    for (i = 0; i < 2; i++) {
        (env->joint + i)->axis[0].limit = D_free_01F8B380[env->model].tilt;
        env->joint[i].axis[1].limit = D_free_01F8B380[env->model].pan;
    }
    clip = motion & 0xFFFFFF;
    name = func_free_01F6D4C0((unsigned)clip >> 4);
    env->attachment = NULL;
    if (name)
        env->attachment = hhObjectNodeFindByName(env->body, name);
    func_free_01F67B30(cid, clip);
    marker = motion >> 24;
    for (i = 0; i < env->node_count; i++) {
        HHObject *node = env->nodes[i];
        if (node)
            env->node_pos[i] = *(Vec4 *)node->pos;
    }
    if (marker)
        blend = 0;
    if (previous != clip)
        env->x8 = fv_chara_motion_play(body, clip, blend);
    if (env->x8)
        env->current_motion = motion;
    if (marker)
        func_free_01F58718(body, marker, 1, blend);
    for (i = 0; i < env->node_count; i++) {
        HHObject *node = env->nodes[i];
        if (node) {
            node->flags |= 0x440000;
            *(GimmickPos *)node->pos = *(GimmickPos *)&env->node_pos[i];
        }
    }
    if (!marker) {
        env->note_index = 0;
        env->x2 = 1;
        if (hhObjectNoteCurrentCountGet(body) > 0 && *(unsigned short *)hhObjectNoteCurrentDataGet(body, 0) == 0x101)
            env->note_index = 1;
        if (env->note_index) {
            env->track = 1;
        } else if (!env->track) {
            WorldPos pos;
            func_free_01F635C0(cid, &env->root_pos);
            pos.x = -env->root_pos.x;
            pos.y = -env->root_pos.y;
            pos.z = -env->root_pos.z;
            env->node->flags |= 0x440000;
            *(WorldPos *)env->node->pos = pos;
        }
    }
}

#ifdef NON_MATCHING /* Clip selection and blend use different registers. */
int fv_chara_motion_play(HHObject *body, int motion, int blend)
{
    int clip = motion & 0xFFFFFF;
    int flags = motion & 0xFF000000;
    int result;
    int resolved = clip == 0x620 ? 0x340 : clip;
    resolved |= flags;
    if (blend > 0)
        result = _fvMotionPlayIP(__FUNCTION__, body, resolved, blend);
    else
        result = _fvMotionPlay(__FUNCTION__, body, resolved);
    return result;
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrmot", fv_chara_motion_play);
#endif

void func_free_01F666C8(int cid)
{
    check_character(cid);
    return;
}

static inline void stop_motion(HHObject *body, const char *caller)
{
    if (body)
        func_free_01F58590(caller, body);
}

void fvCharaMotionStop(int cid)
{
    stop_motion(func_free_01F62948(cid), __FUNCTION__);
    return;
}

int func_free_01F66720(int cid)
{
    return func_free_01F62A88(cid)->current_motion;
}

int func_free_01F66740(int cid)
{
    HHObject *body = func_free_01F62948(cid);
    int result = 0;
    if (body)
        result = func_00127708(body);
    return result;
}

int func_free_01F66778(int cid)
{
    HHObject *body = func_free_01F62948(cid);
    int result = 0;
    if (body)
        result = func_00127308(body);
    return result;
}

int func_free_01F667B0(int cid)
{
    HHObject *body = func_free_01F62948(cid);
    int frame = -1;
    if (body)
        frame = func_001272F0(body) / 32768;
    return frame;
}

int func_free_01F667F8(int cid, int marker)
{
    HHObject *body = func_free_01F62948(cid);
    int frame = -1;
    if (body) {
        frame = hhObjectMotionMarkerFrameGet(body, marker);
        if (frame > 0)
            frame >>= 15;
    }
    return frame;
}

#ifdef NON_MATCHING /* The original copies the return address before the status query. */
void func_free_01F66848(int cid, float speed)
{
    if (func_free_01F670F8(cid)) {
        CharaEnv *env = func_free_01F62A88(cid);
        if (env) {
            HHObject *body;
            env->motion_speed = speed;
            body = func_free_01F62948(cid);
            if (body)
                func_00127828(body, speed);
        }
    }
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrmot", func_free_01F66848);
#endif

int func_free_01F668B8(int cid)
{
    HHObject *body = func_free_01F62948(cid);
    int result = 0;
    if (body)
        result = func_00127308(body);
    return result;
}

void func_free_01F668F0(void (*callback)(int, int, int))
{
    D_free_01FE0A7C = callback;
}

void func_free_01F66900(int (*callback)(int, int))
{
    D_free_01FE0A80 = callback;
}

void func_free_01F66910(int cid, void (*callback)(int, MotionWait *), MotionWait *arg)
{
    CharaEnv *env = func_free_01F62A88(cid);
    if (env) {
        env->notify = callback;
        env->notify_arg = arg;
    }
}

static inline void position_delta(Vec4 *d, Vec4 *current, Vec4 *previous)
{
    d->x = current->x - previous->x;
    d->y = current->y - previous->y;
    d->z = current->z - previous->z;
}

float func_free_01F66950(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    Vec4 d;
    float distance;
    if (!env)
        return 0;
    if (!env->track)
        return -1;
    if (func_free_01F66778(cid))
        return 0;
    if (!func_free_01F667B0(cid))
        return 0;
    position_delta(&d, &env->current_pos, &env->previous_pos);
    distance = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    if (distance > 0.1f)
        distance = 0;
    return distance;
}

int func_free_01F66A58(int cid)
{
    return func_free_01F62A88(cid)->notified;
}

static inline void dispatch_note(CharaEnv *env, int mask, void *arg)
{
    env->notified = 1;
    env->note_count++;
    if (!(mask & 8) && env->notify)
        env->notify(mask, env->notify_arg);
    if (mask & 1)
        func_free_01F66B28(env->cid);
    if (mask & 4)
        func_free_01F66B88(env->cid);
    if (mask & 8)
        func_free_01F66C38(env->cid, arg);
}

void func_free_01F66A78(HHObject *self, void *work, int mask, void *arg)
{
    dispatch_note(work, mask, arg);
    return;
}

void func_free_01F66B28(int cid)
{
    if (!(func_free_01F62A88(cid)->x2C & 1)) {
        int motion = func_free_01F66720(cid);
        if (D_free_01FE0A7C)
            D_free_01FE0A7C(cid, motion, 1);
    }
}

void func_free_01F66B88(int cid)
{
    HHObject *body = func_free_01F62948(cid);
    if (body) {
        CharaEnv *env = func_free_01F62A88(cid);
        int motion;
        if (D_free_01FE0A80)
            D_free_01FE0A80(cid, func_free_01F66720(cid));
        motion = (env->current_motion & 0xFFFFFF) | ((unsigned)hhObjectMotionMarkerCurrentIndexGet(body) << 24);
        env->current_motion = motion;
        func_free_01F67B30(cid, motion);
    }
    return;
}

void func_free_01F66C38(int cid, short *data)
{
    int id;
    CharaEnv *env;
    if (func_free_01F31678() && func_free_01F31A80())
        return;
    id = *data++;
    env = func_free_01F62A88(cid);
    switch (id) {
    case 0x101:
        env->note_index = 1;
        return;
    case 0x102:
        id = *data;
        func_free_01F4A2A8(id, 1, cid);
        func_free_01F4A3E0(id, cid);
        return;
    case 0x103:
    case 0x110:
        id = *data;
        func_free_01F4A2A8(id, 2, cid);
        func_free_01F4A4F0(id, cid);
        return;
    case 0x104:
        func_free_01F4A2A8(data[0], 5, cid);
        return;
    case 0x105:
        func_free_01F4A2A8(data[0], 3, cid);
        return;
    case 0x106:
        func_free_01F4A2A8(data[0], 4, cid);
        return;
    case 0x107:
        id = *data++;
        func_free_01F4A2A8(id, *data, cid);
        return;
    case 0x108:
        func_free_01F66FD0(cid, data[0]);
        return;
    case 0x109:
        func_free_01F670A8(cid, data[0]);
        return;
    case 0x10A:
        func_001229B8(env->body, 4, 0);
        return;
    case 0x10B:
        func_001229B8(env->body, 4, 4);
        return;
    case 0x10C:
        func_free_01F4EFE8(cid);
        return;
    case 0x112:
        func_free_01F4F048(cid);
        return;
    case 0x113:
        func_free_01F4F070(cid);
        return;
    case 0x10D:
        func_free_01F4A6A8(cid, data[0]);
        return;
    case 0x10E:
        func_free_01F4A728(cid, 0);
        return;
    case 0x114:
        func_free_01F4A728(cid, 1);
        return;
    case 0x10F:
        id = *data;
        func_free_01F4A2A8(id, 1, cid);
        func_free_01F69898(id, cid);
        func_free_01F4A7C0(cid, id);
        return;
    case 0x111:
    {
        int door = fmCharaDoorOpenIDGet(cid);
        if (door >= 0)
            func_free_01F69EC0(door, 1, cid);
        return;
    }
    default:
        func_001433A8("不正なノートトラック %08x が呼ばれました。\n", id);
        do {
            if (!(0))
                func_001051D0("fvchrmot.c", 804, "0");
        } while (0);
        break;
    }
}

void func_free_01F66FD0(int cid, unsigned index)
{
    if (index < 32 && !fmCharaMotionNotetrackSEONIgnoreGet(cid)) {
        struct MotionSound *sound = &D_free_01F8BAC0[index];
        switch (sound->kind) {
        case 1:
            if (sound->id)
                func_free_01F3D788(cid, sound->id);
            break;
        case 2:
            if (cid == func_00159D20()) {
                int map = func_free_01F4D128(cid);
                int id = func_free_01F598C8(map);
                func_00110320(id, func_free_01F598F0(map), 64);
            }
            break;
        }
    }
}

void func_free_01F670A8(int cid, unsigned index)
{
    if (index < 32) {
        struct MotionSound *sound = &D_free_01F8BAC0[index];
        if (sound->kind == 1 && sound->id)
            func_free_01F3D7F0(cid, sound->id);
    }
    return;
}

unsigned char func_free_01F670F8(int cid)
{
    return func_free_01F62A88(cid)->x8;
}
