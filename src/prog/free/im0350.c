#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 350: eating together. */
void func_free_01F10388(Im *im)
{
    int cid, other, v, n;

    func_001433A8("state:%d active = %s passive = %s\n", im->kind, func_001697A8(im->act), func_001697A8(im->pas));
    if (im->kind && im->pas == func_00159D20()) {
        cid = im->pas;
        other = im->act;
    } else {
        cid = im->act;
        other = im->pas;
    }
    func_free_01F04358(im);
    func_free_01F03AD8(im, other ? 20 : 5);
    imMotionAuto(cid, 0x1000310);
    if (other)
        imMotionAuto(other, 0x1000310);
    imFadeIn(im);
    v = func_00180300(cid, 1);
    n = v >= 70 ? 4 : 5;
    if (v < 40)
        n = 6;
    func_free_01F02C38(im, cid, n, cid, 0);
    imMotionAuto(cid, 0x4000310);
    if (other)
        imMotionAuto(other, 0x4000310);
    func_free_01F052D0(cid, 0x4000310);
    func_free_01F3C218(cid);
    if (other)
        func_free_01F3C218(other);
}
