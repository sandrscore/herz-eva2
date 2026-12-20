#include "common.h"
#include "fmmap.h"

static inline void reset_unused_objects(void)
{
    func_free_01F60790();
}

void func_free_01F60770(void)
{
    reset_unused_objects();
    return;
}

void func_free_01F60790(void)
{
    signed char used[30];
    int i;
    for (i = 0; i < 30; i++)
        used[i] = 0;
    for (i = PID_BEGIN; i < PID_MAX; i++) {
        unsigned index = func_free_01F4A8F8(12, i) - 66;
        if (index < 30)
            used[index] = 1;
    }
    for (i = 0; i < 30; i++)
        if (!used[i])
            func_free_01F50640(i + 66, 0.0f);
}

void func_free_01F60848(void)
{
}
