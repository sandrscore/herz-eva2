/* Standalone HiG scheduler. The original task records keep their game
 * scratch space. Host call frames and saved registers live separately. */
#include "tasks.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <ucontext.h>
#endif

static void desktop_prepare(HHTask *task);
static void desktop_switch(HHTask *from, HHTask *to);

static void task_error(const char *expression)
{
    fprintf(stderr, "HiG task failure in %s\n", expression);
    abort();
}

/* The standalone scheduler has no EE data cache or TaskMan debug page. */
static void FlushCache(int mode) { (void)mode; }
static void func_001376E0(void) {}
static char *func_001BED68(char *dest, const char *src, int size)
{
    return strncpy(dest, src, size);
}

#define HH_ASSERTMSG(e, msg) do { if (!(e)) task_error(#e); } while (0)
#define HH_ASSERTMSG_STMT HH_ASSERTMSG
#define EVA2_DESKTOP_TASKS
/* hhTaskSleep asserts that an unsigned short fits in USHRT_MAX. */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wtype-limits"
#include "../../src/hahig/hhtask.c"
#pragma GCC diagnostic pop

HHTask D_002C3060[HHTASK_NUM], D_002C5C70;
HHTask *D_002C5DA0, *D_002C5DD0, *D_001D838C;
char *D_002C5C60, *D_002C5C64;
int D_002C5DD4;

static _Alignas(16) char game_stacks[HHTASK_NUM * HHTASK_STACK + 0x10000];
static void run_entry(void)
{
    tasknow->entry();
    func_00137630();
    task_error("returned to a finished task");
}

#ifdef _WIN32
static void *fibers[HHTASK_NUM], *idle;
static int owns_idle;

static void WINAPI fiber_entry(void *arg)
{
    if (arg != tasknow)
        task_error("entered wrong fiber");
    run_entry();
}

static void desktop_prepare(HHTask *task)
{
    /* The game recycles slots after a task yields for the last time.
     * Delete the old stack here, once execution is on another fiber. */
    void **fiber = &fibers[task - D_002C3060];
    if (*fiber)
        DeleteFiber(*fiber);
    *fiber = CreateFiberEx(0, 256 * 1024, FIBER_FLAG_FLOAT_SWITCH, fiber_entry, task);
    if (!*fiber)
        task_error("CreateFiberEx");
}
#else
static _Alignas(16) char host_stacks[HHTASK_NUM][256 * 1024];
static ucontext_t contexts[HHTASK_NUM], idle;

static ucontext_t *context_for(HHTask *task)
{
    return task == &D_002C5C70 ? &idle : &contexts[task - D_002C3060];
}

static void desktop_prepare(HHTask *task)
{
    if (getcontext(context_for(task)) != 0)
        task_error("getcontext");
    ucontext_t *ctx = context_for(task);
    ctx->uc_stack.ss_sp = host_stacks[task - D_002C3060];
    ctx->uc_stack.ss_size = sizeof(host_stacks[0]);
    ctx->uc_stack.ss_flags = 0;
    ctx->uc_link = NULL;
    makecontext(ctx, run_entry, 0);
}

#endif

static void desktop_switch(HHTask *from, HHTask *to)
{
    if (from == to)
        return;
#ifdef _WIN32
    SwitchToFiber(to == &D_002C5C70 ? idle : fibers[to - D_002C3060]);
#else
    if (swapcontext(context_for(from), context_for(to)) != 0)
        task_error("swapcontext");
#endif
    if (tasknow != from)
        task_error("resumed wrong task");
    if (from->stktop && *(u_long128 *)from->stktop != STACK_CHK_DATA)
        task_error("game stack sentinel");
}

void desktop_tasks_shutdown(void)
{
    if (tasknow)
        task_error("reset during a frame");
#ifdef _WIN32
    for (int i = 0; i < HHTASK_NUM; i++) {
        if (fibers[i])
            DeleteFiber(fibers[i]);
        fibers[i] = NULL;
    }
    if (owns_idle && !ConvertFiberToThread())
        task_error("ConvertFiberToThread");
    idle = NULL;
    owns_idle = 0;
#endif
    D_002C5C70.next = NULL;
    func_001375A0();
}

void desktop_tasks_init(void)
{
    desktop_tasks_shutdown();
#ifdef _WIN32
    idle = ConvertThreadToFiberEx(NULL, FIBER_FLAG_FLOAT_SWITCH);
    owns_idle = idle != NULL;
    if (!idle) {
        if (GetLastError() != ERROR_ALREADY_FIBER)
            task_error("ConvertThreadToFiberEx");
        idle = GetCurrentFiber();
    }
#endif
    func_00137220(game_stacks);
}
