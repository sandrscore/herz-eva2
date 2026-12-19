#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Watching television: one of eight programmes by the hour. */

int func_free_01F12DF8(int cid, int seat, int other)
{
    return func_free_01F16BE8(cid, seat, other);
}

int func_free_01F12E10(void)
{
    return func_0014FBD0(func_0015AFE0() / 3 + 1, 1, 8);
}

void func_free_01F12E50(Im *im)
{
    func_free_01F3BFE8(im->act, im->number);
    func_free_01F3C6B8(im->act);
    func_free_01F052E8(im->act, 0x370);
    func_free_01F030A8(im, 1);
    if (func_free_01F3CD40(1) == 1) {
        func_free_01F4A370(5, 1, im->act);
        func_free_01F052E8(im->act, 0x1000370);
    }
    imMotionAuto(im->act, 0x2000370);
    func_free_01F02098(im, 60);
    func_free_01F04358(im);
    func_free_01F03BB0(im);
    imFadeIn(im);
    func_free_01F02C38(im, 0, func_free_01F12E10(), 0, 0);
    if (func_free_01F3CD40(1) == 1) {
        func_free_01F4A370(5, 2, im->act);
        func_free_01F052E8(im->act, 0x1000370);
    }
    func_free_01F030D8(im);
    func_free_01F052E8(im->act, 0x3000370);
    fcLocateFree(im->act);
}
