#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 97: using up an item; the text depends on its kind. */

int func_free_01F0BD30(Im *im)
{
    int ino = func_001665F0(im->act);

    if (func_00165160(ino) & 6)
        ino = func_001665F0(im->act);
    func_free_01F03A20(im, "$o", func_001652F0(ino));
    switch (func_001652B0(ino)) {
    case 1:
        return 3;
    case 2:
        return 4;
    case 3:
        return 5;
    case 4:
        return 6;
    case 5:
        return 7;
    case 6:
        return 8;
    case 8:
        return 10;
    case 9:
        return 11;
    case 10:
        return 12;
    case 11:
        return 13;
    case 12:
        return 14;
    case 13:
        return 15;
    case 15:
        return 17;
    case 16:
        return 18;
    }
    return 0;
}

void func_free_01F0BE48(Im *im)
{
    func_free_01F03910(im, "$0", func_free_01F0BD30(im));
}
