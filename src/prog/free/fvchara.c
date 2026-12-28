#include "common.h"
#include "fmmap.h"

extern CharaEnv D_free_01FD9CF0[];
extern int D_free_01FE0A60, D_free_01FE0A64, D_free_01FE0A68, D_free_01FE0A6C;
extern signed char D_free_01F8B5B0[][3];
extern int D_free_01F8B5E8[][3];
extern char *D_free_01F8B6B8[];

typedef struct CharacterMaps {
    int id, count;
    struct {
        float x0;
        char pad4[12];
        float x10;
        char pad14[12];
    } map[1];
} CharacterMaps;

#define CHECK_CID(line) \
    ((cid >= 1 && cid < 17) ? (void)0 : func_001051D0("fvchara.c", line, "cid >= PID_BEGIN && cid < PID_MAX"))

extern char *D_free_01F8B800[];

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1C68);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1C70);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1C78);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1C80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1C88);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1C90);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1C98);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1CA0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1CA8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1CB0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1CB8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1CC0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1CC8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1CD0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1CD8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1CE0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1CE8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1CF0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1CF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1D00);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1D18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1D30);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1D48);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1D60);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1D78);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1D90);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1DA8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1DC0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1DD8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1DF0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1E08);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1E10);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1E18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1E20);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1E28);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1E30);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1E38);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1E40);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1E48);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1E50);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1E58);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1E60);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1E68);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1E70);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1E78);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1E80);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1E88);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1E90);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1E98);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1EA0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1EA8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1EB0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1EB8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1EC0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1EC8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1ED0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1ED8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1EE0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1EE8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1EF0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1EF8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1F00);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1F08);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1F10);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1F18);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1F20);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1F28);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1F30);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1F38);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1F40);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1F48);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1F50);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1F58);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchara", D_free_01FB1F60);

extern HHTask *D_free_01FE0A70;
extern HHObject *D_free_01FE0A74, *D_free_01FE0A78;
extern int D_001D8140;

void func_free_01F61650(void)
{
    int cid;
    for (cid = PID_BEGIN; cid < PID_MAX; cid++) {
        CharaEnv *env;
        func_free_01F62620(cid);
        env = func_free_01F62A88(cid);
        env->archive = -1;
        env->variant = -1;
    }
    D_free_01FE0A60 = -1;
    D_free_01FE0A6C = -1;
    D_free_01FE0A64 = -1;
    D_free_01FE0A68 = -1;
    D_free_01FE0A70 = hhTaskMake(func_free_01F62E00, 110);
    D_free_01FE0A78 = func_001171F8(fv_chara_job_update, NULL, NULL);
    D_free_01FE0A74 = func_00117268(func_free_01F63270, NULL, NULL);
    func_free_01F668F0(NULL);
    func_free_01F66900(NULL);
    D_001D8140 = 1;
}

static inline void release_character_tasks(void)
{
    hhTaskKill(D_free_01FE0A70);
    func_001172A0(D_free_01FE0A78);
    func_001172A0(D_free_01FE0A74);
}

void func_free_01F61730(void)
{
    int cid;
    for (cid = PID_BEGIN; cid < PID_MAX; cid++) {
        func_free_01F61CC0(cid);
        fvCharaDisperse(cid);
        func_free_01F61828(cid);
    }
    if (D_free_01FE0A68 >= 0) {
        func_00114F88(D_free_01FE0A68);
        D_free_01FE0A68 = -1;
    }
    if (D_free_01FE0A64 >= 0) {
        func_00114F88(D_free_01FE0A64);
        D_free_01FE0A64 = -1;
    }
    if (D_free_01FE0A6C >= 0) {
        func_00114F88(D_free_01FE0A6C);
        D_free_01FE0A6C = -1;
    }
    if (D_free_01FE0A60 >= 0) {
        func_00114F88(D_free_01FE0A60);
        D_free_01FE0A60 = -1;
    }
    release_character_tasks();
    return;
}

