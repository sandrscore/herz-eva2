#include "common.h"
#include "im.h"
#include "shell.h"

/* fcimfunc.c: events 0 (choose the next one) and 1 (go somewhere). */
#define interrupt trd

/* An event to be played. */
struct ImArgs {
    int act, pas, number;
};

static int D_free_01F82D08 = 2;

int func_free_01F39F78(Im *imarg, ImArgs *args);
void func_free_01F3A118(Im *im);
void func_free_01F3A168(Im *im);
void fc_im_normal_move_mode_npc_plan(Im *im, MovePlan *plan);
int func_free_01F3A318(Im *im, MovePlan *plan);
int func_free_01F3A388(Im *im, MovePlan *plan);
int func_free_01F3A3E0(Im *im, MovePlan *plan);
int func_free_01F3A788(Im *im, MovePlan *plan);
int func_free_01F3A810(Im *im, MovePlan *plan);
int func_free_01F3A8B0(int cid, int map);
void func_free_01F3A990(Im *im);
void func_free_01F3A9C8(Im *im);

void func_free_01F39F30(Im *im)
{
    ImArgs args;

    if (!func_free_01F39F78(im, &args))
        fcIMFlowExec(args.act, args.pas, args.number);
    im->number = -1;
}

/* Chooses the next event. Returns 1 when there is none to play now. */
int func_free_01F39F78(Im *imarg, ImArgs *args)
{
    int (*choose)(int cid) = func_free_01F34B30;
    int cid = imarg->act;
    int ret;

    if (func_free_01F39AB8() && cid == func_00159D20())
        choose = fcAIPlayerActsel;
    hhTaskTrans();
    ret = choose(cid);
    args->act = imarg->act;
    args->pas = imarg->pas;
    args->number = imarg->number;
    imarg->number = 0;
    if (ret) {
        args->number = -1;
        return 1;
    }
    if (args->number == -1)
        return 1;
    if (func_free_01F31E88(args->number)) {
        fcAIStateInterrupt(cid, imarg->pas, args->number);
        imarg->number = -1;
        return 1;
    }
    if (imarg->pas) {
        ret = fcAIStateTrap(imarg->pas, imarg);
        if (ret) {
            func_001433A8("%d に対してのトラップが失敗しました。\n", imarg->pas);
            ASSERT_AT("fcimfunc.c", 127, imarg->interrupt == PID_None);
        }
    }
    return ret;
}

void func_free_01F3A0B8(Im *im)
{
    if (func_free_01F39AB8() && im->act == func_00159D20())
        func_free_01F3A118(im);
    else
        func_free_01F3A168(im);
    hhTaskTrans();
}

/* The player walks. */
void func_free_01F3A118(Im *im)
{
    int end;

    fcAIStateTrapIgnore(im->act, 2);
    fmCharaManualMove(im->act);
    fcIMFlowExec(im->act, 0, im->go.next);
    GM_NO_SIBCALL(end);
}

void func_free_01F3A168(Im *im)
{
    MovePlan plan;

    func_001BD148(&plan, 0, sizeof(plan));
    fc_im_normal_move_mode_npc_plan(im, &plan);
    func_free_01F3A318(im, &plan);
}

void fc_im_normal_move_mode_npc_plan(Im *im, MovePlan *plan)
{
    AIEnv *aienv;
    int fail = 1;

    if (im->go.arg)
        fail = func_free_01F3A3E0(im, plan);
    aienv = func_free_01F301E8(im->act, __FUNCTION__);
    if (im->go.flags & 2) {
        *plan = aienv->plan;
        if (plan->map == 0)
            fail = 1;
    }
    if (fail)
        func_free_01F3A388(im, plan);
    func_free_01F3A788(im, plan);
    func_free_01F3A810(im, plan);
    if (func_free_01F44038(im->act, plan->map)) {
        plan->kind = MOVE_MAP;
        plan->x4 = 1;
        plan->x8 = 0;
        plan->map = func_free_01F4D128(im->act);
        plan->x10 = 0;
        plan->count = 0;
    }
    aienv->plan = *plan;
}

int func_free_01F3A318(Im *im, MovePlan *plan)
{
    Vec4 pos;

    plan->flags |= 2;
    fcAIStateTrapIgnore(im->act, 0);
    func_free_01F4C340(im->act, plan);
    fcAIStateTrapIgnore(im->act, -1);
    func_free_01F4D128(im->act);
    fmCharaPosGet(im->act, &pos);
}

/* Just to the map. */
int func_free_01F3A388(Im *im, MovePlan *plan)
{
    plan->kind = MOVE_MAP;
    plan->map = im->go.map;
    plan->x4 = 1;
    plan->x8 = 0;
    plan->x10 = 0;
    plan->count = 0;
    if (plan->map == 0)
        plan->map = func_free_01F4D128(im->act);
    return 0;
}

static inline unsigned char isUsed(GimmickSpot *spot)
{
    return spot->attr & 1;
}

