#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Being given a message to pass on. */

void func_free_01F1AED8(Im *im)
{
    int who = func_001673D0(im->act, im->pas);

    func_free_01F03A20(im, "$o", func_001695D8(im->act, who));
}