static inline void destroy_character_nodes(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    HHObject *root;
    if (env->node)
        hhObjectDestroy(env->node);
    if (env->pivot)
        hhObjectDestroy(env->pivot);
    root = func_free_01F62968(cid);
    if (root)
        hhObjectDestroy(root);
}

void func_free_01F61828(int cid)
{
    destroy_character_nodes(cid);
    return;
}

void func_free_01F61898(int map, int from)
{
    if (D_free_01FE0A60 < 0)
        D_free_01FE0A60 = hhFileArchiveLoad("chara/kage.har");
    if (D_free_01FE0A6C < 0)
        D_free_01FE0A6C = hhFileArchiveLoad("chara/motion.har");
}

static inline void load_character_models(int map, int from)
{
    func_free_01F61948(map);
    func_free_01F61A80(map, from);
    func_0014A910();
}

void func_free_01F61900(int map, int from)
{
    load_character_models(map, from);
    return;
}

void func_free_01F61948(int map)
{
    char path[32];
    int list[17];
    int cid, i;
    CharaEnv *env;

    if (D_free_01FE0A68 >= 0) {
        func_00114F88(D_free_01FE0A68);
        D_free_01FE0A68 = -1;
    }
    if (map != 25 || func_free_01F4D168(map, list) <= 0)
        return;
    cid = list[0];
    for (i = 0; i < 3; i++)
        if (func_00115038(D_free_01FE0A64, D_free_01F8B5E8[cid][i] | 0x11000000))
            return;
    env = func_free_01F62A88(cid);
    env->variant = func_free_01F62D18(cid, map);
    func_001BE248(path, "chara/%s%02d.har", D_free_01F8B800[cid], env->variant);
    D_free_01FE0A68 = hhFileArchiveLoad(path);
}

void func_free_01F61A80(int map, int from)
{
    int cid;
    char *name;

    if (map == 25 || from == 25)
        return;
    if (D_free_01FE0A64 >= 0) {
        func_00114F88(D_free_01FE0A64);
        D_free_01FE0A64 = -1;
    }
    name = NULL;
    if (map >= 0 && map < 33)
        name = D_free_01F8B6B8[map];
    if (name) {
        D_free_01FE0A64 = hhFileArchiveLoad(name);
        hhTaskTrans();
    }
    for (cid = 1; cid < 17; cid++) {
        CharaEnv *env = func_free_01F62A88(cid);

        env->variant = func_free_01F62D18(cid, map);
        if ((unsigned int)env->variant >= 3)
            env->variant = 0;
    }
}

void func_free_01F61B50(int map, int from)
{
    int cid;
    char path[32];

    for (cid = 1; cid < 17; cid++) {
        CharaEnv *env = func_free_01F62A88(cid);
        int variant = env->variant;
        int release = 1, load = 0;

        if (func_free_01F42CC0(map, cid)) {
            variant = func_free_01F62D18(cid, map);
            if (variant == env->variant)
                release = 0;
            else
                load = 1;
        }
        if (map == 25)
            release = 0;
        func_001433A8("cid %2d map %2d to %2d %d/%d type %d/%d Entry %d(%d)\n",
                      cid, from, map, release, load, env->variant, variant, func_free_01F42CC0(map, cid), map);
        if (release)
            func_free_01F61CC0(cid);
        fvCharaDisperse(cid);
        if (load) {
            env->variant = func_free_01F62D18(cid, map);
            func_001BE248(path, "chara/%s%02d.har", D_free_01F8B380[cid].name, env->variant);
            env->archive = hhFileArchiveLoad(path);
            func_0015B928(env->archive);
        }
    }
}

void func_free_01F61CC0(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);

    if (env->archive >= 0) {
        func_001433A8("アーカイブ %d を破棄します。\n", env->archive);
        func_00114F88(env->archive);
        env->archive = -1;
        env->variant = -1;
    }
}

