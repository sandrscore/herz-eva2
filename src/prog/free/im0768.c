#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Finding something out at a terminal. */

void func_free_01F19758(Im *im)
{
    int cid = im->act;
    int motion, n;

    func_free_01F02C38(im, cid, 1, cid, 0);
    func_free_01F052E8(cid, func_free_01F0E020(cid));
    func_free_01F02098(im, 120);
    func_free_01F04358(im);
    func_free_01F03BB0(im);
    imFadeIn(im);
    motion = func_free_01F0DFB8(cid);
    imMotionAuto(cid, motion);
    func_free_01F02C38(im, cid, 2, cid, 0);
    n = func_0016D0F0();
    func_0016CD18(n);
    func_free_01F03A20(im, "$o", func_001527C8(n));
    func_free_01F02C38(im, 0, 3, 0, 0);
    func_free_01F03108(im, im->act);
    func_free_01F052D0(cid, motion);
}
