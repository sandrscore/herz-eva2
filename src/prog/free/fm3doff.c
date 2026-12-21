#include "common.h"
#include "fmmap.h"

/* Object travel distances for the two seated motions. */
static float travel[CP_MAX][2] = {
    { 0.000000f, 0.000000f },
    { 0.283348f, 0.276335f },
    { 0.328651f, 0.419408f },
    { 0.321872f, 0.369521f },
    { 0.354362f, 0.435982f },
    { 0.350864f, 0.410973f },
    { 0.304371f, 0.337605f },
    { 0.403585f, 0.406922f },
    { 0.388881f, 0.425316f },
    { 0.289176f, 0.425211f },
    { 0.288339f, 0.464408f },
    { 0.311948f, 0.331335f },
    { 0.322790f, 0.318932f },
    { 0.268487f, 0.318932f },
    { 0.274988f, 0.318932f },
    { 0.288225f, 0.289106f },
    { 0.000000f, 0.000000f },
};

static Vec4 maya_pos = { -1.6f, 0, -2.42f, 1 };
static Vec4 hyuga_pos = { 0.02f, 0, -1.39f, 1 };
static Vec4 aoba_pos = { 1.64f, 0, -2.43f, 1 };

extern Zone *D_free_01FD8808[16];

int func_free_01F4FD80(int cid, int motion)
{
    return func_free_01F4FD98(cid, motion);
}

int func_free_01F4FD98(int cid, int motion)
{
    fm3DOffMotionGimmickLogicSync(cid, motion);
    if (func_free_01F62730(cid) && func_free_01F471C0(motion))
        fm_motion_play(cid, motion);
    else
        func_free_01F507E0(cid, motion);
    return 0;
}

/* Without a live animation, apply the object changes at the corresponding motion. */
void fm3DOffMotionGimmickLogicSync(int cid, int motion)
{
    int id;

    switch (motion) {
    case 0x1000370:
        func_free_01F4A2A8(5, 5, cid);
        return;
    case 0x3D0:
    case 0x3E0:
        func_free_01F4A2A8(6, 1, cid);
        return;
    case 0x20003D0:
    case 0x20003E0:
        func_free_01F4A2A8(6, 2, cid);
        return;
    case 0x310:
    case 0x1000310:
        if (func_free_01F42B48(func_free_01F4D128(cid)) == 1) {
            id = func_free_01F4A8F8(12, cid);
            func_free_01F50640(id, func_free_01F50418(cid, motion));
        }
        return;
    case 0x10003A0:
        _fmCharaMotionJump(cid, 0x20003A0, __FUNCTION__);
        func_free_01F4A3E0(123, cid);
        func_free_01F4A3E0(126, cid);
        func_free_01F4A3E0(125, cid);
        return;
    case 0x4000310:
        if (func_free_01F42B48(func_free_01F4D128(cid)) == 1) {
            func_free_01F50798(func_free_01F4A8F8(12, cid), cid);
            return;
        }
        break;
    case 0x590:
        id = func_free_01F4A8F8(46, cid);
        func_free_01F50640(id, func_free_01F50418(cid, motion));
        return;
    case 0x4000590:
        func_free_01F50798(func_free_01F4A8F8(46, cid), cid);
        return;
    case 0x330:
        func_free_01F504E0(cid);
        _fmCharaMotionJump(cid, 0x1000330, __FUNCTION__);
        return;
    case 0x4000330:
        func_free_01F50538(cid);
        return;
    case 0x20002D0:
        id = func_free_01F505C0(cid);
        if (id) {
            func_free_01F4A3E0(id, cid);
            return;
        }
        break;
    case 0x30002D0:
        id = func_free_01F505C0(cid);
        if (id) {
            func_free_01F4A4F0(id, cid);
            return;
        }
        break;
    case 0x1e0:
        _fmCharaMotionJump(cid, 0x10001e0, __FUNCTION__);
        return;
    case 0x1f0:
        _fmCharaMotionJump(cid, 0x10001f0, __FUNCTION__);
        return;
    case 0x200:
        _fmCharaMotionJump(cid, 0x1000200, __FUNCTION__);
        return;
    case 0x210:
        _fmCharaMotionJump(cid, 0x1000210, __FUNCTION__);
        return;
    case 0x220:
        _fmCharaMotionJump(cid, 0x1000220, __FUNCTION__);
        return;
    case 0x230:
        _fmCharaMotionJump(cid, 0x1000230, __FUNCTION__);
        return;
    case 0x20001e0:
    case 0x20001f0:
    case 0x2000200:
    case 0x2000210:
    case 0x2000220:
    case 0x2000230:
    case 0x2000240:
    case 0x2000250:
        _fmCharaMotionJump(cid, 0x30, __FUNCTION__);
        break;
    }
}

float func_free_01F50418(int cid, int motion)
{
    ASSERT_AT("fm3doff.c", 211, cid >= PID_BEGIN && cid < PID_MAX);
    switch (motion & 0xFFFFFF) {
    case 0x310:
    case 0x580:
        return travel[cid][0];
    case 0x590:
        return travel[cid][1];
    }
    return 0.0f;
}

static inline void use_seat(int cid, int id)
{
    func_free_01F4A7C0(cid, id);
}

static inline void leave_seat(int cid)
{
    func_free_01F4A840(cid);
}

void func_free_01F504E0(int cid)
{
    int id = func_free_01F50580(cid);
    if (id) {
        func_free_01F4A2A8(id, 1, cid);
        use_seat(cid, id);
    }
    return;
}

