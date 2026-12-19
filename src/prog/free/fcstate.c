#include "common.h"
#include "free.h"
#include "shell.h"

/* fcstate.c: the thread that plays each person's events, and what stops it. */
extern int D_free_01FD2170;                 /* everybody is suspended */
extern int D_free_01FD2174;
extern int D_free_01FD2178;
extern int D_free_01FD217C;                 /* initialized */
extern int D_free_01FD2180;                 /* the player is not to be taken into events */

void fcAIStateInit(void)
{
    AIEnv *aienv;
    int i, end;

    D_free_01FD217C = 1;
    for (i = CP_SHINJI; i < CP_MAX; i++) {
        aienv = func_free_01F301E8(i, __FUNCTION__);
        ASSERT_AT("fcstate.c", 48, aienv != NULL);
        aienv->npc = i != func_00159D20();
        aienv->task = NULL;
        aienv->suspended = 1;
        aienv->x11E = 0;
        aienv->playing = 0;
        fc_ai_state_task_start(i);
        func_00152ED8(i);
    }
    D_free_01FD2170 = 0;
    D_free_01FD2174 = 0;
    D_free_01FD2180 = 0;
    func_free_01F31688(0);
    if (D_001D3914 == 5) {
        for (i = CP_SHINJI; i < CP_MAX; i++)
            func_00166BA0(i, 0);
        func_00166BA0(func_00159D20(), 1);
        aienv = func_free_01F301E8(CP_HIKARI, __FUNCTION__);
        aienv->reserve[0].number = 1;
        aienv->reserve[0].who = 0;
        aienv->reserve[0].map = 1;
        aienv->reserve[0].arg = 0;
        aienv->reserves = 1;
    }
    func_free_01F31058(__FUNCTION__);
    GM_NO_SIBCALL(end);
}

static inline void killTask(AIEnv *aienv)
{
    if (aienv->task) {
        hhTaskKill(aienv->task);
        aienv->task = NULL;
        if (aienv->own.busy)
            func_00168978(&aienv->own);
    }
}

void fc_ai_state_task_start(int cid)
{
    char name[32];
    AIEnv *aienv;

    if (PID_OK(cid) && D_free_01FD217C) {
        aienv = func_free_01F301E8(cid, __FUNCTION__);
        aienv->im = NULL;
        func_free_01F31778(cid);
        fmCharaAlphaSet(cid, func_free_01F5F148(4));
        _fmCharaMovePause(__FUNCTION__, cid, 0);
        killTask(aienv);
        if (!aienv->task) {
            aienv->task = hhTaskMake(fcIMFlow, cid == func_00159D20() ? 10 : 15);
            aienv->suspended = 0;
            func_001BD148(&aienv->own, 0, sizeof(Im));
            func_001BE248(name, "FreeAI cid=%d", cid);
            func_00137658(aienv->task, name);
            fc_ai_state_trapwait_system_lock_set(cid, 0);
            fcAIStateTrapWaitEnableSet(cid, 0);
        }
        if (aienv->task)
            func_00137218(aienv->task, cid);
    }
}

void fcAIStateExit(void)
{
    AIEnv *aienv;
    int i;

    D_free_01FD217C = 0;
    for (i = CP_SHINJI; i < CP_MAX; i++) {
        aienv = func_free_01F301E8(i, __FUNCTION__);
        if (aienv->task) {
            hhTaskKill(aienv->task);
            aienv->task = NULL;
            if (aienv->playing) {
                if (aienv->own.busy) {
                    func_free_01F3AF18(&aienv->own);
                    func_00168978(&aienv->own);
                }
                aienv->playing = 0;
            }
        }
    }
    hhTaskTrans();
    D_free_01FD2170 = 0;
}

