#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Saying how bad it is. */

void func_free_01F17B90(Im *im)
{
    if (im->kind) {
        int act = im->act;
        int pas = im->pas;
        int n;

        func_free_01F02C38(im, act, 1, act, pas);
        switch (func_00166CC8(im->act)) {
        case 2:
            n = 2;
            break;
        case 3:
            n = 3;
            break;
        case 4:
            n = 4;
            break;
        case 5:
            n = 5;
            break;
        case 6:
            n = 6;
            break;
        case 7:
            n = 7;
            break;
        case 8:
            n = 8;
            break;
        default:
            n = 9;
            break;
        }
        func_free_01F02C38(im, act, n, act, pas);
    }
}
