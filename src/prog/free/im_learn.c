#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Studying computers: what is said depends on how good one is already. */

int func_free_01F1BC60(int v)
{
    if (v < 10)
        return 4;
    if (v < 20)
        return 5;
    if (v < 40)
        return 6;
    if (v < 60)
        return 7;
    if (v < 80)
        return 8;
    return 9;
}

void func_free_01F1BCA8(Im *im)
{
    int cid = im->act;
    int stopped;

    func_free_01F02C38(im, 0, 1, cid, 0);
    func_free_01F052E8(cid, func_free_01F0E020(cid));
    func_free_01F04358(im);
    stopped = func_free_01F02A78(im, func_free_01F03B98(im));
    imMotionAuto(cid, func_free_01F0DFB8(cid));
    imFadeIn(im);
    if (!stopped) {
        func_free_01F02C38(im, 0, func_free_01F1BC60(func_00165A38(cid, 3)), 0, 0);
        if (func_00165B10(cid, 3)) {
            char buf[16];

            func_free_01F02C38(im, cid, 2, cid, 0);
            func_001507C8(buf, "%D", func_00165AA0(cid, 3, func_0010CC00(6) + 1));
            func_free_01F03A20(im, "$o", buf);
            func_free_01F02C38(im, 0, 11, 0, 0);
        } else {
            func_free_01F02C38(im, cid, 3, cid, 0);
        }
    } else {
        func_free_01F02C38(im, 0, 10, 0, 0);
        if (func_free_01F31600(cid) == 3)
            func_free_01F0E2E8(im);
        return;
    }
    func_free_01F052D0(cid, func_free_01F0DFB8(cid));
}

void func_free_01F1BE60(Im *im)
{
    func_free_01F19D68(im, func_free_01F1BCA8);
}