/* Take a person into the event im: 0 if it worked. */
int fcAIStateTrap(int cid, Im *im)
{
    AIEnv *aienv;

    if (D_free_01FD2180 && cid == func_00159D20())
        return 1;
    aienv = func_free_01F301E8(cid, __FUNCTION__);
    if (aienv->ignore)
        return 1;
    if (fcAIStateTrapped(cid))
        return 1;
    if (fcAIStateTrapWaitUsedCheck(cid))
        return 1;
    fc_ai_state_trapwait_system_lock_set(cid, 1);
    while (fcAIStateTrapWaitEnableGet(cid))
        hhTaskTrans();
    fc_ai_state_trapwait_system_lock_set(cid, 0);
    if (aienv->own.busy)
        func_00168978(&aienv->own);
    __builtin_memcpy(im, &aienv->own, sizeof(Im));
    aienv->im = im;
    if (aienv->task) {
        hhTaskKill(aienv->task);
        aienv->task = NULL;
    }
    fmCharaMoveAbort(cid);
    if (cid == func_00159D20()) {
        func_free_01F74AE8(0);
        func_free_01F755D0(0);
        if (func_free_01F31678()) {
            func_free_01F31668();
            func_001433A8("補間処理入りっぱなしだったので、切りました。\n");
        }
    }
    return 0;
}

int fcAIStateTrapIgnore(int cid, int ignore)
{
    if (PID_OK(cid))
        func_free_01F301E8(cid, __FUNCTION__)->ignore = ignore;
    return 0;
}

int fcAIStateTrapIgnoreGet(int cid)
{
    int ignore = 0;

    if (PID_OK(cid))
        ignore = func_free_01F301E8(cid, __FUNCTION__)->ignore;
    return ignore;
}

int fcAIStateTrapIgnoreCheck(int cid)
{
    int ignore = 1;

    if (PID_OK(cid))
        ignore = func_free_01F301E8(cid, __FUNCTION__)->ignore != 0;
    return ignore;
}

void fcAIStateTrapWaitEnableSet(int cid, int v)
{
    func_free_01F301E8(cid, __FUNCTION__)->waitable = v;
}

int fcAIStateTrapWaitEnableGet(int cid)
{
    return func_free_01F301E8(cid, __FUNCTION__)->waitable;
}

void fc_ai_state_trapwait_system_lock_set(int cid, int v)
{
    func_free_01F301E8(cid, __FUNCTION__)->locked = v;
}

int fcAIStateTrapWaitUsedCheck(int cid)
{
    return func_free_01F301E8(cid, __FUNCTION__)->locked;
}

/* Break into who's event with the event number; does not return if it works. */
int fcAIStateInterrupt(int cid, int who, int event)
{
    Im *im = _fcAIStateIMArgGet(who, __FUNCTION__);

    if (im->trd)
        return 1;
    im->trd = cid;
    im->x52 = event;
    while (1)
        hhTaskTrans();
}

int fcAIStateInterruptAccept(int cid, Im *im)
{
    AIEnv *aienv = func_free_01F301E8(cid, __FUNCTION__);

    aienv->im = im;
    if (aienv->task) {
        fmCharaMoveAbort(cid);
        hhTaskKill(aienv->task);
        aienv->task = NULL;
        if (aienv->own.busy)
            func_00168978(&aienv->own);
    }
    if (im->act != func_00159D20())
        fcAIStateTrapIgnoreOnRestartSet(im->act, 1);
    if (im->pas != func_00159D20())
        fcAIStateTrapIgnoreOnRestartSet(im->pas, 1);
    if (cid != func_00159D20())
        fcAIStateTrapIgnoreOnRestartSet(cid, 1);
    return 0;
}

int fcAIStateRelease(int cid)
{
    AIEnv *aienv;
    int keep;

    if (!PID_OK(cid))
        return 0;
    aienv = func_free_01F301E8(cid, __FUNCTION__);
    if (aienv->im)
        aienv->im = NULL;
    if (!aienv->task)
        fc_ai_state_task_start(cid);
    keep = fcAIStateTrapIgnoreOnRestartGet(cid);
    if (keep)
        fcAIStateTrapIgnore(cid, keep);
    fcAIStateTrapIgnoreOnRestartSet(cid, 0);
    return 0;
}

void fcAIStateSuspend(int cid)
{
    AIEnv *aienv;

    if (PID_OK(cid)) {
        aienv = func_free_01F301E8(cid, __FUNCTION__);
        if (aienv->task) {
            aienv->suspended = 1;
            func_001371E8(aienv->task);
            _fmCharaMovePause(__FUNCTION__, cid, 1);
            GM_NO_SIBCALL(cid);
        }
    }
}

void func_free_01F31058(const char *who)
{
    int i;

    for (i = CP_SHINJI; i < CP_MAX; i++)
        fcAIStateSuspend(i);
    D_free_01FD2170 = 1;
}