int func_free_01F61D18(int cid, int model, int unused)
{
    return fvCharaSummonArchive(cid, -1, model);
}

#include "hh_assert.h"
#include "desktop_light.h"

#define FVCHARA_MODEL_NODE_MAX 16
#define CHARA_ASSERTMSG(line, e, text, msg) \
    ((e) ? 0 : (D_00215848 = text, D_00215844 = "fvCharaSummonArchive", D_0021583C = "fvchara.c", \
                D_00215840 = line, func_00134B58 msg))

typedef struct ShadowName {
    const unsigned char *name;
    int x4;
} ShadowName;

extern int D_free_01F8B8D0[2];
extern ShadowName *D_free_01F8B8D8[2];
extern const unsigned char *D_free_01F8B5A0[2], *D_free_01F8B5A8, *D_free_01F8B740[48];
extern WorldPos D_free_01F8B850;

static inline int node_id(const unsigned char *name)
{
    return name[0] | ((unsigned)name[3] << 24) | ((name[2] << 16) | (name[1] << 8));
}

static inline void object_set_callback(HHObject *self, void (*callback)(HHObject *, void *, int, void *))
{
    if (self->note_func)
        func_001433A8("[警告] イベント処理コールバックを上書きします。\n");
    self->note_func = (void *)callback;
}

static inline void object_place(HHObject *self, const WorldPos *pos)
{
    *(WorldPos *)self->pos = *pos;
    self->flags |= 0x440000;
}

static inline void object_scale(HHObject *self, float scale)
{
    self->scale[0] = self->scale[1] = self->scale[2] = scale;
    self->flags |= 0x440000;
    self->flags = (self->flags & ~0x200000) |
        ((self->scale[0] != 1.0f || self->scale[1] != 1.0f || self->scale[2] != 1.0f) << 21);
}

