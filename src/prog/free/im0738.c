#include "common.h"
#include "im.h"
#include "im_trace.h"

void func_free_01F18438(Im *im)
{
    func_free_01F4B850(im->act, 0x4000360, "im0738");
    func_free_01F4DDB0(im->act, 0x4000360);
    func_free_01F3C218(im->act);
    func_free_01F31628(im->act, 0);
}
