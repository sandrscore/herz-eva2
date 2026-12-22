#define EVA2_NO_HEADER_STRINGS
#include "common.h"
#include "fmmap.h"

/* The task runs once a frame. The waiting character also runs the steps
 * that can suspend the task during a map change. */
enum {
    MOVE_START, MOVE_ORDER, MOVE_UPDATE, MOVE_CHECK, MOVE_CHANGE, MOVE_WAIT, MOVE_DONE
};

typedef int (*MoveStep)(int cid);
extern CharaOps D_free_01F88E40[7];
extern int D_free_01F89160[];
extern MoveStep D_free_01F89180[];
extern HHTask *D_001D838C;

typedef struct MovePath {
    char pad0[0x850];
    HHObject *object;
} MovePath;

int func_free_01F4C2B8(int cid)
{
    int type = func_free_01F42B48(func_free_01F4D128(cid));
    int mode = D_free_01F89160[type];
    if (!mode)
        mode = func_free_01F4EFA0(cid) != 0;
    return mode;
}

CharaOps *func_free_01F4C308(int cid)
{
    return &D_free_01F88E40[func_free_01F4C2B8(cid)];
}

int func_free_01F4C340(int cid, MovePlan *plan)
{
    int result = fmCharaMoveAuto(cid, plan);
    if (!result)
        result = fmCharaMoveSync(cid) != 0;
    return result;
}

int fmCharaMoveAuto(int cid, MovePlan *plan)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    env->moving = 1;
    env->result = 0;
    env->paused = 0;
    env->move.plan = *plan;
    env->move.flags = 5;
    env->move.state = MOVE_START;
    env->move.gateway = -1;
    _fmCharaMovePause(__FUNCTION__, cid, 0);
    return 0;
}

void fmCharaMoveLastcellClear(int cid)
{
    if (cid >= PID_BEGIN && cid < PID_MAX)
        func_free_01F30240(cid, __FUNCTION__)->last_cell = -1;
}

int func_free_01F4C468(int cid, void *pos)
{
    func_free_01F4C600(cid, pos);
    fmCharaMoveSync(cid);
    return 0;
}

int func_free_01F4C498(int cid, int map, void *pos, int mode)
{
    func_free_01F4C4C8(cid, map, pos, mode);
    fmCharaMoveSync(cid);
    return 0;
}

int func_free_01F4C4C8(int cid, int map, void *pos, int mode)
{
    return func_free_01F4C530(cid, map, pos, 0, mode, 0);
}

int func_free_01F4C4E8(int cid, int map, void *pos, int rot, int mode)
{
    func_free_01F4C518(cid, map, pos, rot, mode);
    fmCharaMoveSync(cid);
    return 0;
}

int func_free_01F4C518(int cid, int map, void *pos, int rot, int mode)
{
    return func_free_01F4C530(cid, map, pos, rot, mode, 1);
}

int func_free_01F4C530(int cid, int map, void *pos, int rot, int mode, int flags)
{
    MovePlan plan;
    if (cid < PID_BEGIN || cid >= PID_MAX)
        return -1;
    func_001BD148(&plan, 0, sizeof(plan));
    plan.kind = MOVE_SPOT;
    plan.map = map;
    plan.x8 = 0;
    *(GimmickPos *)&plan.pos = *(GimmickPos *)pos;
    plan.x4 = mode;
    plan.flags = flags;
    plan.rot = rot;
    fmCharaMoveAuto(cid, &plan);
    return 0;
}

int func_free_01F4C600(int cid, void *pos)
{
    signed char maps[32];
    int i, n, cell;
    GimmickPos *dst = pos;
    n = func_free_01F58FD0(func_free_01F4D128(cid), maps, 32);
    for (i = 0; i < n; i++) {
        if (func_free_01F42B48(maps[i]) == 1) {
            func_001433A8("マップ %d をチェックします。\n", maps[i]);
            cell = func_free_01F6C938(maps[i], pos);
            func_001433A8("セル番号 %d\n", cell);
            if (cell >= 0) {
                func_free_01F4C4C8(cid, maps[i], pos, 0);
                return 0;
            }
        }
    }
    func_001433A8("マップを特定できませんでした。cid=%d dst=<%f, %f> action=%d\n",
                  cid, dst->x, dst->z, fcAIStateActionGet(cid));
    func_001051D0("fmchmove.c", 269, "0");
    return 0;
}

int fmCharaMoveDestMapGet(int cid)
{
    int map;
    if (!fmCharaMoveCheck(cid))
        return -1;
    map = func_free_01F30240(cid, __FUNCTION__)->move.plan.map;
    if (!map)
        map = func_free_01F4D128(cid);
    return map;
}

void _fmCharaMovePause(const char *who, int cid, int paused)
{
    func_free_01F30240(cid, __FUNCTION__)->paused = paused;
}

