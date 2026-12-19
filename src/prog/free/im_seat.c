#include "common.h"
#include "im.h"
#include "im_trace.h"

void func_free_01F13348(Im *im)
{
    func_free_01F3BFE8(im->act, im->number);
    func_free_01F3C6B8(im->act);
    func_free_01F052E8(im->act, 0x1D0);
    func_free_01F02C38(im, im->act, 1, im->act, 0);
    func_free_01F03BB0(im);
    func_free_01F3C218(im->act);
}
