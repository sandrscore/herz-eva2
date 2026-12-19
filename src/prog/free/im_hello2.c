#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Answering a greeting. */

int func_free_01F18A20(Im *im)
{
    int act = im->act;
    int pas = im->pas;

    if (func_001599E8(act) < 10)
        return 8;
    if (func_00159880(act) < 10)
        return 9;
    if (func_00159970(act) < 10)
        return 10;
    if (!func_free_01F188D8(pas, func_00159538(pas)))
        return 1;
    switch (im->greet) {
    case 2:
        return 2;
    case 3:
        return func_free_01F18920() + 3;
    default:
        return 0;
    }
}

void func_free_01F18AF0(Im *im)
{
    func_free_01F03910(im, "$0", func_free_01F18A20(im));
}
