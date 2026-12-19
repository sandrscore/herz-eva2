#include "common.h"
#include "im.h"

/* Waits; a button skips them while the flag is clear. */

extern int D_free_01FB6028;                         /* someone else ended the wait */

void func_free_01F02078(Im *im)
{
    D_free_01FB6028 = 0;
}

void func_free_01F02088(Im *im)
{
    D_free_01FB6028 = 0;
}

void func_free_01F02098(Im *im, int frames)
{
    if (im->kind)
        hhTaskSleep(frames);
}

void func_free_01F020D0(void)
{
    D_free_01FB6028 = 0;
}

void func_free_01F020E0(void)
{
    D_free_01FB6028 = 1;
}

void func_free_01F020F0(void)
{
    while (D_free_01FB6028 == 0) {
        hhTaskTrans();
        if (D_00215804 & 0x6F)
            break;
    }
}
