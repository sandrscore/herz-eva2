#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Sitting at a terminal. */

void func_free_01F19D68(Im *im, void (*act)(Im *))
{
    act(im);
}

void func_free_01F19D88(Im *im)
{
    int cid = im->act;

    func_free_01F02C38(im, 0, 1, 0, 0);
    func_free_01F052E8(cid, func_free_01F0E020(cid));
    func_free_01F04358(im);
    func_free_01F03BB0(im);
    imMotionAuto(cid, func_free_01F0DFB8(cid));
    imFadeIn(im);
    func_free_01F02C38(im, cid, 2, cid, cid);
    func_free_01F03108(im, cid);
    func_free_01F052D0(cid, func_free_01F0DFB8(cid));
}

void func_free_01F19E40(Im *im)
{
    func_free_01F19D68(im, func_free_01F19D88);
}

void func_free_01F19E60(Im *im)
{
    func_free_01F19E40(im);
}