/* Builds a character's model from its archive. */
int fvCharaSummonArchive(int cid, int archive, int model)
{
    HHObject *root, *node;
    CharaEnv *env;
    int id, i, j, group;

    CHECK_CID(0x23A);
    fvCharaDisperse(cid);
    root = func_free_01F62968(cid);
    env = func_free_01F62A88(cid);
    env->model = model;
    env->x514 = 0;
    if (archive >= 0) {
        func_free_01F61CC0(cid);
        env->archive = archive;
    }
    id = func_free_01F62D98(cid);
    func_00115038(D_free_01FE0A64, id | 0x11000000);
    env->body = hhObjectGetByID(id);
    env->draw_priority = 124;
    func_free_01F582C0(env->body, 124);
    func_free_01F68058(env->body, cid, env->variant);
    node = env->body;
    env->model_count = 0;
    env->draw_link = NULL;
    do {
        switch (node->objtype) {
        case 0x4F4D:
            CHARA_ASSERTMSG(609, env->model_count < FVCHARA_MODEL_NODE_MAX, "chara->modelnodecount < FVCHARA_MODEL_NODE_MAX",
                            ("モデルノードバッファのサイズが足りません。"));
            env->models[env->model_count++] = (HHModel *)node;
            break;
        case 0x4C44:
            CHARA_ASSERTMSG(616, env->draw_link == NULL, "chara->drawlinknode == NULL",
                            ("DrawLinkノードが複数存在したデータには対応していません。"));
            env->draw_link = node;
            break;
        }
        node = func_00122A38(node);
    } while (node != env->body);
    env->parts[0] = (HHObject *)func_0011DDA0();
    hhObjectGroupMasterSet(env->parts[0], env->body);
    env->parts[0]->i100 = id;
    env->parts[1] = (HHObject *)func_0011DDA0();
    hhObjectGroupMasterSet(env->parts[1], env->body);
    env->parts[1]->i100 = id;
    env->marker = hhObjectCreate();
    hhObjectGroupMasterSet(env->marker, env->body);
    env->marker->id = node_id((const unsigned char *)"LEAK");
    env->shadow_count = 0;
    for (group = 0; group < 2; group++) {
        for (j = 0; j < D_free_01F8B8D0[group]; j++)
            env->shadow_nodes[env->shadow_count++] = hhObjectNodeFindByName(env->body, D_free_01F8B8D8[group][j].name);
    }
    CHARA_ASSERTMSG(647, env->shadow_count <= FVCHARA_MODEL_NODE_MAX, "chara->shadownodecount <= FVCHARA_MODEL_NODE_MAX",
                    ("影ノードバッファのサイズが足りません。"));
    env->shadow_root = hhObjectNodeFindByName(env->body, (const unsigned char *)"SHDW");
    func_001214E0(env->body, env->node);
    object_place(env->body, &D_free_01F8B850);
    object_scale(root, D_free_01F8B380[model].x14);
    for (i = 0; i < 2; i++)
        func_free_01F62420(&env->joint[i], env->body, D_free_01F8B5A0[i]);
    {
        unsigned char *parent = &env->joint[2].parent;
        func_free_01F62420(&env->joint[2], env->body, D_free_01F8B5A8);
        *parent = 0;
    }
    for (i = 0; i < 2; i++) {
        env->near_weight[i] = 0;
        env->point_lights[i] = (HHObject *)func_00117E70();
        hhObjectGroupMasterSet(env->point_lights[i], env->body);
    }
    env->directional = func_00117E70();
    hhObjectGroupMasterSet((HHObject *)env->directional, env->body);
    env->shadow = (HHObject *)func_00117E70();
    hhLightColorRGBSet((HHLight *)env->shadow, 0, 0, 0);
    func_0011E710((HHModel *)env->body, 3, env->shadow, (int)env->body);
    func_0011E710((HHModel *)env->body, 0, NULL, (int)env->body);
    func_0011E710((HHModel *)env->body, 1, NULL, (int)env->body);
    func_0011E710((HHModel *)env->body, 2, NULL, (int)env->body);
    func_free_01F66158(cid, 0);
    func_free_01F66318(cid, 48);
    env->body->userparam = env;
    object_set_callback(env->body, func_free_01F66A78);
    env->body->notemask |= 13;
    env->turn_node = hhObjectNodeFindByName(env->body, (const unsigned char *)"SHDW");
    if (env->turn_node) {
        hhModelZWriteEnableSet((HHModel *)env->turn_node, 0);
        func_00122E30(env->turn_node, (void (*)(HHObject *, void *))func_free_01F623A0, func_001234C8(env->turn_node));
        func_001214E0(env->turn_node, NULL);
    }
#ifdef EVA2_DESKTOP
    for (i = 0; i < env->model_count; i++)
        desktop_light_mark((HHObject *)env->models[i], LIGHT_PERSON | cid << 8);
    if (env->turn_node)
        desktop_light_mark(env->turn_node, LIGHT_BLOB);
#endif
    env->nodes = func_0014A420(48 * sizeof(*env->nodes));
    env->node_pos = func_0014A420(48 * sizeof(*env->node_pos));
    env->node_count = 48;
    for (i = 0; i < 48; i++)
        env->nodes[i] = hhObjectNodeFindByName(env->body, D_free_01F8B740[i]);
    func_free_01F623B8(cid);
    return 0;
}

void func_free_01F623A0(HHObject *self, HHObject *parent)
{
    func_001214E0(self, parent);
}

void func_free_01F623B8(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);

    if (cid == func_00159D20())
        func_00122E30(env->node, func_free_01F62418, env);
}

void func_free_01F62418(HHObject *self, void *work)
{
}