/* To a thing of the kind asked for: one nearby, or else any. Returns 1 when there is none. */
int func_free_01F3A3E0(Im *im, MovePlan *plan)
{
    Gimmick *list[32];
    GimmickSpot *spots[32];
    Vec4 pos, to, d;
    Gimmick *gim;
    GimmickSpot *spot;
    int map = im->go.map;
    int i, n, count, total, here, near;

    if (im->go.flags & 1) {
        spot = func_free_01F70500(im->go.arg);
        if (!spot)
            return 1;
    } else {
        n = func_free_01F6FCA0(im->go.arg, im->act, list, 32);
        if (n == 0)
            return 1;
        gim = NULL;
        spot = NULL;
        total = 0;
        here = func_free_01F4D128(im->act);
        for (i = 0; i < n; i++) {
            count = func_free_01F70268(list[i], spots, 32);
            if (count > 0 && func_free_01F42CC0(list[i]->map, im->act) == 1) {
                if (im->go.arg == 0xEF)
                    near = func_free_01F3A8B0(im->act, list[i]->map);
                else
                    near = func_free_01F42B60(list[i]->map) == func_free_01F42B60(here);
                if (near) {
                    gim = list[i];
                    spot = spots[func_0010CC00(count)];
                    break;
                }
                total += count;
                if (func_0010CC00(total) < count) {
                    gim = list[i];
                    spot = spots[func_0010CC00(count)];
                }
            }
        }
        if (!gim || !spot)
            return 1;
        map = gim->map;
    }
    fmCharaPosGet(im->act, &pos);
    to.x = spot->pos[im->act].x / 100.0f;
    to.y = 0.0f;
    to.z = spot->pos[im->act].z / 100.0f;
    d.x = pos.x - to.x;
    d.y = pos.y - to.y;
    d.z = pos.z - to.z;
    if (sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) < 0.05f)
        return 1;
    plan->kind = MOVE_SPOT;
    plan->x4 = 1;
    plan->map = map;
    plan->pos = to;
    plan->x8 = 0;
    plan->count = spot->count;
    if (isUsed(spot)) {
        plan->flags |= 1;
        plan->gimmick = spot->number;
    }
    for (i = 0; i < spot->count; i++) {
        plan->path[i].x = spot->path[i].x / 100.0f;
        plan->path[i].z = spot->path[i].z / 100.0f;
    }
    return 0;
}

/* Nobody goes to a closed map. */
int func_free_01F3A788(Im *im, MovePlan *plan)
{
    if (plan->map == func_001586E0(im->act))
        return 0;
    if (plan->map == D_free_01F82D08)
        return 0;
    if (!func_free_01F42C10(plan->map))
        return 0;
    if (func_free_01F42C30(plan->map))
        return 0;
    plan->map = func_free_01F4D128(im->act);
    func_free_01F3A388(im, plan);
    return 0;
}

/* Nor stays on one. */
int func_free_01F3A810(Im *im, MovePlan *plan)
{
    int map;

    if (plan->map == func_001586E0(im->act) || plan->map == D_free_01F82D08)
        return 0;
    map = func_free_01F4D128(im->act);
    if (!func_free_01F42C10(map))
        return 0;
    if (func_free_01F42C30(map))
        return 0;
    plan->map = func_free_01F43B98(map, map);
    func_free_01F3A388(im, plan);
    return 0;
}

/* Where each person sits at headquarters. */
int func_free_01F3A8B0(int cid, int map)
{
    int ret = 0;

    switch (cid) {
    case CP_SHINJI:
        if (map == 12)
            ret = 1;
        break;
    case CP_ASUKA:
        if (map == 12)
            ret = 1;
        break;
    case CP_REI:
        if (map == 12)
            ret = 1;
        break;
    case CP_MISATO:
        if (map == 10)
            ret = 1;
        break;
    case CP_GENDO:
        if (map == 8)
            ret = 1;
        break;
    case CP_FUYUTSUKI:
        if (map == 8)
            ret = 1;
        break;
    case CP_RITSUKO:
        if (map == 12)
            ret = 1;
        break;
    case CP_MAYA:
    case CP_HYUGA:
    case CP_AOBA:
        if (map == 9)
            ret = 1;
        break;
    case CP_KAJI:
        if (map == 12)
            ret = 1;
        break;
    }
    return ret;
}

/* After sitting down. */
void func_free_01F3A940(Im *im)
{
    if (im->act == func_00159D20()) {
        func_free_01F3A990(im);
        return;
    }
    func_free_01F3A9C8(im);
}

void func_free_01F3A990(Im *im)
{
    fcAIStateTrapIgnore(im->act, -1);
    fcIMFlowExec(im->act, 0, 0);
}

/* The others stay seated until they choose something else. */
void func_free_01F3A9C8(Im *im)
{
    ImArgs args;
    int seated;

    if (im->number == 208) {
        fcAIStateTrapIgnore(im->act, 0);
        func_free_01F3B170(im, 5);
        fcAIStateTrapIgnore(im->act, -1);
    }
    while (1) {
        hhTaskTrans();
        func_001433A8("[%d] 座り時起点選択\n", im->act);
        if (func_free_01F39F78(im, &args))
            continue;
        seated = 0;
        switch (args.number) {
        case 0:
        case 208:
        case 214:
        case 240:
            seated = 1;
            break;
        }
        if (!seated)
            break;
    }
    fcIMFlowExec(args.act, args.pas, args.number);
}
