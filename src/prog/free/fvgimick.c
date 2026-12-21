#include "common.h"
#include "fmmap.h"

#define FVGMKSLOT_MAX 128
extern struct GimmickEntry {
    HHObject *object;
    int cid, action, number;
} D_free_01FE8810[256];
extern ViewGimmick D_free_01FE0A90[FVGMKSLOT_MAX];
extern ViewGimmick *D_free_01FE8290[];
extern int D_free_01FE87FC;
extern const char D_free_01FB3D18[], D_free_01FB3D70[];
extern int D_free_01FE8800, D_free_01FE8804;
extern HHObject *D_free_01FE8808;
extern const char *D_free_01F8D0EC;
extern const unsigned char D_free_01FB3D60[];

static const ViewGimmick empty_slot __attribute__((aligned(16))) = {
    .archive = -1, .visible = 1, .x18 = 0x00FF00FF,
    .speed = 1.0f, .motion = -1, .alpha = 128, .target = 128
};

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvgimick", D_free_01FB3C10);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvgimick", D_free_01FB3C28);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvgimick", D_free_01FB3C40);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvgimick", D_free_01FB3C58);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvgimick", D_free_01FB3C70);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvgimick", D_free_01FB3C88);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvgimick", D_free_01FB3CA0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvgimick", D_free_01FB3CB8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvgimick", D_free_01FB3CD0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvgimick", D_free_01FB3CE8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvgimick", D_free_01FB3D00);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvgimick", D_free_01FB3D18);

void func_free_01F68598(void)
{
    int i;
    D_free_01FE8804 = hhFileArchiveLoad(D_free_01F8D0EC);
    D_free_01FE87FC = 1;
    for (i = 0; i < FVGMKSLOT_MAX; i++) {
        D_free_01FE0A90[i].archive = -1;
        func_free_01F69550(i);
    }
    for (i = 346; i >= 0; i--)
        D_free_01FE8290[i] = NULL;
    for (i = 1; i < 347; i++)
        func_free_01F6D868(i);
    D_free_01FE8808 = func_001171F8(func_free_01F6B3D8, NULL, NULL);
    D_free_01FE8800 = -1;
}

static inline void release_gimmicks(void)
{
    func_001172A0(D_free_01FE8808);
    func_free_01F69250();
    if (D_free_01FE8800 >= 0)
        func_00114F88(D_free_01FE8800);
    if (D_free_01FE8804 >= 0)
        func_00114F88(D_free_01FE8804);
}

void func_free_01F68698(void)
{
    release_gimmicks();
    return;
}

extern int (*D_free_01F8D0D0[7])(ObjectInfo *);

void func_free_01F686F8(int map)
{
    int id;
    unsigned mask;
    func_free_01F69E30();
    mask = 1U << map;
    for (id = 1; id < 347; id++) {
        ObjectInfo *info;
        D_free_01FE8290[id] = NULL;
        info = func_free_01F6D868(id);
        if ((info->map_mask & mask) && info->kind != 4 && func_001BE7EC(info->name)) {
            if (info->loadcond >= 7)
                func_001051D0(D_free_01FB3D18, 314, "gmkdat->loadcond < Arraysize(_gmkloadcondfunclist)");
            if (D_free_01F8D0D0[info->loadcond](info)) {
                ViewGimmick *g = func_free_01F69758();
                if (g)
                    func_free_01F68838(g, id, map);
            }
        }
    }
}

int func_free_01F68838(ViewGimmick *g, int id, int map)
{
    if (func_free_01F6D868(id)->kind != 4) {
        g->id = id;
        func_free_01F697B0(g, id);
        func_free_01F688A8(g, id, map);
    }
}

extern void (*D_free_01F8D178[])(ViewGimmick *, void *);
extern void (*D_free_01F8D190[])(ViewGimmick *);

static inline void set_note_callback(HHObject *object, void (*callback)(int, ViewGimmick *, int), void *param, int mask)
{
    object->notemask |= mask;
    object->userparam = param;
    if (object->note_func)
        func_001433A8("[警告] イベント処理コールバックを上書きします。\n");
    object->note_func = callback;
}

