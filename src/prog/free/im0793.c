#include "common.h"
#include "im.h"
#include "im_trace.h"

void func_free_01F1ADC8(Im *im)
{
    int pas = im->pas;

    func_free_01F02C38(im, 0, 1, 0, 0);
    func_free_01F01F80(im);
    func_free_01F052E8(pas, 0x4000410);
}
