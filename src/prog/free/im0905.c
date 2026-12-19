#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Events 672 to 677 following another. */

void func_free_01F17AA8(Im *im)
{
    int pas = im->pas;
    int act = im->act;

    if (pas == CP_REI && func_00164CA0(0xA2E)) {
        func_free_01F042F0(im, 0x2A2);
        func_free_01F042F0(im, 0x2A3);
        func_free_01F042F0(im, 0x2A4);
        if (im->kind)
            func_00164C18(0xA2E, 0);
    } else {
        func_free_01F042F0(im, 0x2A5);
    }
    if (im->number == 905)
        func_00166FD0(pas, act);
}

void func_free_01F17B78(Im *im)
{
    func_free_01F17AA8(im);
}
