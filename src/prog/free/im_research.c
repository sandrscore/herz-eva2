#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Events 769 to 772: Ritsuko's research. */

/* Each try makes the next more likely. */
int func_free_01F19988(Im *im)
{
    int flag, n;

    switch (im->number) {
    case 769:
        flag = 3;
        break;
    case 770:
        flag = 4;
        break;
    case 771:
        flag = 5;
        break;
    case 772:
        flag = 6;
        break;
    default:
        return 0;
    }
    n = func_00164CA0(flag) + 1;
    if (n > 30)
        n = 30;
    func_00164C18(flag, n);
    func_001433A8("リツコ研究---------------------------------------im%04d  成功確率 %d/%d\n", im->number, n, 30);
    return func_0010CC00(30) < n;
}

int func_free_01F19A68(Im *im)
{
    return func_free_01F19988(im) ? 0xA2A : -1;
}

void func_free_01F19A98(int what)
{
    switch (what) {
    case 0xA2A:
        func_0015D668();
        break;
    case 0xA2B:
        func_0015D708();
        break;
    case 0xA2C:
        func_0015D6C8();
        break;
    case 0xA2D:
        func_0015D6E8();
        break;
    }
    GM_NO_SIBCALL(what);
}

void func_free_01F19B28(Im *im, int (*study)(Im *))
{
    int cid = im->act;
    int what;

    func_free_01F052E8(cid, func_free_01F0E020(cid));
    func_free_01F04358(im);
    func_free_01F03BB0(im);
    imMotionAuto(cid, func_free_01F0DFB8(cid));
    imFadeIn(im);
    what = study(im);
    if (what != -1) {
        func_free_01F02C38(im, cid, 1, cid, 0);
        func_free_01F02C38(im, 0, 3, 0, 0);
        if (func_00159D20() == CP_RITSUKO)
            func_free_01F19A98(what);
        else
            func_00164C18(what, 1);
    } else {
        func_free_01F02C38(im, cid, 2, cid, 0);
        func_free_01F02C38(im, 0, 4, 0, 0);
    }
    func_free_01F052D0(cid, func_free_01F0DFB8(cid));
}

void func_free_01F19C58(Im *im)
{
    func_free_01F19B28(im, func_free_01F19A68);
}
