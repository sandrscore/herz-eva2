#include "common.h"
#include "im.h"
#include "im_trace.h"

/* The telephone rings; who answers decides the text. */

void func_free_01F0E7B8(Im *im, int who)
{
    int se;

    func_free_01F046C0(im);
    func_free_01F04670(im, 0);
    se = func_0010FBB0(0x8048);
    imMotionAuto(im->act, 0x3B0);
    hhTaskSleep(120);
    func_0010FEE0(se);
    hhTaskSleep(120);
    func_free_01F046C0(im);
    if (who == 1) {
        func_free_01F02C38(im, im->act, 1, im->act, 0);
        func_free_01F052D0(im->act, 0x10003B0);
        imMotionAuto(im->act, 0x20003B0);
        func_free_01F02C38(im, im->act, 2, im->act, 0);
    } else {
        func_free_01F02C38(im, im->act, 3, im->act, 0);
    }
    func_free_01F04358(im);
    func_free_01F58178(0);
    func_free_01F749A0();
    func_free_01F04530(im);
}

void func_free_01F0E8C8(Im *im)
{
    int se;

    func_free_01F046C0(im);
    func_free_01F04670(im, 0);
    se = func_0010FBB0(0x8047);
    hhTaskSleep(300);
    func_free_01F046C0(im);
    func_0010FEE0(se);
    func_free_01F04358(im);
    func_free_01F58178(0);
    func_free_01F749A0();
    func_free_01F04530(im);
}

void func_free_01F0E940(Im *im)
{
    switch (func_free_01F38D70(im)) {
    default:
        func_free_01F0E8C8(im);
        break;
    case 1:
        func_free_01F0E7B8(im, 1);
        return;
    case 2:
        func_free_01F0E7B8(im, 2);
        return;
    }
}
