#include "common.h"
#include "im.h"
#include "fvgmupd.h"

void func_free_01F6B3D8(HHObject *self, void *work)
{
    int i;
    for (i = 0; i < 128; i++) {
        ViewGimmick *g = func_free_01F69700(i);
        if (g->object) {
            func_free_01F6B450(g);
            func_free_01F6B758(g);
            func_free_01F6B8A0(g);
            func_free_01F6BA30(g);
            func_free_01F6BAC8(g);
        }
    }
}

static inline void add_position(Vec4 *out, Vec4 *a, Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
    out->w = a->w + b->w;
}

static inline void subtract_position(Vec4 *out, Vec4 *a, Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
    out->w = a->w - b->w;
}

void func_free_01F6B450(ViewGimmick *g)
{
    Vec4 pos, delta, old, next;
    if (g->follow) {
        func_00121AA8(g->follow, &pos.x);
        subtract_position(&delta, &pos, &g->origin);
        g->origin = pos;
        old = *(Vec4 *)g->root->pos;
        add_position(&next, &old, &delta);
        func_free_01F6B570(g, (GimmickPos *)&next);
        subtract_position(&g->velocity, &next, &old);
    }
}

void func_free_01F6B570(ViewGimmick *g, GimmickPos *pos)
{
    struct ObjectInfo *info = func_free_01F6D868(g->id);
    float low, high;

    if (info->movable & 1) {
        low = info->start[0] > info->end[0] ? info->end[0] - info->x : info->start[0] - info->x;
        high = info->end[0] > info->start[0] ? info->end[0] - info->x : info->start[0] - info->x;
        if (pos->x < low)
            pos->x = low;
        if (pos->x > high)
            pos->x = high;
    }
    if (info->movable & 2) {
        low = info->start[1] > info->end[1] ? info->end[1] - info->y : info->start[1] - info->y;
        high = info->end[1] > info->start[1] ? info->end[1] - info->y : info->start[1] - info->y;
        if (pos->y < low)
            pos->y = low;
        if (pos->y > high)
            pos->y = high;
    }
    if (info->movable & 4) {
        low = info->start[2] > info->end[2] ? info->end[2] - info->z : info->start[2] - info->z;
        high = info->end[2] > info->start[2] ? info->end[2] - info->z : info->start[2] - info->z;
        if (pos->z < low)
            pos->z = low;
        if (pos->z > high)
            pos->z = high;
    }
    if (!(info->movable & 1))
        pos->x = 0;
    if (!(info->movable & 2))
        pos->y = 0;
    if (!(info->movable & 4))
        pos->z = 0;
    *(GimmickPos *)g->root->pos = *pos;
    g->root->flags |= 0x440000;
}

void func_free_01F6B758(ViewGimmick *g)
{
    int angles[4];
    Vec4 origin, pos, delta;
    int turn;

    if (g->turn) {
        func_001218B0(g->object, angles);
        turn = angle_delta(angles[1], g->yaw);
        g->yaw = angles[1];
        fmCharaRotSet(g->turn, fmCharaRotGet(g->turn) + turn);
        func_00121AA8(g->object, &origin.x);
        fmCharaPosGet(g->turn, &pos);
        delta.x = pos.x - origin.x;
        delta.y = pos.y - origin.y;
        delta.z = pos.z - origin.z;
        delta.w = pos.w - origin.w;
        func_free_01F58870(&delta, -turn);
        pos.x = origin.x + delta.x;
        pos.y = origin.y + delta.y;
        pos.z = origin.z + delta.z;
        pos.w = origin.w + delta.w;
        fmCharaPosSet(g->turn, &pos);
    }
}

static inline float distance_between(Vec4 *a, Vec4 *b)
{
    Vec4 d;
    d.x = a->x - b->x;
    d.y = a->y - b->y;
    d.z = a->z - b->z;
    return sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
}

void func_free_01F6B8A0(ViewGimmick *g)
{
    Vec4 old, next, speed;
    if (g->moving) {
        old = *(Vec4 *)g->root->pos;
        add_position(&next, &old, &g->velocity);
        func_free_01F6B570(g, (GimmickPos *)&next);
        if (distance_between(&old, &next) <= 0.0f) {
            g->moving = 0;
        } else {
            speed = g->velocity;
            add_position(&g->velocity, &g->velocity, &g->acceleration);
            if (speed.x * g->velocity.x + speed.y * g->velocity.y + speed.z * g->velocity.z <= 0)
                g->moving = 0;
        }
    }
}

#ifdef NON_MATCHING /* The original adds an unwritten fourth component to the root position. */
void func_free_01F6BA30(ViewGimmick *g)
{
    struct ObjectInfo *info = func_free_01F6D868(g->id);
    Vec4 base, offset, pos;

    base.x = info->x;
    base.y = info->y;
    base.z = info->z;
    base.w = 0;
    offset = *(Vec4 *)g->root->pos;
    add_position(&pos, &offset, &base);
    func_free_01F4ACB8(g->id, (GimmickPos *)&pos);
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvgmupd", func_free_01F6BA30);
#endif

static inline void update_gimmick_alpha(ViewGimmick *g)
{
    if (!g->alpha && g->object)
        func_001213D8(g->object, 0);
    if (g->alpha != g->target) {
        struct ObjectInfo *info;

        g->alpha += func_001523D8(g->target - g->alpha, -8, 8);
        info = func_free_01F6D868(g->id);
        func_free_01F581B0(g->object, g->alpha);
        func_free_01F582C0(g->object, 128 - info->alpha);
        func_001213D8(g->object, g->alpha != 0);
    }
}

void func_free_01F6BAC8(ViewGimmick *g)
{
    update_gimmick_alpha(g);
    return;
}
