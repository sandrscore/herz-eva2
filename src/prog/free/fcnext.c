#include "common.h"
#include "im.h"

/* Tells the main game which angel comes next. */
void func_free_01F410F8(int unused)
{
    FreeWork *work = (FreeWork *)func_0015C5C0();

    func_001BD148(work->arg, 0, sizeof(work->arg));
    work->x8 = func_00182938(func_0017AE78() + 1);
    work->xD = 1;
}
