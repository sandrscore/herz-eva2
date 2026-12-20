#include "common.h"
#include "fmmap.h"
#include "fm3dpath.h"

struct TraceDriver {
    int (*init)(int, Vec4 *, PathState *);
    int (*trace)(int, PathState *, PathState *);
    int (*exit)(int, PathState *);
    float (*speed)(int);
};

struct MapPath {
    int from, to;
    Vec4 *points;
    int count;
};

extern struct TraceDriver D_free_01F8A6F8[];
extern void *D_free_01FD8848, *D_free_01FD884C;
extern int (*D_free_01F8A770[])(int, Vec4 *, PathState *, const char *);
extern int (*D_free_01F8A780[])(int, PathState *);

int func_free_01F53F68(int cid, PathRequest *request, Vec4 *goal)
{
    struct GimmickSpot *spot = func_free_01F70500(request->x18);
    if (spot) {
        goal->x = spot->pos[cid].x / 100.0f;
        goal->y = 0.0f;
        goal->z = spot->pos[cid].z / 100.0f;
    } else {
        func_free_01F53F00(cid, request, goal);
    }
    return 0;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F54020);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F54360);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fm3dpath", D_free_01FB01F8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F54430);

int func_free_01F545C0(int cid, PathState *state, int map, Vec4 *goal)
{
    return func_free_01F54810(cid, state, map, goal);
}

void fmAutoMoveInit(int cid)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    env->in_motion = 1;
    env->failure = 0;
}

#ifdef NON_MATCHING /* Returning the environment adds a register copy before the byte stores. */
int fmAutoMoveDone(int cid, int failure)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    env->failure = failure;
    env->in_motion = 0;
    return (int)env;
}
#else
INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", fmAutoMoveDone);
#endif

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F54640);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F54748);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F54810);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F54960);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fm3dpath", D_free_01FB0240);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", fm_auto_find_init);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fm3dpath", D_free_01FB0318);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F54C48);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F54D70);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F54F30);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", fm_auto_find_point_convert);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F55208);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F55398);

MapPath *func_free_01F554B8(int from, int to)
{
    return func_free_01F554D8(from, to, 0, 0);
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F554D8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F55640);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fm3dpath", D_free_01FB03E8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", fm_auto_find_path_extend);

int func_free_01F55798(int cid, PathState *state)
{
    func_free_01F557D8(cid, state);
    func_free_01F55998(cid, state);
    return 0;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F557D8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F55998);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F55BD8);

static inline void place_at_path_end(int cid, int from, int to)
{
    MapPath *path = func_free_01F554B8(to, from);
    if (path)
        fmCharaPosSet(cid, &path->points[path->count - 1]);
}

void func_free_01F55CF0(int cid, int from, int to)
{
    place_at_path_end(cid, from, to);
    return;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F55D40);

TraceDriver *func_free_01F55F38(PathState *state)
{
    return &D_free_01F8A6F8[state->driver];
}

int func_free_01F55F58(void)
{
    if (func_free_01F31678() && func_free_01F31A80())
        return 1;
    return 0;
}

void func_free_01F55F90(void)
{
    D_free_01FD8848 = func_free_01F6D848();
    D_free_01FD884C = func_free_01F6D858();
}

void func_free_01F55FC0(void)
{
}

static inline void update_auto_move(int cid)
{
    char *name = "Free3DUpdate AutoMove";
    func_0012E410(name);
    func_free_01F56010(cid);
    func_0012E5E0(name);
}

void func_free_01F55FC8(int cid)
{
    update_auto_move(cid);
    return;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F56010);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fm3dpath", D_free_01FB0570);

INCLUDE_RODATA("asm/prog/free/nonmatchings/fm3dpath", D_free_01FB0580);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", _fm3DPathTraceUpdateMoveAbort);

int func_free_01F56188(int cid, PathState *state)
{
    func_free_01F561B8(cid, state);
    fm3DPathTraceSync(cid);
    return 0;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F561B8);

