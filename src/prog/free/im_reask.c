#include "common.h"
#include "im.h"
#include "im_trace.h"

/* The answer given in im_answer.c, with event 10's texts. */
void func_free_01F0A1D0(Im *im)
{
    int key = im->answer;

    if (im->kind) {
        func_free_01F03A48(im, 10);
        func_free_01F02C38(im, im->act, key, im->act, im->pas);
    }
}
