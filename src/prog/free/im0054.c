#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 54: the answer to im0049.c. */

/* How much the others love cid on average. */
int func_free_01F0B5E8(int cid)
{
    int i, n = 0, sum = 0;

    for (i = 1; i < CP_MAX; i++)
        if (cid != i && !func_00167FB8(i)) {
            n++;
            sum += func_00152C40(i, cid);
        }
    if (n > 0)
        return sum / n;
    return 0;
}

int func_free_01F0B688(int cid, int other, int kind)
{
    int v;

    if (kind == 0) {
        v = func_00152BC8(cid);
        if (v <= 30)
            return 0;
        if (v < 70)
            return 1;
        return 2;
    }
    if (kind == 1) {
        v = func_00152C40(cid, other);
        if (v > 300)
            return 3;
        if (v >= -300)
            return 4;
        return 5;
    }
    if (kind == 2) {
        v = func_free_01F0B5E8(other);
        if (v > 300)
            return 6;
        if (v >= -300)
            return 7;
        return 8;
    }
    if (kind == 3) {
        v = func_0015C830();
        if (v < 2)
            return 9;
        if (v < 4)
            return 10;
        return 11;
    }
    ASSERT_AT("../im/im0054.c", 0xB1, 0);
    return 0;
}

void func_free_01F0B798(Im *im)
{
    int n = func_free_01F0B688(im->act, im->pas, im->advice);

    func_free_01F03910(im, "$0", n + 1);
}