void fcAIStateResume(int cid)
{
    AIEnv *aienv = func_free_01F301E8(cid, __FUNCTION__);

    if (aienv->task) {
        aienv->suspended = 0;
        func_00137248(aienv->task);
    }
    _fmCharaMovePause(__FUNCTION__, cid, 0);
    GM_NO_SIBCALL(cid);
}

void func_free_01F31100(void)
{
    int i;

    for (i = CP_SHINJI; i < CP_MAX; i++)
        fcAIStateResume(i);
    D_free_01FD2170 = 0;
}

int fcAIStateSuspendStatusGet(int cid)
{
    int suspended = 1;
    AIEnv *aienv = func_free_01F301E8(cid, __FUNCTION__);

    if (aienv->task)
        suspended = aienv->suspended;
    return suspended;
}

void fcAIStateNextReserve(int cid, int v)
{
    func_free_01F301E8(cid, __FUNCTION__)->next = v;
}

int fcAIStateNextReserveGet(int cid)
{
    return func_free_01F301E8(cid, __FUNCTION__)->next;
}

/* Everybody but the player stops. */
void fcAIStateNPCPauseStart(void)
{
    func_free_01F31058(__FUNCTION__);
    fcAIStateResume(func_00159D20());
    func_free_01F4D088();
    func_free_01F6A9D8();
}

void func_free_01F31218(void)
{
    func_free_01F31100();
    fmCharaMotionPauseEnd();
    func_free_01F6AA28();
}

/* The number of the event a person is in. */
int fcAIStateActionGet(int cid)
{
    int number = 0;
    Im *im = _fcAIStateIMArgGet(cid, __FUNCTION__);

    if (im)
        number = im->number;
    return number;
}

int fcAIStateLastIMGet(int cid)
{
    return func_free_01F301E8(cid, __FUNCTION__)->last;
}

int fcAIStateLastTargetGet(int cid)
{
    return func_free_01F301E8(cid, __FUNCTION__)->target;
}

int func_free_01F312C8(int cid)
{
    return func_free_01F312E8(fcAIStateActionGet(cid));
}

int func_free_01F312E8(int number)
{
    return number >= 2;
}

int fcAIStateTrapped(int cid)
{
    if (func_00166B80(cid) != 1)
        return 1;
    return func_free_01F301E8(cid, __FUNCTION__)->im != NULL;
}

Im *_fcAIStateIMArgGet(int cid, const char *who)
{
    AIEnv *aienv;

    if (who)
        ASSERT_AT("fcstate.c", 804, (cid >= PID_BEGIN) && (cid < PID_MAX));
    aienv = func_free_01F301E8(cid, __FUNCTION__);
    return aienv->im ? aienv->im : &aienv->own;
}

/* Break off the event a person is in. */
int fcAIStateAbort(int cid)
{
    Im was;
    Im *im;
    AIEnv *aienv = func_free_01F301E8(cid, __FUNCTION__);

    im = aienv->im ? aienv->im : &aienv->own;
    was = *im;
    im->xB8 = 1;
    func_001433A8("IMARG: cid %2d IM-%04d onseq %d\n", cid, im->number, im->busy);
    if (im->busy) {
        func_001433A8("fcIMSequenceEnd exec\n");
        func_free_01F3AF18(im);
    }
    fc_ai_state_task_start(was.act);
    fc_ai_state_task_start(was.pas);
    fc_ai_state_task_start(was.x57);
    fc_ai_state_task_start(was.trd);
    if (D_free_01FD2170) {
        fcAIStateSuspend(was.act);
        fcAIStateSuspend(was.pas);
        fcAIStateSuspend(was.x57);
        fcAIStateSuspend(was.trd);
    }
    return 0;
}

void fcAIStateAbortAll(void)
{
    unsigned char own[CP_MAX];
    AIEnv *aienv;
    int i;

    for (i = CP_SHINJI; i < CP_MAX; i++)
        own[i] = func_free_01F301E8(i, __FUNCTION__)->im == NULL;
    for (i = CP_SHINJI; i < CP_MAX; i++) {
        if (own[i])
            fcAIStateAbort(i);
        fmCharaMoveAbort(i);
        aienv = func_free_01F301E8(i, __FUNCTION__);
        if (aienv->task) {
            hhTaskKill(aienv->task);
            aienv->task = NULL;
            fc_ai_state_task_start(i);
        }
    }
}

int fcAIStateModeGet(int cid)
{
    return func_free_01F301E8(cid, __FUNCTION__)->mode;
}

