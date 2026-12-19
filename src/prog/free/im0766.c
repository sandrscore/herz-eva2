#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Events 766 on: working at the city's defences. */

void func_free_01F194A0(Im *im)
{
    func_free_01F052E8(im->act, im->number == 766 ? 0x1000640 : 0x1000340);
}

int func_free_01F194D8(Im *im)
{
    int motion = im->number == 766 ? 0x1000590 : 0x1000310;

    imMotionAuto(im->act, motion);
    return motion;
}

/* How much gets done, by skill. */
int func_free_01F19520(int cid)
{
    int v = func_00165A38(cid, 2);
    int n;

    if (v < 10)
        n = 3;
    else if (v < 20)
        n = 4;
    else if (v < 30)
        n = 6;
    else if (v < 40)
        n = 9;
    else if (v < 50)
        n = 14;
    else if (v < 60)
        n = 20;
    else if (v < 70)
        n = 30;
    else if (v < 80)
        n = 45;
    else if (v < 90)
        n = 70;
    else
        n = 99;
    func_0015C8F0(n);
    return n;
}

void func_free_01F195C8(Im *im)
{
    char a[64], b[64];
    int n, left, motion;

    func_free_01F02C38(im, im->act, 1, im->act, 0);
    func_free_01F194A0(im);
    func_free_01F02098(im, 120);
    func_free_01F04358(im);
    func_free_01F03BB0(im);
    n = func_free_01F19520(im->act);
    left = func_0015C8A0();
    motion = func_free_01F194D8(im);
    if (left > 0)
        func_free_01F02C38(im, im->act, 2, im->act, 0);
    else
        func_free_01F02C38(im, im->act, 4, im->act, 0);
    imFadeIn(im);
    if (left > 0 && im->kind) {
        func_001526F0(n, a);
        func_001526F0(left, b);
        func_free_01F03A20(im, "$o", a);
        func_free_01F03A20(im, "$p", b);
        func_free_01F02C38(im, 0, 3, 0, 0);
    }
    func_free_01F03108(im, im->act);
    func_free_01F052D0(im->act, motion);
    func_free_01F4A2A8(0x61, 3, 0);
}

void func_free_01F19728(Im *im)
{
    func_free_01F195C8(im);
}
