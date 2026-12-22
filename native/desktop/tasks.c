/* Game side: the HiG scheduler on PC stacks. The original task records keep their
 * game scratch space. Call frames and saved registers live in platform.c.
 * With EVA2_GAME the unit is the original one, otherwise only its scheduler. */
#include "tasks.h"
#include <stddef.h>

static void desktop_prepare(HHTask *task);
static void desktop_switch(HHTask *from, HHTask *to);

#define task_error(what) platform_fail(__FILE__, __LINE__, what)

#ifdef EVA2_GAME
#define EVA2_DESKTOP_TASKS
#include "../../src/hahig/hhtask.c"
#else
/* The standalone scheduler has no EE data cache or TaskMan debug page. */
static void FlushCache(int mode) { (void)mode; }
static void func_001376E0(void) {}

#define HH_ASSERTMSG(e, msg) do { if (!(e)) task_error(#e); } while (0)
#define HH_ASSERTMSG_STMT HH_ASSERTMSG
#define EVA2_DESKTOP_TASKS
#define EVA2_TASKS_ONLY
/* hhTaskSleep asserts that an unsigned short fits in USHRT_MAX. */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wtype-limits"
#include "../../src/hahig/hhtask.c"
#pragma GCC diagnostic pop
_Static_assert(__builtin_offsetof(HHTask, next) == 0x130 && sizeof(HHTask) == 0x160, "task record");

HHTask D_002C3060[HHTASK_NUM], D_002C5C70;
HHTask *D_002C5DA0, *D_002C5DD0, *D_001D838C;
char *D_002C5C60, *D_002C5C64;
int D_002C5DD4;
#endif

#ifndef EVA2_GAME
static _Alignas(16) char game_stacks[HHTASK_NUM * HHTASK_STACK + 0x10000];
#endif
static void run_entry(void)
{
    tasknow->entry();
    func_00137630();
    task_error("returned to a finished task");
}

/* Context 0 is the main loop, which runs the idle task. */
static int context_for(HHTask *task)
{
    return task == &D_002C5C70 ? 0 : task - D_002C3060 + 1;
}

static void desktop_prepare(HHTask *task)
{
    platform_context_make(context_for(task), run_entry);
}

static void desktop_switch(HHTask *from, HHTask *to)
{
    if (from == to)
        return;
    platform_context_switch(context_for(from), context_for(to));
    if (tasknow != from)
        task_error("resumed wrong task");
    if (from->stktop && *(u_long128 *)from->stktop != STACK_CHK_DATA)
        task_error("game stack sentinel");
}

#ifndef EVA2_GAME
void desktop_tasks_shutdown(void)
{
    if (tasknow)
        task_error("reset during a frame");
    D_002C5C70.next = NULL;
    func_001375A0();
}

void desktop_tasks_init(void)
{
    desktop_tasks_shutdown();
    func_00137220(game_stacks);
}
#endif