void fcAIStateModeSet(int cid, int v)
{
    func_free_01F301E8(cid, __FUNCTION__)->mode = v;
}

void func_free_01F31658(void)
{
    D_free_01FD2174 = 1;
}

void func_free_01F31668(void)
{
    D_free_01FD2174 = 0;
}

int func_free_01F31678(void)
{
    return D_free_01FD2174;
}

void func_free_01F31688(int off)
{
    D_free_01FD2180 = off;
}

int fcAIStateDebugTaskAlive(int cid)
{
    return func_free_01F301E8(cid, __FUNCTION__)->task != NULL;
}

void fcAIStateDebugPauseStart(void)
{
    D_free_01FD2178 = 1;
    func_free_01F31058(__FUNCTION__);
    func_free_01F4D088();
}

void func_free_01F316F0(void)
{
    fmCharaMotionPauseEnd();
    func_free_01F31100();
    D_free_01FD2178 = 0;
}

void fcAIStateSufUpdateIntervalSet(int cid, int kind, int interval)
{
    AIEnv *aienv;

    if (interval < 0)
        interval = 0;
    aienv = func_free_01F301E8(cid, __FUNCTION__);
    aienv->elapsed[kind] = 0;
    aienv->interval[kind] = interval;
}

void func_free_01F31778(int cid)
{
    func_free_01F40580(cid);
    GM_NO_SIBCALL(cid);
}

int fcAIStatePrevInitalIMGet(int cid)
{
    return func_free_01F301E8(cid, __FUNCTION__)->first;
}

void fcAIStatePrevInitalIMSet(int cid, int v)
{
    func_free_01F301E8(cid, __FUNCTION__)->first = v;
}

int fcAIStatePrevActselMap(int cid)
{
    return func_free_01F301E8(cid, __FUNCTION__)->prevmap;
}

void fcAIStatePrevActselMapSet(int cid, int v)
{
    func_free_01F301E8(cid, __FUNCTION__)->prevmap = v;
}

void fcAIStateDebugTaskRestart(int cid)
{
    killTask(func_free_01F301E8(cid, __FUNCTION__));
    fc_ai_state_task_start(cid);
    GM_NO_SIBCALL(cid);
}

int func_free_01F318B8(void)
{
    return D_free_01FD2170;
}

int fcAIStateNearmissStateGet(int cid)
{
    return func_free_01F301E8(cid, __FUNCTION__)->nearmiss;
}

void fcAIStateNearmissStateSet(int cid, int v)
{
    func_free_01F301E8(cid, __FUNCTION__)->nearmiss = v;
}

int fcAIStateNearmissFlagGet(int cid)
{
    return func_free_01F301E8(cid, __FUNCTION__)->nearflag;
}

void fcAIStateNearmissFlagSet(int cid, int v)
{
    func_free_01F301E8(cid, __FUNCTION__)->nearflag = v;
}

int fcAIStateReentryforbiddenStateGet(int cid)
{
    return func_free_01F301E8(cid, __FUNCTION__)->reentry;
}

void fcAIStateReentryforbiddenStateSet(int cid, int v)
{
    func_free_01F301E8(cid, __FUNCTION__)->reentry = v;
}

void fcAIStateIM0776IntervalSet(int cid, int v)
{
    func_free_01F301E8(cid, __FUNCTION__)->wait776 = v;
}

int fcAIStateIM0776IntervalGet(int cid)
{
    return func_free_01F301E8(cid, __FUNCTION__)->wait776;
}

void fcAIStateIM0777IntervalSet(int cid, int v)
{
    func_free_01F301E8(cid, __FUNCTION__)->wait777 = v;
}

int fcAIStateIM0777IntervalGet(int cid)
{
    return func_free_01F301E8(cid, __FUNCTION__)->wait777;
}

int func_free_01F31A80(void)
{
    return fcAIStateActionGet(func_00159D20()) == 599;
}

int fcAIStateTrapIgnoreOnRestartGet(int cid)
{
    int keep = 0;

    if (PID_OK(cid))
        keep = func_free_01F301E8(cid, __FUNCTION__)->keep;
    return keep;
}

void fcAIStateTrapIgnoreOnRestartSet(int cid, int keep)
{
    if (PID_OK(cid))
        func_free_01F301E8(cid, __FUNCTION__)->keep = keep;
}
