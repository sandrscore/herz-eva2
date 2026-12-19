#include "common.h"
#include "im.h"
#include "im_trace.h"

void func_free_01F10EE8(Im *im)
{
    func_free_01F052E8(im->pas, 0x3000340);
}

void func_free_01F10F08(Im *im)
{
    func_free_01F038E8(im, 0);
    func_free_01F052E8(im->act, 0x2000340);
    fcAIStateNextReserve(im->act, 0x1E4);
}

void func_free_01F10F48(Im *im)
{
    func_free_01F038E8(im, 0);
    func_free_01F052E8(im->act, 0x2000340);
    fcAIStateNextReserve(im->act, 0x1E4);
}

void func_free_01F10F88(Im *im)
{
    func_free_01F052E8(im->act, 0x1000340);
    func_free_01F04358(im);
    func_free_01F03BB0(im);
    imFadeIn(im);
    func_free_01F052E8(im->act, 0x310);
    func_free_01F02C38(im, im->act, 1, im->act, 0);
}
