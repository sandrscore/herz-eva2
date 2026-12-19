#include "common.h"
#include "im.h"
#include "im_trace.h"

void func_free_01F14648(Im *im)
{
    func_free_01F052E8(im->act, 0x1000610);
    func_free_01F02098(im, 240);
    func_free_01F04358(im);
    func_free_01F40860(im->act, 2);
    func_free_01F03BB0(im);
    imFadeIn(im);
    func_free_01F052E8(im->act, 0x5000610);
    imMotionAuto(im->act, 0x1000580);
    func_free_01F02C38(im, im->act, 1, im->act, 0);
    func_free_01F03108(im, im->act);
}

void func_free_01F146E8(Im *im)
{
    func_free_01F04358(im);
    func_free_01F03BB0(im);
    imFadeIn(im);
    func_free_01F052E8(im->act, 0x580);
    func_free_01F03108(im, im->act);
}
