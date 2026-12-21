#include "common.h"
#include "fmmap.h"
extern struct {
    int map;
    float x0, z0, x1, z1;
} D_free_01F8B8E8[];
struct LightSample {
    float intensity, red, green, blue;
    char pad10[16];
};

struct LightList {
    int id, count;
    struct LightSample entries[1];
};

extern int D_free_01F8B860, D_free_01F8B864;
extern void (*D_free_01F8B868[])(int);

void func_free_01F62E00(void)
{
    int cid;
    for (;;) {
        for (cid = 1; cid <= 16; cid++)
            func_free_01F62A88(cid)->notified = 0;
        hhTaskTrans();
    }
}

static inline void update_characters(void)
{
    int cid;
    func_0012E410("Free3DUpdate");
    for (cid = 1; cid <= 16; cid++) {
        if (func_free_01F62A88(cid)->body)
            func_free_01F62EA0(cid);
    }
    func_0012E5E0("Free3DUpdate");
}

void fv_chara_job_update(HHObject *self, void *work)
{
    update_characters();
    return;
}

static inline void update_look_state(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    D_free_01F8B868[env->look_state](cid);
}

void func_free_01F62EA0(int cid)
{
    update_look_state(cid);
    return;
}

void func_free_01F62EE0(void)
{
}

void func_free_01F62EE8(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    int diff = angle_delta(env->look_angle, fmCharaRotGet(cid));
    func_free_01F67208(cid, env->look_frame, diff / 2);
    func_free_01F67410(cid, env->look_frame);
    env->look_state = 2;
}

void func_free_01F62F80(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    if (!func_free_01F67118(cid, env->look_frame)) {
        if (++env->look_frame >= 2)
            env->look_state = 3;
        else
            env->look_state = 1;
    }
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", fv_chara_job_look_reqbody);

void fv_chara_job_look_chkbody(int cid)
{
    if (func_free_01F66000(cid)) {
        func_free_01F4B708(cid, 0x30, __FUNCTION__);
        func_free_01F62A88(cid)->look_state = 5;
    }
}

static inline void finish_look(int cid)
{
    fmCharaLookSettingDiscard(cid);
}

void fv_chara_job_look_finish(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    env->look_state = 0;
    if (env->motion) {
        func_free_01F4B708(cid, env->motion, __FUNCTION__);
        env->motion = 0;
    }
    finish_look(cid);
    return;
}

void func_free_01F63270(void)
{
    int cid;
    for (cid = 1; cid <= 16; cid++) {
        CharaEnv *env = func_free_01F62A88(cid);
        if (env->body) {
            func_0012E410("Free3DUpdate ChrJobDelay");
            func_free_01F639D8(cid);
            func_free_01F63428(cid);
            func_free_01F63980(cid);
            if (env->visible) {
                func_free_01F63FB0(cid);
                func_free_01F63620(cid);
                func_free_01F637F0(cid);
            }
            func_free_01F63340(cid);
            func_free_01F67800(cid);
            func_free_01F63A38(cid);
            func_free_01F63E08(cid);
            func_0012E5E0("Free3DUpdate ChrJobDelay");
        }
    }
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F63340);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F63428);

int func_free_01F635C0(int cid, Vec4 *pos)
{
    CharaEnv *env = func_free_01F62A88(cid);
    HHObject *base;
    if (!env)
        return 1;
    base = hhObjectNodeFindByName(env->body, "BASE");
    if (!base)
        return 1;
    *pos = *(Vec4 *)base->pos;
    return 0;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F63620);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F637F0);

void func_free_01F63980(int cid)
{
    Vec4 pos;
    int map = func_free_01F4D128(cid);
    func_free_01F65C58(cid, &pos);
    pos.y = func_free_01F6D888(map, &pos);
    func_free_01F65BC8(cid, &pos);
}

static inline void sync_turn_node(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    if (env && env->turn_node) {
        int rot = fmCharaRotGet(cid);
        hhObjectEulerSet(env->turn_node, 0, rot, 0);
    }
}

void func_free_01F639D8(int cid)
{
    sync_turn_node(cid);
    return;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F63A38);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F63E08);

void func_free_01F63F90(int enabled)
{
    D_free_01F8B860 = enabled;
}

void func_free_01F63FA0(int enabled)
{
    D_free_01F8B864 = enabled;
}