void func_free_01F688A8(ViewGimmick *g, int id, int map)
{
    GimmickPos pos;
    ObjectInfo *info = func_free_01F6D868(id);
    HHObject *node;
    int i, found, here, state, turn;
    void *param;
    hhObjectUserParamFuncSet(func_free_01F68C78, 0, 31);
    g->object = hhObjectGetByID(info->file);
    func_00122F50();
    func_free_01F68D08(g->object);
    g->root = hhObjectCreate();
    func_001214E0(g->object, g->root);
    g->parent = hhObjectCreate();
    func_001214E0(g->root, g->parent);
    param = g->object->userparam;
    if (param) {
        D_free_01F8D178[info->kind](g, param);
        func_0014A530(param);
    }
    func_free_01F58340(g->object, func_free_01F6A640, g);
    set_note_callback(g->object, func_free_01F6A640, g, 1);
    func_free_01F582C0(g->object, 128 - info->alpha);
    func_free_01F697C8(g->id, 1);
    hhObjectUpdatePrioSet(g->object, 0xC0);
    if (info->kind == 1)
        g->object->i100 = 0;
    pos.x = info->x;
    pos.y = info->y;
    pos.z = info->z;
    *(GimmickPos *)g->parent->pos = pos;
    g->parent->flags |= 0x440000;
    hhObjectEulerSet(g->root, 0, info->angle, 0);
    g->speed *= info->speed / 1000.0f;
    here = func_free_01F693E8(info, map);
    found = 0;
    for (i = 0; i < 2; i++) {
        if (info->maps[i] == here) {
            found = 1;
            func_free_01F5C5B8(g->object, info->maps[i]);
            func_free_01F5C740(g->object, info->maps[i]);
            break;
        }
    }
    if (!found) {
        if (info->maps[0]) {
            func_free_01F5C5B8(g->object, info->maps[0]);
            func_free_01F5C740(g->object, info->maps[0]);
        } else {
            func_free_01F5C710(g->object);
        }
    }
    func_free_01F4AD08(id, &pos);
    func_free_01F6AA78(id, &pos);
    if (!(info->movable & 0x10)) {
        node = hhObjectNodeFindByName(g->object, D_free_01FB3D60);
        if (node) {
            hhTaskTrans();
            func_00121AA8(node, &g->saved_pos.x);
            g->use_saved = 1;
        }
    }
    if (info->setup < 7)
        D_free_01F8D190[info->setup](g);
    state = func_free_01F4A398(id);
    switch (state) {
    case 1:
        func_free_01F69EA8(id, 1);
        hhTaskTrans();
        func_free_01F6A468(id);
        hhTaskTrans();
        break;
    case 2:
        func_free_01F69EA8(id, 0);
        break;
    default:
        func_free_01F69EA8(id, state);
        break;
    }
    turn = func_free_01F4A8B0(id);
    if (turn)
        func_free_01F6AE08(id, turn);
    func_free_01F69E28(g);
}

