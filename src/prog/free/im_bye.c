#include "common.h"
#include "im.h"
#include "im_trace.h"

void func_free_01F0D798(Im *im)
{
    int act = im->act;
    int pas = im->pas;

    func_free_01F02C38(im, act, 1, act, pas);
    if (act == func_00159D20())
        func_free_01F02C38(im, 0, 2, 0, 0);
    if (pas == func_00159D20())
        func_free_01F02C38(im, 0, 3, 0, 0);
}

void func_free_01F0D848(Im *im)
{
    func_free_01F0D798(im);
}
