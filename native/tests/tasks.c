#include "tasks.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static char events[64];
static unsigned used;
static HHTask *first, *second;

static void record(char event)
{
    assert(used + 1 < sizeof(events));
    events[used++] = event;
    events[used] = 0;
}

static void yield_nested(int *local)
{
    hhTaskTrans();
    *local += 5;
}

static CROSS void early(void)
{
    int local = 37;
    record('A');
    yield_nested(&local);
    assert(local == 42);
    record('a');
    hhTaskSleep(2);
    record('!');
    func_00137630();
    assert(0);
}

static CROSS void peer(void)
{
    record('B');
    hhTaskSleep(1);
    record('b');
}

static CROSS void late(void)
{
    record('C');
    func_001371E8(second);
    hhTaskTrans();
    record('c');
}

static int calls;
static CROSS void once(void) { calls++; }
static CROSS void cancelled(void)
{
    hhTaskTrans();
    assert(0);
}

/* Exercise the game's controller wait with a scripted device state. */
extern CROSS int func_0015C5D0(void);
static int pad_state, pad_result, polls;
CROSS int func_00106408(void) { polls++; return pad_state; }
CROSS int func_00106418(void) { return 1; }

static CROSS void check_pad(void)
{
    pad_result = func_0015C5D0();
}

static CROSS void spawn_check(void)
{
    hhTaskMake(check_pad, 2);
    hhTaskTrans();
    pad_state = 6;
}

static void test_controller_wait(void)
{
    pad_result = -1;
    pad_state = 1;
    hhTaskMake(spawn_check, 1);
    func_00137250();
    assert(pad_result == -1 && polls == 1 && func_00137078() == 2);
    func_00137250();
    assert(pad_result == 1 && polls == 2 && func_00137078() == 0);

    pad_result = -1;
    pad_state = 1;
    polls = 0;
    hhTaskMake(check_pad, 2);
    for (int frame = 0; frame < 60; frame++) {
        func_00137250();
        assert(pad_result == -1);
    }
    func_00137250();
    assert(pad_result == 0 && polls == 61 && func_00137078() == 0);
}

int main(int argc, char **argv)
{
    desktop_tasks_init();
    func_00137250();
    assert(func_00137078() == 0);

    hhTaskMake(late, 65535);
    first = hhTaskMake(early, 0);
    second = func_00137290(peer, 0);
    char *top = func_00137680(second);
    assert(func_00137608(second, 17) == top);
    assert(func_00137680(second) == top - 32);
    func_00137218(first, 99);
    func_00137250();
    assert(!strcmp(events, "ABC"));
    assert(func_00137600(first) == 99);
    func_00137250();
    assert(!strcmp(events, "ABCac"));
    func_00137248(second);
    func_00137250();
    assert(!strcmp(events, "ABCacb"));
    func_00137250();
    assert(!strcmp(events, "ABCacb!"));
    assert(func_00137078() == 0);

    HHTask *old = hhTaskMake(cancelled, 5);
    func_00137250();
    hhTaskKill(old);
    assert(hhTaskMake(once, 5) == old);
    func_00137250();
    assert(calls == 1);

    hhTaskMake(cancelled, 1);
    desktop_tasks_init();
    for (int pass = 0; pass < 100; pass++) {
        for (int i = 0; i < 32; i++)
            hhTaskMake(once, i % 4);
        assert(func_00137078() == 32);
        func_00137250();
        assert(func_00137078() == 0);
    }
    assert(calls == 3201);
    test_controller_wait();
    desktop_tasks_shutdown();
    puts("Standalone HiG task tests passed");
    return 0;
}
