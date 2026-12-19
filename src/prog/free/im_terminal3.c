#include "common.h"
#include "im.h"
#include "im_trace.h"

void func_free_01F19EC0(Im *im)
{
    int cid = im->act;

    func_free_01F02C38(im, cid, 2, cid, 0);
    func_free_01F03108(im, cid);
}
