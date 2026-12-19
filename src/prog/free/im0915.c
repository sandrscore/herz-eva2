#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 915: dropping in, and talking about how the war goes. */

/* The third person says line n to one of the two, if there is such a line. */
#define TRY_LINE(n, to) \
    if (func_free_01F039D8(im, n, trd, to)) { \
        func_free_01F02C38(im, trd, n, trd, to); \
        return; \
    }

static inline int bond(int cid, int other)
{
    return func_00152C40(cid, other) + func_00152C78(cid, other);
}

void func_free_01F1D7C8(Im *im)
{
    int trd = im->trd;
    int act = im->act;
    int pas = im->pas;
    int sum = bond(trd, act);

    sum += bond(trd, pas);

    if (sum >= 3000) {
        TRY_LINE(2, act)
        TRY_LINE(2, pas)
    } else if (sum > -3000) {
        TRY_LINE(3, act)
        TRY_LINE(3, pas)
    } else {
        TRY_LINE(4, act)
        TRY_LINE(4, pas)
    }
    func_free_01F029A8(im, 0, "割込セリフが見つからない");
}

int func_free_01F1DA68(Im *im)
{
    switch (func_0015C830()) {
    case 1:
        return 0;
    case 2:
    case 3:
        return 1;
    case 4:
        return 2;
    }
    func_001051D0("../im/im0915.c", 70, "0");
    return -1;
}

void func_free_01F1DAD8(Im *im)
{
    int trd = im->trd;
    int act = im->act;
    int pas = im->pas;

    imMotionAuto(trd, 0xE0);
    func_free_01F1D7C8(im);
    func_free_01F024E8(im);
    if (im->kind) {
        if (trd != func_00159D20())
            func_free_01F02C38(im, 0, 1, 0, 0);
        if (im->kind) {
            int n = func_free_01F1DA68(im);

            func_free_01F02C38(im, act, n + 5, act, trd);
            func_free_01F02C38(im, pas, n + 5, pas, trd);
            func_free_01F02C38(im, 0, n + 8, 0, 0);
        }
    }
}