static inline void update_character_jobs(int cid)
{
    func_free_01F64008(cid);
    func_free_01F649A8(cid);
    func_free_01F64A48(cid);
    func_free_01F64F00(cid);
    func_free_01F65520(cid);
    func_free_01F65720(cid);
    func_free_01F65920(cid);
}

void func_free_01F63FB0(int cid)
{
    update_character_jobs(cid);
    return;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F64008);

int func_free_01F64770(int cid, int map, Vec4 *pos, Vec4 *color)
{
    return func_free_01F647A0(cid, map, map == 47 ? 23 : map, pos, color);
}

#ifdef NON_MATCHING /* The two map arguments use opposite saved registers. */
int func_free_01F647A0(int cid, int source, int map, Vec4 *pos, Vec4 *color)
{
    struct LightSample light;
    color->z = color->y = color->x = 1.0f;
    if (func_free_01F42B48(map) != 1) {
        map = source = fmCharaPrevMap(cid);
        if (func_free_01F42B48(source) != 1)
            return 1;
    }
    if (func_free_01F6CA48(map, pos, color))
        return 1;
    func_free_01F65310(cid, source, &light);
    color->x *= light.red * light.intensity;
    color->y *= light.green * light.intensity;
    color->z *= light.blue * light.intensity;
    return 0;
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F647A0);
#endif

int func_free_01F648B8(int map, Vec4 *pos)
{
    int i;
    int selected = map;
    for (i = 0; i < 22; i++) {
        if (func_free_01F590A0(map, D_free_01F8B8E8[i].map) &&
            pos->x >= D_free_01F8B8E8[i].x0 && pos->z >= D_free_01F8B8E8[i].z0 &&
            pos->x <= D_free_01F8B8E8[i].x1 && pos->z <= D_free_01F8B8E8[i].z1) {
            selected = D_free_01F8B8E8[i].map;
            break;
        }
    }
    return func_free_01F6FAE8(selected);
}

void func_free_01F649A8(int cid)
{
    Vec4 rgb;
    CharaEnv *env = func_free_01F62A88(cid);
    func_free_01F65448(env->history, 12, &rgb);
    rgb.x = func_001523F0(rgb.x, 0.0f, 1.0f);
    rgb.y = func_001523F0(rgb.y, 0.0f, 1.0f);
    rgb.z = func_001523F0(rgb.z, 0.0f, 1.0f);
    hhLightColorRGBSet((HHLight *)env->shadow, rgb.x, rgb.y, rgb.z);
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F64A48);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F64CD8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F64F00);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F65100);

void func_free_01F65310(int cid, int map, LightSample *out)
{
    int i;
    out->intensity = 0.0f;
    out->red = 0.0f;
    out->green = 0.0f;
    out->blue = 0.0f;
    for (i = 0; i < 5; i++) {
        struct LightList *list = func_free_01F6D5E8(cid, i);
        if (list && map > 0 && map <= list->count) {
            float weight = func_free_01F5CF98(map, i) / 1000.0f;
            out->red += list->entries[map - 1].red * weight;
            out->green += list->entries[map - 1].green * weight;
            out->blue += list->entries[map - 1].blue * weight;
            out->intensity += list->entries[map - 1].intensity * weight;
        }
    }
}

void func_free_01F65448(float samples[][4], int count, Vec4 *rgb)
{
    int i;
    func_001BD148(rgb, 0, sizeof(*rgb));
    for (i = 0; i < count; i++) {
        rgb->x += samples[i][0];
        rgb->y += samples[i][1];
        rgb->z += samples[i][2];
    }
    rgb->x /= count;
    rgb->y /= count;
    rgb->z /= count;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F65520);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F65720);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F65920);

int func_free_01F65B18(int cid)
{
    CharaEnv *env = func_free_01F62A88(cid);
    int i;

    for (i = 0; i < 2; i++)
        if (!env->slot_used[i])
            return i;
    return -1;
}

int func_free_01F65B70(int cid)
{
    int map = func_free_01F4D128(cid);
    if (func_free_01F42B48(map) != 1)
        map = fmCharaPrevMap(cid);
    return map;
}

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB22E0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB22E8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB22F0);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB22F8);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB2300);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB2308);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB2310);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB2318);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fvchrjob", D_free_01FB231C);
