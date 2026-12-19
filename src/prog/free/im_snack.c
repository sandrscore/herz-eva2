#include "common.h"
#include "im.h"
#include "im_trace.h"

/* A snack is offered. */

unsigned char D_free_01F7D060[4] = {5, 6, 8, 9};

int func_free_01F0D640(Im *im)
{
    return D_free_01F7D060[func_0010CC00(4)];
}

void func_free_01F0D678(Im *im)
{
    int act = im->act;
    int pas = im->pas;
    int n, ino;

    func_free_01F02C38(im, act, 1, act, pas);
    func_free_01F02C38(im, pas, 2, pas, act);
    n = func_00165C68(act);
    if (func_free_01F4D128(act) == 23)
        n += func_free_01F789E8(act);
    if (n < 16) {
        ino = func_free_01F0D640(im);
        func_free_01F03A20(im, "$o", func_001652F0(ino));
        func_free_01F02C38(im, pas, 3, pas, act);
        func_free_01F02C38(im, 0, 4, 0, 0);
        func_00165E08(act, ino);
    }
}
