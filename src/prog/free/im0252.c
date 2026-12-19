#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 252: an ending talk, for Shinji and for Gendo. */

void func_free_01F0CB28(Im *im)
{
    func_free_01F03238(im);
}

void func_free_01F0CB40(Im *im)
{
    int act = im->act;
    int pas = im->pas;

    func_free_01F02C38(im, act, 1, act, pas);
    func_free_01F02C38(im, pas, 2, pas, act);
    func_free_01F02C38(im, act, 3, act, pas);
    func_free_01F02C38(im, pas, 4, pas, act);
    func_free_01F02C38(im, act, 5, act, pas);
    func_free_01F02C38(im, act, 6, act, pas);
    func_free_01F02C38(im, pas, 7, pas, act);
    func_free_01F02C38(im, act, 8, act, pas);
}

void func_free_01F0CC30(Im *im)
{
    int act = im->act;
    int pas = im->pas;

    func_free_01F02C38(im, act, 9, act, pas);
    func_free_01F02C38(im, pas, 10, pas, act);
    func_free_01F02C38(im, act, 11, act, pas);
    func_free_01F02C38(im, pas, 12, pas, act);
    func_free_01F02C38(im, act, 13, act, pas);
    func_free_01F02C38(im, pas, 14, pas, act);
    func_free_01F02C38(im, act, 15, act, pas);
    func_free_01F02C38(im, pas, 16, pas, act);
    func_free_01F02C38(im, act, 17, act, pas);
    func_free_01F02C38(im, pas, 18, pas, act);
    func_free_01F02C38(im, act, 19, act, pas);
    func_free_01F02C38(im, pas, 20, pas, act);
}

void func_free_01F0CD80(Im *im)
{
    if (im->kind == 0)
        return;
    switch (func_00159D20()) {
    case CP_SHINJI:
        func_free_01F0CB40(im);
        break;
    case CP_GENDO:
        func_free_01F0CC30(im);
        break;
    }
    func_free_01F01F80(im);
    func_free_01F0CB28(im);
}
