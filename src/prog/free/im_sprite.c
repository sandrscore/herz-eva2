#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Pictures shown by an event script. */

#define THIS_FILE "../im/sprite.c"

void func_free_01F065B0(Im *arg)
{
    int i;

    for (i = 0; i < 4; i++)
        arg->sprite.handle[i] = -1;
}

void func_free_01F065E8(Im *arg)
{
    int i;

    for (i = 0; i < 4; i++)
        if (arg->sprite.handle[i] != -1) {
            func_0014B988(arg->sprite.handle[i]);
            arg->sprite.handle[i] = -1;
        }
}

void func_free_01F06640(Im *arg, int index, const char *name, int x, int y, int prio)
{
    ASSERT_AT(THIS_FILE, 0x48, arg->sprite.handle[index]==-1);
    arg->sprite.handle[index] = func_0014B898(name, x, y, prio);
}

void func_free_01F066D8(Im *arg, int index)
{
    ASSERT_AT(THIS_FILE, 0x5B, arg->sprite.handle[index]!=-1);
    func_0014B988(arg->sprite.handle[index]);
    arg->sprite.handle[index] = -1;
}

void func_free_01F06740(Im *arg, int index)
{
    func_0014B410(arg->sprite.handle[index]);
}

void func_free_01F06760(Im *arg, int index)
{
    func_0014B458(arg->sprite.handle[index]);
}

void func_free_01F06780(Im *arg, int index)
{
    func_0014B738(arg->sprite.handle[index], 48);
}

void func_free_01F067A8(Im *arg, int index)
{
    func_0014B7B8(arg->sprite.handle[index], 48);
}
