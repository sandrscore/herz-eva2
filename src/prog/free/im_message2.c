#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Passing it on. */

void func_free_01F1AF30(Im *im)
{
    int act = im->act;
    int pas = im->pas;
    int n;

    func_free_01F03A20(im, "$c", func_001695D8(act, func_001673D0(act, pas)));
    n = func_001673A0(act, pas);
    func_00167350(act, pas, 0, 0);
    func_free_01F03910(im, "$0", n);
}
