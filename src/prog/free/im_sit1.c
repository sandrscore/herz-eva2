#include "common.h"
#include "im.h"
#include "im_trace.h"

void func_free_01F183F0(Im *im)
{
    func_free_01F31628(im->act, 1);
    func_free_01F3BFE8(im->act, im->number);
    func_free_01F3C6B8(im->act);
    func_free_01F052E8(im->act, 0x360);
}
