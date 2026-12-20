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

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrmot", func_free_01F66358);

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

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrmot", func_free_01F66C38);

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