int fm3DPathTraceSync(int cid)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    while (env->in_motion)
        hhTaskTrans();
    return 0;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F562C8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", fm_auto_trace_phase_move);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F568F0);

int func_free_01F56D48(int cid, PathState *state, TraceDriver *driver)
{
    int result = 0;
    if (state->request.flags & 2)
        result = driver->exit(cid, state);
    return result;
}

int func_free_01F56D80(int cid, Vec4 *goal, PathState *trace)
{
    return fm_auto_trace_init_driver(cid, goal, trace);
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", fm_auto_trace_normal_on_trace);

int func_free_01F56F60(int cid, PathState *state)
{
    return func_free_01F57800(cid, state);
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F56F78);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", fm_auto_trace_back_on_init);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", fm_auto_trace_back_on_trace);

int func_free_01F57178(int cid, PathState *state)
{
    return func_free_01F56F60(cid, state);
}

float func_free_01F57190(int cid)
{
    float speed = fmCharaBackspeedGet(cid);
    if (!func_free_01F62730(cid))
        speed *= 8.0f;
    return speed;
}

int func_free_01F571E0(void)
{
    return 0;
}

int fm_auto_trace_side_right_on_trace(int cid)
{
    func_free_01F4B708(cid, 0x470, __FUNCTION__);
    return 0;
}

int fm_auto_trace_side_left_on_trace(int cid)
{
    func_free_01F4B708(cid, 0x460, __FUNCTION__);
    return 0;
}

int func_free_01F57238(void)
{
    return 0;
}

float func_free_01F57240(int cid)
{
    return fmCharaSidespeedGet(cid);
}

void func_free_01F57258(void)
{
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F57260);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F573E8);

void func_free_01F57490(void)
{
}

void func_free_01F57498(void)
{
}

int fm_auto_trace_init_driver(int cid, Vec4 *goal, PathState *trace)
{
    int (*step)(int, Vec4 *, PathState *, const char *);
    if (func_free_01F4EFA0(cid))
        return 0;
    step = D_free_01F8A770[trace->init_step];
    if (!step)
        return 0;
    trace->init_step = step(cid, goal, trace, __FUNCTION__);
    return 1;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F57528);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", fm_auto_trace_init_turn);

int func_free_01F57788(int cid, Vec4 *goal, PathState *trace, const char *who)
{
    int delta = angle_delta(fmCharaRotGet(cid), trace->heading);
    if (delta < 0)
        delta = -delta;
    return delta < 0x2AA8 ? 3 : 2;
}

int func_free_01F57800(int cid, PathState *state)
{
    int (*step)(int, PathState *) = D_free_01F8A780[state->exit_step];
    if (!step)
        return 0;
    state->exit_step = step(cid, state);
    return 1;
}

int fm_auto_trace_exit_2_start(int cid, PathState *state)
{
    func_free_01F4BAE0(cid);
    func_free_01F4B708(cid, 0x30, __FUNCTION__);
    return 3;
}

int func_free_01F57890(int cid, PathState *state)
{
    if (func_free_01F4EFA0(cid))
        return 4;
    return func_free_01F4B960(cid) ? 3 : 4;
}

int func_free_01F578E0(int cid, PathState *state)
{
    if (!(state->request.options & 1))
        return fm_auto_trace_exit_2_start(cid, state);
    if (func_free_01F4D128(cid) != state->request.map)
        return fm_auto_trace_exit_2_start(cid, state);
    func_free_01F4BA88(cid, state->request.rot);
    return func_free_01F57970(cid, state);
}

int func_free_01F57970(int cid, PathState *state)
{
    if (func_free_01F4BB28(cid))
        return fm_auto_trace_exit_2_start(cid, state);
    return 1;
}

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F579C8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F57AD0);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F57B40);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F57BE0);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F57CF8);

INCLUDE_ASM("asm/prog/free/nonmatchings/fm3dpath", func_free_01F57EC8);
