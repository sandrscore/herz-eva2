#include "common.h"
#include "fmmap.h"

extern int D_free_01F8B860, D_free_01F8B864;
extern void (*D_free_01F8B868[])(int);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F62E00);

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

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F62EE8);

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

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F63270);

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

int func_free_01F64770(int cid, int map, int x, int z)
{
    return func_free_01F647A0(cid, map, map == 47 ? 23 : map, x, z);
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F647A0);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F648B8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F649A8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F64A48);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F64CD8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F64F00);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F65100);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F65310);

INCLUDE_ASM("asm/prog/free/nonmatchings/fvchrjob", func_free_01F65448);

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
