#include "common.h"
#include "im.h"
#include "fmmap.h"

static inline void node_scale(HHObject *obj, Vec4 *dst)
{
    *dst = *(Vec4 *)obj->scale;
}

int func_free_01F6AFC8(int id, Vec4 *box, float *bounds, int flags)
{
    Vec4 pos, scale;
    ViewGimmick *g = func_free_01F696E8(id);
    int saved;
    float ratio, tmp;

    if (!g)
        return 1;
    if (!g->object)
        return 1;
    if (bounds[2] == 0 && bounds[0] == 0 && bounds[3] == 0 && bounds[1] == 0)
        return 1;
    saved = g->use_saved;
    if (func_free_01F4A3B8(id)) {
        int action = func_free_01F6A8A8(id);
        int state = func_free_01F6A8D8(id);
        if (action == 1 && state == 2)
            saved = 0;
    }
    if (flags & 1)
        saved = 0;
    if ((flags & 2) && func_free_01F4A3B8(id))
        saved = 1;
    scale.z = scale.y = scale.x = 1.0f;
    ratio = 1.0f;
    if (saved) {
        pos = g->saved_pos;
    } else {
        HHObject *node = hhObjectNodeFindByName(g->object, "M000");
        if (!node)
            return 1;
        func_00121AA8(node, &pos.x);
        node_scale(node, &scale);
        if (g->scale.x != 0)
            ratio = scale.x / g->scale.x;
    }
    box->x = pos.x + bounds[0] * ratio;
    box->y = pos.z + bounds[1] * ratio;
    box->z = box->x + (bounds[2] - bounds[0]) * ratio;
    box->w = box->y + (bounds[3] - bounds[1]) * ratio;
    if (box->x > box->z) {
        tmp = box->z;
        box->z = box->x;
        box->x = tmp;
    }
    if (box->y > box->w) {
        tmp = box->w;
        box->w = box->y;
        box->y = tmp;
    }
    return 0;
}

int func_free_01F6B1F8(int id, short *a, short *b)
{
    ViewGimmick *g = func_free_01F696E8(id);
    Vec4 box;
    float x1, z1, x2, z2, tmp;
    int changed;

    if (!g)
        return 1;
    if (!g->object)
        return 1;
    if (func_free_01F6AEF8(id, &box))
        return 1;
    x1 = a[0] / 100.0f;
    z1 = a[1] / 100.0f;
    x2 = b[0] / 100.0f;
    z2 = b[1] / 100.0f;
    if (x1 < x2) {
        tmp = x2;
        x2 = x1;
        x1 = tmp;
    }
    if (z1 < z2) {
        tmp = z2;
        z2 = z1;
        z1 = tmp;
    }
    changed = 0;
    if (box.z < x1 && x2 < box.z) {
        x2 = box.z;
        changed = 1;
    }
    if (x2 < box.x && box.x < x1) {
        x1 = box.x;
        changed = 1;
    }
    if (box.w < z1 && z2 < box.w) {
        z2 = box.w;
        changed = 1;
    }
    if (z2 < box.y && box.y < z1) {
        z1 = box.y;
        changed = 1;
    }
    if (!changed)
        return 1;
    a[0] = x2 * 100.0f;
    a[1] = z2 * 100.0f;
    b[0] = x1 * 100.0f;
    b[1] = z1 * 100.0f;
    return 0;
}
