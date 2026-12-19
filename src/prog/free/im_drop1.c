#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Dropping in on two others: how much the third likes the two decides what is said. */

/* The third person says line n to one of the two, if there is such a line. */
#define TRY_LINE(n, to) \
    if (func_free_01F039D8(im, n, trd, to)) { \
        func_free_01F02C38(im, trd, n, trd, to); \
        return; \
    }

void func_free_01F1C370(Im *im)
{
    int trd = im->trd;
    int act = im->act;
    int pas = im->pas;
    int sum = func_00152CB0(trd, act) + func_00152CB0(trd, pas);

    if (sum >= 3000) {
        TRY_LINE(1, act)
        TRY_LINE(1, pas)
        TRY_LINE(2, act)
        TRY_LINE(2, pas)
    } else if (sum > -1500) {
        TRY_LINE(3, act)
        TRY_LINE(3, pas)
        TRY_LINE(4, act)
        TRY_LINE(4, pas)
    } else {
        TRY_LINE(5, act)
        TRY_LINE(5, pas)
        TRY_LINE(6, act)
        TRY_LINE(6, pas)
    }
    func_free_01F029A8(im, 0, "割込セリフが見つからない");
}

void func_free_01F1C7B0(Im *im, int to, int who)
{
    int v = func_00152CB0(who, to);
    int n;

    if (v >= 1500)
        n = 8;
    else if (v > -1500)
        n = 9;
    else
        n = 10;
    func_free_01F02C38(im, who, n, who, to);
}

void func_free_01F1C820(Im *im)
{
    int trd = im->trd;
    int act = im->act;
    int pas = im->pas;

    imMotionAuto(trd, 0xE0);
    func_free_01F1C370(im);
    func_free_01F024E8(im);
    if (im->kind) {
        if (trd != func_00159D20())
            func_free_01F02C38(im, 0, 7, 0, 0);
        if (im->kind) {
            int sum, n;

            func_free_01F1C7B0(im, trd, act);
            func_free_01F1C7B0(im, trd, pas);
            sum = func_00152CB0(trd, act);
            sum += func_00152CB0(trd, pas);
            sum += func_00152CB0(act, trd);
            sum += func_00152CB0(act, pas);
            sum += func_00152CB0(pas, trd);
            sum += func_00152CB0(pas, act);
            if (sum >= 4500)
                n = 11;
            else if (sum > -4500)
                n = 12;
            else
                n = 13;
            func_free_01F02C38(im, 0, n, 0, 0);
        }
    }
}