static inline void attach_joint(JointNode *joint, HHObject *model, const unsigned char *name)
{
    joint->active = hhObjectNodeFindByName(model, name);
    if (!joint->active)
        return;
    joint->object = hhObjectCreate();
    joint->tip = hhObjectCreate();
    joint->enabled = hhObjectCreate();
    joint->axis[0].speed = 455;
    joint->axis[1].speed = 182;
    joint->base = joint->active;
    joint->active = func_001234C8(joint->base);
    func_00122FA0(hhObjectNodeFindByName(model, name), joint->object);
    hhObjectGroupMasterSet(joint->enabled, model);
    joint->tip->pos[0] = 0;
    joint->tip->pos[1] = 0;
    joint->tip->pos[2] = 1.0f;
    joint->tip->flags |= 0x440000;
    func_001214E0(joint->tip, joint->base);
    hhObjectGroupMasterSet(joint->tip, model);
}

void func_free_01F62420(JointNode *joint, HHObject *model, const unsigned char *name)
{
    attach_joint(joint, model, name);
    return;
}

static inline void disperse_character(int cid)
{
    CharaEnv *env;

    CHECK_CID(0x3F8);
    env = func_free_01F62A88(cid);
    func_free_01F66158(cid, 0);
    if (env->shadow) {
        hhObjectDestroy(env->shadow);
        env->shadow = NULL;
    }
    fm3DOffMotionGimmickLogicSync(cid, func_free_01F66720(cid));
    func_free_01F69CE0(cid);
    if (env->body) {
        hhObjectDestroy(env->body);
        env->body = NULL;
    }
    if (env->nodes) {
        func_0014A530(env->nodes);
        env->nodes = NULL;
    }
    if (env->node_pos) {
        func_0014A530(env->node_pos);
        env->node_pos = NULL;
    }
    if (env->motion) {
        func_free_01F4B708(cid, env->motion, "fvCharaDisperse");
        env->motion = 0;
    }
    func_free_01F61828(cid);
    func_free_01F62620(cid);
}

void fvCharaDisperse(int cid)
{
    disperse_character(cid);
    return;
}

static inline void reset_character(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    int archive = env->archive;
    int variant = env->variant;

    func_001BD148(env, 0, sizeof(*env));
    env->current_motion = -1;
    env->target.z = env->target.y = env->target.x = 1.0f;
    env->archive = archive;
    env->variant = variant;
    env->cid = cid;
    env->x65A = 1;
    env->root = hhObjectCreate();
    env->node = hhObjectCreate();
    env->pivot = hhObjectCreate();
    env->draw_link = NULL;
    env->model_count = 0;
    env->light_weight = 0.0f;
    func_001214E0(env->pivot, env->root);
    func_001214E0(env->node, env->pivot);
    func_free_01F65FA0(cid);
}

void func_free_01F62620(int cid)
{
    reset_character(cid);
    return;
}

void func_free_01F626F0(void)
{
    int cid;

    for (cid = 1; cid < 17; cid++)
        fvCharaDisperse(cid);
}

int func_free_01F62730(int cid)
{
    return func_free_01F62A88(cid)->body != NULL;
}

static inline void play_part_motion(int cid, int part, int id)
{
    CharaEnv *env = func_free_01F62A88(cid);
    HHObject *object = NULL;

    switch (part) {
    case 1:
        object = env->parts[0];
        break;
    case 2:
        object = env->parts[1];
        break;
    }
    if (!object)
        return;
    func_00127490(object, id);
}

void func_free_01F62758(int cid, int part, int id)
{
    play_part_motion(cid, part, id);
    return;
}

static inline void follow_character(int cid)
{
    func_free_01F5A2F8(func_free_01F62968(cid));
}

void func_free_01F627C8(int cid)
{
    follow_character(cid);
    return;
}

static inline void follow_node(int cid, const unsigned char *name)
{
    HHObject *body = func_free_01F62948(cid);

    if (!body)
        return;
    func_free_01F5A2F8(hhObjectNodeFindByName(body, name));
}

void func_free_01F627F0(int cid, const unsigned char *name)
{
    follow_node(cid, name);
    return;
}