void func_free_01F50538(int cid)
{
    int id = func_free_01F50580(cid);
    if (id) {
        func_free_01F4A2A8(id, 2, cid);
        leave_seat(cid);
    }
    return;
}

int func_free_01F50580(int cid)
{
    switch (cid) {
    case CP_MAYA: return 23;
    case CP_HYUGA: return 24;
    case CP_AOBA: return 25;
    }
    return 0;
}

int func_free_01F505C0(int cid)
{
    switch (cid) {
    case CP_SHINJI: return func_00165700() ? 40 : 39;
    case CP_ASUKA: return 37;
    case CP_REI: return 41;
    case CP_MISATO: return 38;
    }
    return 0;
}

static inline void vec_sub(Vec4 *out, Vec4 *a, Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
    out->w = a->w - b->w;
}

static inline void vec_add(Vec4 *out, Vec4 *a, Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
    out->w = a->w + b->w;
}

static inline void vec_scale(Vec4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    v->w *= scale;
}

static inline float vec_length(Vec4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

void func_free_01F50640(int id, float distance)
{
    Vec4 a, b, d;
    Vec4 pos;
    struct ObjectInfo *obj = func_free_01F6D868(id);
    float length;

    if (!obj->movable)
        return;
    a.x = obj->start[0];
    a.y = obj->start[1];
    a.z = obj->start[2];
    b.x = obj->end[0];
    b.y = obj->end[1];
    b.z = obj->end[2];
    vec_sub(&d, &b, &a);
    length = vec_length(&d);
    if (length < 0.001f)
        return;
    vec_scale(&d, distance / length);
    vec_add(&pos, &a, &d);
    func_free_01F4AC78(id, (GimmickPos *)&pos);
}

static inline void stand(int cid)
{
    func_free_01F66318(cid, 0x10);
}

void func_free_01F50798(int id, int cid)
{
    func_free_01F50640(id, 0.0f);
    if (func_free_01F62730(cid))
        stand(cid);
    return;
}

static inline void position_at_seat(int cid)
{
    func_free_01F50808(cid);
}

void func_free_01F507E0(int cid, int motion)
{
    if (motion == 0x330)
        position_at_seat(cid);
    return;
}

static inline int degrees(int angle)
{
    return (angle * 0x10000 / 360) & 0xFFFF;
}

void func_free_01F50808(int cid)
{
    switch (cid) {
    case CP_MAYA:
        fmCharaPosSet(cid, &maya_pos);
        fmCharaRotSet(cid, degrees(301));
        return;
    case CP_HYUGA:
        fmCharaPosSet(cid, &hyuga_pos);
        fmCharaRotSet(cid, degrees(1));
        return;
    case CP_AOBA:
        fmCharaPosSet(cid, &aoba_pos);
        fmCharaRotSet(cid, degrees(61));
        break;
    }
}

/* The off-screen dispatch table has no model to query or update. */
int func_free_01F508E8(int cid)
{
    return 1;
}

int func_free_01F508F0(int cid)
{
    return 0;
}

int func_free_01F508F8(int cid)
{
    return 1;
}

int func_free_01F50900(int cid)
{
    return 0;
}

int func_free_01F50908(int cid)
{
    return 0;
}

int func_free_01F50910(int cid)
{
    return 0;
}

int func_free_01F50918(int cid, int rot)
{
    fmCharaRotSet(cid, rot);
    return 0;
}

int func_free_01F50938(int cid)
{
    return 0;
}

int func_free_01F50940(int cid)
{
    return 1;
}

int func_free_01F50948(int cid, Vec4 *pos)
{
    return 0;
}

int func_free_01F50950(int cid, int rot)
{
    return 0;
}

int func_free_01F50958(int cid, int other, int ignore_angle)
{
    return 5;
}

int func_free_01F50960(int cid, int other)
{
    return 5;
}

int func_free_01F50968(int cid, int other)
{
    return -1;
}

void func_free_01F50970(int cid, int part, int yaw, int pitch)
{
}

int func_free_01F50978(int cid, int part)
{
    return 1;
}

int func_free_01F50980(int cid)
{
    return fmCharaRotGet(cid);
}

int func_free_01F50998(int cid, int rot)
{
    fmCharaRotSet(cid, rot);
    return 0;
}

int func_free_01F509B8(int cid)
{
    return 1;
}

int fm3dOffMotionCurrentGet(int cid)
{
    return func_free_01F30240(cid, __FUNCTION__)->motion;
}

void func_free_01F509E8(int cid, int visible)
{
    func_free_01F66158(cid, visible);
}

void fm3dOffLookMotionOnEnd(int cid, int motion)
{
    if (motion)
        func_free_01F4B708(cid, motion, __FUNCTION__);
}

int fm3DOffLookPersonWithNode(int cid, int other, int node, int offset)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    env->look[2].offset = offset;
    env->look[2].person = other;
    env->look[2].node = node;
    env->look[2].active = 4;
    return 0;
}

void func_free_01F50A90(void)
{
    int i;
    for (i = 15; i >= 0; i--)
        D_free_01FD8808[i] = NULL;
}

void func_free_01F50AC8(void)
{
}

void func_free_01F50AD0(Zone *zone)
{
    int i;
    func_free_01F50B40(zone);
    for (i = 0; i < 16; i++) {
        if (!D_free_01FD8808[i]) {
            D_free_01FD8808[i] = zone;
            break;
        }
    }
}

void func_free_01F50B40(Zone *zone)
{
    int i;
    for (i = 0; i < 16; i++) {
        if (D_free_01FD8808[i] == zone)
            D_free_01FD8808[i] = NULL;
    }
}
