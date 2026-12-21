#include "common.h"
#include "fmmap.h"

typedef int (*GimmickAction)(ViewGimmick *);
extern GimmickAction D_free_01F8D1C0[][4];
extern GimmickAction D_free_01F8D1C4[][4];
extern GimmickAction D_free_01F8D1C8[][4];

int func_free_01F6A078(ViewGimmick *g)
{
    g->state = 2;
    return 0;
}

int func_free_01F6A088(ViewGimmick *g)
{
    fv_gimmick_actionstart_loopplay(g);
    func_001229B8(g->object, 8, 8);
    g->marker = hhObjectMotionMarkerCurrentIndexGet(g->object);
    return 0;
}

int func_free_01F6A0D0(ViewGimmick *g)
{
    func_free_01F691F0(g);
    g->playing = 1;
    return func_free_01F6A088(g);
}

int fv_gimmick_actionstart_loopplay(ViewGimmick *g)
{
    int motion = func_free_01F6A020(g);

    g->motion = -1;
    if (_fvMotionPlay(__FUNCTION__, g->object, motion))
        g->motion = motion;
    func_00127828(g->object, g->speed);
    g->state = 1;
    return 0;
}

int fv_gimmick_actionstart_revplay(ViewGimmick *g)
{
    _fvMotionPlay(__FUNCTION__, g->object, func_free_01F6A020(g));
    func_00127828(g->object, -g->speed);
    func_00127320(g->object, (func_001277C8(g->object) << 16) - 1);
    g->state = 1;
    return 0;
}

int fv_gimmick_actionstart_seqmark(ViewGimmick *g)
{
    int marker;
    int motion = func_free_01F6A020(g);

    if (g->motion < 0 && _fvMotionPlay(__FUNCTION__, g->object, motion))
        g->motion = motion;
    marker = 1;
    func_00127648(g->object);
    func_00127828(g->object, g->speed);
    func_001229B8(g->object, 8, 8);
    g->marker = marker;
    return 0;
}

int func_free_01F6A268(ViewGimmick *g)
{
    func_00127648(g->object);
    func_00127828(g->object, -g->speed);
    g->marker = 0;
    return 0;
}

int fv_gimmick_actionstart_chara(ViewGimmick *g)
{
    int cid = CP_MAX;
    int motion = func_free_01F6A020(g);
    int kind = (motion & 0xFFF) >> 4;
    struct ObjectInfo *info = func_free_01F6D868(g->id);
    int blend;
    float speed;

    if (info->cid)
        cid = info->cid;
    blend = func_free_01F6D3C0(cid, kind);
    speed = func_free_01F6D400(cid, kind);
    g->motion = -1;
    if (_fvMotionPlayIP(__FUNCTION__, g->object, motion, blend))
        g->motion = motion;
    func_00127828(g->object, speed);
    g->state = 1;
    return 0;
}

int func_free_01F6A380(ViewGimmick *g)
{
    struct ObjectInfo *info = func_free_01F6D868(g->id);

    g->state = 2;
    g->target = info->action[g->action].value;
    return 0;
}

int func_free_01F6A3C8(ViewGimmick *g)
{
    g->target = 0;
    g->state = 2;
    return 0;
}

int fv_gimmick_actionstart_fadeandmotion(ViewGimmick *g)
{
    func_free_01F6A380(g);
    g->motion = -1;
    if (_fvMotionPlay(__FUNCTION__, g->object, 0))
        g->motion = 0;
    func_00127648(g->object);
    func_00127828(g->object, g->speed);
    func_001229B8(g->object, 8, 0);
    g->marker = hhObjectMotionMarkerCurrentIndexGet(g->object);
    g->state = 1;
    return 0;
}

int func_free_01F6A468(int id)
{
    ViewGimmick *g = func_free_01F696E8(id);
    GimmickAction run;
    unsigned int type;
    int result;

    if (!g)
        return 1;
    type = func_free_01F6D868(id)->action[g->action].type;
    result = 0;
    run = D_free_01F8D1C0[0][3];
    if (type < 14)
        run = (D_free_01F8D1C0 + type)[0][3];
    if (run)
        result = run(g);
    return result;
}