void func_free_01F62830(int cid, float x, float y, float z)
{
    CharaEnv *env = func_free_01F62A88(cid);

    if (env) {
        unsigned int i = env->cursor;

        do {
            unsigned int slot = i % 12;

            env->history[slot].x = x;
            env->history[slot].y = y;
            env->history[slot].z = z;
            i++;
        } while (i < 12);
        env->cursor = i;
    }
}

void func_free_01F628C8(int cid, float x, float y, float z)
{
    CharaEnv *env;

    CHECK_CID(0x4EB);
    env = func_free_01F62A88(cid);
    if (env) {
        env->target.x = x;
        env->target.y = y;
        env->target.z = z;
    }
}

HHObject *func_free_01F62948(int cid)
{
    return func_free_01F62A88(cid)->body;
}

HHObject *func_free_01F62968(int cid)
{
    return func_free_01F62A88(cid)->root;
}

HHObject *func_free_01F62988(int cid, const unsigned char *name)
{
    HHObject *body;

    CHECK_CID(0x521);
    body = func_free_01F62948(cid);
    if (body)
        return hhObjectNodeFindByName(body, name);
    return NULL;
}

HHObject *func_free_01F62A08(int cid, int id)
{
    HHObject *body;

    CHECK_CID(0x539);
    body = func_free_01F62948(cid);
    if (body)
        return func_001214A8(body, id);
    return NULL;
}

CharaEnv *func_free_01F62A88(int cid)
{
    CHECK_CID(0x54F);
    return &D_free_01FD9CF0[cid];
}

float func_free_01F62AE0(int cid)
{
    CharacterMaps *data = func_free_01F6D5C8(cid);
    int map = func_free_01F4D128(cid);

    if (map <= data->count)
        return data->map[map - 1].x0;
    return 1.0f;
}

void func_free_01F62B38(int cid, float value)
{
    CharacterMaps *data = func_free_01F6D5C8(cid);
    int map = func_free_01F4D128(cid);

    if (map <= data->count)
        data->map[map - 1].x0 = value;
}

float func_free_01F62B98(int cid)
{
    return func_free_01F62BC8(cid, func_free_01F4D128(cid));
}

float func_free_01F62BC8(int cid, int map)
{
    CharacterMaps *data = func_free_01F6D5C8(cid);
    float result = 1.0f;

    if (map <= data->count)
        result = data->map[map - 1].x10;
    return result;
}

void func_free_01F62C10(int cid, float value)
{
    CharacterMaps *data = func_free_01F6D5C8(cid);
    int map = func_free_01F4D128(cid);

    if (map <= data->count)
        data->map[map - 1].x10 = value;
}

static inline void clear_character_lights(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    int i;

    for (i = 0; i < 2; i++)
        env->near_weight[i] = 0;
    if (env->body) {
        func_0011E710((HHModel *)env->body, 0, NULL, (int)env->body);
        func_0011E710((HHModel *)env->body, 1, NULL, (int)env->body);
        func_0011E710((HHModel *)env->body, 2, NULL, (int)env->body);
    }
}

void func_free_01F62C70(int cid)
{
    clear_character_lights(cid);
    return;
}

int func_free_01F62D00(int cid, int map)
{
    return func_free_01F62D18(cid, map);
}

int func_free_01F62D18(int cid, int map)
{
    int type = func_free_01F598A0(map);
    int variant = D_free_01F8B5B0[cid][type];

    if (map == 25) {
        variant = func_free_01F62A88(cid)->variant;
        if (variant < 0)
            variant = D_free_01F8B5B0[cid][1];
    }
    return variant;
}

int func_free_01F62D98(int cid)
{
    int variant = func_free_01F62A88(cid)->variant;

    return D_free_01F8B5E8[cid][variant];
}

int func_free_01F62DE0(void)
{
    return D_free_01FE0A6C;
}

int func_free_01F62DF0(void)
{
    return D_free_01FE0A64;
}
