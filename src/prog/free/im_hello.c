#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Greetings. */

/* Who belongs in a kind of place. */
int D_free_01F7D988[13] = {0, 0xF00E, 0x15896, 8, 0xFF9E, 0x7F0, 0x60, 0xAFFE, 0x7F0, 0xAFFE, 0xAFFE, 0xA00E, 0xFF0};

/* Kind of place by map. */
int func_free_01F18848(int map)
{
    switch (map) {
    case 21:
    case 22:
        return 1;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        return 2;
    case 19:
    case 20:
        return 3;
    case 8:
        return 6;
    case 9:
        return 5;
    case 10:
        return 12;
    case 11:
        return 7;
    case 12:
        return 8;
    case 14:
        return 9;
    case 17:
        return 10;
    case 23:
        return 4;
    case 26:
        return 11;
    default:
        return 0;
    }
}

int func_free_01F188D8(int cid, int map)
{
    return D_free_01F7D988[func_free_01F18848(map)] & (1 << cid);
}

/* Time of day for the greeting: 0 early, 1 morning, 2 day, 3 evening, 4 night. */
int func_free_01F18920(void)
{
    int t = func_0015AF80();

    if (t <= 240)
        return 4;
    if (t <= 360)
        return 0;
    if (t <= 600)
        return 1;
    if (t <= 1020)
        return 2;
    if (t <= 1380)
        return 3;
    return 4;
}

void func_free_01F18980(Im *im)
{
    int act, pas, n;

    im->greet = 0;
    act = im->act;
    pas = im->pas;
    if (func_00167550(act, pas)) {
        n = 2;
        im->greet = 2;
    } else {
        n = func_free_01F18920() + 3;
        im->greet = 3;
    }
    func_00167588(act, pas);
    func_001676A0(act, pas);
    func_free_01F03910(im, "$0", n);
}
