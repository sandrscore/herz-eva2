#include "common.h"
#include "im.h"
#include "im_trace.h"

/* The opening messages every conversation sends. */

void func_free_01F067D0(Im *im)
{
    func_free_01F02C38(im, im->act, 1, im->act, im->pas);
    func_free_01F02C38(im, im->act, 2, im->act, 0);
    func_free_01F02C38(im, 0, 3, 0, 0);
    func_free_01F02C38(im, 0, 3, im->act, im->pas);
}
