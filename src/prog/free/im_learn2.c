#include "common.h"
#include "im.h"
#include "im_trace.h"

/* The same for another skill, done at home. */

int func_free_01F1BE80(int v)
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

void func_free_01F1BEC8(Im *im)
{
    int cid = im->act;
    int se;

    func_free_01F02C38(im, 0, 1, 0, 0);
    se = func_0010FBB0(0xA045);
    func_free_01F04358(im);
    func_free_01F03BB0(im);
    imFadeIn(im);
    if (se != -1)
        func_0010FEE0(se);
    func_free_01F02C38(im, 0, func_free_01F1BE80(func_00165A38(cid, 4)), 0, 0);
    if (func_00165B10(cid, 4)) {
        char buf[16];

        func_free_01F02C38(im, cid, 2, cid, 0);
        func_001507C8(buf, "%D", func_00165AA0(cid, 4, func_0010CC00(6) + 1));
        func_free_01F03A20(im, "$o", buf);
        func_free_01F02C38(im, 0, 10, 0, 0);
    } else {
        func_free_01F02C38(im, cid, 3, cid, 0);
    }
}

void func_free_01F1C010(int cid)
{
    if (func_00165B10(cid, 4))
        func_00165AA0(cid, 4, func_0010CC00(6) + 1);
}

void func_free_01F1C068(Im *im)
{
    if (im->kind)
        func_free_01F1BEC8(im);
}
