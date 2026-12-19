#include "common.h"
#include "im.h"

/* Event 49: asking advice. */

const char *D_free_01F7CEE8[4] = {"自分に自信がない", "恋愛相談", "人間関係の相談", "今後について"};

int func_free_01F0B1B0(Im *im)
{
    return func_001615B0(D_free_01F7CEE8);
}

int func_free_01F0B1D0(Im *im)
{
    int cid = im->act;
    int wish;

    if (func_00152BC8(cid) <= 30)
        return 0;
    wish = func_00152DE0(cid, 1);
    if (wish == 5)
        return 1;
    if (wish == 4)
        return 2;
    return 3;
}

void func_free_01F0B238(Im *im)
{
    int n;

    if (im->act == func_00159D20())
        n = func_free_01F0B1B0(im);
    else
        n = func_free_01F0B1D0(im);
    im->advice = n;
    func_free_01F03910(im, "$0", n + 2);
}
