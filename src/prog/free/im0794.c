#include "common.h"
#include "im.h"
#include "im_trace.h"

void func_free_01F1AE20(Im *im)
{
    func_free_01F052E8(im->act, 0x4000410);
}

void func_free_01F1AE40(Im *im)
{
    func_free_01F1AE20(im);
}