int func_free_01F6A500(ViewGimmick *g)
{
    func_00127320(g->object, func_free_01F6A968(g->id));
    return 0;
}

int func_free_01F6A538(ViewGimmick *g)
{
    return fv_gimmick_loopend_startupplay(g);
}

int func_free_01F6A550(ViewGimmick *g)
{
    func_free_01F6AB00(g->id, func_free_01F6D868(g->id)->action[g->action].value);
    return 0;
}

int func_free_01F6A598(ViewGimmick *g)
{
    func_free_01F6AB00(g->id, 0);
    return 0;
}

int func_free_01F6A5C0(ViewGimmick *g)
{
    func_free_01F6A550(g);
    func_free_01F6A500(g);
    return 0;
}

int func_free_01F6A5F0(ViewGimmick *g)
{
    func_00128748(g->object, hhObjectMotionMarkerCurrentIndexGet(g->object) + 1);
    func_00127828(g->object, 0.0f);
    g->state = 2;
    return 0;
}

void func_free_01F6A640(int unused, ViewGimmick *g, int flags)
{
    GimmickAction run = NULL;
    unsigned int type = func_free_01F6D868(g->id)->action[g->action].type;

    if (type < 14) {
        if (flags & 1)
            run = D_free_01F8D1C4[type][0];
        if (flags & 4)
            run = D_free_01F8D1C8[type][0];
    }
    if (run)
        run(g);
}

int func_free_01F6A6E0(ViewGimmick *g)
{

    return 0;
}

int func_free_01F6A6E8(ViewGimmick *g)
{
    g->state = 2;
    return 0;
}

int func_free_01F6A6F8(ViewGimmick *g)
{
    func_00127828(g->object, 0.0f);
    func_00127320(g->object, 0);
    g->state = 2;
    return 0;
}

int func_free_01F6A740(ViewGimmick *g)
{
    struct ObjectInfo *info = func_free_01F6D868(g->id);

    g->playing = 0;
    func_free_01F5C5B8(g->object, info->maps[0]);
    func_free_01F5C740(g->object, info->maps[0]);
    return func_free_01F6A6F8(g);
}

int fv_gimmick_loopend_startupplay(ViewGimmick *g)
{
    if (g->state == 1) {
        struct ObjectInfo *info = func_free_01F6D868(g->id);
        int motion = (info->action[g->action].value + 1) * 16;
        if (info->kind == 1)
            motion += info->file;
        _fvMotionPlay(__FUNCTION__, g->object, motion);
        func_00127828(g->object, g->speed);
        g->state = 3;
    }
    return 0;
}

int func_free_01F6A830(ViewGimmick *g)
{
    func_free_01F69EA8(g->id, 0);
    return 0;
}

int func_free_01F6A858(ViewGimmick *g)
{
    int old = g->marker;

    g->marker++;
    if (!old)
        return 0;
    func_00127828(g->object, 0.0f);
    g->state = 2;
    return 0;
}

int func_free_01F6A8A8(int id)
{
    ViewGimmick *g = func_free_01F696E8(id);

    return g ? g->action : -1;
}

int func_free_01F6A8D8(int id)
{
    ViewGimmick *g = func_free_01F696E8(id);

    return g ? g->state : 0;
}

void func_free_01F6A908(int id, float speed)
{
    ViewGimmick *g = func_free_01F696E8(id);

    if (g)
        g->speed = speed;
}

float func_free_01F6A938(int id)
{
    ViewGimmick *g = func_free_01F696E8(id);

    return g ? g->speed : 1.0f;
}

int func_free_01F6A968(int id)
{
    ViewGimmick *g = func_free_01F696E8(id);

    return g ? func_001277C8(g->object) : 0;
}

int func_free_01F6A998(int id)
{
    ViewGimmick *g = func_free_01F696E8(id);

    return g ? func_001272F0(g->object) : -1;
}

void func_free_01F6A9D8(void)
{
    int i;

    for (i = 0; i < 128; i++) {
        ViewGimmick *g = func_free_01F69700(i);
        if (g->object)
            func_00127710(g->object);
    }
}

