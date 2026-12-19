#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Dropping in: the friendship between them. */

/* The third person says line n to one of the two, if there is such a line. */
#define TRY_LINE(n, to) \
    if (func_free_01F039D8(im, n, trd, to)) { \
        func_free_01F02C38(im, trd, n, trd, to); \
        return; \
    }

void func_free_01F1C990(Im *im)
{
    int trd = im->trd;
    int act = im->act;
    int pas = im->pas;
    int sum = func_00152C40(trd, act) + func_00152C40(trd, pas);

    if (sum >= 3000) {
        TRY_LINE(2, act)
        TRY_LINE(2, pas)
    } else if (sum > -1500) {
        TRY_LINE(3, act)
        TRY_LINE(3, pas)
    } else {
        TRY_LINE(4, act)
        TRY_LINE(4, pas)
    }
    func_free_01F029A8(im, 0, "割込セリフが見つからない");
}

void func_free_01F1CBF0(Im *im, int who, int to)
{
    int v = func_00152C40(who, to);
    int n;

    if (v >= 500)
        n = 5;
    else if (v > -500)
        n = 6;
    else
        n = 7;
    func_free_01F02C38(im, who, n, who, to);
}

void func_free_01F1CC60(Im *im)
{
    int trd = im->trd;
    int act = im->act;
    int pas = im->pas;

    imMotionAuto(trd, 0xE0);
    func_free_01F1C990(im);
    func_free_01F024E8(im);
    if (im->kind) {
        if (trd != func_00159D20())
            func_free_01F02C38(im, 0, 1, 0, 0);
        if (im->kind) {
            int sum, n;

            func_free_01F1CBF0(im, act, trd);
            func_free_01F1CBF0(im, pas, trd);
            sum = func_00152C40(act, pas) + func_00152C40(pas, act);
            if (sum >= 1000)
                n = 8;
            else if (sum >= 0)
                n = 9;
            else
                n = 10;
            func_free_01F02C38(im, 0, n, 0, 0);
        }
    }
}