void func_free_01F68C78(HHObject *self, int kind, GimmickPos *pos)
{
    HHObject *parent;
    GimmickPos *param;
    while ((parent = func_001234C8(self)) != NULL)
        self = parent;
    param = self->userparam;
    if (!param) {
        param = func_0014A740(sizeof(*param), 1);
        self->userparam = param;
    }
    if (kind == 9)
        *param = *pos;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvgimick", D_free_01FB3D60);

void func_free_01F68D08(HHObject *object)
{
    int i;
    for (i = 0; i < 10; i++) {
        HHObject *child = func_00122BA0(object, "KAG0", i);
        if (child)
            hhModelZWriteEnableSet((HHModel *)child, 0);
    }
}

int func_free_01F68D78(void)
{
    return 1;
}

int func_free_01F68D80(void)
{
    return !func_00165700();
}

int func_free_01F68DA0(void)
{
    return func_00165700();
}

int func_free_01F68DB8(void)
{
    return (unsigned)(func_0015C8A0() - 300) < 300;
}

int func_free_01F68DE0(void)
{
    return (unsigned)(func_0015C8A0() - 600) < 400;
}

int func_free_01F68E08(void)
{
    return func_0015C8A0() >= 1000;
}

int func_free_01F68E30(void)
{
    return func_0015CFF0(func_0015CD38(1));
}

void func_free_01F68E50(ViewGimmick *g, GimmickPos *pos)
{
    *(GimmickPos *)g->start = *pos;
}


static inline void node_scale(HHObject *obj, Vec4 *dst)
{
    *dst = *(Vec4 *)obj->scale;
}

void func_free_01F68E78(ViewGimmick *g, GimmickPos *bounds)
{
    HHObject *node = hhObjectNodeFindByName(g->object, D_free_01FB3D60);
    if (node) {
        Vec4 a, b;
        float width, depth;
        ObjectInfo *info;
        node_scale(node, &g->scale);
        a.x = bounds->x * g->scale.x;
        a.y = 0;
        a.z = bounds->y * g->scale.z;
        b.x = bounds->z * g->scale.x;
        b.y = 0;
        b.z = bounds->w * g->scale.z;
        info = func_free_01F6D868(g->id);
        func_free_01F58870(&a, -info->angle);
        func_free_01F58870(&b, -info->angle);
        if (a.x > b.x) {
            float tmp = b.x;
            b.x = a.x;
            a.x = tmp;
        }
        if (a.z > b.z) {
            float tmp = b.z;
            b.z = a.z;
            a.z = tmp;
        }
        bounds->x = a.x;
        bounds->y = a.z;
        bounds->z = b.x;
        bounds->w = b.z;
        *(GimmickPos *)g->end = *bounds;
        width = bounds->z - bounds->x;
        depth = bounds->w - bounds->y;
        if (width > depth) {
            width += 0.225f;
            depth = 0.75f;
        } else {
            width = 0.75f;
            depth += 0.225f;
        }
        g->start[0] = (bounds->z + bounds->x - width) * 0.5f;
        g->start[2] = (bounds->z + bounds->x + width) * 0.5f;
        g->start[1] = (bounds->w + bounds->y - depth) * 0.5f;
        g->start[3] = (bounds->w + bounds->y + depth) * 0.5f;
    }
}

void func_free_01F69078(void)
{
}

void func_free_01F69080(ViewGimmick *g)
{
    ViewGimmick *other = func_free_01F696E8(6);
    if (other) {
        HHObject *joint = func_001234E0(other->object);
        if (joint) {
            HHObject *root = g->root;
            root->pos[0] = 0;
            root->pos[1] = 0;
            root->pos[2] = 0;
            root->flags |= 0x440000;
            hhTaskTrans();
            func_free_01F6AB78(g->id, joint);
        }
    }
    return;
}

void func_free_01F690F8(ViewGimmick *g)
{
    HHObject *light;
    g->light = func_00117E70();
    func_001214E0((HHObject *)g->light, func_001234E0(g->object));
    light = (HHObject *)g->light;
    light->pos[0] = 0;
    light->pos[1] = 0;
    light->pos[2] = -3.0f;
    light->flags |= 0x440000;
}

void func_free_01F69160(ViewGimmick *g)
{
    HHObject *light;
    g->light = func_00117E70();
    func_001214E0((HHObject *)g->light, g->object);
    light = (HHObject *)g->light;
    light->pos[0] = 0;
    light->pos[1] = 0;
    light->pos[2] = 0;
    light->flags |= 0x440000;
}

static inline void attach_light(ViewGimmick *g)
{
    g->light = func_00117E70();
    func_0011E130((HHModel *)g->object, 3, g->light);
}

void func_free_01F691B8(ViewGimmick *g)
{
    attach_light(g);
    return;
}

void func_free_01F691F0(ViewGimmick *g)
{
    func_0011E130((HHModel *)g->object, 0, NULL);
    func_0011E130((HHModel *)g->object, 1, NULL);
    func_0011E130((HHModel *)g->object, 2, NULL);
    func_0011E130((HHModel *)g->object, 3, NULL);
}

static inline void release_slots(void)
{
    int i;
    for (i = 0; i < FVGMKSLOT_MAX; i++) {
        func_free_01F69618(i);
        func_free_01F69298(i);
    }
    func_free_01F69E30();
}

void func_free_01F69250(void)
{
    release_slots();
    return;
}

void func_free_01F69298(int slotid)
{
    ViewGimmick *g;
    if ((unsigned)slotid >= FVGMKSLOT_MAX)
        func_001051D0(D_free_01FB3D18, 908, D_free_01FB3D70);
    g = &D_free_01FE0A90[slotid];
    if (g->archive >= 0) {
        func_00114F88(g->archive);
        g->archive = -1;
    }
}

void func_free_01F69310(int map)
{
    int i;
    if (map == 5 && !func_00165700())
        map = 3;
    for (i = 0; i < FVGMKSLOT_MAX; i++) {
        ViewGimmick *g = &D_free_01FE0A90[i];
        if (g->object && !g->playing) {
            ObjectInfo *info = func_free_01F6D868(g->id);
            int room = func_free_01F693E8(info, map);
            if (info->maps[0] == room || info->maps[1] == room) {
                func_free_01F5C740(g->object, room);
                func_free_01F5C5B8(g->object, room);
            }
        }
    }
}

int func_free_01F693E8(ObjectInfo *info, int map)
{
    int a = info->maps[0], b = info->maps[1];
    if (a > b) {
        int tmp = a;
        a = b;
        b = tmp;
    }
    if (a == 1 && b == 2) {
        switch (map) {
        case 3:
        case 4:
        case 5:
        case 6:
            map = 1;
            break;
        case 7:
            map = 2;
            break;
        }
    }
    return map;
}

HHObject *func_free_01F69460(int id)
{
    ViewGimmick *g = func_free_01F696E8(id);
    HHObject *object = NULL;
    if (g)
        object = g->object;
    return object;
}

HHLight *func_free_01F69490(int id)
{
    ViewGimmick *g = func_free_01F696E8(id);
    if (g)
        return g->light;
    return NULL;
}

int func_free_01F694B8(int *ids, int max)
{
    int i, n = 0;
    for (i = 0; i < FVGMKSLOT_MAX; i++) {
        if (D_free_01FE0A90[i].id) {
            ids[n++] = D_free_01FE0A90[i].id;
            if (n >= max)
                break;
        }
    }
    return n;
}

int func_free_01F69530(int id)
{
    return func_free_01F696E8(id) != NULL;
}

void func_free_01F69550(int slotid)
{
    ViewGimmick *g;
    int archive;
    if ((unsigned)slotid >= FVGMKSLOT_MAX)
        func_001051D0(D_free_01FB3D18, 1106, D_free_01FB3D70);
    g = &D_free_01FE0A90[slotid];
    archive = g->archive;
    *g = empty_slot;
    D_free_01FE0A90[slotid].archive = archive;
}

static inline void reset_slot(int slotid)
{
    func_free_01F69550(slotid);
}

void func_free_01F69618(int slotid)
{
    ViewGimmick *g;
    if ((unsigned)slotid >= FVGMKSLOT_MAX)
        func_001051D0(D_free_01FB3D18, 1125, D_free_01FB3D70);
    g = &D_free_01FE0A90[slotid];
    if (g->id)
        D_free_01FE8290[g->id] = NULL;
    if (g->light)
        hhObjectDestroy((HHObject *)g->light);
    if (g->object)
        hhObjectDestroy(g->object);
    if (g->parent) {
        hhObjectDestroy(g->root);
        if (g->parent)
            hhObjectDestroy(g->parent);
    }
    reset_slot(slotid);
    return;
}

/* Old EE as corrupts the HI16 at 0x01F696EC after the bounds copy. */
__asm__(".align 3");

ViewGimmick *func_free_01F696E8(int id)
{
    return D_free_01FE8290[id];
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvgimick", D_free_01FB3D70);

ViewGimmick *func_free_01F69700(int index)
{
    if ((unsigned)index >= FVGMKSLOT_MAX)
        func_001051D0(D_free_01FB3D18, 1175, "index >= 0 && index < FVGMKSLOT_MAX");
    return &D_free_01FE0A90[index];
}

ViewGimmick *func_free_01F69758(void)
{
    int i;
    ViewGimmick *result = NULL;
    for (i = 0; i < FVGMKSLOT_MAX; i++) {
        if (!D_free_01FE0A90[i].id) {
            result = &D_free_01FE0A90[i];
            break;
        }
    }
    return result;
}

void func_free_01F697B0(ViewGimmick *g, int id)
{
    D_free_01FE8290[id] = g;
}

int func_free_01F697C8(int id, int visible)
{
    ViewGimmick *g = func_free_01F696E8(id);
    if (g) {
        g->visible = visible;
        func_free_01F69858(g);
    }
}

void func_free_01F69800(void)
{
}

void func_free_01F69808(int visible)
{
    int i;
    D_free_01FE87FC = visible;
    for (i = 0; i < FVGMKSLOT_MAX; i++)
        func_free_01F69858(&D_free_01FE0A90[i]);
}

int func_free_01F69858(ViewGimmick *g)
{
    if (g->object)
        func_001213D8(g->object, D_free_01FE87FC * g->visible);
}

extern const int D_free_01F8D1B0[4];

int func_free_01F69898(int id, int cid)
{
    GimmickPos pos;
    ObjectInfo *info = func_free_01F6D868(id);
    CharaEnv *env;
    MotionSlot *slot;
    HHObject *parent;
    char *name;
    int i, map, file, archive;
    if (info->kind != 4)
        return 0;
    if (!info->file)
        return 1;
    slot = NULL;
    env = func_free_01F62A88(cid);
    for (i = 0; i < 3; i++) {
        if (!env->slot[i].object) {
            slot = &env->slot[i];
            break;
        }
    }
    if (!slot)
        return 1;
    file = info->file | 0x11000000;
    archive = func_free_01F62DF0();
    if (!func_00115038(D_free_01FE8800, file) && !func_00115038(D_free_01FE8804, file) && archive >= 0 && !func_00115038(archive, file))
        return 1;
    slot->object = hhObjectGetByID(info->file);
    if (!slot->object)
        return 1;
    slot->thing = id;
    slot->x8 = 0;
    slot->state = 0;
    pos.x = info->x;
    pos.y = info->y;
    pos.z = info->z;
    *(GimmickPos *)slot->object->pos = pos;
    slot->object->flags |= 0x440000;
    hhObjectEulerSet(slot->object, 0, info->angle, 0);
    func_001213D8(slot->object, 1);
    func_free_01F581B0(slot->object, 0);
    func_free_01F68D08(slot->object);
    for (i = 0; i < 4; i++) {
        slot->lights[i] = (HHObject *)func_00117E70();
        hhObjectGroupMasterSet(slot->lights[i], slot->object);
        func_0011E130((HHModel *)slot->object, D_free_01F8D1B0[i], (HHLight *)slot->lights[i]);
    }
    if (cid)
        map = func_free_01F4D128(cid);
    else
        map = 0;
    for (i = 0; i < 2; i++) {
        if (info->maps[i] == map) {
            func_free_01F5C5B8(slot->object, info->maps[i]);
            func_free_01F5C740(slot->object, info->maps[i]);
            break;
        }
    }
    parent = env->attachment;
    name = func_free_01F6D4E8(info->joint);
    if (name)
        parent = hhObjectNodeFindByName(func_free_01F62948(cid), name);
    if (parent)
        func_001214E0(slot->object, parent);
    func_free_01F582C0(slot->object, 128 - info->alpha);
    func_free_01F69C00(slot->object, slot->object);
    for (i = 0; i < 256; i++) {
        if (!D_free_01FE8810[i].object) {
            D_free_01FE8810[i].object = slot->object;
            D_free_01FE8810[i].cid = cid;
            D_free_01FE8810[i].action = fcAIStateActionGet(cid);
            D_free_01FE8810[i].number = id;
            break;
        }
    }
    return 0;
}

void func_free_01F69C00(HHObject *object, HHObject *root)
{
}

int func_free_01F69C08(int id, int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    int i, j;
    for (i = 0; i < 3; i++) {
        if (env->slot[i].thing == id) {
            MotionSlot *slot = &env->slot[i];
            for (j = 0; j < 256; j++)
                if (D_free_01FE8810[j].object == slot->object)
                    D_free_01FE8810[j].object = NULL;
            if (slot->object)
                hhObjectDestroy(slot->object);
            slot->thing = 0;
            slot->object = NULL;
        }
    }
    return 0;
}

void func_free_01F69CE0(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    int i, j;
    for (i = 0; i < 3; i++) {
        MotionSlot *slot = &env->slot[i];
        for (j = 0; j < 256; j++)
            if (D_free_01FE8810[j].object == slot->object)
                D_free_01FE8810[j].object = NULL;
        if (slot->object) {
            hhObjectDestroy(slot->object);
            func_001433A8("slot->object %p の強制排除を行ないました。\n", slot->object);
        }
        slot->thing = 0;
        slot->object = NULL;
    }
}

static inline void load_from_archive(int id, int archive)
{
    ViewGimmick *g = func_free_01F696E8(id);
    if (g)
        func_free_01F69618(g - D_free_01FE0A90);
    g = func_free_01F69758();
    g->archive = archive;
    g->id = id;
    func_free_01F688A8(g, id, func_free_01F59880());
    func_free_01F697B0(g, id);
}

void func_free_01F69D90(int id, int archive)
{
    load_from_archive(id, archive);
    return;
}

void func_free_01F69E28(ViewGimmick *g)
{
}

void func_free_01F69E30(void)
{
    int i;
    for (i = 0; i < 256; i++) {
        struct GimmickEntry *entry = &D_free_01FE8810[i];
        if (entry->object)
            func_001433A8("[%d] ギミック %p, キャラ %d, 行動 %d, 番号 %d\n",
                          i, entry->object, entry->cid, entry->action, entry->number);
        entry->object = NULL;
    }
}

void func_free_01F69EA8(int id, int state)
{
    func_free_01F69EC0(id, state, 0);
}

typedef int (*GimmickAction)(ViewGimmick *);
extern GimmickAction D_free_01F8D1C0[][4];

int func_free_01F69EC0(int id, int action, int cid)
{
    ViewGimmick *g = func_free_01F696E8(id);
    ObjectInfo *info;
    GimmickAction start;
    int result;
    unsigned type;

    if (!g)
        return 1;
    if (g->action == action && g->state == 1)
        return 1;
    g->action = action;
    if (!g->object)
        return 1;
    info = func_free_01F6D868(id);
    type = info->action[action].type;
    start = D_free_01F8D1C0[0][0];
    if (type < 14)
        start = D_free_01F8D1C0[type][0];
    g->marker = hhObjectMotionMarkerCurrentIndexGet(g->object);
    result = start(g);
    if (!cid) {
        int map, i;
        cid = func_00159D20();
        map = func_free_01F4D128(func_00159D20());
        for (i = 0; i < 2; i++)
            if (map == info->maps[i])
                break;
        if (i == 2)
            cid = 0;
    }
    if (cid) {
        if (info->action[action].sound)
            func_free_01F3D788(cid, info->action[action].sound);
    }
    return result;
}

int func_free_01F6A020(ViewGimmick *g)
{
    ObjectInfo *info = func_free_01F6D868(g->id);
    int offset = info->action[g->action].value * 16;
    if (info->kind == 1)
        offset += info->file;
    return offset;
}
