#include "common.h"
#include "im.h"
#include "im_trace.h"

/* The third person talks to the first. */

int func_free_01F1DBF8(int cid, int other)
{
    int v = func_00152C08(cid, other) + func_00152C78(cid, other);

    if (v >= 1500)
        return 0;
    if (v > -1500)
        return 1;
    return 2;
}

void func_free_01F1DC60(Im *im)
{
    int trd = im->trd;
    int act = im->act;
    int pas = im->pas;

    func_free_01F02430(trd, act);
    func_free_01F02C38(im, trd, func_free_01F1DBF8(trd, act) + 2, trd, act);
    if (act == func_00159D20())
        func_free_01F02C38(im, 0, 1, 0, 0);
    func_free_01F02430(act, trd);
    func_free_01F02C38(im, act, func_free_01F1DBF8(act, trd) + 5, act, trd);
    if (pas == func_00159D20())
        func_free_01F02C38(im, 0, 8, 0, 0);
}
