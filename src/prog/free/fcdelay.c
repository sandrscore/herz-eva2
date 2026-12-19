#include "common.h"
#include "im.h"

/* Things to do when the running event is over. */
#define DELAY_MAX 16
#define DELAY_ASSERT(line, e) ((e) ? (void)0 : func_001051D0("fcdelay.c", line, #e))

typedef struct Delay {
    void (*func)(void);
    int prio;                       /* 0 first, up to 2 */
} Delay;

typedef struct DelayWork {
    int init;
    Delay item[DELAY_MAX];
    Delay *used[DELAY_MAX];         /* +0x84 */
} DelayWork;

extern DelayWork D_free_01FD3460;
#define my D_free_01FD3460

int func_free_01F40940(void)
{
    int i;

    for (i = 0; i < DELAY_MAX; i++) {
        if (my.used[i] == 0)
            return i;
    }
    return -1;
}

int func_free_01F40988(void (*func)(void))
{
    int i;

    for (i = 0; i < DELAY_MAX; i++) {
        if (my.used[i] && my.used[i]->func == func)
            return i;
    }
    return -1;
}

void func_free_01F409D8(void)
{
    func_001BD148(&my, 0, sizeof(my));
    my.init = 1;
}

void func_free_01F40A18(void)
{
    func_001BD148(&my, 0, sizeof(my));
}

void func_free_01F40A40(void (*func)(void), int prio)
{
    int i;

    DELAY_ASSERT(144, my.init==1);
    if (func_00181C08(2))
        return;
    i = func_free_01F40988(func);
    if (i != -1)
        return;
    i = func_free_01F40940();
    if (i == -1)
        return;
    my.used[i] = &my.item[i];
    my.used[i]->func = func;
    my.used[i]->prio = prio;
}

/* Does them; returns how many there were. */
int func_free_01F40AF8(void)
{
    int i, prio;
    int count;

    DELAY_ASSERT(189, my.init==1);
    count = 0;
    for (prio = 0; prio < 3; prio++) {
        for (i = 0; i < DELAY_MAX; i++) {
            if (my.used[i] && my.used[i]->prio == prio) {
                my.used[i]->func();
                my.used[i] = 0;
                count++;
            }
        }
    }
    return count;
}

void func_free_01F40BC0(void)
{
    func_free_01F409D8();
}
