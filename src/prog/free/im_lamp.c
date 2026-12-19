#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Switching the light off and on. */

Vec4 D_free_01F7D170 = {-2.08f, 0.0f, 4.87f, 1.0f};

void func_free_01F0F2E0(Im *im, int off)
{
    int map = func_free_01F4D128(im->act);

    if (func_free_01F3CA50(im->act, im->number)) {
        func_free_01F3BFE8(im->act, im->number);
        func_free_01F3C6B8(im->act);
        imMotionAuto(im->act, 0x510);
        func_free_01F052D0(im->act, 0x510);
        if (off) {
            func_free_01F41388(map, 0);
            func_001433A8("明り消す\n");
        } else {
            func_free_01F41388(map, 1);
            func_001433A8("明り付ける\n");
        }
        func_free_01F3C218(im->act);
        if (map == 4)
            func_free_01F4BB70(im->act, &D_free_01F7D170);
    }
    GM_NO_SIBCALL(im);
}

void func_free_01F0F3C0(Im *im)
{
    int cid = im->act;

    if (cid == func_00159D20() && func_00152BC8(cid) < 30) {
        imMotionAuto(cid, 0x60);
        func_free_01F02C38(im, 0, 1, 0, 0);
    } else {
        func_free_01F0F2E0(im, 0);
    }
}

void func_free_01F0F450(Im *im)
{
    func_free_01F0F2E0(im, 1);
}