unsigned char fmCharaMovePauseState(int cid)
{
    return func_free_01F30240(cid, __FUNCTION__)->paused;
}

void fmCharaMoveAbort(int cid)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    MovePath *path;
    env->moving = 0;
    env->in_motion = 0;
    env->xE60 = 0;
    path = frShellGeomPathenvGet(cid);
    if (path->object) {
        hhObjectDestroy(path->object);
        path->object = NULL;
    }
}

int fmCharaMoveSync(int cid)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    int from, to;
    while (from = func_free_01F4D128(cid), fmCharaMoveCheck(cid)) {
        if (func_free_01F4C2B8(cid) == 5 && env->move.state == MOVE_ORDER)
            fm_chara_automove_task_level(cid);
        if (env->move.state == MOVE_START || env->move.state == MOVE_CHANGE)
            fm_chara_automove_task_level(cid);
        hhTaskTrans();
        if (cid == func_00159D20()) {
            to = func_free_01F4D128(cid);
            if (to != from)
                fm_chara_player_map_switch(cid, to, from, 1);
        }
    }
    return func_free_01F30240(cid, __FUNCTION__)->result;
}

void fm_chara_automove_task_level(int cid)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    int state = env->move.state;
    env->move.state = MOVE_WAIT;
    env->move.state = D_free_01F89180[state](cid);
}

void fm_chara_move_update(HHObject *self, void *work)
{
    int cid;
    if (!func_free_01F43998()) {
        for (cid = PID_BEGIN; cid < PID_MAX; cid++) {
            GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
            if (env->moving && !env->paused)
                fm_chara_automove_update_by_chara(cid);
        }
    }
}

void fm_chara_automove_update_by_chara(int cid)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    MoveStep step = D_free_01F89180[env->move.state];
    if (!step) {
        env->moving = 0;
        env->result = 0;
        return;
    }
    env->move.state = step(cid);
}

int func_free_01F4CAE0(int cid)
{
    if (D_001D838C && func_free_01F4D128(cid) == 21 && cid != func_00159D20() && fcAIStateActionGet(cid) == 1) {
        int ignore = fcAIStateTrapIgnoreCheck(cid);
        func_free_01F401D8(cid);
        fcAIStateTrapIgnore(cid, ignore);
    }
    return fm_chara_automove_inmaporder(cid);
}

int fm_chara_automove_inmaporder(int cid)
{
    CharaOps *ops = func_free_01F4C308(cid);
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    AutoMove *move = &env->move;
    int flags = move->flags;
    if (move->plan.map == func_free_01F4D128(cid)) {
        flags |= 2;
        flags &= ~4;
    }
    move->gateway = ops->move(cid, &move->plan, (move->plan.flags & 2) ? flags | 32 : flags);
    move->flags &= ~1;
    move->flags &= ~16;
    move->flags &= ~4;
    return fm_chara_automove_inmapproc(cid);
}

int fm_chara_automove_inmapproc(int cid)
{
    CharaOps *ops = func_free_01F4C308(cid);
    if (ops->update)
        ops->update(cid);
    return func_free_01F30240(cid, __FUNCTION__)->in_motion ? MOVE_UPDATE : MOVE_CHECK;
}

int fm_chara_automove_endcheck(int cid)
{
    GeomEnv *env = func_free_01F30240(cid, __FUNCTION__);
    if (env->failure) {
        env->result = env->failure;
        return MOVE_DONE;
    }
    if (env->move.gateway < 0) {
        env->result = 1;
        return MOVE_DONE;
    }
    if (!env->move.gateway)
        return MOVE_DONE;
    return MOVE_CHANGE;
}

int fm_chara_automove_mapchange(int cid)
{
    int ignore = fcAIStateTrapIgnoreCheck(cid);
    GeomEnv *env;
    int to, from, old_type, new_type;
    fcAIStateTrapIgnore(cid, -1);
    env = func_free_01F30240(cid, __FUNCTION__);
    from = func_free_01F4D128(cid);
    to = env->move.gateway;
    if (func_free_01F43E30(cid, to))
        return MOVE_DONE;
    func_free_01F4B648(cid, to, from);
    old_type = func_free_01F42B48(from);
    new_type = func_free_01F42B48(to);
    if (old_type != 1 && new_type == 1) {
        frShellGeomPathenvGet(cid);
        env->move.flags |= 16;
        func_free_01F55CF0(cid, from, to);
        fcAIStateReentryforbiddenStateSet(cid, 20);
    }
    fcAIStateTrapIgnore(cid, ignore);
    return MOVE_START;
}

int func_free_01F4CE10(void)
{
    return MOVE_WAIT;
}

unsigned char fmCharaMoveCheck(int cid)
{
    if (cid < PID_BEGIN || cid >= PID_MAX)
        return 0;
    return func_free_01F30240(cid, __FUNCTION__)->moving;
}
