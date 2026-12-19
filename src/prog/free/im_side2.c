#include "common.h"
#include "im.h"
#include "im_trace.h"

/* The third person talks to the second. */

int func_free_01F1DD70(int cid, int other)
{
    int v = func_00152C08(cid, other) + func_00152C78(cid, other);

    if (v >= 1500)
        return 0;
    if (v > -1500)
        return 1;
    return 2;
}

void func_free_01F1DDD8(Im *im)
{
    int trd = im->trd;
    int pas = im->pas;
    int act = im->act;

    func_free_01F02430(trd, pas);
    func_free_01F02C38(im, trd, func_free_01F1DD70(trd, pas) + 3, trd, pas);
    if (pas == func_00159D20())
        func_free_01F02C38(im, 0, 1, 0, 0);
    func_free_01F02430(pas, trd);
    func_free_01F02C38(im, pas, func_free_01F1DD70(pas, trd) + 6, pas, trd);
    if (act == func_00159D20())
        func_free_01F02C38(im, 0, 2, 0, 0);
}