void func_free_01F6AA28(void)
{
    int i;

    for (i = 0; i < 128; i++) {
        ViewGimmick *g = func_free_01F69700(i);
        if (g->object)
            func_00127648(g->object);
    }
}

void func_free_01F6AA78(int id, GimmickPos *pos)
{
    ViewGimmick *g = func_free_01F696E8(id);

    if (g) {
        struct ObjectInfo *info = func_free_01F6D868(id);
        GimmickPos delta;

        delta.x = pos->x - info->x;
        delta.y = pos->y - info->y;
        delta.z = pos->z - info->z;
        func_free_01F6B570(g, &delta);
    }
}

void func_free_01F6AB00(int id, int alpha)
{
    ViewGimmick *g = func_free_01F696E8(id);

    if (g) {
        struct ObjectInfo *info;
        g->alpha = alpha;
        g->target = alpha;
        info = func_free_01F6D868(id);
        func_free_01F581B0(g->object, alpha);
        func_free_01F582C0(g->object, 128 - info->alpha);
    }
    return;
}

static inline void set_follow_object(int id, HHObject *object)
{
    ViewGimmick *g = func_free_01F696E8(id);

    if (g) {
        g->follow = object;
        if (object)
            func_00121AA8(object, &g->origin.x);
    }
}

void func_free_01F6AB78(int id, HHObject *object)
{
    set_follow_object(id, object);
    return;
}

static inline void follow_character(int id, int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);

    func_free_01F6AB78(id, env->attachment);
}

void func_free_01F6ABB8(int id, int cid)
{
    follow_character(id, cid);
    return;
}

#ifdef NON_MATCHING /* Scale division and acceleration copy scheduling differ. */
void func_free_01F6ABF0(int id)
{
    ViewGimmick *g = func_free_01F696E8(id);
    struct ObjectInfo *info;
    Vec4 pos, start, delta;
    float distance, speed, scale;
    Vec4 *v, *a;
    if (!g || !g->follow)
        return;
    func_00121AA8(g->root, &pos.x);
    info = func_free_01F6D868(g->id);
    start.x = info->start[0];
    start.y = info->start[1];
    start.z = info->start[2];
    delta.x = pos.x - start.x;
    delta.y = pos.y - start.y;
    delta.z = pos.z - start.z;
    distance = sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
    if (distance <= 0.0f)
        return;
    v = &g->velocity;
    speed = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    if (speed < 0.0f)
        return;
    scale = speed * speed * 0.5f * distance;
    if (g->velocity.x * (start.x - pos.x) < 0.0f)
        g->velocity.x = -g->velocity.x;
    if (g->velocity.y * (start.y - pos.y) < 0.0f)
        g->velocity.y = -g->velocity.y;
    if (g->velocity.z * (start.z - pos.z) < 0.0f)
        g->velocity.z = -g->velocity.z;
    a = &g->acceleration;
    scale /= speed;
    g->acceleration = g->velocity;
    a->x *= scale;
    a->y *= scale;
    a->z *= scale;
    a->w *= scale;
    g->moving = 1;
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvgmact", func_free_01F6ABF0);
#endif

void func_free_01F6AE08(int id, int turn)
{
    ViewGimmick *g = func_free_01F696E8(id);

    if (g && g->object && turn) {
        int angles[4];
        g->turn = turn;
        func_001218B0(g->object, angles);
        g->yaw = angles[1];
    }
}

void func_free_01F6AE68(int id)
{
    ViewGimmick *g = func_free_01F696E8(id);

    if (g)
        g->turn = 0;
}

int func_free_01F6AE90(int id, Vec4 *pos)
{
    ViewGimmick *g = func_free_01F696E8(id);

    if (!g)
        return 1;
    return func_free_01F6AFC8(id, pos, g->start, 0);
}

int func_free_01F6AEF8(int id, Vec4 *pos)
{
    ViewGimmick *g = func_free_01F696E8(id);

    if (!g)
        return 1;
    return func_free_01F6AFC8(id, pos, g->end, 1);
}

int func_free_01F6AF60(int id, Vec4 *pos)
{
    ViewGimmick *g = func_free_01F696E8(id);

    if (!g)
        return 1;
    return func_free_01F6AFC8(id, pos, g->end, 3);
}
