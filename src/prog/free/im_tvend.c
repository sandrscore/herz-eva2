#include "common.h"
#include "im.h"
#include "im_trace.h"

void func_free_01F0D5C0(Im *im)
{
    if (im->act == func_00159D20())
        func_free_01F02C38(im, 0, 1, 0, 0);
    if (im->pas == func_00159D20())
        func_free_01F02C38(im, 0, 2, 0, 0);
    func_free_01F0D528(im);
}
